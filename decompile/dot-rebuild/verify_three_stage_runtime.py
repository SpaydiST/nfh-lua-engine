#!/usr/bin/env python3
"""Replay rebuilt game logic against the supplied Build 84 profile.

This is not a GUI, media-device, or original-game equivalence test.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
import tempfile
import zipfile

import verify_showcase_data as fixtures

ROOT = Path(__file__).resolve().parent
CASES = {
    "peep": "rebuild_host/test_real_peep_win.cpp",
    "mail": "rebuild_host/test_real_mail_behaviors.cpp",
    "mail_queue": "rebuild_host/test_real_mail_queue.cpp",
    "mail_hazards": "rebuild_host/test_real_mail_hazards.cpp",
    "combinations": "rebuild_host/test_real_combinations.cpp",
    "traces": "rebuild_host/test_real_traces.cpp",
    "sofa": "rebuild_host/test_real_sofa_session.cpp",
    "sofa_queue": "rebuild_host/test_real_sofa_queue.cpp",
    "actions": "rebuild_host/test_real_diagnostic_actions.cpp",
    "world_pointer": "rebuild_host/test_real_world_pointer.cpp",
    "pointer": "rebuild_host/test_real_pointer.cpp",
    "engine_lifecycle": "rebuild_host/test_real_engine_lifecycle.cpp",
    "engine_negative": "rebuild_host/test_parity_negative.cpp",
    "engine_ui": "rebuild_host/test_episode_ui.cpp",
    "engine_time_limit": "rebuild_host/test_real_engine_time_limit.cpp",
    "engine_caught": "rebuild_host/test_real_caught_presentation.cpp",
    "engine_camera": "rebuild_scene_render/test_scene_camera.cpp",
    "engine_neighbor_icons": "rebuild_host/test_real_neighbor_icons.cpp",
    "engine_render_perf": "rebuild_host/bench_camera_render.cpp",
    "engine_focus": "rebuild_scene_render/test_camera_focus.cpp",
    "engine_audio": "rebuild_audio/test_event_audio.cpp",
    "engine_music": "rebuild_audio/test_background_music.cpp",
    "engine_event_bridge": "rebuild_host/test_real_engine_event_bridge.cpp",
    "house": "rebuild_host/test_real_house.cpp",
    "pie": "rebuild_host/test_real_pie_diagnostic.cpp",
    "pie_glue": "rebuild_host/test_real_pie_glue.cpp",
    "pie_new_tricks": "rebuild_host/test_real_pie_new_tricks.cpp",
    "pie_glue_identity": "rebuild_host/test_pie_glue_identity.cpp",
    "pie_swap_identity": "rebuild_host/test_pie_swap_identity.cpp",
    "pie_doors": "rebuild_host/test_real_pie_door_contention.cpp",
    "pie_open": "rebuild_host/test_pie_invalid_open.cpp",
    "peep_singleuse": "rebuild_host/test_real_peep_singleuse.cpp",
    "peep_order": "rebuild_host/test_real_peep_gfx_order.cpp",
    "classic_order": "rebuild_host/test_classic_gfx_order.cpp",
}

EXPLICIT_MEDIA_CASES = {"pie", "pie_glue", "pie_new_tricks", "engine_event_bridge", "engine_caught", "world_pointer"}


def house_variants(directory):
    """Independent 1x1 BGR TGA with a different signature from release art."""
    header = bytearray(18)
    header[2], header[12], header[14], header[16], header[17] = 2, 1, 1, 24, 0x20
    tga = bytes(header) + bytes((0xD1, 0x61, 0x11))
    for path, resource, payload in (
        ("compatible.pack", "HOUSE/House14.TGA", tga),
        ("no-house.pack", "demo/elsewhere.tga", tga),
        ("bad-tga.pack", "house/house14.tga", b"not a TGA"),
    ):
        with zipfile.ZipFile(directory / path, "w") as archive:
            archive.writestr(resource, payload)


def pie_media_repack(data, output, graphics, sound):
    """New pack names, no fallback, reordered uppercase Windows-style members."""
    output.mkdir()
    shutil.copyfile(data / "gamedata.bnd", output / "gamedata.bnd")
    uppercase = str.maketrans("abcdefghijklmnopqrstuvwxyz", "ABCDEFGHIJKLMNOPQRSTUVWXYZ")
    paths = []
    for source, filename in ((graphics, "fresh.color"), (sound, "fresh.sound")):
        path = output / filename
        paths.append(path)
        written = set()
        with zipfile.ZipFile(source) as incoming, zipfile.ZipFile(path, "w", zipfile.ZIP_STORED) as target:
            for entry in reversed(incoming.infolist()):
                if entry.is_dir():
                    continue
                name = entry.filename.translate(uppercase).replace("/", chr(92))
                if name in written:
                    raise ValueError(f"cannot form an unambiguous Windows-style media repack: {entry.filename}")
                written.add(name)
                target.writestr(name, incoming.read(entry))
    return paths


def peep_compatibility_variants(data, root):
    """Use modified game data, not an altered hash or a graphics-only repack."""
    source = data / "gamedata.bnd"
    changed = {"generic/objects.xml", "generic/anims.xml", "generic/trigger.xml",
               "level_peep/objects.xml", "level_peep/anims.xml", "level_peep/level.xml",
               "level_peep/combine.xml", "level_peep/tricks.xml", "level_peep/trigger.xml"}
    for mode in ("edited", "missing-recipe", "optional-triggers"):
        out = root / mode
        out.mkdir()
        with zipfile.ZipFile(source) as incoming, zipfile.ZipFile(out / "gamedata.bnd", "w") as archive:
            for entry in incoming.infolist():
                key = entry.filename
                if mode == "optional-triggers" and key in {"generic/trigger.xml", "level_peep/trigger.xml"}:
                    continue
                payload = incoming.read(entry)
                if key in changed:
                    # Insert a comment after the declaration (some level documents
                    # have a legacy comment byte and use the exact declaration).
                    payload = payload.replace(b'?>', b'?>\n<!-- Modified edition -->', 1)
                if mode == "edited" and key == "level_peep/objects.xml":
                    assert b'gui/inv/i_cable_norm.tga' in payload
                    payload = payload.replace(b'gui/inv/i_cable_norm.tga', b'gui/inv/i_pins_norm.tga', 1)
                if mode == "missing-recipe" and key == "level_peep/combine.xml":
                    payload = payload.replace(b'name="superglue"', b'name="invalid_ingredient"', 1)
                if mode == "optional-triggers" and key == "level_peep/level.xml":
                    assert b'364/375' in payload
                    payload = payload.replace(b'364/375', b'374/375', 1)
                archive.writestr(entry.filename, payload)
        for name in ("gfxdata.bnd", "sfxdata.bnd", "sfxdatahigh.bnd"):
            if (data / name).is_file() and mode in {"edited","missing-recipe"}:
                try:
                    os.link(data / name, out / name)
                except OSError:
                    shutil.copyfile(data / name, out / name)
        yield mode, out


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("data", type=Path, help="directory with the verified game profile and actual media")
    parser.add_argument("--episodes", nargs="+", choices=CASES, default=["peep", "mail", "sofa"])
    parser.add_argument("--peep-compat", action="store_true", help="exercise compatible and incomplete Peep mod fixtures")
    parser.add_argument("--jobs", type=int, default=4, choices=range(1, 7))
    parser.add_argument("--pie-graphics", type=Path, help="also replay Pie with this explicit graphics pack")
    parser.add_argument("--pie-sound", type=Path, help="also replay Pie with this explicit audio pack")
    parser.add_argument("--pie-repack", action="store_true", help="repeat explicit Pie checks with newly repacked media")
    args = parser.parse_args()
    if bool(args.pie_graphics) != bool(args.pie_sound) or (args.pie_graphics and not EXPLICIT_MEDIA_CASES.intersection(args.episodes)):
        parser.error("Pass both explicit Pie media paths and include a compatible media case in --episodes")
    if args.pie_repack and not args.pie_graphics:
        parser.error("--pie-repack requires explicit graphics and sound inputs")
    if args.peep_compat and "peep" not in args.episodes:
        parser.error("--peep-compat requires the peep case")
    data = args.data.resolve()
    with (data / "gamedata.bnd").open("rb") as file:
        if hashlib.file_digest(file, "sha256").hexdigest() != fixtures.EXPECTED:
            raise SystemExit("Against unknown game logic, the recorded replay would be invalid")
    cc = shlex.split(os.environ.get("CXX", "g++"))
    flags = ["-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
             "-fsanitize=undefined", "-fno-sanitize-recover=all", "-pthread"]
    sources = [path for path in fixtures.CASES[7][1] if path != "rebuild_host/test_real_host_media.cpp"]
    cases = {key: CASES[key] for key in args.episodes}

    with tempfile.TemporaryDirectory(prefix="nfh-three-stage-") as directory:
        scratch = Path(directory)
        snapshot = scratch / "source"
        for folder in [*ROOT.glob("rebuild_*"), ROOT / "loader_model"]:
            if not folder.is_dir():
                continue
            for source in folder.rglob("*"):
                if source.is_file() and source.suffix in {".h", ".hpp", ".cpp", ".inc"}:
                    destination = snapshot / source.relative_to(ROOT)
                    destination.parent.mkdir(exist_ok=True, parents=True)
                    shutil.copy2(source, destination)
        if "pie_open" in cases:
            invalid_open = Path("rebuild_host/test_pie_invalid_open.py")
            shutil.copy2(ROOT / invalid_open, snapshot / invalid_open)

        def compile_one(item):
            number, path = item
            obj = scratch / f"part{number}.o"
            media_flag = []
            if all((data / archive).is_file() for archive in ("gfxdata.bnd", "sfxdata.bnd")):
                if path == CASES["peep"]:
                    media_flag.append("-DNFH_PEEP_RELEASE_MEDIA")
                elif path == CASES["mail"]:
                    media_flag.append("-DNFH_MAIL_RELEASE_MEDIA")
            subprocess.run([*cc, *flags, *media_flag, "-c", str(snapshot / path), "-o", str(obj)], check=True)
            return obj

        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            objects = list(pool.map(compile_one, enumerate([*sources, *cases.values()])))
        shared=objects[:len(sources)]
        repacked_data = scratch / "repacked-data"
        repacked_paths = (pie_media_repack(data, repacked_data, args.pie_graphics.resolve(), args.pie_sound.resolve())
                          if args.pie_repack else None)
        for (episode, _), main_object in zip(cases.items(), objects[len(sources):]):
            exe = scratch / episode
            run = scratch / f"{episode}-run"
            run.mkdir()
            subprocess.run([*cc, *flags, *map(str,shared), str(main_object), "-lz", "-o", str(exe)], check=True)
            params = [str(exe), str(data)]
            if episode in {"engine_audio", "engine_music"}:
                subprocess.run([*params, str(data / "sfxdata.bnd")], cwd=run, check=True)
                subprocess.run([*params, str(data / "sfxdatahigh.bnd")], cwd=run, check=True)
                if repacked_paths:
                    subprocess.run([str(exe), str(repacked_data), str(repacked_paths[1])],
                                   cwd=run, check=True)
                print(f"PASS portable shared {episode}", flush=True)
                continue
            if episode == "pie_open":
                subprocess.run([sys.executable, str(snapshot / invalid_open),
                                str(exe), str(data / "gamedata.bnd")], cwd=run, check=True)
                print("PASS portable pie OpenStage isolation", flush=True)
                continue
            if episode == "house":
                house_variants(run)
                params.append(str(run))
            subprocess.run(params, cwd=run, check=True)
            print(f"PASS portable {episode} episode", flush=True)
            if episode == "peep" and args.peep_compat:
                for mode, variant in peep_compatibility_variants(data, scratch):
                    replay = [str(exe), str(variant)]
                    if mode != "edited":
                        replay.append(mode)
                    subprocess.run(replay, cwd=variant, check=True)
                    print(f"PASS portable peep compatible data: {mode}", flush=True)
            if episode in {"engine_ui", "engine_neighbor_icons"} and repacked_paths:
                subprocess.run([str(exe), str(repacked_data), str(repacked_paths[0])],
                               cwd=run, check=True)
                print(f"PASS portable {episode} with fresh media repack", flush=True)
            if episode in EXPLICIT_MEDIA_CASES and args.pie_graphics:
                other = scratch / f"{episode}-other-media-run"
                other.mkdir()
                subprocess.run([*params, str(args.pie_graphics.resolve()), str(args.pie_sound.resolve())],
                               cwd=other, check=True)
                print(f"PASS portable {episode} episode with explicit media", flush=True)
                if repacked_paths:
                    repack_run = scratch / f"{episode}-repack-run"
                    repack_run.mkdir()
                    subprocess.run([str(exe), str(repacked_data), *map(str, repacked_paths)],
                                   cwd=repack_run, check=True)
                    print(f"PASS portable {episode} episode with fresh media repack", flush=True)

if __name__ == "__main__":
    main()

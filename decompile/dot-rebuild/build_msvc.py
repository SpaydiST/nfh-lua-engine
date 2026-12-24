#!/usr/bin/env python3
"""Build the rebuilt Build 84 engine and its replay tests with MSVC x86, and run them.

  python build_msvc.py --out DIR                       build NFH84-Rebuilt.exe
  python build_msvc.py --out DIR --data BUILD/data --tests all
  python build_msvc.py --out DIR --data BUILD/data --tests mail sofa --no-host

Objects are kept in DIR and reused while neither the source nor a header it includes changed.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import os
import re
from pathlib import Path
import shutil
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parent
sys.path[:0] = [str(ROOT), str(ROOT / "rebuild_host")]
import build_dev_host
import verify_showcase_data as fixtures
from verify_three_stage_runtime import CASES, house_variants

MINIZ = ROOT.parents[1] / "source/mod/vendor/miniz"
# pie_open is driven by its own Python script.
RUNNABLE = [name for name in CASES if name != "pie_open"]
# Tests of one module: no profile, at most the level data to read.
UNITS = {Path(p).stem.replace("test_", "unit_"): p for p in (
    "rebuild_app/UserData_test.cpp", "rebuild_audio/test_pcm_wave.cpp",
    "rebuild_core/test_room_routing.cpp", "rebuild_episodes/test_episode_states.cpp", "rebuild_host/test_diagnostic_viewport.cpp",
    "rebuild_host/test_door_handshake.cpp", "rebuild_host/test_game_fonts.cpp", "rebuild_assetmap/test_asset_map.cpp", "rebuild_loader/test_level_config.cpp",
    "rebuild_scene_render/test_world_draw.cpp", "rebuild_scene_render/test_animation_clock.cpp",
    "rebuild_start/test_classic_woody_intro.cpp", "rebuild_pie/pie_intro_test.cpp", "rebuild_motion/test_interaction_reach.cpp",
    "rebuild_host/test_frame_cadence.cpp", "rebuild_jobs/test_script_queue.cpp",
    "rebuild_motion/test_actor_motion.cpp", "rebuild_motion/test_speed_assets.cpp", "rebuild_peep/test_peep_adapter.cpp",
    "rebuild_scene_render/test_frame_binding.cpp", "rebuild_scene_render/test_scene_render.cpp",
    "rebuild_start/test_peep_handoff.cpp",
    "rebuild_start/test_peep_startup.cpp", "rebuild_tga/test_tga.cpp", "rebuild_tick/test_world_tick.cpp",
    "rebuild_timing/test_animation_timing.cpp", "rebuild_video/test_alpha_native.cpp", "rebuild_video/test_video_pixels.cpp")}
QUEUES = {n: f"rebuild_host/test_real_{n}.cpp" for n in ("mail_queue", "sofa_queue", "mod_path", "routes")}
QUEUES["menu_pages"] = "rebuild_host/test_menu_pages.cpp"
QUEUES["touch"] = "rebuild_host/test_touch.cpp"
QUEUES["host_media"] = "rebuild_host/test_real_host_media.cpp"
CASES = {**CASES, **UNITS, **QUEUES}
RUNNABLE += [*UNITS, *QUEUES]
IMPORTER = Path("rebuild_app/import_build84_profile_cli.cpp")
IMPORTER_NEEDS = [Path(p) for p in ("rebuild_app/UserData.cpp", "rebuild_bnd/bnd.cpp", "rebuild_integration/campaign_catalog.cpp", "rebuild_loader/level_config.cpp")]
METER = Path("rebuild_audio/win_peak.cpp")
LIBS = "gdi32 user32 comdlg32 shell32 winmm ole32 mfuuid shlwapi advapi32".split()


def environment():
    if os.environ.get("VSCMD_ARG_TGT_ARCH") == "x86":
        return dict(os.environ)
    where = Path(os.environ["ProgramFiles(x86)"]) / "Microsoft Visual Studio/Installer/vswhere.exe"
    root = subprocess.check_output([str(where), "-latest", "-products", "*", "-requires",
        "Microsoft.VisualStudio.Component.VC.Tools.x86.x64", "-property", "installationPath"], text=True).strip()
    dump = subprocess.check_output(f'cmd /s /c ""{root}\\Common7\\Tools\\VsDevCmd.bat" -arch=x86 -host_arch=x64 >nul && set"',
                                   text=True, errors="replace")
    return dict(line.split("=", 1) for line in dump.splitlines() if "=" in line)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--data", type=Path)
    parser.add_argument("--tests", nargs="+", default=[], choices=["all", *RUNNABLE])
    parser.add_argument("--no-host", action="store_true")
    parser.add_argument("--no-run", action="store_true", help="build the tests and stop")
    parser.add_argument("--jobs", type=int, default=max(2, (os.cpu_count() or 4) // 2))
    args = parser.parse_args()
    if args.tests and not args.data:
        parser.error("--tests needs --data")
    out = args.out.resolve()
    (out / "obj").mkdir(parents=True, exist_ok=True)
    env = environment()
    cl = next(str(Path(p) / "cl.exe") for p in env.get("PATH", env.get("Path", "")).split(";") if (Path(p) / "cl.exe").is_file())
    def includes(file, seen):
        """Every project header reached through #include "...", read once."""
        for name in re.findall(rb'^\s*#\s*include\s*"([^"]+)"', file.read_bytes(), re.M):
            header = (file.parent / os.fsdecode(name)).resolve()
            if header not in seen and header.is_file():
                seen.add(header)
                includes(header, seen)
        return seen

    shim = b"".join(p.read_bytes() for p in sorted((ROOT / "msvc_shim").iterdir()))
    flags = ["/nologo", "/c", "/std:c++17", "/EHsc", "/O2", "/MT", "/W3", "/utf-8", "/permissive-", "/Zc:__cplusplus",
             "/D_WIN32_WINNT=0x0601", "/DNOMINMAX", "/D_CRT_SECURE_NO_WARNINGS", f"/I{ROOT / 'msvc_shim'}"]

    def compile_one(path):
        full = path if path.is_absolute() else ROOT / path
        extra = []
        if path.as_posix() == CASES["peep"]: extra = ["/DNFH_PEEP_RELEASE_MEDIA"]
        if path.as_posix() == CASES["mail"]: extra = ["/DNFH_MAIL_RELEASE_MEDIA"]
        if full.name == "HostWin32.cpp": extra = ["/DUNICODE", "/D_UNICODE"]
        local = [f for f in flags if full.suffix != ".c" or not f.startswith(("/std", "/Zc", "/permissive"))]
        key = hashlib.sha256(full.read_bytes() + shim + b"".join(h.read_bytes() for h in sorted(includes(full, set()))) + repr((local, extra)).encode()).hexdigest()
        obj = out / "obj" / (full.parent.name + "__" + full.stem + ".obj")
        stamp = obj.with_suffix(".key")
        if obj.is_file() and stamp.is_file() and stamp.read_text() == key:
            return obj
        run = subprocess.run([cl, *local, *extra, str(full), f"/Fo{obj}"], env=env, capture_output=True, text=True, errors="replace")
        if run.returncode:
            stamp.unlink(missing_ok=True)
            errors = [line for line in run.stdout.splitlines() if " error C" in line]
            raise RuntimeError("\n".join([str(path), *errors[:20]]) if errors else f"{path}\n{run.stdout[-3500:]}")
        stamp.write_text(key)
        return obj

    def link(exe, objects, *options):
        run = subprocess.run([str(Path(cl).with_name("link.exe")), "/nologo", "/STACK:8388608", f"/OUT:{exe}", *options,
                              *map(str, objects), *(lib + ".lib" for lib in LIBS)], env=env, capture_output=True, text=True, errors="replace")
        if run.returncode:
            raise RuntimeError(f"link {exe.name}\n{run.stdout[-3500:]}")

    miniz = [MINIZ / f"{n}.c" for n in ("miniz", "miniz_tinfl", "miniz_tdef", "miniz_zip")]
    names = RUNNABLE if "all" in args.tests else args.tests
    host = [] if args.no_host else [Path(p) for p in build_dev_host.src]
    importer = [IMPORTER, *IMPORTER_NEEDS, METER] if host else []
    shared = [Path(p) for p in fixtures.CASES[7][1] if p != "rebuild_host/test_real_host_media.cpp"] if names else []
    units = list(dict.fromkeys([*miniz, *host, *importer, *shared, *(Path(CASES[n]) for n in names)]))
    started = time.time()
    def guarded(path):
        try: return compile_one(path)
        except RuntimeError as error: return error
    with ThreadPoolExecutor(args.jobs) as pool:
        built = dict(zip(units, pool.map(guarded, units)))
    failed = [e for e in built.values() if isinstance(e, RuntimeError)]
    for error in failed: print("COMPILE FAILED", error, flush=True)
    if failed: raise SystemExit(1)
    print(f"compiled {len(units)} units in {time.time() - started:.0f}s", flush=True)
    if host:
        exe = out / "NFH84-Rebuilt.exe"
        link(exe, [built[p] for p in [*host, *miniz]], "/SUBSYSTEM:WINDOWS")
        print("HOST", exe, hashlib.sha256(exe.read_bytes()).hexdigest(), flush=True)
        tool = out / "NFH84-ImportProfile.exe"
        link(tool, [built[p] for p in [IMPORTER, *IMPORTER_NEEDS, *miniz]], "/SUBSYSTEM:CONSOLE")
        link(out / "NFH84-AudioPeak.exe", [built[METER]], "/SUBSYSTEM:CONSOLE")
    if not names: return
    data = args.data.resolve()
    if hashlib.sha256((data / "gamedata.bnd").read_bytes()).hexdigest() != fixtures.EXPECTED:
        raise SystemExit("Against unknown game logic, the recorded replay would be invalid")

    def run_case(name):
        exe = out / f"test_{name}.exe"
        link(exe, [built[p] for p in [*shared, *miniz, Path(CASES[name])]], "/SUBSYSTEM:CONSOLE")
        if args.no_run: return True
        work = out / f"run_{name}"
        shutil.rmtree(work, ignore_errors=True)  # tests insist on a fresh profile directory
        work.mkdir()
        params = [str(exe), str(data)] if name not in UNITS else [str(exe)]
        if name in ("unit_world_draw", "unit_animation_clock"):  # a made-up archive, then the real one
            subprocess.run([sys.executable, str(ROOT / "rebuild_scene_render/make_scene_media_fixture.py"), "valid.bnd", "bad-crc.bnd"],
                           cwd=work, check=True, capture_output=True)
            params += [str(work / "valid.bnd"), str(data / "gamedata.bnd")]
        if name == "unit_game_fonts":  # an empty folder of its own each time
            (work / "fixture").mkdir()
            params += [str(data / "gamedata.bnd"), str(work / "fixture")]
        if name in ("unit_classic_woody_intro", "pie_intro_test", "unit_interaction_reach"):
            params.append(str(data / "gamedata.bnd"))
        if name == "host_media":  # made-up archives: names, damage, two sound packs side by side
            sys.path.insert(0, str(ROOT / "rebuild_host"))
            import test_media_archives
            test_media_archives.fixtures(work / "packs")
            params.append(str(work / "packs"))
        if name == "house":
            house_variants(work)
            params.append(str(work))
        if name in ("routes", "touch"):  # the fourteen-level copy of the same data
            subprocess.run([sys.executable, str(ROOT / "make_campaign_data.py"), str(data), str(work / "data")], check=True, capture_output=True)
            params[1] = str(work / "data")
        if name in {"engine_audio", "engine_music"}: runs = [[*params, str(data / n)] for n in ("sfxdata.bnd", "sfxdatahigh.bnd")]
        else: runs = [params]
        if name == "routes":  # eleven levels, each on its own
            runs = [[*params, f"level_{n}"] for n in ("pie", "bath", "piano", "art", "suntan", "pig", "barbecue", "laundry", "fitness", "DIY", "hunter")] + [[*params, f"tutorial_{n}"] for n in (1, 2, 3)]
        begin = time.time()
        def run(command):
            try:
                done = subprocess.run(command, cwd=work, capture_output=True, text=True, errors="replace", timeout=300, stdin=subprocess.DEVNULL)
                return done.stdout + done.stderr, done.returncode
            except subprocess.TimeoutExpired:
                return "\nTIMEOUT", 1
        with ThreadPoolExecutor(4 if name == "routes" else 1) as own:
            ended = list(own.map(run, runs))
        text, code = "".join(t for t, _ in ended), next((c for _, c in ended if c), 0)
        (out / f"{name}.log").write_text(text, encoding="utf-8")
        print(f"{'PASS' if code == 0 else 'FAIL'} {name} {time.time() - begin:.0f}s" + ("" if code == 0 else f" exit={code}\n" + text[-700:]), flush=True)
        return code == 0
    with ThreadPoolExecutor(args.jobs) as pool:
        results = list(pool.map(run_case, names))
    print(f"{sum(results)}/{len(results)} replay tests {'built' if args.no_run else 'passed'}")
    raise SystemExit(0 if all(results) else 1)


if __name__ == "__main__":
    main()

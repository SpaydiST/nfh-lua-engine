#!/usr/bin/env python3
"""Build the Android launcher and engine APK without Gradle (Python stdlib and Pillow only).

  python android/build_apk.py --out DIR --kds "C:/Users/you/Documents/кдс"
  python android/build_apk.py --out DIR --kds DIR --fonts DIR --game DIR/data
  python android/build_apk.py ... --about DIR --mod "reboot=Name shown=DIR/data" --mod ...
  python android/build_apk.py --out DIR --no-native

DIR keeps intermediates, the debug keystore and nfh-debug.apk; it must be outside the repository.
--kds points at the folder holding Export_converted_png; without it the launcher draws placeholders.
The converted game pictures and sounds only ever go into DIR. --fonts and --game likewise put the
game's lettering and its data (installed by the app on first start) only into the APK, and so do --mod
(further games, installed after it) and --about (avatar.png and discord.png of the about screen).
"""
import argparse
import hashlib
from concurrent.futures import ThreadPoolExecutor
import io
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import zipfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent  # decompile/dot-rebuild
REPO = ROOT.parents[1]
SDK = Path(os.environ.get("LOCALAPPDATA", "")) / "Android/Sdk"
TOOLS = SDK / "build-tools/36.0.0"
ANDROID_JAR = SDK / "platforms/android-37.0/android.jar"
JDK = Path("C:/Program Files/Eclipse Adoptium/jdk-21.0.6.7-hotspot/bin")
NDK = Path.home() / Path("android/ndk-r30/toolchains/llvm/prebuilt/windows-x86_64/bin")
VERSION_CODE, VERSION_NAME = 2, "0.0.5(beta)"
TARGETS = {"arm64-v8a": "aarch64-linux-android26", "x86_64": "x86_64-linux-android26"}
CFLAGS = ["-O2", "-fPIC", "-fsigned-char", "-ffp-contract=off", "-ffunction-sections", "-fdata-sections",
          "-fvisibility=hidden", "-Imsvc_shim", "-Wall"]
LDFLAGS = ["-shared", "-static-libstdc++", "-Wl,--gc-sections", "-Wl,-z,max-page-size=16384",
           "-Wl,--no-undefined", "-Wl,--build-id"]
LIBS = ["-llog", "-landroid", "-laaudio", "-lmediandk"]


def run(command, cwd=None):
    result = subprocess.run([str(c) for c in command], cwd=cwd, capture_output=True, text=True, errors="replace")
    if result.returncode:
        sys.exit(f"FAILED ({result.returncode}): {Path(str(command[0])).name}\n{result.stdout}{result.stderr}")
    return result.stdout + result.stderr


def fresh(folder):
    if folder.exists():
        shutil.rmtree(folder)
    folder.mkdir(parents=True)
    return folder


# Assets

def find_one(base, pattern):
    hits = sorted(base.glob(pattern))
    if not hits:
        sys.exit(f"asset not found: {base / pattern}")
    return hits[0]


def solid_box(image):
    return image.getchannel("A").point(lambda a: 255 if a > 8 else 0).getbbox()


def pack_animation(folders, target, stands_last=False):
    """Big endian [count, anchor x, anchor y, count lengths], then the WebP frames.

    A later folder continues the pose the one before ends in: it is shifted so that the two match,
    and all frames are padded to one canvas.
    """
    from PIL import Image
    placed, anchor, last = [], None, None  # placed: (image, x, y)
    for folder in folders:
        files = sorted(f for f in folder.glob("full_frame_*.png") if "contact_sheet" not in f.name)
        if not files:
            sys.exit(f"no frames in {folder}")
        shift = None
        if anchor is None and stands_last:  # he walks in: the feet of the last frame are home
            with Image.open(files[-1]) as source:
                box = solid_box(source.convert("RGBA"))
            anchor, shift = ((box[0] + box[2]) // 2, box[3]), (0, 0)
        for file in files:
            with Image.open(file) as source:
                image = source.convert("RGBA")
            if shift is None:
                box = solid_box(image)
                if anchor is None:  # the feet of the first, standing frame
                    anchor, shift = ((box[0] + box[2]) // 2, box[3]), (0, 0)
                else:
                    end = solid_box(last[0])
                    shift = (last[1] + end[0] - box[0], last[2] + end[1] - box[1])
            last = (image, *shift)
            placed.append(last)
    left, top = min(p[1] for p in placed), min(p[2] for p in placed)
    size = (max(p[1] + p[0].width for p in placed) - left, max(p[2] + p[0].height for p in placed) - top)
    if size[0] > 600 or size[1] > 400:
        sys.exit(f"frames of {size} do not fit: {folders}")  # Neighbor.java reuses 600x400
    blobs = []
    for image, x, y in placed:
        canvas = Image.new("RGBA", size, (0, 0, 0, 0))
        canvas.paste(image, (x - left, y - top))
        data = io.BytesIO()
        canvas.save(data, "WEBP", quality=80, method=4)
        blobs.append(data.getvalue())
    head = struct.pack(f">3i{len(blobs)}i", len(blobs), anchor[0] - left, anchor[1] - top, *map(len, blobs))
    target.write_bytes(head + b"".join(blobs))


def cut_panel(image):
    """The box pictures are opaque: make everything outside the panel's notched outline transparent."""
    from PIL import Image, ImageChops, ImageDraw
    outline = [(0, 7), (7, 0), (591, 0), (598, 7), (598, 46), (586, 59), (586, 265), (598, 278), (598, 327),
               (591, 334), (7, 334), (0, 327), (0, 278), (12, 265), (12, 61), (0, 48)]
    mask = Image.new("L", (598 * 4, 334 * 4), 0)
    ImageDraw.Draw(mask).polygon([(x * 4, y * 4) for x, y in outline], fill=255)
    image.putalpha(ImageChops.multiply(image.getchannel("A"), mask.resize(image.size, Image.LANCZOS)))
    return image


def widen_papers(art):
    """The 800x600 desk picture continued with its own wallpaper, so that wide phones see one picture."""
    from PIL import Image, ImageDraw, ImageFilter, ImageOps
    patch = art.crop((40, 0, 240, 24)).convert("RGB")  # plain wallpaper above the papers
    pair = Image.new("RGB", (patch.width * 2, patch.height))
    pair.paste(patch, (0, 0))
    pair.paste(ImageOps.mirror(patch), (patch.width, 0))
    tile = Image.new("RGB", (pair.width, pair.height * 2))
    tile.paste(pair, (0, 0))
    tile.paste(ImageOps.flip(pair), (0, pair.height))
    wide = Image.new("RGB", (1340, 600))  # 2.23 : 1, enough for 20 : 9
    for x in range(0, wide.width, tile.width):
        for y in range(0, wide.height, tile.height):
            wide.paste(tile, (x, y))
    left, fade = (wide.width - art.width) // 2, 56
    # Keep the damask barely visible, so that the tiling does not read as a pattern of its own.
    flat = Image.new("RGB", wide.size, patch.resize((1, 1), Image.BOX).getpixel((0, 0)))
    wide = Image.blend(flat, wide.filter(ImageFilter.GaussianBlur(1.5)), 0.35)
    # The desk casts a soft shadow onto the wallpaper and melts into it: no edge to see.
    shade = Image.new("L", wide.size, 0)
    draw = ImageDraw.Draw(shade)
    for x in range(left):
        near = max(0.0, 1 - (left - x) / 90)
        outer = max(0.0, 1 - x / 160)
        value = int(150 * near * near + 170 * outer)
        draw.line([(x, 0), (x, 599)], fill=value)
        draw.line([(wide.width - 1 - x, 0), (wide.width - 1 - x, 599)], fill=value)
    wide.paste((20, 10, 24), (0, 0), shade)
    mask = Image.new("L", art.size, 255)
    draw = ImageDraw.Draw(mask)
    for x in range(fade):
        t = x / fade
        value = int(255 * t * t * (3 - 2 * t))
        draw.line([(x, 0), (x, 599)], fill=value)
        draw.line([(art.width - 1 - x, 0), (art.width - 1 - x, 599)], fill=value)
    edge = wide.crop((left, 0, left + art.width, 600))
    dark = Image.blend(edge, Image.new("RGB", edge.size, (20, 10, 24)), 0.55)
    dark.paste(art.convert("RGB"), (0, 0), mask)
    wide.paste(dark, (left, 0))
    return wide.convert("RGBA")


def convert_assets(kds, assets):
    from PIL import Image
    base = kds / "Export_converted_png/Отдельно"
    if not base.is_dir():
        sys.exit(f"--kds: no folder {base}")
    pictures = base / "gfxblob.blo/gfxblob"
    sprites = find_one(base / "mainmenu.cap", "01_CAP_*") / "sprites"
    static = sprites / "static"
    art, anim, sound = (assets / n for n in ("art", "anim", "snd"))
    for folder in (art, anim, sound):
        folder.mkdir(parents=True)
    panel = (107, 61, 705, 395)  # the striped panel inside the 800x600 message box pictures
    for name, source, crop in (
            ("menu", pictures / "mainmenu_background.png", None),
            ("papers", pictures / "selectmedium_background.png", None),
            ("panel_info", pictures / "messagebox_info_background.png", panel),
            ("panel_error", pictures / "messagebox_error_background.png", panel),
            ("panel_input", pictures / "messagebox_input_background.png", panel),
            ("logo", static / "138_logo_q_logo_main.png", None),
            ("xboxa", static / "091_buttons_q_xboxa.png", None),
            ("xboxb", static / "092_buttons_q_xboxb.png", None),
            ("progress_front", static / "222_mainmenu_q_progress_front.png", None),
            ("progress_back", static / "223_mainmenu_q_progress_back.png", None)):
        with Image.open(source) as image:
            image = image.convert("RGBA")
            if crop:
                image = cut_panel(image.crop(crop))
            elif name == "papers":
                image = widen_papers(image)
            elif name.startswith("xbox"):
                image = image.crop(image.getbbox())  # the button fills a corner of its sprite
            image.save(art / f"{name}.webp", "WEBP", quality=85, method=4)
    for name, parts in (("stand", ["049_*_hn_stand"]), ("nose", ["056_*_nasenbohren"]),
                        ("bodyhit", ["050_*_bodyhit"]), ("fusshit", ["053_*_fusshit"]),
                        ("pfurz", ["057_*_pfurz", "058_*_pfurz_end"]), ("kopfhit", ["054_*_kopfhit"]),
                        ("duck", ["055_*_kopfhitduck"]), ("look", ["051_*_button_look"]),
                        ("finger", ["052_*_finger_look"]), ("walkin", ["059_*_reinkommen*"])):
        pack_animation([find_one(sprites / "animated", p) for p in parts], anim / f"{name}.bin",
                       stands_last=name == "walkin")
    for name in ("but_hover1", "select_button", "error", "na_fart1", "na_hmpf1", "na_aaa_hurt1", "na_aaa_hurt3",
                 "na_aaa_hurt4", "na_swish1", "na_kill_hits1"):
        shutil.copyfile(base / "mainmenu.rws/audio" / f"{name}.wav.wav", sound / f"{name}.wav")


def make_icon(kds, res):
    anydpi, values, drawable = res / "mipmap-anydpi-v26", res / "values", res / "drawable"
    for folder in (anydpi, values, drawable):
        folder.mkdir(parents=True, exist_ok=True)
    (values / "icon.xml").write_text(
        '<resources><color name="icon_background">#3D7EDB</color></resources>\n', encoding="utf-8")
    (anydpi / "ic_launcher.xml").write_text(
        '<adaptive-icon xmlns:android="http://schemas.android.com/apk/res/android">'
        '<background android:drawable="@color/icon_background"/>'
        '<foreground android:drawable="@drawable/icon_foreground"/></adaptive-icon>\n', encoding="utf-8")
    if not kds:
        (drawable / "icon_foreground.xml").write_text(
            '<vector xmlns:android="http://schemas.android.com/apk/res/android" android:width="108dp" '
            'android:height="108dp" android:viewportWidth="108" android:viewportHeight="108">'
            '<path android:fillColor="#FFD21E" android:strokeColor="#000000" android:strokeWidth="3" '
            'android:pathData="M40,32L82,54L40,76Z"/></vector>\n', encoding="utf-8")
        return
    from PIL import Image
    sprites = find_one(kds / "Export_converted_png/Отдельно/mainmenu.cap", "01_CAP_*") / "sprites"
    frame = find_one(find_one(sprites / "animated", "049_*_hn_stand"), "full_frame_000_*.png")
    with Image.open(frame) as image:
        image = image.convert("RGBA")
    box = image.getbbox()
    side = 150  # head and shoulders
    middle = (box[0] + box[2]) // 2
    head = image.crop((middle - side // 2, box[1], middle + side // 2, box[1] + side)).resize((288, 288), Image.LANCZOS)
    layer = Image.new("RGBA", (432, 432), (0, 0, 0, 0))
    layer.alpha_composite(head, (72, 76))
    (res / "drawable-xxxhdpi").mkdir(exist_ok=True)
    layer.save(res / "drawable-xxxhdpi/icon_foreground.png")
    legacy = Image.new("RGBA", (432, 432), (0x3D, 0x7E, 0xDB, 255))
    legacy.alpha_composite(layer)
    (res / "mipmap-xxxhdpi").mkdir(exist_ok=True)
    legacy.crop((72, 72, 360, 360)).resize((192, 192), Image.LANCZOS).save(res / "mipmap-xxxhdpi/ic_launcher.png")


def font_files(folder):
    """[(source, name in assets/font)] of the game's comic faces."""
    found = {f.name.lower(): f for f in folder.iterdir() if f.is_file()}
    missing = [n for n in ("acmesa.ttf", "acmesab.ttf") if n not in found]
    if missing:
        sys.exit(f"--fonts: {', '.join(missing)} not in {folder}")
    return [(found[n], n) for n in ("acmesa.ttf", "acmesab.ttf")]


def fuller_sound(top):
    """The sound archive with more files: mods ship a stub beside the high quality one."""
    count = {}
    for name in ("sfxdata.bnd", "sfxdatahigh.bnd"):
        if name in top:
            with zipfile.ZipFile(top[name]) as archive:
                count[name] = len(archive.namelist())
    return max(count, key=count.get, default="sfxdata.bnd")  # the standard one when equal


def mod_games(options):
    """[(id, name, files, {path: place in the APK of the same large file})] of the --mod options."""
    result, large = [], {}
    for option in options:
        ident, name, folder = option.split("=", 2)
        if not re.fullmatch(r"[a-z0-9_]{1,30}", ident) or not name.strip():
            sys.exit(f"--mod: want id=name=folder, got {option}")
        files, shared = [], {}
        for source, path in game_files(Path(folder).resolve()):
            if source.stat().st_size > 1 << 20:
                with source.open("rb") as stream:
                    digest = hashlib.file_digest(stream, "sha256").digest()
                if digest in large:
                    shared[path] = large[digest]
                    continue
                large[digest] = f"mods/{ident}/{path}"
            files.append((source, path))
        result.append((ident, name.strip(), files, shared))
    return result


def make_bricks(files, art):
    """One seamless piece of the house's outer wall, for the sides of the 4:3 picture."""
    from PIL import Image, ImageEnhance
    gfx = next(source for source, name in files if name == "gfxdata.bnd")
    with zipfile.ZipFile(gfx) as archive:
        data = archive.read("house/house04.tga")
    width, height = struct.unpack("<HH", data[12:16])
    if data[2] != 2 or data[16] != 16:
        sys.exit("house/house04.tga: not the 16 bit picture of the game")
    wall = Image.frombytes("RGB", (width, height), data[18 + data[0]:18 + data[0] + width * height * 2], "raw", "BGR;16",
                           0, 1 if data[17] & 0x20 else -1)
    art.mkdir(parents=True, exist_ok=True)
    wall = ImageEnhance.Brightness(wall.crop((0, 40, 256, 296))).enhance(1.35)  # the night wall is very dark
    wall.save(art / "bricks.webp", "WEBP", quality=90, method=4)


def about_art(folder, art):
    from PIL import Image, ImageDraw
    art.mkdir(parents=True, exist_ok=True)
    with Image.open(folder / "avatar.png") as image:
        face = image.convert("RGB").resize((480, 480), Image.LANCZOS)
    mask = Image.new("L", (1920, 1920), 0)
    ImageDraw.Draw(mask).ellipse((0, 0, 1919, 1919), fill=255)
    face.putalpha(mask.resize(face.size, Image.LANCZOS))
    face.save(art / "avatar.webp", "WEBP", quality=88, method=4)
    with Image.open(folder / "discord.png") as image:
        image.convert("RGBA").save(art / "discord.webp", "WEBP", quality=92, method=4)


def game_files(folder):
    """[(source, path in assets/game)] of a data folder: ImportRules.storedName, without mod routes."""
    top = {f.name.lower(): f for f in folder.iterdir() if f.is_file()}
    for needed in ("gamedata.bnd", "gfxdata.bnd"):
        if needed not in top:
            sys.exit(f"--game: no {needed} in {folder}")
    wanted = ["gamedata.bnd", "gfxdata.bnd", "game.xml", "fonts.xml"]
    wanted.append(fuller_sound(top))
    result = [(top[n], n) for n in wanted if n in top]
    for low, file in sorted(top.items()):
        if low.endswith((".ttf", ".otf")):
            result.append((file, file.name))
        elif low.endswith(".xml") and low not in wanted:
            result.append((file, low))
    for sub in folder.iterdir():
        if sub.is_dir() and sub.name.lower() == "cursor":
            result += [(f, "cursor/" + f.name.lower()) for f in sorted(sub.iterdir()) if f.is_file()]
    return result


# Native

def sources():
    sys.dont_write_bytecode = True
    sys.path.insert(0, str(ROOT))
    import build_msvc as b
    listed = [Path(p) for p in b.fixtures.CASES[7][1] if p != "rebuild_host/test_real_host_media.cpp"]
    listed += [Path(p) for p in b.build_dev_host.src]
    listed = [p for p in listed if p.as_posix() != "rebuild_host/HostWin32.cpp" and p.name != "win_peak.cpp"]
    listed += [b.MINIZ / f"{n}.c" for n in ("miniz", "miniz_tinfl", "miniz_tdef", "miniz_zip")]
    listed += sorted(HERE.glob("native/*.cpp")) + sorted(ROOT.glob("rebuild_audio/*_android.cpp"))
    listed += [p for p in [ROOT / "rebuild_audio/aaudio_mixer.cpp"] if p.is_file()]
    unique = {}
    for p in listed:
        full = (ROOT / p).resolve()
        unique.setdefault(os.path.normcase(full), full)
    return list(unique.values())


def dependencies(depfile):
    """The files of a -MMD depfile: "object: a b\\ c \\<newline> d"."""
    text = re.sub(r"\\\r?\n", " ", depfile.read_text(encoding="utf-8", errors="replace"))
    rule = re.split(r":(?=\s)", text.splitlines()[0], maxsplit=1)[1]
    return [ROOT / n.replace("\\ ", " ").replace("$$", "$") for n in re.findall(r"(?:\\ |\S)+", rule)]


def compile_one(job):
    """Returns (compiled, exit code, messages); skips an object newer than all it was made from."""
    source, obj, command = job
    stamp, depfile = obj.with_suffix(".cmd"), obj.with_suffix(".d")
    line = "\n".join(map(str, command))
    if obj.is_file() and depfile.is_file() and stamp.is_file() and stamp.read_text(encoding="utf-8") == line:
        built = obj.stat().st_mtime_ns
        if all(n.is_file() and n.stat().st_mtime_ns <= built for n in dependencies(depfile)):
            return False, 0, ""
    stamp.unlink(missing_ok=True)
    result = subprocess.run([str(c) for c in command], cwd=ROOT, capture_output=True, text=True, errors="replace")
    if not result.returncode:
        stamp.write_text(line, encoding="utf-8")
    return True, result.returncode, result.stderr


def build_native(out, abis, jobs, link):
    """Returns {abi: stripped library}."""
    listed = sources()
    libraries, broken = {}, []
    with ThreadPoolExecutor(jobs) as pool:  # one pool: the job limit covers both ABIs
        for abi in abis:
            folder = out / "obj" / abi
            folder.mkdir(parents=True, exist_ok=True)
            work = []
            for source in listed:
                c = source.suffix == ".c"
                obj = folder / (re.sub(r"[^A-Za-z0-9_.-]", "_", os.path.relpath(source, REPO)) + ".o")
                command = [NDK / ("clang.exe" if c else "clang++.exe"), f"--target={TARGETS[abi]}",
                           *CFLAGS, *([] if c else ["-std=c++17"]), "-MMD", "-MF", obj.with_suffix(".d"),
                           "-c", source, "-o", obj]
                work.append((source, obj, command))
            done = list(pool.map(compile_one, work))
            log = "".join(f"== {job[0]}\n{err}" for job, (_, _, err) in zip(work, done) if err)
            if log:
                (folder / "compile.log").write_text(log, encoding="utf-8")
            failed = [(job[0], err) for job, (_, code, err) in zip(work, done) if code]
            print(f"{abi}: {sum(d[0] for d in done)} of {len(work)} compiled, {len(failed)} failed", flush=True)
            if failed:
                for source, err in failed:
                    errors = [e for e in err.splitlines() if "error" in e][:4]
                    print(f"  {source}\n    " + "\n    ".join(errors))
                broken.append(str(folder / "compile.log"))
                continue
            if not link:
                continue
            response = folder / "link.rsp"
            response.write_text("\n".join(f'"{job[1].name}"' for job in work), encoding="utf-8")
            run([NDK / "clang++.exe", f"--target={TARGETS[abi]}", *LDFLAGS, "@link.rsp", *LIBS,
                 "-o", "libnfh.so"], cwd=folder)
            stripped = out / "lib" / abi / "libnfh.so"
            stripped.parent.mkdir(parents=True, exist_ok=True)
            run([NDK / "llvm-strip.exe", "-o", stripped, folder / "libnfh.so"])
            libraries[abi] = stripped
    if broken:
        sys.exit("native compile failed, messages in " + ", ".join(broken))
    return libraries


# APK

def package(out, kds, libraries, fonts=None, game=None, mods=(), about=None):
    java = JDK / "java.exe"
    assets = fresh(out / "assets")
    res = fresh(out / "res_gen")
    if kds:
        convert_assets(kds, assets)
    if game:
        make_bricks(game, assets / "art")
    if about:
        about_art(about, assets / "art")
    make_icon(kds, res)

    # aapt2 runs inside out with relative paths, so that a non-ASCII --out does no harm.
    shutil.copytree(HERE / "res", fresh(out / "res_src"), dirs_exist_ok=True)
    shutil.copyfile(HERE / "AndroidManifest.xml", out / "AndroidManifest.xml")
    gen = fresh(out / "gen")
    aapt2 = TOOLS / "aapt2.exe"
    run([aapt2, "compile", "--dir", "res_src", "-o", "res_src.zip"], cwd=out)
    run([aapt2, "compile", "--dir", "res_gen", "-o", "res_gen.zip"], cwd=out)
    run([aapt2, "link", "-I", ANDROID_JAR, "--manifest", "AndroidManifest.xml", "--java", "gen",
         "--min-sdk-version", "26", "--target-sdk-version", "35", "--version-code", VERSION_CODE,
         "--version-name", VERSION_NAME, "-o", "base.apk", "res_src.zip", "res_gen.zip"], cwd=out)

    # No shrinking: the native library looks up Java members by name.
    classes = fresh(out / "classes")
    javas = sorted((HERE / "java").rglob("*.java")) + sorted(gen.rglob("*.java"))
    messages = run([JDK / "javac.exe", "-J-Xmx512m", "-encoding", "UTF-8", "--release", "17", "-Xlint:-options",
                    "-classpath", ANDROID_JAR, "-d", classes, *javas]).strip()
    if messages:
        print(messages)
    with zipfile.ZipFile(out / "classes.jar", "w") as jar:
        for file in sorted(classes.rglob("*.class")):
            jar.write(file, file.relative_to(classes).as_posix())
    dex = fresh(out / "dex")
    run([java, "-Xmx768m", "-cp", TOOLS / "lib/d8.jar", "com.android.tools.r8.D8", "--release",
         "--min-api", "26", "--lib", ANDROID_JAR, "--output", "dex", "classes.jar"], cwd=out)

    unsigned, aligned, apk = out / "unsigned.apk", out / "aligned.apk", out / "nfh-debug.apk"
    with zipfile.ZipFile(out / "base.apk") as base, zipfile.ZipFile(unsigned, "w") as result:
        for info in base.infolist():
            result.writestr(info, base.read(info.filename), compress_type=info.compress_type)
        for file in sorted(dex.glob("*.dex")):
            result.write(file, file.name, zipfile.ZIP_DEFLATED)
        for file in sorted(f for f in assets.rglob("*") if f.is_file()):
            result.write(file, "assets/" + file.relative_to(assets).as_posix(), zipfile.ZIP_STORED)
        for folder, files in (("font", fonts), ("game", game)):
            for source, name in files or []:
                result.write(source, f"assets/{folder}/{name}", zipfile.ZIP_STORED)
        for ident, name, files, shared in mods:
            result.writestr(f"assets/mods/{ident}/name.txt", name + "\n", zipfile.ZIP_STORED)
            if shared:
                result.writestr(f"assets/mods/{ident}/shared.txt",
                                "".join(f"{path}={place}\n" for path, place in shared.items()), zipfile.ZIP_STORED)
            for source, path in files:
                result.write(source, f"assets/mods/{ident}/{path}", zipfile.ZIP_STORED)
        for abi, library in libraries.items():
            result.write(library, f"lib/{abi}/libnfh.so", zipfile.ZIP_STORED)
    zipalign = TOOLS / "zipalign.exe"
    run([zipalign, "-P", "16", "-f", "4", "unsigned.apk", "aligned.apk"], cwd=out)

    if not (out / "debug.keystore").is_file():
        run([JDK / "keytool.exe", "-genkeypair", "-keystore", "debug.keystore", "-storepass", "android",
             "-keypass", "android", "-alias", "androiddebugkey", "-keyalg", "RSA", "-keysize", "2048",
             "-validity", "10000", "-dname", "CN=Android Debug,O=Android,C=US"], cwd=out)
    signer = [java, "-Xmx512m", "-jar", TOOLS / "lib/apksigner.jar"]
    run([*signer, "sign", "--ks", "debug.keystore", "--ks-pass", "pass:android", "--min-sdk-version", "26",
         "--out", apk.name, aligned.name], cwd=out)
    print(run([*signer, "verify", "--verbose", apk.name], cwd=out).strip())
    run([zipalign, "-c", "-P", "16", "4", apk.name], cwd=out)
    print("zipalign check passed (16 KB pages)")
    for leftover in (unsigned, aligned, out / "base.apk"):
        leftover.unlink()
    return apk


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--kds", type=Path)
    parser.add_argument("--fonts", type=Path, help="folder with the game's acmesa.TTF and acmesab.TTF")
    parser.add_argument("--game", type=Path, help="data folder to build in as the standard game")
    parser.add_argument("--mod", action="append", default=[], metavar="ID=NAME=DATA",
                        help="data folder of a mod to build in beside the game; the id never changes")
    parser.add_argument("--about", type=Path, help="folder with avatar.png and discord.png")
    parser.add_argument("--abi", default="arm64-v8a,x86_64")
    parser.add_argument("--jobs", type=int, default=3)
    parser.add_argument("--no-native", action="store_true")
    parser.add_argument("--compile-only", action="store_true", help="compile the native sources and stop")
    parser.add_argument("--install", action="store_true")
    args = parser.parse_args()
    out = args.out.resolve()
    if out == REPO or REPO in out.parents:
        parser.error("--out must be outside the repository (it receives game assets and a key)")
    abis = [a for a in args.abi.split(",") if a]
    if not abis or any(a not in TARGETS for a in abis):
        parser.error("--abi takes " + ",".join(TARGETS))
    for needed in (TOOLS / "aapt2.exe", ANDROID_JAR, JDK / "javac.exe",
                   *([] if args.no_native else [NDK / "clang++.exe"])):
        if not needed.is_file():
            sys.exit(f"missing tool: {needed}")
    fonts = font_files(args.fonts.resolve()) if args.fonts else None
    game = game_files(args.game.resolve()) if args.game else None
    mods = mod_games(args.mod)
    out.mkdir(parents=True, exist_ok=True)
    if args.compile_only:
        build_native(out, abis, max(1, args.jobs), link=False)
        return
    libraries = {} if args.no_native else build_native(out, abis, max(1, args.jobs), link=True)
    apk = package(out, args.kds.resolve() if args.kds else None, libraries, fonts, game, mods,
                  args.about.resolve() if args.about else None)
    print(f"APK {apk} ({apk.stat().st_size / 1e6:.2f} MB)")
    if args.install:
        print(run([SDK / "platform-tools/adb.exe", "install", "-r", apk]).strip())


if __name__ == "__main__":
    for stream in (sys.stdout, sys.stderr):
        stream.reconfigure(errors="replace")
    main()

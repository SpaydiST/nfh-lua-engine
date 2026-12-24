#!/usr/bin/env python3
"""Run the engine's replay tests on an Android device or emulator, without the application.

  python android/replay.py --out DIR --data BUILD/data routes level_pie patrol
  python android/replay.py --out DIR --data BUILD/data touch

The first word names rebuild_host/test_real_<name>.cpp or test_<name>.cpp; the rest are its arguments.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
import sys

import build_apk as apk

DEVICE = "/data/local/tmp/nfh"


def job(source, abi, folder):
    c = source.suffix == ".c"
    obj = folder / (apk.re.sub(r"[^A-Za-z0-9_.-]", "_", apk.os.path.relpath(source, apk.REPO)) + ".o")
    return source, obj, [apk.NDK / ("clang.exe" if c else "clang++.exe"), f"--target={apk.TARGETS[abi]}",
                         *apk.CFLAGS, *([] if c else ["-std=c++17"]), "-MMD", "-MF", obj.with_suffix(".d"),
                         "-c", source, "-o", obj]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--data", type=Path)
    parser.add_argument("--abi", default="x86_64", choices=list(apk.TARGETS))
    parser.add_argument("--jobs", type=int, default=3)
    parser.add_argument("--build-only", action="store_true")
    parser.add_argument("test", nargs="+")
    args = parser.parse_args()
    name, *rest = args.test
    test = next(p for p in (apk.ROOT / f"rebuild_host/test_real_{name}.cpp", apk.ROOT / f"rebuild_host/test_{name}.cpp",
                            apk.ROOT / f"rebuild_audio/test_{name}.cpp") if p.is_file())
    folder = args.out / "obj" / args.abi
    folder.mkdir(parents=True, exist_ok=True)
    work = [job(source, args.abi, folder) for source in
            [*(s for s in apk.sources() if "native" not in Path(s).parts), test]]
    with ThreadPoolExecutor(args.jobs) as pool:
        done = list(pool.map(apk.compile_one, work))
    broken = [f"{job[0]}\n{err}" for job, (_, code, err) in zip(work, done) if code]
    if broken:
        raise SystemExit("\n".join(broken)[:4000])
    exe = args.out / f"test_{name}_{args.abi}"
    apk.run([apk.NDK / "clang++.exe", f"--target={apk.TARGETS[args.abi]}", "-static-libstdc++", "-Wl,--gc-sections",
             "-o", exe, *(j[1] for j in work), "-llog", "-landroid", "-laaudio", "-lmediandk"])
    print(exe, flush=True)
    if args.build_only:
        return
    adb = apk.SDK / "platform-tools/adb.exe"
    apk.run([adb, "shell", f"mkdir -p {DEVICE}/data {DEVICE}/run"])
    if args.data:
        have = subprocess.run([str(adb), "shell", f"cd {DEVICE}/data && stat -c '%s %n' *"], capture_output=True, text=True).stdout.splitlines()
        for file in sorted(args.data.iterdir()):
            if file.suffix.lower() in (".bnd", ".xml", ".ttf") and file.name.lower() not in ("sfxdatahigh.bnd",) \
                    and f"{file.stat().st_size} {file.name}" not in have:
                apk.run([adb, "push", file, f"{DEVICE}/data/"])
    apk.run([adb, "push", exe, f"{DEVICE}/{name}"])
    # The Windows build has an 8 MB stack, the default of the shell here.
    result = subprocess.run([str(adb), "shell", f"cd {DEVICE}/run && rm -rf * && chmod 755 ../{name} && "
                             f"time ../{name} ../data {' '.join(rest)}"], text=True, encoding="utf-8", errors="replace")
    sys.exit(result.returncode)


if __name__ == "__main__":
    main()

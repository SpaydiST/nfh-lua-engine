#!/usr/bin/env python3
"""Verify the portable NFH scene against a game profile and actual media archives."""
from pathlib import Path
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
import shlex
import shutil
import subprocess
import tempfile

import verify_showcase_data as fixtures

ROOT = Path(__file__).resolve().parent


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("data", type=Path, help="directory with the verified game profile")
    parser.add_argument("--graphics", type=Path, help="explicit compatible graphics BND")
    parser.add_argument("--sound", type=Path, help="explicit compatible sound BND")
    parser.add_argument("--both-layouts", action="store_true", help="check default layout before explicit paths")
    args = parser.parse_args()
    if bool(args.graphics) != bool(args.sound):
        parser.error("Pass both explicit media paths or neither")

    _, sources, _ = fixtures.CASES[7]
    inputs = ["rebuild_host/test_release_media.cpp" if p == "rebuild_host/test_real_host_media.cpp" else p for p in sources]
    with tempfile.TemporaryDirectory(prefix="nfh-release-qa-") as work:
        scratch = Path(work)
        staged = scratch / "source"
        # Compile from one snapshot so later independent edits cannot mix object ABIs.
        for folder in [*ROOT.glob("rebuild_*"), ROOT / "loader_model"]:
            if not folder.is_dir():
                continue
            for source in folder.rglob("*"):
                if source.is_file() and source.suffix in {".h", ".hpp", ".cpp", ".inc"}:
                    destination = staged / source.relative_to(ROOT)
                    destination.parent.mkdir(exist_ok=True, parents=True)
                    shutil.copy2(source, destination)
        exe = scratch / "probe"
        compiler = shlex.split(os.environ.get("CXX", "g++"))
        flags = ["-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-fsanitize=undefined"]
        def compile_one(item):
            number, path = item
            obj = scratch / f"part{number}.o"
            subprocess.run([*compiler, *flags, "-c", str(staged / path), "-o", str(obj)], check=True)
            return str(obj)
        with ThreadPoolExecutor(max_workers=max(1, min(6, int(os.environ.get("NFH_VERIFY_JOBS", "4"))))) as pool:
            objects = list(pool.map(compile_one, enumerate(inputs)))
        subprocess.run([*compiler, *flags, *objects, "-lz", "-o", str(exe)], check=True)
        paths = [str(x.resolve()) if x else "-" for x in (args.graphics, args.sound)]
        if args.both_layouts and args.graphics:
            subprocess.run([str(exe), str(args.data.resolve()), "-", "-"], cwd=work, check=True)
        subprocess.run([str(exe), str(args.data.resolve()), *paths], cwd=work, check=True)


if __name__ == "__main__":
    main()

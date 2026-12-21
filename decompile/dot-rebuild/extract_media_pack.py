#!/usr/bin/env python3
"""Stage only the media BNDs from an authorized NFH release ZIP; never extract executables."""
import argparse
from pathlib import Path
import shutil
import stat
import tempfile
import zipfile

MAX_BND = 512 * 1024 * 1024
REQUIRED = {"gfxdata.bnd", "sfxdata.bnd"}
OPTIONAL = {"sfxdatahigh.bnd"}


def select(zipped):
    pairs = {}
    for entry in zipped.infolist():
        parts = entry.filename.replace("\\", "/").split("/")
        if entry.is_dir() or len(parts) < 2:
            continue
        name = parts[-1].casefold()
        if parts[-2].casefold() != "data" or name not in REQUIRED | OPTIONAL:
            continue
        mode = entry.external_attr >> 16
        if (
            stat.S_ISLNK(mode) or entry.flag_bits & 1
            or any(part in {"", ".", ".."} or ":" in part for part in parts)
            or not 1 <= entry.file_size <= MAX_BND
        ):
            raise ValueError(f"Unsafe or oversized media member: {entry.filename!r}")
        key = tuple(part.casefold() for part in parts[:-1])
        table = pairs.setdefault(key, {})
        if name in table:
            raise ValueError(f"Duplicate media file: {'/'.join(parts)!r}")
        table[name] = entry
    complete = [members for members in pairs.values() if REQUIRED <= members.keys()]
    if len(complete) != 1:
        raise ValueError(f"Expected one data directory with both gfxdata.bnd and sfxdata.bnd; found {len(complete)}")
    return complete[0]


def stage(archive, destination):
    destination = Path(destination)
    if destination.exists() or destination.is_symlink():
        raise FileExistsError(f"Choose a new output directory: {destination}")
    if not destination.parent.is_dir():
        raise FileNotFoundError(f"Missing output parent: {destination.parent}")
    with zipfile.ZipFile(archive) as zipped:
        members = select(zipped)
        with tempfile.TemporaryDirectory(prefix=".nfh-media-", dir=destination.parent) as temp:
            payload = Path(temp, "data")
            payload.mkdir(mode=0o700)
            for name, entry in sorted(members.items()):
                out = payload / name  # never use the archive path as an output path
                with zipped.open(entry) as reader, out.open("xb") as writer:
                    shutil.copyfileobj(reader, writer, length=1024 * 1024)
                if out.stat().st_size != entry.file_size:
                    raise ValueError(f"Invalid staged size for {name}")
            # Never replace an existing data folder, including an empty one.
            destination.mkdir(mode=0o700)
            try:
                payload.rename(destination / "data")
            except BaseException:
                destination.rmdir()
                raise
            return [(name, entry.file_size) for name, entry in sorted(members.items())]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path)
    parser.add_argument("output_directory", type=Path)
    args = parser.parse_args()
    try:
        for name, size in stage(args.archive, args.output_directory):
            print(f"data/{name}: {size} bytes, ZIP CRC verified")
    except (OSError, ValueError, zipfile.BadZipFile, RuntimeError) as error:
        parser.exit(2, f"{error}\n")


if __name__ == "__main__":
    main()

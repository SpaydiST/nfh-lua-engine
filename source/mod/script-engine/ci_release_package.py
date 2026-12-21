"""Build-84 candidate artifact from the pinned official baseline asset. No upload."""
import argparse
from copy import copy
import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import shutil
import stat
import struct
import zipfile


BASELINE_TAG = "v0.1-b84-lua"
BASELINE_SHA256 = "f88e153d311be063c9b71a25576d8e68c30082737e1f9f6ce409428b957bdf0f"
BIN_NAMES = ("game.exe", "Loader.dll", "GFXEngine.dll", "SFXEngine.dll")
DATA_NAMES = ("gamedata.bnd", "gfxdata.bnd")
SCRIPT_DLL = "ScriptEnginemod.dll"


def sha_stream(file):
    digest = hashlib.sha256()
    for block in iter(lambda: file.read(1024 * 1024), b""):
        digest.update(block)
    return digest.hexdigest()


def sha_path(path):
    with path.open("rb") as file:
        return sha_stream(file)


def require_pe32(data, name, dll):
    if len(data) < 64 or data[:2] != b"MZ":
        raise ValueError(f"{name}: not an MZ/PE executable")
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    if pe + 26 > len(data) or data[pe:pe + 6] != b"PE\0\0L\x01":
        raise ValueError(f"{name}: expected PE32 Intel i386")
    characteristics, magic = struct.unpack_from("<HH", data, pe + 22)
    if magic != 0x10B or bool(characteristics & 0x2000) != dll:
        raise ValueError(f"{name}: wrong PE32 role")


def members(archive):
    by_name = {}
    for entry in archive.infolist():
        parts = entry.filename.replace("\\", "/").removesuffix("/").split("/")
        if any(not part or part in {".", ".."} or ":" in part for part in parts):
            raise ValueError(f"Unusable archive path: {entry.filename!r}")
        if stat.S_ISLNK(entry.external_attr >> 16):
            raise ValueError(f"Unsupported symlink entry: {entry.filename!r}")
        if entry.is_dir():
            continue
        key = "/".join(parts).lower()
        if key in by_name:
            raise ValueError(f"Ambiguous duplicate archive path: {entry.filename!r}")
        by_name[key] = entry
    return by_name


def select(by_name):
    candidates = []
    for key in by_name:
        if PurePosixPath(key).name != SCRIPT_DLL.lower():
            continue
        folder = PurePosixPath(key).parent
        bin_files = tuple((folder / name.lower()).as_posix() for name in BIN_NAMES)
        data = folder.parent / "data"
        data_files = tuple((data / name).as_posix() for name in DATA_NAMES)
        if all(name in by_name for name in (*bin_files, *data_files)):
            candidates.append((folder.name, key, bin_files, data_files))
    bin84 = [candidate for candidate in candidates if candidate[0] == "bin84"]
    chosen = bin84 or candidates
    if len(chosen) != 1:
        raise ValueError(f"Expected one Build 84 installation; found {len(chosen)}")
    _, key, bin_files, data_files = chosen[0]
    return by_name[key], tuple(by_name[name] for name in bin_files), tuple(by_name[name] for name in data_files)


def verify_baseline(base):
    if sha_path(base) != BASELINE_SHA256:
        raise ValueError(f"{BASELINE_TAG} baseline SHA-256 mismatch")


def prepare(archive, directory):
    _, bin_files, data_files = select(members(archive))
    directory.mkdir()
    (directory / "bin84").mkdir()
    (directory / "data").mkdir()
    for info, canonical in zip(bin_files, BIN_NAMES):
        data = archive.read(info)
        require_pe32(data, canonical, canonical.lower().endswith(".dll"))
        (directory / "bin84" / canonical).write_bytes(data)
    for info, canonical in zip(data_files, DATA_NAMES):
        with archive.open(info) as source, (directory / "data" / canonical).open("xb") as destination:
            shutil.copyfileobj(source, destination)


def package(archive, dll, output):
    if output.exists():
        raise FileExistsError(output)
    target, _, _ = select(members(archive))
    require_pe32(dll, SCRIPT_DLL, True)
    source_hashes = {}
    with zipfile.ZipFile(output, "x", allowZip64=True) as result:
        result.comment = archive.comment
        for info in archive.infolist():
            if info is target:
                body = dll
            else:
                body = archive.read(info)
                source_hashes[info.filename] = hashlib.sha256(body).hexdigest()
            result.writestr(copy(info), body)
    with zipfile.ZipFile(output) as result:
        if result.namelist() != archive.namelist() or result.testzip() is not None:
            raise ValueError("Candidate ZIP did not round-trip")
        if result.read(target.filename) != dll:
            raise ValueError("Candidate ZIP did not retain the freshly built DLL")
        for entry, expected in source_hashes.items():
            with result.open(entry) as file:
                if sha_stream(file) != expected:
                    raise ValueError(f"Unexpected change in {entry}")
    return target.filename


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    command = parser.add_subparsers(dest="action", required=True)
    phase = command.add_parser("prepare")
    phase.add_argument("baseline", type=Path)
    phase.add_argument("fixture", type=Path)
    phase = command.add_parser("package")
    phase.add_argument("baseline", type=Path)
    phase.add_argument("dll", type=Path)
    phase.add_argument("output", type=Path)
    phase.add_argument("--commit", required=True)
    args = parser.parse_args()
    verify_baseline(args.baseline)
    with zipfile.ZipFile(args.baseline) as archive:
        if args.action == "prepare":
            prepare(archive, args.fixture)
        else:
            if not re.fullmatch(r"[a-f0-9]{40}", args.commit):
                raise ValueError("Expected the validated Git commit SHA")
            dll = args.dll.read_bytes()
            member = package(archive, dll, args.output)
            manifest = {
                "baseline_tag": BASELINE_TAG,
                "baseline_sha256": BASELINE_SHA256,
                "source_commit": args.commit,
                "candidate_sha256": sha_path(args.output),
                "candidate_dll_member": member,
                "candidate_dll_sha256": hashlib.sha256(dll).hexdigest(),
                "pe": "PE32 i386 DLL",
                "notes": "Build and test artifact only; no GUI gameplay run or publication."
            }
            args.output.with_suffix(".json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()

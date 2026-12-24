#!/usr/bin/env python3
"""Exercise the compiled HostMedia test against generated media and real gamedata.
Usage: python3 test_media_archives.py /path/to/test_real_host_media /path/to/data
"""
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import zipfile


def bundle(path, entries, compression=zipfile.ZIP_DEFLATED):
    path.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(path, "w", compression=compression) as out:
        for name, data in entries.items():
            out.writestr(name, data)


def fixtures(root):
    header = bytearray(18)
    header[2], header[12], header[14], header[16], header[17] = 2, 1, 1, 24, 0x20
    sprite = bytes(header) + bytes((0x80, 0x40, 0x20))
    raw = b"\x7b\x80\x81\0"
    wav = struct.pack("<4sI4s4sIHHIIHH4sI", b"RIFF", 36 + len(raw), b"WAVE",
                      b"fmt ", 16, 1, 1, 8000, 8000, 1, 8, b"data", len(raw)-1) + raw
    images = {
        "woody/W_triumph_0022.tga": sprite,   # actual Windows spelling
        "w_triumph_0023.tga": sprite,         # basename must not bind
        "other/w_triumph_0023.tga": sprite,   # wrong directory must not bind
        "woody/W_TRIUMPH_0025.tga": sprite,   # two nonexact aliases, ambiguous
        "woody/W_triumph_0025.tga": sprite,
        "woody/W_TRIUMPH_0026.tga": b"not a TGA",
        "woody/w_triumph_0026.tga": sprite,   # exact always wins
        "woody/w_triumph_0024.tga": b"not a TGA",
    }
    cues = {"sfx/Wod_Step2a.wav": wav}
    data = root / "release" / "BuIlD" / "Data"
    bundle(data / "GFXDATA.BND", images)
    bundle(data / "SfxDataHigh.Bnd", cues)
    bundle(root / "images" / "other.pack", {**images, "unused/other.tga": sprite},
           zipfile.ZIP_STORED)
    house = "house/House_level_peep_1.tga"
    bundle(root / "images" / "replacement.pack", {house: sprite})
    bundle(root / "images" / "damaged.pack", {house: b"bad TGA"})
    bundle(root / "images" / "conflicting.pack", {house: sprite, house.upper(): sprite})
    bundle(root / "images" / "bad-crc.pack", {house: sprite}, zipfile.ZIP_STORED)
    corrupt = root / "images" / "bad-crc.pack"
    corrupt.write_bytes(corrupt.read_bytes().replace(sprite, sprite[:-1] + b"\x00", 1))
    bundle(root / "audio" / "older.zip", cues, zipfile.ZIP_STORED)
    bundle(root / "ambiguous" / "gfxdata.bnd", images)
    bundle(root / "ambiguous" / "data" / "gfxdata.bnd", images)
    bundle(root / "damaged" / "sfxdatahigh.bnd", cues)
    for name, low, high in (("stub", {}, cues), ("equal", cues, cues)):  # packs side by side
        bundle(root / name / "sfxdata.bnd", {"list.txt": b"", **low} if name == "stub" else low)
        bundle(root / name / "sfxdatahigh.bnd", {"list.txt": b"", **high} if name == "stub" else high)
    (root / "damaged" / "sfxdata.bnd").write_bytes(b"not a ZIP")
    # Keep a valid central directory and damage one stored resource's CRC.
    stored = (root / "audio" / "older.zip").read_bytes()
    (root / "audio" / "bad-crc.bnd").write_bytes(stored.replace(raw, b"\x7c\x80\x81\0", 1))


def main():
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    with tempfile.TemporaryDirectory(prefix="nfh-media-") as temp:
        root = Path(temp)
        fixtures(root)
        subprocess.run([str(Path(sys.argv[1]).resolve()), str(Path(sys.argv[2]).resolve()),
                        str(root)], cwd=root, check=True)


if __name__ == "__main__":
    main()

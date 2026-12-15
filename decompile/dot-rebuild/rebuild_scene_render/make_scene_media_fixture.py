#!/usr/bin/env python3
"""Generate test-only single-pixel TGA and three-sample PCM; no game data."""
import io
import struct
import sys
import zipfile


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: make_scene_media_fixture.py <valid.bnd> <bad-crc.bnd>")
    image = bytearray(18)
    image[2], image[12], image[14], image[16], image[17] = 2, 1, 1, 24, 0x20
    image.extend((255, 42, 24))
    rgba = image[:18]
    rgba[12], rgba[16], rgba[17] = 2, 32, 0x28
    rgba.extend((60, 80, 100, 128, 3, 2, 1, 255))

    raw = b"\x7b\x80\x81\0"  # Three samples plus mandatory RIFF pad byte.
    wave = struct.pack("<4sI4s4sIHHIIHH4sI", b"RIFF", 36 + len(raw), b"WAVE",
                       b"fmt ", 16, 1, 1, 8000, 8000, 1, 8, b"data", len(raw)-1) + raw
    target = io.BytesIO()
    with zipfile.ZipFile(target, "w", compression=zipfile.ZIP_STORED) as out:
        for name, data in [("A.tga", image), ("B.tga", b"x"),
                           ("nested/a.tga", image),
                           ("actorpaint/A.tga", image[:18]+bytes((30,200,75))),
                           ("actorpaint/B.tga", rgba),
                           ("nested/prop/A.tga", image[:18]+bytes((10,40,230))),
                           ("sfx/cue.wav", wave),
                           ("sfx/MISSING.wav", wave), ("sfx/unsupported.wav", b"bad")]:
            out.writestr(name, data)
    data = target.getvalue()
    with open(sys.argv[1], "wb") as file:
        file.write(data)
    broken = data.replace(b"\xff\x2a\x18", b"\xff\x2a\x19", 1)
    broken = broken.replace(b"\x7b\x80\x81\0", b"\x7c\x80\x81\0", 1)
    with open(sys.argv[2], "wb") as file:
        file.write(broken)


if __name__ == "__main__":
    main()

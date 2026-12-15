"""Static Build 84 quality path + optional real PCM census. No PE execution."""
from collections import Counter
from pathlib import Path
import struct
import sys
import zipfile

from verify_cursor_b84 import Image


def verify(images, sfx):
    e = Image(images/"game.exe", "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f", 0x400000)
    g = Image(images/"GFXEngine.dll", "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f", 0x10000000)
    s = Image(sfx, "4a47689372c54257cbea89636398ffb54389380c516f0f4da8cdd37d05a0ad8f", 0x10000000)

    # Live quality event, plus native Cancel restoring the saved value.
    g.string_push(0x10074ec0, "soundquality1")
    g.check(0x10074ec5, "68 c8bd0c10")
    g.check(0x1001fb62, "8b0d c8bd0c10")
    g.check(0x1001fb8c, "8b7020 33d2 3bf3 0f94c2 8bcf 895020")
    g.call(0x1001fba2, 0x10021a90)
    g.call(0x1001fbae, 0x10021520)
    g.call(0x1001fbb7, 0x10021e00)
    g.check(0x10021e0e, "c700 a8210a10")
    g.check(0x1001fbe8, "8b4820")  # read new quality
    g.check(0x1001fbee, "894e04")
    g.check(0x1001fc0a, "ff5248")
    g.check(0x1001fc16, "ff5208")
    g.check(0x100a21a8+8, struct.pack("<I",0x1001f820))
    g.check(0x1001f84d, "ff502c")
    g.call(0x1001fb18, 0x10020500)
    g.check(0x10020583, "8b501c 57 6a14 895020")
    g.check(0x10020648, "c700 a8210a10")
    g.check(0x10020688, "8b462c 8b4020 51 894304")
    g.check(0x100206a9, "ff5248")
    g.check(0x100206b5, "ff5208")
    g.call(0x100206d3, 0x10021a90)
    for table in (0x4e7ed0, 0x4e8ca0):
        e.check(table+0x2c, struct.pack("<I",0x402790))
    e.check(0x40262c, "8b5020 895614")
    e.call(0x4027ca, 0x40f180)
    e.check(0x4027f1, "8b4104 33f6 2bc6 7427 48 7551")
    e.check(0x402804, "be01000000")
    e.call(0x402809, 0x404d40)
    e.check(0x402818, "ff5234")
    e.check(0x402828, "33f6")
    e.call(0x40282a, 0x404d40)
    e.check(0x402839, "ff5234")
    e.check(0x402853, "ff5208 3bf0 7409 8b4500 56 8bcd ff500c")

    # An archive filename in the image is not proof of a high-pack remount.
    e.check(0x402e00, "c700 047e4e00")
    e.check(0x4e7e04+0x34, struct.pack("<I",0x402ec0))
    e.check(0x402ec0, "8a442404 888114040000 c20400")
    e.check(0x513ccc, struct.pack("<II",0x4e7eb4,0x4e7ea4))
    e.check(0x4e7eb4, b"sfxdata.bnd\0")
    e.check(0x4e7ea4, b"sfxdatahigh.bnd\0")
    e.check(0x40316a, "a1 cc3c5100")
    e.call(0x4031a4, 0x416550)
    e.call(0x4031ec, 0x416070)
    e.check(0x403215, "894f04")
    e.check(0x40323f, "8b4704 894708")
    e.check(0x4e7e04+8, struct.pack("<I",0x403960))
    e.check(0x403961, "8a81 14040000 84c0")
    e.check(0x403972, "8d5108 7503 8d5104 8b12")

    # Actual SFX vtable -> Miles backend -> driver, 16-bit stereo.
    s.call(0x10007be4, 0x10004470)
    s.call(0x10007bff, 0x100087d0)
    s.check(0x10008829, "c706 00430110")
    s.check(0x10014300+8, struct.pack("<II",0x100074d0,0x100074e0))
    s.check(0x100074d0, "8b4104 c3")
    s.check(0x100074eb, "8b7c240c 8bc7 48 7421 48 7415 48 740b")
    s.check(0x100074fa, "33c9 b8 22560000 33ff eb17")
    s.check(0x10007515, "33c9 b8 44ac0000")
    s.check(0x1000751c, "51 50 51 8b4e0c 8bc4 8908 8b4e08 8b11 89642418 ff524c 897e04")
    s.call(0x100044a6, 0x10005bb0)
    s.check(0x10005bf3, "c706 98430110")
    s.check(0x10014398+0x4c, struct.pack("<I",0x100035b0))
    s.check(0x100035e4, "8b7d0c")
    s.check(0x10003613, "8a4654 84c0 0f8423030000")
    s.check(0x1000378b, "8b5510 8b450c 52 50")
    s.call(0x1000379f, 0x100020b0)
    s.check(0x10003941, "8b4d10 8b5508 51 57")
    s.call(0x10003952, 0x100020b0)
    s.check(0x100020fe, "8b7510")
    s.check(0x10002154, "6a00 6a02 6a10 56 ff15 20310110")
    s.check(0x10013120, struct.pack("<I",0x166fc))
    s.check(0x100166fe, b"_AIL_open_digital_driver@16\0")
    print(f"QUALITY_STATIC_OK checks: game={e.count} gfx={g.count} sfx={s.count}; "
          "archive alias at init; output=22050/44100 PCM16 stereo")


def census(data):
    for name in ("sfxdata.bnd", "sfxdatahigh.bnd"):
        counts = Counter()
        with zipfile.ZipFile(data/name) as pack:
            for info in pack.infolist():
                if not info.filename.lower().endswith(".wav"):
                    continue
                with pack.open(info) as member:
                    h = member.read(36)
                if h[:4]!=b"RIFF" or h[8:16]!=b"WAVEfmt " or len(h)!=36:
                    raise ValueError(f"{info.filename}: not the B84 WAV layout")
                tag, channels, hz, _, _, bits = struct.unpack_from("<HHIIHH",h,20)
                if (tag, channels, bits)!=(1, 1, 16):
                    raise ValueError(f"{info.filename}: not mono PCM16")
                counts[hz] += 1
        if not counts:
            raise ValueError(f"{name}: no WAV sources")
        print(f"QUALITY_SOURCE {name} mono PCM16 counts by Hz: {dict(sorted(counts.items()))}")


if __name__=="__main__":
    if len(sys.argv) not in (3,4):
        raise SystemExit("usage: verify_quality_b84.py GAME_AND_GFX_DIR SFXEngine.dll [DATA_DIR]")
    verify(Path(sys.argv[1]), Path(sys.argv[2]))
    if len(sys.argv)==4:
        census(Path(sys.argv[3]))

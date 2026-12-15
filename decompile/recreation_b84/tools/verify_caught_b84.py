"""Verify the Build 84 caught sequence by static reads only. Never executes native code."""
from zipfile import ZipFile
import xml.etree.ElementTree as ET
import argparse
import hashlib
from pathlib import Path
import struct


def eq(label, got, want):
    if got != want:
        raise ValueError(f"{label}: {got!r} != {want!r}")


class PE:
    """Map preferred VAs through section headers. Never load the PE as code."""
    def __init__(self, path, sha):
        self.b = path.read_bytes()
        self.blocks = []
        self.checks = 0
        pe, = struct.unpack_from("<I", self.b, 0x3c)
        eq("PE signature/i386", self.b[pe:pe+6], b"PE\0\0L\1")
        n, = struct.unpack_from("<H", self.b, pe + 6)
        size, = struct.unpack_from("<H", self.b, pe + 20)
        opt = pe + 24
        eq("PE32", self.b[opt:opt+2], b"\x0b\x01")
        base, = struct.unpack_from("<I", self.b, opt + 28)
        for i in range(n):
            pos = opt + size + 40*i
            rva, count, raw = struct.unpack_from("<III", self.b, pos+12)
            self.blocks.append((base + rva, count, raw))
        self.base = base
        self.sha = sha
        self.name = path.name

    def read(self, va, length):
        for start, n, raw in self.blocks:
            if 0 <= va-start <= n-length:
                a = raw + va-start
                return self.b[a:a+length]
        raise ValueError(f"unmapped VA {va:#x}")

    def check(self, va, expected):
        if isinstance(expected, str):
            expected = bytes.fromhex(expected)
        eq(f"{self.name} {va:#x}", self.read(va, len(expected)).hex(), expected.hex())
        self.checks += 1

    def dword(self, va):
        return struct.unpack("<I", self.read(va, 4))[0]

    def word32(self, va, value):
        self.check(va, struct.pack("<I", value))

    def call(self, va, target):
        self.check(va, b"\xe8" + struct.pack("<i", target - va - 5))

    def wide(self, va, value):
        self.check(va, (value + "\0").encode("utf-16le"))

    def done(self):
        actual = hashlib.sha256(self.b).hexdigest()
        eq(self.name + " SHA-256", actual, self.sha)
        print(f"{self.name}: {self.checks} static checks; SHA-256 {actual}")


def intern(pe, addr, literal, slot, name):
    pe.wide(literal, name)
    pe.check(addr, b"\x68" + struct.pack("<I", literal) + b"\x68" + struct.pack("<I", slot))
    pe.call(addr + 10, 0x413f70 if pe.base == 0x400000 else 0x10031930)


def world(p):
    for site, literal, slot, name in (
        (0x4a7510, 0x4e7b4c, 0x519628, "woody"),
        (0x4a74f0, 0x4e84c8, 0x5195ec, "neighbor"),
        (0x4a7570, 0x4e18ec, 0x519618, "HAL"),
        (0x4a7470, 0x4e18b8, 0x519624, "ms1"),
        (0x4a74b0, 0x4e18c8, 0x51963c, "ms3"),
        (0x4a4590, 0x4e0d48, 0x519024, "music/jingle_caught.mp3"),
        (0x4a77b0, 0x4e19b4, 0x519620, "fear1"),
        (0x4a77d0, 0x4e19c0, 0x5195cc, "fear3"),
        (0x4b64b0, 0x4e54f0, 0x51b3e4, "fear1_loop"),
        (0x4b64d0, 0x4e5508, 0x51b3f4, "fear3_loop"),
        (0x4b64f0, 0x4e5538, 0x51b3d4, "kill1"),
        (0x4b64ff, 0x4e552c, 0x51b3d8, "kill2"),
        (0x4b650e, 0x4e5520, 0x51b3dc, "kill3"),
    ):
        intern(p, site, literal, slot, name)

    # Before actor update: resolve both actors, check pause, rooms and flags.
    p.call(0x439d72, 0x436bb0)
    p.call(0x439d91, 0x444db0)
    p.check(0x436c76, "8b 0d 28 96 51 00")
    p.call(0x436c8c, 0x448bf0)
    p.check(0x436c92, "8b 0d ec 95 51 00")
    p.call(0x436cad, 0x448bf0)
    p.check(0x436ccf, "38 58 78 0f 85 ef 00 00 00")
    p.call(0x436cdd, 0x444b00)
    p.call(0x436cf0, 0x444b00)
    p.check(0x436d04, "74 33 3b c3 74 2f 3b c8 75 2b")
    p.check(0x436d12, "6a 04")
    p.call(0x436d14, 0x43c2b0)
    p.check(0x436d19, "85 c0 75 14")
    p.check(0x436d21, "6a 04")
    p.call(0x436d23, 0x43c2b0)
    p.check(0x436d28, "85 c0 75 05 c6 44 24 09 01")
    p.check(0x436d5f, "38 5c 24 09")
    p.check(0x436da9, "b8 03 00 00 00")
    # Commit after actor snapshot; own queue publication and next drain.
    p.check(0x439dd0, "39 5c 24 20 75 8d")
    p.check(0x439de3, "3b 9d 80 00 00 00 74 0d")
    p.check(0x439ded, "89 9d 80 00 00 00")
    p.call(0x439df3, 0x437de0)
    p.check(0x437e0b, "c7 00 d4 09 4e 00")
    p.check(0x437e52, "83 be 80 00 00 00 05 0f 94 c1 88 4f 04")
    p.check(0x437e64, "8b 4e 0c")
    p.check(0x437e6d, "ff 52 08")
    p.check(0x43b148, "8b 4e 0c 8b 11 ff 52 10")
    p.check(0x43b162, "ff 50 0c")
    p.check(0x43b1a3, "ff 52 08")
    p.word32(0x4e09d4+8, 0x435f30)
    p.check(0x435f5d, "ff 90 ac 00 00 00")
    p.word32(0x4e07b8+0xac, 0x440d40)
    p.word32(0x4e1638+0xac, 0x440d40)
    # Optional active Neighbor, HAL and two distinct EndJobs, caught jingle.
    p.check(0x440d5d, "8b 0d 28 96 51 00")
    p.check(0x440da9, "8b 0d ec 95 51 00")
    p.check(0x440dfe, "6a 20")
    p.call(0x440e00, 0x43c2b0)
    p.check(0x440e05, "85 c0 75 11")
    p.check(0x440e1b, "8b 0d 18 96 51 00")
    p.call(0x440e8e, 0x447730)
    p.call(0x440e99, 0x4787d0)
    p.call(0x440ebd, 0x447730)
    p.call(0x440ee0, 0x4787d0)
    p.call(0x440f04, 0x447730)
    p.call(0x478804, 0x478250)
    p.check(0x478809, "c7 06 9c 54 4e 00")
    p.check(0x478264, "88 48 0c 88 48 0d c3")
    p.word32(0x4e549c+8, 0x478ca0)
    p.check(0x440f26, "8b 80 80 00 00 00 83 c0 fe")
    p.check(0x440f34, "ff 24 85 bc 0f 44 00")
    p.word32(0x440fbc+4, 0x440f3b)
    p.check(0x440f3c, "8b 0d 24 90 51 00")
    p.call(0x440f63, 0x438690)
    p.check(0x440f20, "ff 50 28")
    p.word32(0x4e0cb8 + 0x28, 0x438370)
    p.check(0x4383a0, "c7 00 10 0a 4e 00")
    p.check(0x4383ec, "89 7e 04 89 7e 08")
    p.check(0x4383ff, "ff 50 08")
    # Actor identity; first-pass focus and per-job staging.
    p.check(0x478cc5, "8b 0d 28 96 51 00")
    p.check(0x478cea, "8d 4c 24 18 51")
    p.call(0x478cf6, 0x448bf0)
    p.check(0x478d0e, "8b 0d ec 95 51 00")
    p.check(0x478d33, "8d 4c 24 14 51")
    p.call(0x478d3f, 0x448bf0)
    p.check(0x478d62, "6a 20")
    p.call(0x478d64, 0x43c2b0)
    p.check(0x478d80, "8b 44 24 38 8b 54 24 14 3b c2 8a 47 0d 0f 85 88 00 00 00")
    p.check(0x478d9b, "6a 01 51 8b 0d 28 96 51 00")
    p.check(0x478db0, "ff 52 40")
    p.word32(0x4e0cb8+0x40, 0x4388e0)
    p.check(0x438930, "89 77 48")
    p.call(0x478de6, 0x478870)
    p.call(0x478e40, 0x478500)
    p.call(0x478e65, 0x4782c0)
    p.check(0x4782e4, "c6 41 0d 01")
    p.call(0x4782f3, 0x444690)
    p.call(0x478301, 0x444690)
    p.call(0x478328, 0x44bac0)
    p.call(0x478336, 0x44bae0)
    p.check(0x47833f, "83 ba 80 00 00 00 03 0f 85 d4 00 00 00")
    p.word32(0x512da0, 0x23)
    p.check(0x478354, "8b 0d a0 2d 51 00 03 c5 99 2b c2 8b 54 24 2c d1 f8")
    p.check(0x47836f, "7d 05 8d 04 11 eb 0b 8d 1c 01 3b df 7e 04 8b c7 2b c1")
    p.check(0x47838e, "7c 04 8d 7c 24 3c")
    p.check(0x4783a6, "7c 04 8d 44 24 14")
    p.check(0x4783b2, "3b c5 8b 4c 24 30 89 4c 24 28 7c 5c 75 50")
    p.check(0x4783c0, "8b 15 28 96 51 00")
    p.call(0x4783f0, 0x413780)
    p.check(0x47840e, "75 0a")
    p.check(0x478410, "8b 4c 24 1c 89 4c 24 24 eb 16")
    p.check(0x47841a, "89 7c 24 24 eb 10")
    p.check(0x478433, "c7 46 38 00 00 00 00")
    p.call(0x478471, 0x44b9f0)
    p.call(0x4784b1, 0x444d30)
    # Woody: mark first action, select side by current x and queue fear.
    p.check(0x478a2b, "c6 41 0c 01")
    p.check(0x478a35, "83 e8 03 0f 84 20 01 00 00")
    p.call(0x478b69, 0x444690)
    p.call(0x478b79, 0x444690)
    p.check(0x478b7e, "39 28")
    p.check(0x478b8b, "7d 77 8b 15 cc 95 51 00")
    p.call(0x478bc6, 0x477f60)
    p.call(0x478bdf, 0x444d30)
    p.check(0x478c09, "8b 0d 20 96 51 00")
    p.call(0x478c3d, 0x477f60)
    p.call(0x478c56, 0x444d30)
    # Neighbor waits for either fear loop, not a hardcoded timer.
    p.check(0x478520, "8a 41 0c 84 c0")
    p.check(0x47852d, "74 07 b0 01")
    p.check(0x478540, "83 e8 03 74 2f")
    p.check(0x478575, "8b 0d e4 b3 51 00")
    p.call(0x478593, 0x445070)
    p.call(0x4785a8, 0x413780)
    p.check(0x4785b0, "84 c0 75 58")
    p.check(0x4785b5, "8b 0d f4 b3 51 00")
    p.call(0x4785cf, 0x445070)
    p.call(0x4785e4, 0x413780)
    p.check(0x478628, "0f 84 c3 00 00 00")
    p.check(0x478715, "3b 54 24 28")
    p.check(0x478722, "7d 07 68 3c 96 51 00 eb 05 68 24 96 51 00")
    p.call(0x47879f, 0x4377f0)
    # Bounded random dispatch, UseJob on Woody, one-shot flag.
    p.word32(0x512d9c, 0x3)
    p.check(0x47862e, "8b 0d 9c 2d 51 00 51 8b cd")
    p.call(0x478637, 0x435810)
    p.check(0x435810, "81 c1 8c 00 00 00 8b 01 ff 60 08")
    p.check(0x47863c, "8b 34 85 d4 b3 51 00")
    p.check(0x478675, "8b cf")
    p.call(0x47867c, 0x418130)
    p.call(0x478696, 0x477f60)
    p.check(0x4786a8, "8b 4c 24 60")
    p.call(0x4786b1, 0x444d30)
    p.check(0x4786e6, "c6 40 0c 01")
    # Resume Woody: wait for empty Neighbor queue, then publish the second event.
    p.check(0x47888c, "8a 41 0c 84 c0")
    p.check(0x478899, "0f 84 88 01 00 00")
    p.check(0x4788a7, "74 0d")
    p.call(0x4788a9, 0x445040)
    p.check(0x445041, "8b 49 18")
    p.call(0x44504a, 0x478eb0)
    p.check(0x478ecf, "8b 41 0c 85 c0 56 57 75 19 33 f6")
    p.check(0x478ef1, "8b 49 08 85 c9 74 02 8b 09 8b 74 24 0c 8d 41 08")
    p.check(0x44504f, "83 38 00")
    p.check(0x445056, "0f 95 c3")
    p.check(0x4788ae, "84 c0 0f 85 d1 03 00 00")
    p.check(0x478c87, "32 c0")
    p.check(0x4788c4, "c7 00 b4 54 4e 00")
    p.check(0x4788f6, "bb 05 00 00 00")
    p.check(0x47890c, "39 9e 80 00 00 00 0f 94 c1 88 4f 04")
    p.check(0x478918, "83 be 80 00 00 00 04 0f 94 c2")
    p.check(0x478926, "88 57 05")
    p.check(0x47895b, "ff 52 10 8b 00 8b 48 10 89 4f 10")
    p.call(0x4789b1, 0x416690)
    p.check(0x4789b6, "89 47 0c")
    p.call(0x4789cc, 0x4357d0)
    p.check(0x4789d2, "89 47 08")
    p.call(0x4789e9, 0x42d7b0)
    p.check(0x4789f7, "ff 52 08")
    p.check(0x478a0b, "6a 06")
    p.call(0x478a0f, 0x438550)
    p.word32(0x438670 + 6*4, 0x4385c5)
    p.check(0x4385c5, "bf 0c 8d 51 00")
    p.check(0x4385cf, "8a 8b 8b 00 00 00 84 c9 74 7f")
    intern(p, 0x4a2d30, 0x4e1048, 0x518d0c, "sfx/applause.wav")
    p.check(0x478a20, "b0 01")
    p.word32(0x4e54b4+8, 0x478270)
    p.check(0x47829d, "ff 90 fc 00 00 00")


def world_random(p):
    # World+8c constructor, reseed by imported GetTickCount, vtable slots.
    p.check(0x43bc07, "8d 8e 8c 00 00 00")
    p.call(0x43bc12, 0x4198d0)
    p.check(0x4198d3, "c7 06 24 c6 4d 00")
    p.call(0x43bce0, 0x4170b0)
    p.check(0x4170b0, "ff 25 70 c0 4d 00")
    p.word32(0x4dc070, 0xfb2a8)
    p.check(0x4fb2aa, b"GetTickCount\0")
    p.check(0x43bce5, "8b f8 8b 86 8c 00 00 00 8d 8e 8c 00 00 00 57 ff 10")
    for slot, function in enumerate((0x419700, 0x419740, 0x419870)):
        p.word32(0x4dc624 + 4*slot, function)
    # 69069 recurrence; wrap after 624 words, lag 397, in-place twist.
    p.check(0x419722, "69 f6 cd 0d 01 00")
    p.check(0x419746, "3d 70 02 00 00")
    p.check(0x41975a, "68 05 11 00 00")
    p.check(0x41976f, "8b 9c 8a 34 06 00 00")
    p.check(0x419784, "8b 3c bd cc 14 50 00")
    p.check(0x5014cc, "00 00 00 00 df b0 08 99")
    p.check(0x419795, "81 f9 e3 00 00 00")
    p.check(0x4197ba, "8b 9c 11 74 fc ff ff")
    p.check(0x4197fb, "8b b9 30 06 00 00")
    p.check(0x41983a, "c1 ea 0b 33 ca 8b c1 25 ad 58 3a ff c1 e0 07 33 c8 "
                      "8b d1 81 e2 8c df ff ff c1 e2 0f 33 ca 8b c1 c1 e8 12 33 c1")
    # World::random(3) returns the unsigned remainder, not a scaled float.
    p.word32(0x512d9c, 3)
    p.check(0x47862e, "8b 0d 9c 2d 51 00 51 8b cd")
    p.check(0x419870, "8b 01 ff 50 04 33 d2 f7 74 24 04 8b c2 c2 04 00")


def presentation(p):
    intern(p, 0x100617c0, 0x100a4ce8, 0x100ce4f0, "gameover")
    intern(p, 0x100617e0, 0x100a3db4, 0x100ce4f4, "timeover")
    intern(p, 0x10061840, 0x100a3d84, 0x100ce4fc, "failed")
    p.check(0x100a3d6c, b"dialogs\\gameover.xml\0")
    p.wide(0x100a3e90, "ok")
    p.wide(0x100a3dc8, "restart")
    # GUI queue drain, distinct from the sprite visitor (no-op for +fc).
    p.word32(0x100a3c08 + 8, 0x1000f010)
    p.word32(0x100a1c10 + 0xfc, 0x1000ec10)
    p.check(0x1000ec10, "b0 01 c2 04 00")
    p.call(0x1000f054, 0x10010520)
    p.check(0x10010568, "c7 06 d0 39 0a 10")
    p.check(0x1000f08e, "ff 52 10 84 c0 75 55")
    p.check(0x1000f0aa, "89 18")
    p.check(0x1000f0ba, "ff 52 0c 8b 08 8b 11 c6 44 24 38 08 ff 52 08")
    p.check(0x1000f0e3, "ff 52 10 84 c0 74 ab")
    # GFX visitor builds dialog, forwards flags, picks failed for false/false.
    p.word32(0x100a3740+0xfc, 0x10010fb0)
    p.word32(0x100a39d0+0xfc, 0x10010fb0)
    p.call(0x10010fed, 0x10011b90)
    p.check(0x10011bd9, "c7 06 d4 38 0a 10")
    p.check(0x10011037, "8a 48 05 33 d2 8a 50 04")
    p.check(0x10011044, "8b 48 10 52 8b 50 0c 8b 40 08 51 52 50")
    p.call(0x10011051, 0x1000de00)
    p.check(0x1000de1b, "68 6c 3d 0a 10")
    p.call(0x1000de21, 0x10004f60)
    p.check(0x1000e10f, "8a 44 24 78 84 c0")
    p.check(0x1000e119, "0f 85 e2 00 00 00 8a 84 24 80 00 00 00 84 c0")
    p.check(0x1000e133, "74 49 8b 15 f4 e4 0c 10")
    p.check(0x1000e17e, "8b 15 fc e4 0c 10")
    p.check(0x1000e18e, "8b 0d f0 e4 0c 10")
    p.call(0x1000e1c7, 0x1000c7f0)
    p.check(0x1000e48d, "ff 50 34")
    p.check(0x1000e640, "ff 52 38")
    p.check(0x1000e70c, "ff 50 38")
    # Post pause(true) after building the dialog.
    p.check(0x10011064, "c7 00 30 37 0a 10")
    p.check(0x100110a7, "c6 46 04 01")
    p.check(0x100110d1, "ff 50 48")
    p.check(0x100110dd, "ff 50 08")
    p.word32(0x100a3730+8, 0x10010de0)
    p.check(0x10010e0d, "ff 90 a0 00 00 00")
    # Click bit 4: OK posts (0,2); restart posts (0,3) via same visitor.
    p.word32(0x100a38d4+0x20, 0x1000e550)
    p.check(0x1000e571, "33 db a8 04")
    p.check(0x1000e579, "0f 84 a2 01 00 00")
    p.check(0x1000e583, "68 90 3e 0a 10")
    p.call(0x1000e591, 0x10031060)
    p.check(0x1000e5af, "c7 00 74 3e 0a 10")
    p.check(0x1000e5f0, "89 5e 04 8b c4 c7 46 08 02 00 00 00")
    p.check(0x1000e61d, "ff 52 08")
    p.check(0x1000e669, "68 c8 3d 0a 10")
    p.call(0x1000e677, 0x10031060)
    p.call(0x1000e68b, 0x1000d0b0)
    p.check(0x1000d0be, "c7 00 74 3e 0a 10")
    p.check(0x1000e6b8, "89 5e 04 8b c4 c7 46 08 03 00 00 00")
    p.check(0x1000e6e9, "ff 50 08")
    p.word32(0x100a3e74+8, 0x1000cb60)
    p.check(0x1000cb8d, "ff 90 e4 00 00 00")


def callbacks(p):
    # World output list copied into separate GFX and GUI inputs.
    p.check(0x42d7b1, "8b 49 08")
    p.word32(0x4e0cb8 + 8, 0x43af30)
    p.call(0x43b2f5, 0x439cd0)
    p.check(0x43b3a9, "8b 4e 08")
    p.check(0x43b3b2, "ff 52 18 8b 4e 08 8b 01 ff 50 1c")
    p.check(0x408eb7, "ff 52 08")
    p.check(0x408ebb, "8b 4f 10")
    p.check(0x408ed1, "ff 52 18")
    p.check(0x408ed5, "8b 4f 18")
    p.check(0x408ee6, "ff 52 18")
    p.check(0x408f3a, "8b 4f 24")
    p.check(0x408f43, "ff 52 08")
    p.check(0x408f57, "8b 4f 34")
    p.check(0x408f65, "ff 52 08")
    p.call(0x409035, 0x409b90)
    p.check(0x409bd8, "c7 06 f0 77 4e 00")
    p.check(0x40908f, "ff 50 0c")
    p.check(0x40909a, "ff 52 08")
    # Read the world, set pause, dispatch menu/restart request.
    p.word32(0x4e77f0+0xa0, 0x40b250)
    p.word32(0x4e7430+0xa0, 0x40b250)
    p.call(0x40b276, 0x401150)
    p.check(0x401151, "8b 48 30")
    p.check(0x40b27f, "0f b6 52 04")
    p.check(0x40b28d, "ff 50 38")
    p.word32(0x4e0cb8+0x38, 0x4397e0)
    p.check(0x4397e0, "8a 44 24 04 88 81 89 00 00 00")
    p.word32(0x4e77f0+0xe4, 0x40afb0)
    p.word32(0x4e7430+0xe4, 0x40afb0)
    p.check(0x40aff7, "bb 03 00 00 00")
    p.check(0x40b00b, "8b 41 04 83 f8 07")
    p.check(0x40b01b, "ff 24 85 2c b2 40 00")
    p.word32(0x40b22c, 0x40b022)
    p.check(0x40b022, "8b 49 08 83 f9 02 75 33")
    p.call(0x40b04f, 0x40fdf0)
    p.check(0x40fe28, "89 77 3c c7 47 0c 03 00 00 00")
    p.check(0x40fe48, "c7 47 0c 02 00 00 00")
    p.check(0x40b05d, "3b cb 0f 85 9d 01 00 00")
    p.call(0x40b068, 0x406800)
    p.check(0x406800, "c6 40 54 01 c3")
    p.check(0x408c89, "38 5f 54")
    p.check(0x408c93, "88 5f 54")
    p.call(0x408c96, 0x406810)


def duration(p):
    p.wide(0x1002757c, "inv")
    # Loader.dll, not GFXEngine.dll: skip inv; nonnegative last-frame index.
    p.check(0x1000a8c1, "68 7c 75 02 10")
    p.check(0x1000a8d9, "75 2b")
    p.check(0x1000a949, "68 7c 75 02 10")
    p.check(0x1000a961, "75 3e")
    p.check(0x1000a98f, "3b c8")
    p.check(0x1000a995, "7c 04")
    p.check(0x1000a9e6, "8b 44 24 14 48 89 44 24 2c 85 c0")
    p.check(0x1000a9fd, "7f 04 8d 44 24 24 8b 00 89 45 28")


def assets(data):
    # Index by logical paths rather than requiring exact pack order or spelling.
    def index(pack):
        files = {}
        for member in pack.infolist():
            if not member.is_dir():
                name = member.filename.replace("\\", "/").lower()
                if name in files:
                    raise ValueError(f"{pack.filename}: ambiguous member {name}")
                files[name] = member
        return files

    def xml(pack, entries, key):
        blob = pack.read(entries[key])
        text = blob.decode("utf-16" if blob.startswith((b"\xff\xfe", b"\xfe\xff")) else "utf-8-sig")
        # objects.xml is a fragment with more than one top-level element.
        if text.lstrip().startswith("<?xml"):
            text = text.split("?>", 1)[1]
        return ET.fromstring("<root>" + text + "</root>")

    with ZipFile(data / "gamedata.bnd") as game:
        entries = index(game)
        actions = xml(game, entries, "generic/objects.xml")
        anims = xml(game, entries, "generic/anims.xml")
        strings = xml(game, entries, "generic/strings.xml")
        dialog = xml(game, entries, "dialogs/gameover.xml")
    eq("dialog buttons", {b.get("name") for b in dialog.iter("button")}, {"restart", "ok"})
    for key in ("failed", "timeover"):
        value, = strings.findall(f".//string[@category='gameover'][@name='{key}']")
        if not value.get("text"):
            raise ValueError("untranslated result key " + key)
    art = set()
    sound = {"music/jingle_caught.mp3", "sfx/applause.wav"}
    frames = cues = 0
    for actor, name, count, hits in (
        ("woody", "fear1", 9, 2), ("woody", "fear3", 9, 2),
        ("woody", "fear1_loop", 2, 0), ("woody", "fear3_loop", 2, 0),
        ("neighbor", "kill1", 60, 14), ("neighbor", "kill2", 76, 21),
        ("neighbor", "kill3", 68, 20),
    ):
        clip, = anims.findall(f".//object[@name='{actor}']/animation[@name='{name}']")
        loop = name.endswith("_loop")
        eq(name + " playback", clip.get("type"), "loop" if loop else "oneshot")
        if not loop:
            action, = actions.findall(f".//action[@name='{name}'][@actor='{actor}']")
            eq(name + " animation", action.get("actoranim"), name)
            eq(name + " duration", action.get("time"), "auto")
            if actor == "woody":
                eq(name + " continuation", action.get("actornextanim"), name + "_loop")
            else:
                eq(name + " target", action.get("objanim"), "inv")
        seq = clip.findall("frame")
        eq(name + " frames", len(seq), count)
        indices = [i for i, frame in enumerate(seq, 1) if frame.get("sfx")]
        eq(name + " sound events", len(indices), hits)
        for frame in seq:
            art.add((actor + "/" + frame.attrib["gfx"]).lower())
            if frame.get("sfx"):
                sound.add(frame.attrib["sfx"].lower())
        frames += len(seq)
        cues += len(indices)
        print(f"{actor}/{name}: {count} frames, sound frames (1-based): {indices}")
    for filename, used in (("gfxdata.bnd", art), ("sfxdata.bnd", sound), ("sfxdatahigh.bnd", sound)):
        with ZipFile(data / filename) as pack:
            by_name = index(pack)
            for path in sorted(used):
                if not pack.read(by_name[path]):  # Full read checks ZIP CRC.
                    raise ValueError(f"{filename}/{path}: empty entry")
        print(f"{filename}: {len(used)} unique members, CRC OK")
    print(f"PASS: {frames} frame entries, {cues} frame cues + caught jingle + applause; no native execution")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("exe", "gfx", "loader", "data"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    exe = PE(args.exe, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    gfx = PE(args.gfx, "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f")
    loader = PE(args.loader, "14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f")
    world(exe)
    world_random(exe)
    presentation(gfx)
    callbacks(exe)
    duration(loader)
    for pe in (exe, gfx, loader):
        pe.done()
    assets(args.data)


if __name__ == "__main__":
    main()

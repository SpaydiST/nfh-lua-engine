"""Static PE32 checks only. Usage: python verify_input_b84.py game.exe [GFXEngine.dll]"""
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


def route(exe):
    # WM_* → event records → outer singleton → active view, not a direct call.
    exe.check(0x412dbe, "8b cf c1 e9 10 51 0f b7 d7 52 53 56")
    exe.call(0x412dca, 0x412ad0)
    exe.check(0x412e18, "00 00 00 01 00 00")
    exe.check(0x412aec, "0f bf ca")
    exe.check(0x412b04, "89 4c 24 10")
    for offset, target in enumerate((0x3b, 0x3b, 0x50, 0x42, 0x42, 0x50, 0x49, 0x49)):
        exe.word32(0x412b98 + 4*offset, 0x412b00 + target)
    exe.check(0x412bc8, "00 01 03 00 01 03 00 01 03 02")
    exe.call(0x412b81, 0x419960)
    exe.check(0x412b8f, "ff 52 10")
    exe.check(0x411c99, "c7 06 44 6d 4e 00")
    exe.word32(0x4e6d44 + 0x10, 0x412390)
    exe.call(0x4123d1, 0x40f930)
    exe.check(0x40f930, "8b 48 10 85 c9 74 05 8b 11 ff 62 10 32 c0 c2 04 00")
    exe.check(0x412c8e, "33 d2 66 85 c0 0f 94 c2 42 89 54 24 00")
    exe.word32(0x4e6d44 + 0x18, 0x4124d0)
    exe.call(0x4124dd, 0x40fd80)
    exe.check(0x40fdcd, "ff 52 18")
    for table in (0x4e799c, 0x4e79c0):
        exe.word32(table + 0x10, 0x407dc0)
        exe.word32(table + 0x18, 0x406f80)
    # Native 38-byte procedure missing in the initial decompiler export.
    exe.check(0x406f75, "c2 04 00" + "90"*8)
    exe.check(0x406f80, "8bc1 8b4c2404 8b09 49 740f 49 7513 b101")
    exe.call(0x406f90, 0x406940)
    exe.check(0x406f95, "8ac1 c20400 32c9")
    exe.call(0x406f9c, 0x406940)
    exe.check(0x406fa1, "b001 c20400" + "90"*10)
    exe.check(0x406940, "88 48 53 c3")
    exe.check(0x406950, "8a4853 84c9 7513 8b4830 85c9 740c 8b01 ff503c 84c0 7503 33c0 c3 b801000000 c3")
    for off, target in ((0x10, 0x436240), (0x14, 0x436270), (0x18, 0x436300),
                        (0x3c, 0x4397f0), (0x40, 0x4388e0), (0x44, 0x436f90)):
        exe.word32(0x4e0cb8 + off, target)
    exe.check(0x4397f0, "8a8189000000 c3")
    exe.check(0x436f91, "8b4948")
    exe.check(0x4388fd, "8a474c")
    exe.check(0x438930, "897748")
    exe.check(0x4062d2, "895f58")
    exe.check(0x407de9, "8bf9 894738 385f51 8b4e0c 8965f0 897dc0 895dfc 894f3c 0f85c8000000")
    exe.check(0x407e06, "8b4f08 8b11 56 ff5214 3ac3 746c")
    exe.check(0x407e2b, "ff501c c6474001")
    exe.check(0x407e7a, "e9 be020000")
    exe.check(0x407e7f, "8b4f30 8b11 8d45d4 50 ff5244 3918")
    exe.check(0x407ea2, "885f40 668b4606 a801 7406 f6460401 740a a802 7417 f6460402 7511")
    exe.check(0x407ebd, "53 51 8bc4 8918 8b4f30 8b01 896508 ff5040")
    exe.check(0x407ee3, "f6460601 7422 f6460401 751c")
    for call, thunk, iat, name in ((0x407eef, 0x4170b0, 0x4dc070, b"GetTickCount"),
                                   (0x407ef7, 0x4170c0, 0x4dc224, b"GetDoubleClickTime")):
        exe.call(call, thunk)
        exe.check(thunk, b"\xff\x25" + struct.pack("<I", iat))
        exe.check(exe.base + exe.dword(iat) + 2, name + b"\0")
    exe.check(0x407efc, "8b4f58 03c8 8b45d4 3bc8 77c6 894758")
    exe.check(0x40807c, "668b4606 a801 740a f6460401 7504 b101 eb02 32c9 "
                        "a802 740a f6460402 7504 6a01 eb05 3acb 740a 53 8d4d9c 57")
    exe.call(0x4080a7, 0x4077a0)
    exe.check(0x40813d, "8b4608 33d2 83f808 7d07 ba02000000 eb0c 3d18030000 7605 bafeffffff "
                        "8b460c 83f808 7d14 8b4f24 8b01 bb02000000 53 52 ff500c e958fdffff "
                        "3d50020000 7605 bbfeffffff 8b4f24 8b01 53 52 ff500c e93dfdffff")
    exe.check(0x407ed3, "b001")
    exe.check(0x407ee0, "c20400")
    exe.check(0x408191, "8b4dc0 8b4104 85c0 7405")
    exe.call(0x40819b, 0x40fde0)
    exe.check(0x40fde0, "c7400c01000000 c3")
    exe.check(0x4081a0, "b8ce7e4000 c3")


def context(exe):
    for build, resolve, release in ((0x407e61, 0x407e69, 0x407e75),
                                     (0x40806f, 0x408077, 0x4080c7),
                                     (0x409003, 0x40900c, 0x40901b)):
        exe.call(build, 0x406fb0)
        exe.call(resolve, 0x407240)
        exe.call(release, 0x4081b0)
    exe.check(0x407e50, "8b4e08 51 8d5580 52 8b560c 8bcf")
    exe.check(0x40805e, "8b4e08 51 8d559c 52 8b560c 8bcf")
    # Two distinct lookup rounds: preflight and context builder.
    for sites in ((0x407f24, 0x407f34, 0x407f44, 0x407f5f, 0x407f7a, 0x407f8e, 0x408058),
                  (0x406fed, 0x407013, 0x407028, 0x407047, 0x407066, 0x407079, 0x40708b)):
        for va, op in zip(sites, ("ff5020", "ff5028", "ff5010", "ff5230", "ff5230", "ff5224", "ff5218")):
            exe.check(va, op)
    exe.call(0x408029, 0x413780)
    exe.call(0x407095, 0x406950)
    exe.call(0x408dea, 0x406950)
    exe.call(0x4070d9, 0x413780)
    exe.check(0x4070de, "8b4c241c 83c408 85c9 8ad8 7442 84db 751f 6a02 51 8bc4 8908 "
                        "8b4e30 8b01 89642428 ff5014 85c0 7408 8b442448 85c0 741f")
    exe.check(0x40713d, "8a4820 84c9 752f")
    for i, site in enumerate((0x407116, 0x40714c, 0x407187, 0x407196)):
        exe.check(site, bytes((0xc6, 0x45, 0x18+i, 1)))
    exe.check(0x407231, "c20800")
    exe.check(0x40725d, "8bf1")
    exe.check(0x40727e, "8a4751")
    for addr, mask in zip((0x40745a, 0x40747b, 0x40749c, 0x4074bd), (2, 4, 8, 16)):
        exe.check(addr, bytes((0xf6, 0xc4, mask)))  # test AH, mask
    exe.check(0x4074de, "84c3")
    exe.check(0x4074fe, "a840")
    for address, name in ((0x4e7c2c, "end"), (0x4e7c34, "fro"), (0x4e7d74, "camera"),
                          (0x4e7d98, "hide"), (0x4e7db4, "wait"), (0x4e7c74, "nocombine"),
                          (0x4e7cb0, "move"), (0x4e7ccc, "usewith"), (0x4e8064, "arrow"),
                          (0x4e8994, "doorup"), (0x4e89ec, "doordown"), (0x4e89c8, "doorleft"),
                          (0x4e89a4, "doorright")):
        exe.wide(address, name)
    exe.check(0x407727, "ff5020")
    exe.check(0x407732, "51 8bc4 89642420 8918 51 8bc4 8930 8b4f34 8b11 89642424 ff521c")
    exe.check(0x407792, "c3")
    exe.check(0x4081de, "c7460400000000")
    exe.check(0x4081fc, "c70600000000")
    exe.check(0x40820d, "c20400")


def dispatch(exe):
    # Constructors, object vtables, dispatch method, sink offset, two XML writer tables.
    for factory, size, ctor, vt, visitor, off, writer, tag in (
        (0x409760, 0x20, 0x40977c, 0x4e7a14, 0x405e70, 0x108, 0x43df20, "CombineMsg"),
        (0x4097a0, 0x14, 0x4097b9, 0x4e77e4, 0x405dd0, 0x7c, 0x43e070, "UseObjectMsg"),
        (0x4097e0, 0x1c, 0x4097f9, 0x4e79fc, 0x405e20, 0x78, 0x43e250, "GoToPosMsg"),
        (0x409820, 0x14, 0x409836, 0x4e7a08, 0x405fb0, 0xa8, None, None),
    ):
        exe.check(factory, bytes((0x56, 0x6a, size)))
        exe.check(ctor, b"\xc7\x00" + struct.pack("<I", vt))
        exe.word32(vt + 8, visitor)
        op = bytes((0xff, 0x50, off)) if off < 128 else b"\xff\x90" + struct.pack("<I", off)
        exe.check(visitor + 0x2d, op)
        if writer:
            for table in (0x4e0620, 0x4e1078):
                exe.word32(table + off, writer)
            exe.check(writer + 0x1a, "68")
            exe.wide(exe.dword(writer + 0x1b), tag)
    for site, var, name in ((0x499280, 0x51d0a8, "floor"), (0x4993c0, 0x51d0f4, "goto"),
                            (0x4996e0, 0x51d088, "look"), (0x49a140, 0x51d2c8, "use"),
                            (0x49a2a0, 0x51d034, "sfx/illegal.wav"),
                            (0x4a3330, 0x518ea0, "door"), (0x4a40b0, 0x518e94, "sneaking")):
        exe.check(site, "68")
        exe.wide(exe.dword(site+1), name)
        exe.check(site+5, b"\x68" + struct.pack("<I", var))
    exe.check(0x4077ba, "8b6c2430 56 8bf1 8b4d34 8b01 57 8d542438 52 ff5018")
    exe.check(0x4077cf, "51 8bc4 33db 8918 8b4d34 8b01 895c2434 8964241c ff5014")
    exe.check(0x4077e6, "385e18 0f84f7020000")
    exe.check(0x407810, "c700147a4e00")
    exe.check(0x4078fe, "6880000000")
    exe.check(0x407a26, "6a02")
    exe.check(0x407ae6, "385e19 0f848a010000")
    exe.check(0x407c79, "385e1a 0f8497000000")
    exe.check(0x407d19, "385e1b 746b")
    for addr, target in ((0x407922, 0x409760), (0x4079ed, 0x4097a0), (0x407afd, 0x409760),
                         (0x407c08, 0x4097e0), (0x407caa, 0x4097e0), (0x407d22, 0x409820)):
        exe.call(addr, target)
    # All seven copies of the right-release byte, matched with serializer offsets.
    exe.check(0x40788d, "8a4c243c 894708 884f18 895f14 895f10")
    exe.check(0x407967, "8a4c243c 895f08 895f14 895f10 884f18")
    exe.check(0x407a4b, "8a4c243c 895f08 884f0c")
    exe.check(0x407ada, "8a4c243c 884f0c")
    exe.check(0x407b5e, "8b4e10 8a44243c 894f10 8b5614 895714 884718")
    exe.check(0x407c50, "8a54243c 895e08 8b44241c 89460c 8b4c2420 51 894e10 885614")
    exe.check(0x407ce7, "8a44243c 894e0c 8b542420 895610 884614 c6461501")
    exe.check(0x407c41, "885e15")
    for addr, key, key_address, read in (
        (0x43e012, 0x43e01b, 0x518e94, "8a4718"), (0x43e10a, 0x43e112, 0x518e94, "8a570c"),
        (0x43e2e3, 0x43e2eb, 0x518e94, "8a4714"), (0x43e30c, 0x43e314, 0x518ea0, "8a4715"),
    ):
        exe.check(addr, read)
        exe.check(key, b"\x8b\x0d" + struct.pack("<I", key_address))
    for op, clear in ((0x407bf4, 0x407c04), (0x407c96, 0x407ca6)):
        exe.check(op, "8d442424 8964242c 50 ff522c")
        exe.check(clear, "895c2420")  # local Y overwritten before posting
    exe.check(0x407d4e, "c7460c0000003f 6834d05100 8d4e04 895c2440 c746080000803f")
    exe.check(0x407db0, "c20800")


def graphics(gfx):
    for slot, method in ((0x0c, 0x10024da0), (0x20, 0x10025990), (0x24, 0x10025890),
                         (0x28, 0x10025910), (0x2c, 0x100259b0), (0x30, 0x10025a40)):
        gfx.word32(0x100a1ae0 + slot, method)
    for slot, method in ((0x14, 0x1000f4d0), (0x18, 0x1000f520), (0x1c, 0x1000f550),
                         (0x3c, 0x1000ffe0), (0x40, 0x1000fbb0)):
        gfx.word32(0x100a3908 + slot, method)
    gfx.check(0x10024da0, "8b442404 8b542408 894174 895178 c20800")
    gfx.check(0x10025998, "2b5170 8b30 2b716c")
    gfx.call(0x1000f4ff, 0x10013ad0)
    gfx.call(0x1000f531, 0x10013a70)
    gfx.check(0x10013b95, "c785ac030000 ffffffff 8b5c242c 85db 0f84c1000000")
    gfx.check(0x1000f58b, "897e50")
    gfx.check(0x1000f5ac, "897e54 c6466001")
    gfx.check(0x1000fc5c, "c21400")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("gfx", type=Path, nargs="?")
    args = parser.parse_args()
    exe = PE(args.game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    route(exe)
    context(exe)
    dispatch(exe)
    exe.done()
    if args.gfx:
        gfx = PE(args.gfx, "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f")
        graphics(gfx)
        gfx.done()


if __name__ == "__main__":
    main()

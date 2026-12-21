"""Static check of the B84/PE menu annotations. Reads files only; never loads a DLL.

Usage: python verify_menu_b84.py PATH_TO_GAME_EXE_AND_DLLS
All VAs use the preferred image base for the individual PE, not process addresses.
Only these exact files are supported. Their .text and .rdata have raw offset==RVA.
Checks branch targets, selected operands, tables and literals, not runtime parity.
"""
import hashlib
from pathlib import Path
import struct
import sys


class Image:
    def __init__(self, path, sha, base):
        self.data = path.read_bytes()
        self.base = base
        self.name = path.name
        self.count = 0
        if hashlib.sha256(self.data).hexdigest() != sha:
            raise ValueError(f"{self.name}: wrong SHA256; expected {sha}")
        pe = struct.unpack_from("<I", self.data, 60)[0]
        self.check(base + pe, b"PE\0\0L\x01")
        self.table(base + pe + 52, base)
        first = pe + 24 + struct.unpack_from("<H", self.data, pe + 20)[0]
        for offset in (first, first + 40):
            rva, _, raw = struct.unpack_from("<III", self.data, offset + 12)
            if raw != rva:
                raise ValueError(f"{self.name}: non-identity section layout")

    def check(self, addr, expected):
        self.count += 1
        i = addr - self.base
        got = self.data[i:i+len(expected)]
        if got != expected:
            raise ValueError(f"{self.name}:{addr:#x} {got.hex()} != {expected.hex()}")

    def table(self, addr, *values):
        self.check(addr, struct.pack(f"<{len(values)}I", *values))

    def ops(self, mapping):
        for addr, op in mapping.items():
            self.check(addr, bytes.fromhex(op))

    def calls(self, target, *sites):
        for site in sites:
            self.check(site, b"\xe8" + struct.pack("<i", target-site-5))

    def xml(self, site, ptr, name):
        self.check(site, b"\x68"+struct.pack("<I", ptr))
        self.check(ptr, name.encode("ascii")+b"\0")

    def cstring(self, addr):
        start = addr-self.base
        return self.data[start:self.data.index(b"\0", start)]


def verify(root):
    e = Image(root/"game.exe", "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f", 0x400000)
    g = Image(root/"GFXEngine.dll", "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f", 0x10000000)
    l = Image(root/"Loader.dll", "14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f", 0x10000000)

    # Export #6: same decorated name as EXE IAT, including GUI mode and String.
    e.table(0x4dc03c, 0xfb49a)
    g.table(0x100b0a58 + 5*4, 0x1b170)
    g.check(0x100b0a88 + 5*2, b"\x05\0")
    name = 0x10000000 + struct.unpack_from("<I", g.data, 0xb0a70+5*4)[0]
    symbol = e.cstring(0x4fb49c)
    e.check(0x4fb49c, b"?createMainMenuGUI@@")
    g.check(name, symbol+b"\0")
    e.table(0x4dc1b0, 0xfb388)
    e.check(0x4fb38a, b"?createMsgList@@")

    # App pending code, independent of the MainMenuGUI state selector.
    e.calls(0x40fde0, 0x4122ed)
    e.calls(0x40ff90, 0x4100a2)
    e.table(0x410048, 0x40ffa9, 0x40ffbb, 0x40ffcd, 0x40ffdd, 0x410025, 0x410013, 0x410035)
    e.ops({0x40fde0:"c7400c01000000", 0x40fe28:"89773cc7470c03000000",
           0x40fe48:"c7470c02000000", 0x40ffa2:"ff248548004100",
           0x40ffa9:"6a00", 0x40ffbb:"6a01", 0x40f4da:"8b4e1085c90f84a3000000",
           0x40f4ea:"8a44241c", 0x40f4fd:"7446", 0x40f417:"8b4e3c",
           0x40f647:"894714", 0x40ea31:"8b484c", 0x4100be:"ff501c"})
    e.calls(0x40f490, 0x40ffab, 0x40ffbd)
    e.calls(0x40f3c0, 0x40ffcd)
    e.calls(0x40f600, 0x410015)
    e.calls(0x40ea30, 0x40f68f)
    for mode, (site, call) in enumerate([(0x40f58f,0x40f5a5), (0x40f545,0x40f555),
                                        (0x40f4ff,0x40f50f), (0x40f69f,0x40f6b4),
                                        (0x40f420,0x40f432)]):
        e.check(site, bytes((0x6a, mode)))
        e.calls(0x401b00, call)

    # Stack reconstruction: factory refs, constructor, 7 words in the external call.
    e.ops({0x401b27:"8d442434508d4c2434518d542434528d5c2418",
           0x401b6e:"83ff02", 0x401b84:"83ff04", 0x401cb9:"6a24",
           0x401cd6:"8b4c2428", 0x401ce0:"8b442424", 0x401ce6:"8b542420",
           0x401d00:"c706348e4e00c7462000000000", 0x401d1d:"890b", 0x401d36:"c20c00",
           0x404c17:"897d04", 0x404caf:"894d08", 0x4011f0:"894f0c",
           0x401231:"89471c", 0x40126a:"894f10", 0x4012a8:"894f14",
           0x4013f7:"8b5510", 0x401403:"8b4d14", 0x40140f:"8b4f08",
           0x401421:"ff153cc04d0083c41c", 0x40144d:"894718", 0x4014b9:"c21000",
           0x40146f:"8b0d04d65100", 0x401adf:"8b0d04d65100"})
    e.calls(0x401ca0, 0x401b42)
    e.calls(0x401170, 0x401cfb)
    e.calls(0x40ef00, 0x40147f, 0x401af0)
    g.calls(0x1001b870, 0x1001b1ad)
    g.calls(0x1001a550, 0x1001b8ce)
    g.ops({0x1001b8d3:"c706f82d0a10", 0x1001b1f7:"ff5210",
           0x1001a781:"ff248534aa0110", 0x1001a918:"8b471485c0754f"})
    g.table(0x100a2df8, 0x1001a4b0, 0x1001ba00, 0x1001afb0, 0x1001a720, 0x1001a750)
    g.table(0x1001aa34, 0x1001a788, 0x1001a802, 0x1001a8a8, 0x1001a983, 0x1001a8a8)
    g.calls(0x1001a310, 0x1001a9ea)
    g.calls(0x10019720, 0x1001a88e)
    for site, ptr, file in [(0x1001a7cf,0x100a2f14,"splasher"), (0x1001a878,0x100a2efc,"mainmenu"),
                            (0x1001a8ed,0x100a2efc,"mainmenu"), (0x1001a311,0x100a3004,"mainmenuwhilegame"),
                            (0x1001a963,0x100a2ee8,"options"), (0x1001c58a,0x100a2864,"newgameright"),
                            (0x1001c62e,0x100a284c,"newgameleft")]:
        g.xml(site, ptr, "dialogs\\"+file+".xml")

    # Selection vs result. The latter is not a single generic victory screen.
    e.calls(0x401990, 0x401b7d, 0x402c5b)
    e.calls(0x4019c0, 0x401b97)
    e.calls(0x40c920, 0x40ee2a)
    e.calls(0x40e580, 0x40c958)
    e.ops({0x401995:"ff6224", 0x401a1d:"ff5028", 0x401a22:"50", 0x401a2a:"8938",
           0x401a39:"ff502c", 0x40e5cd:"c706ac704e00", 0x40bef4:"8b401c", 0x40bf11:"33c0"})
    e.table(0x4e70ac+0x28, 0x40be90)
    e.calls(0x413780, 0x40bed7)
    g.table(0x100a2df8+0x24, 0x1001ac00, 0x1001ad00, 0x1001ad40)
    g.calls(0x1001c510, 0x1001acb3)
    g.ops({0x1001adaa:"8d47fd83f803", 0x1001adb4:"772a", 0x1001adb6:"ff248548ae0110"})
    g.table(0x1001ae48, 0x1001adbd, 0x1001adc4, 0x1001adcb, 0x1001add2)
    for site, ptr, suffix in [(0x1001adbd,0x100a2eb8,"dlg"), (0x1001adc4,0x100a2e98,"_bronze_dlg"),
                              (0x1001adcb,0x100a2e78,"_silver_dlg"), (0x1001add2,0x100a2e58,"_gold_dlg")]:
        g.xml(site, ptr, "dialogs/victory"+suffix+".xml")
    g.calls(0x10023170, 0x1001adf2)

    # Splash input → output list → sink callback → mode 1.
    e.table(0x4e8e34+0x1c, 0x401610)
    e.table(0x4e8ca0+0x10, 0x402c80)
    e.calls(0x401c10, 0x40163b)
    e.calls(0x401ac0, 0x402ca6)
    e.ops({0x401c58:"c706a08c4e00", 0x401e33:"897e04", 0x401692:"ff5008",
           0x4016de:"ff5218", 0x4016e6:"ff501084c07542", 0x4016f4:"8938",
           0x401705:"ff520c", 0x401711:"ff5208", 0x40172d:"ebb2",
           0x402c96:"8b7104ba01000000", 0x401ac4:"c70000000000", 0x401ad3:"52ff5010"})
    g.table(0x100a2be8+0x18, 0x10022370, 0x10022460)
    g.table(0x100a2084+8, 0x10021f10)
    g.table(0x100a41f0+0x48, 0x10009780)
    g.ops({0x1001b41a:"c706e82b0a10", 0x10022390:"833801", 0x10022480:"f6400607",
           0x100223af:"c70084200a10", 0x10022498:"c70084200a10",
           0x10022417:"ff5008", 0x10022503:"ff5008", 0x10021f3d:"ff5010",
           0x10009781:"8b4934", 0x1001b0b0:"ff5248", 0x1001b0bc:"ff5218", 0x1001b0e8:"ff521c"})
    l.calls(0x10009380, 0x10009336)
    l.table(0x100275c4+8, 0x10009040, 0x100090d0, 0x100091a0, 0x100091b0, 0x10009260, 0x100092d0)
    l.ops({0x100093d1:"c706c4750210", 0x10009156:"4889450c",
           0x100091a0:"8b510c33c085d20f94c0", 0x100092a3:"ff5208"})

    # Yes/No callback through receiver +e4, then id-2 switch.
    g.check(0x100a3e88, "yes\0".encode("utf-16le"))
    g.check(0x100a3e80, "no\0".encode("utf-16le"))
    g.ops({0x1000cf39:"68883e0a10", 0x1000cf53:"bd02000000", 0x1000cf5a:"68803e0a10",
           0x1000cf74:"bd03000000", 0x1000cf25:"c700743e0a10", 0x1000d040:"894f04",
           0x1000d045:"896f08", 0x1000cb8d:"ff90e4000000"})
    g.table(0x100a3e74+8, 0x1000cb60)
    e.table(0x4e8ca0+0xe4, 0x401f70)
    e.table(0x4020dc, 0x401fab,0x4020c8,0x4020c8,0x401fd1,0x401ff7,0x4020c8,0x402045,0x4020ba)
    e.ops({0x401fa4:"ff2485dc204000", 0x40fe70:"c7400c05000000"})
    for site in [0x401fab,0x401fd1,0x401ff7,0x402045,0x4020ba]:
        e.check(site, bytes.fromhex("837a0802"))
    e.calls(0x40fe80, 0x402015)
    e.calls(0x406800, 0x40feca)
    e.calls(0x40fe70, 0x40fee0)
    print("B84_MENU_STATIC_OK", {im.name: im.count for im in (e, g, l)})


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: verify_menu_b84.py DIRECTORY")
    verify(Path(sys.argv[1]))

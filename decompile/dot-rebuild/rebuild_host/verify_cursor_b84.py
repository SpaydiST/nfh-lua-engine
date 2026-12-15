"""Read-only Build 84 cursor registration + HUD state proof. No native execution."""
from pathlib import Path
import hashlib
import struct
import sys


class Image:
    def __init__(self, path, digest, base):
        self.data = path.read_bytes()
        if hashlib.sha256(self.data).hexdigest() != digest:
            raise ValueError(f"{path.name}: not the pinned Build 84 image")
        # Only .text and .rdata in these two pinned images: RVA = raw offset.
        self.base = base
        self.count = 0

    def check(self, site, expected):
        if isinstance(expected, str):
            expected = bytes.fromhex(expected)
        offset = site - self.base
        if self.data[offset:offset+len(expected)] != expected:
            raise ValueError(f"mismatch at {site:#x}, expected {expected.hex()}")
        self.count += 1

    def string_push(self, site, name, encoding="utf-16le"):
        self.check(site, "68")
        address, = struct.unpack_from("<I", self.data, site+1-self.base)
        self.check(address, (name+"\0").encode(encoding))

    def call(self, site, target):
        self.check(site, b"\xe8"+struct.pack("<i", target-site-5))


def verify(root):
    e = Image(root/"game.exe", "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f", 0x400000)
    g = Image(root/"GFXEngine.dll", "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f", 0x10000000)
    e.check(0x404a7b, "8b0f 894e04 8b5704 8b4c2400 895608 c6460c00")
    e.check(0x404dc1, "33db")
    e.check(0x404de5, "6a7d")
    e.string_push(0x404de7, "wait")
    for path, key, ctor, name, hot, xy in (
        (0x404e53,"hide",0x404efc,0x404f0c,0x404ee6,(17,25)),
        (0x404f3f,"camera",0x404ff5,0x405005,0x404fdf,(3,4)),
        (0x405038,"doorup",0x4050e6,0x4050f6,0x4050d8,(0,0)),
        (0x405129,"doorright",0x4051d7,0x4051e7,0x4051c9,(0,0)),
        (0x40521a,"doordown",0x4052c8,0x4052d8,0x4052ba,(0,0)),
        (0x40530b,"doorleft",0x4053b9,0x4053c9,0x4053ab,(0,0)),
        (0x4053fc,"arrow",0x4054af,0x4054bc,0x40548d,(1,1)),
        (0x4054ef,"use",0x4055a2,0x4055af,0x405580,(1,1)),
        (0x4055e2,"usewith",0x405695,0x4056a2,0x405673,(1,1)),
        (0x4056d5,"move",0x405788,0x405795,0x405766,(1,1)),
        (0x4057c8,"look",0x40587b,0x405888,0x405859,(1,1)),
        (0x4058bb,"nocombine",0x405969,0x405976,0x40595b,(0,0)),
    ):
        leaf = {"doorup":"use_door_0","doorright":"use_door_1","doordown":"use_door_2",
                "doorleft":"use_door_3","arrow":"normal","move":"goto","usewith":"use_with",
                "nocombine":"not_possible"}.get(key,key)
        e.string_push(path, f"cursor/{leaf}.tga", "ascii")
        e.string_push(name, key)
        e.call(ctor, 0x404a50)
        e.check(name+10, "ff5224")
        if xy == (1,1):
            e.check(hot, "b801000000 51 8b4c2454 89442420 89442424")
        elif xy == (0,0):
            e.check(hot, "895c2420 895c2424")
        else:
            e.check(hot, "c7442420 %02x000000 c7442424 %02x000000" % xy)
    # E:407240 resolver, GUI and retained-camera branches before world-backed tests.
    e.check(0x40727e, "8a4751")
    e.check(0x4072ce, "8a4740")
    e.check(0x4072df, "ff503c")
    e.check(0x407309, "ff5044")
    e.check(0x407370, "8a461b")
    for site, key in [(0x40728f,"wait"),(0x40732c,"camera"),(0x40737b,"nocombine"),
                      (0x407430,"usewith"),(0x407463,"doorup"),(0x407484,"doordown"),
                      (0x4074a5,"doorleft"),(0x4074c6,"doorright"),(0x4074e6,"move"),
                      (0x407506,"hide"),(0x40759c,"usewith"),(0x4075eb,"move"),
                      (0x40764d,"move"),(0x4076eb,"arrow")]:
        e.string_push(site,key)
    e.check(0x407727,"ff5020")
    g.check(0x100a3908+0x3c,struct.pack("<I",0x1000ffe0))
    g.call(0x1000fff7,0x10013a70)
    g.check(0x10013a71,"8b81ac030000")
    g.call(0x1001001b,0x100139d0)
    g.call(0x1001005c,0x100139d0)
    g.check(0x100139ef,"8b81b0030000")
    g.check(0x10010039,"7541")
    g.check(0x1001007a,"7419")
    for site,key in [(0x1001003b,"nocombine"),(0x1001007c,"use"),(0x10010095,"arrow")]:
        g.string_push(site,key)
    print(f"CURSOR_STATIC_OK: {e.count} game.exe + {g.count} GFX checks; read-only")


if __name__ == "__main__":
    if len(sys.argv)!=2:
        raise SystemExit("usage: verify_cursor_b84.py DIRECTORY_WITH_GAME_AND_GFX")
    verify(Path(sys.argv[1]))

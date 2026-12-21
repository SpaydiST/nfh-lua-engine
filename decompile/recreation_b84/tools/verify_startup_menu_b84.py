"""Static checks for STARTUP_MENU_B84.md; never loads or runs a PE.

Run from this directory: python verify_startup_menu_b84.py PATH_TO_GAME_EXE_AND_DLLS
The existing menu verifier pins and checks the surrounding factory, message
transport and dispatcher. This pass ties their controls to individual handlers.
"""
from pathlib import Path
import struct
import sys

import verify_menu_b84 as menu


def verify(root):
    menu.verify(root)
    e = menu.Image(root/"game.exe", "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f", 0x400000)
    g = menu.Image(root/"GFXEngine.dll", "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f", 0x10000000)

    def wide(site, addr, value):
        g.check(site, b"\x68"+struct.pack("<I", addr))
        g.check(addr, (value+"\0").encode("utf-16le"))

    # Different global wrappers, identical UTF-16 literal. The menu
    # page constructor and the splash continuation both ask for title.
    for site, ptr, name, holder in [(0x4974a0,0x4e8ecc,"title",0x51d604),
                                    (0x49e6c0,0x4e8ecc,"title",0x51ca5c),
                                    (0x49e6a0,0x4e8ed8,"menu",0x51c79c)]:
        e.check(site,b"\x68"+struct.pack("<I", ptr)+b"\x68"+struct.pack("<I", holder))
        e.check(ptr,(name+"\0").encode("utf-16le"))
        e.calls(0x413f70,site+10)
    e.xml(0x40f011,0x4e6f50,"music/titel.mp3")
    e.xml(0x40eff5,0x4e6fac,"music/ingame2_slow.mp3")
    e.ops({0x40f017:"8b0d5cca5100",0x40effb:"8b0d9cc75100",
           0x40ef29:"68f4010000",0x40ef3c:"ff5034",
           0x40f00e:"ff523c",0x40f02a:"ff523c"})

    # Two distinct version formatters. Here the resource offset is the raw
    # position of the VS_VERSION_INFO header, not a guessed .rsrc RVA.
    if e.data[0x114786:0x1147a6] != "VS_VERSION_INFO\0".encode("utf-16le"):
        raise ValueError("unrecognized version resource")
    if struct.unpack_from("<4I", e.data, 0x1147a8) != (0xfeef04bd, 0x10000, 0x10000, 84):
        raise ValueError("unexpected file version")
    e.ops({0x412fb3:"6a106a01", 0x413028:"66a3223e5100", 0x413032:"66a3243e5100",
           0x41303f:"66890d203e5100", 0x413046:"66a3263e5100",
           0x412e40:"8b0d203e5100", 0x412e4c:"8b15243e5100", 0x4013eb:"5152"})
    e.calls(0x412e40, 0x4013da)
    g.ops({0x1001a5c1:"894604894e08", 0x1001a7e1:"8d4f04", 0x1001a88a:"8d4f04",
           0x10022137:"0fb74e04", 0x10019787:"0fb74e06"})
    for a,b in [(0x10022118,0x10022142), (0x10019768,0x10019792)]:
        g.xml(a, 0x100a3104, "Version %01d.%02d ")
        g.xml(b, 0x100a30f4, "(Build #%04d) ")

    # The static splasher background has a second drawable child. Its
    # rectangle, five named tracks and motion intervals are not XML offsets.
    g.calls(0x10021f60, 0x1001b415)
    g.calls(0x10022e20, 0x10021fb5)
    g.calls(0x100220d0, 0x1001a7e5)
    g.ops({0x10021fdf:"89462c", 0x10021ff5:"c74424108b000000c744241458000000",
           0x10022011:"c74424100f020000c744241456010000",
           0x10022e69:"c70654200a10", 0x100222d5:"8b752c", 0x100222e6:"ff552c",
           0x10022358:"8b4e2c8b015eff6008"})
    g.table(0x100a2054+8, 0x10022d80)
    g.table(0x100a2054+0x2c, 0x100225b0)
    for row in [(0x100225d3,0x100a2160,"splasher"), (0x100225fe,0x100a2148,"jowood_logo"),
                (0x1002260d,0x100a36d0,"presents"), (0x10022624,0x100a2134,"game_logo"),
                (0x1002263b,0x100a2120,"subtitle"), (0x10022652,0x100a2110,"anykey"),
                (0x10022669,0x100a20e4,"gui/main/JWD_LOGO.tga"),
                (0x10022697,0x100a3664,"gui/logo/logo_main.tga"),
                (0x100226c8,0x100a20cc,"pressanykey"), (0x100226db,0x100a20b0,"splasher_big"),
                (0x100226f6,0x100a2090,"splasher_small")]:
        wide(*row)
    g.calls(0x10002590, 0x10022a62,0x10022a7d,0x10022a98,0x10022ab3,0x10022ace)
    g.calls(0x100026d0, 0x10022b03,0x10022b25,0x10022b4a,0x10022b6c,0x10022b9a)
    g.ops({0x10022961:"83e832",0x1002297b:"8d4c0b0f",0x10022a15:"83c323",
           0x10022a21:"8d4b32",0x10022a51:"c78424c800000014000000",
           0x10022ae7:"8db3b90b0000568dabb80b000055",
           0x10022b82:"8d8b941100005181c3ac0d0000",0x10001f2a:"f7fb",0x10001f3a:"f7fb"})

    # Main control activation bit -> message constructors -> vdispatch +8 ->
    # receiver offset -> EXE callback. Keys are not inferred from captions.
    g.ops({0x1001b4a9:"c706f42a0a10",0x100199b3:"a804",0x10019a32:"885e04",
           0x10019ad7:"c6460401",0x10019cf0:"885e04",0x10019d76:"c6460401",
           0x10019e20:"c6460401",0x10019fe0:"833801",0x10019ff1:"8378041b",
           0x1001a009:"c7002c2f0a10",0x1001a050:"c6460401"})
    g.table(0x100a2af4+0x18, 0x10019fc0,0x10005690,0x10019990)
    for site, ptr, key, producer, table, dispatcher, indirect, slot, sink in [
            (0x100199c3,0x100a4674,"start",0x100199ef,0x100a2f44,0x10019450,0x1001947d,0x5c,0x402100),
            (0x10019a8a,0x100a30bc,"startother",0x1001a33e,0x100a2f44,0x10019450,0x1001947d,0x5c,0x402100),
            (0x10019b0d,0x100a30a4,"backtogame",0x1001a36e,0x100a2fb8,0x100194a0,0x100194cd,0x58,0x402320),
            (0x10019b8c,0x100a3dc8,"restart",0x1001a39e,0x100a2fec,0x100194f0,0x1001951d,0x54,0x402380),
            (0x10019c24,0x100a32c8,"credits",0x1001a3ce,0x100a2ff8,0x10019540,0x1001956d,0x50,0x402480),
            (0x10019ca3,0x100a3094,"options",0x1001a3fe,0x100a2f78,0x10019590,0x100195bd,0x4c,0x4024c0),
            (0x10019dd3,0x100a3360,"quit",0x1001a42e,0x100a2f2c,0x100195e0,0x1001960d,0x48,0x401e50),
            (0x10019e56,0x100a3058,"backtomain",0x1001a45e,0x100a2f38,0x10019630,0x1001965d,0x44,0x402220)]:
        wide(site,ptr,key)
        g.check(producer,b"\xc7\x00"+struct.pack("<I",table))
        g.table(table+8,dispatcher)
        g.check(indirect,bytes((0xff,0x50,slot)))
        e.table(0x4e8ca0+slot,sink)
    e.ops({0x401ee1:"6a02",0x402191:"6a05",0x402402:"6a06",0x4022a2:"6a09",
           0x401aad:"ff5210",0x401aab:"6a01"})
    e.calls(0x4017e0,0x401fb8)
    e.calls(0x401990,0x4021fa,0x401fde)
    e.calls(0x401a90,0x4020c3)

    # Credits are a loop; only specific input ends the panel.
    e.calls(0x401970,0x4024a0)
    e.ops({0x401975:"ff621c",0x401985:"ff6220"})
    g.table(0x100a2df8+0x1c,0x1001aab0,0x1001ab70)
    g.xml(0x1001ab17,0x100a2ed0,"dialogs\\creditsdlg.xml")
    g.xml(0x10016a76,0x100a32e8,"dialogs\\credits.xml")
    g.xml(0x10016905,0x100a32fc,"dialogs\\creditstext.xml")
    g.calls(0x100169c0,0x1001ab2e)
    g.table(0x100a2bc0+8,0x10016dc0)
    g.table(0x100a2bc0+0x18,0x10016bd0,0x10016cc0)
    g.ops({0x100169e6:"b98b000000",0x100169ed:"ba58000000",0x100169f5:"be0f020000",
           0x100169fd:"b956010000",0x100175c7:"c7455496000000",0x10017995:"c7455496000000",
           0x10016df7:"0faf5564b8d34d6210",0x10016e0a:"c1ef06",0x10016e57:"3bcf7d3a",
           0x10016e60:"89455c",0x10016e92:"894550",0x10016bf0:"833801",
           0x10016ce5:"84d1",0x10016ced:"844804",0x10016c0f:"c70000320a10",
           0x10016d04:"c70000320a10",0x1001678d:"ff501c"})
    g.table(0x100a3200+8,0x10016760)
    e.table(0x4e8ca0+0x1c,0x402b50)
    e.calls(0x401980,0x402b70)
    print("B84_STARTUP_MENU_OK", {im.name: im.count for im in (e,g)})


if __name__ == "__main__":
    if len(sys.argv)!=2:
        raise SystemExit("usage: verify_startup_menu_b84.py DIRECTORY")
    verify(Path(sys.argv[1]))

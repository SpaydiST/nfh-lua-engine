"""Read-only static check of Build 84 inventory descriptions in GFXEngine.dll."""
import argparse
from pathlib import Path
from verify_input_b84 import PE


def verify_inventory(p):
    p.call(0x100035a8, 0x10031c30)
    p.check(0x10031c30, "ff2544f10910")  # GetTickCount IAT
    p.check(0x1000360f, "751d 8b542414 885d3f c744241001000000 895554")
    p.check(0x10003632, "885d3f c744241002000000")
    p.check(0x1000352a, "8a513f 84d2 741e 8b5154 83faff 7416")
    p.check(0x10003539, "81c2e8030000 3bd6 730c")
    p.check(0x10003543, "c74154ffffffff 0d00400000")
    p.check(0x10003564, "ff5220")
    p.check(0x10012ecc, "c706b4330a10")
    p.check(0x100107ad, "c70654390a10")
    for table in (0x100a33b4, 0x100a3954):
        p.word32(table + 0x20, 0x100144c0)
        p.word32(table + 8, 0x100130f0)
    p.call(0x100145e8, 0x100140c0)
    p.check(0x100140e5, "f6c440 57 8bf1 0f84e9000000")
    p.check(0x100140f4, "6bc91c 8b54312c")
    p.call(0x1001410c, 0x10005170)
    p.check(0x10014112, "8b4f30")
    p.check(0x10014121, "8b1530d70c10")
    p.check(0x10067440, "68a44e0a10 6830d70c10")
    p.wide(0x100a4ea4, "description")
    p.check(0x1001413f, "ff5044")
    p.check(0x10014150, "ff500c")
    p.check(0x10014174, "ff5220 8b4804 8b5614 8b00 8b7e10 03ca")
    p.check(0x10014188, "03c7 894c241c 8d4c2418 89442418 83c0c4")
    p.call(0x100141a7, 0x10012f50)
    p.check(0x10012ffe, "68b0340a10")
    p.wide(0x100a34b0, "ingame_bubble")
    p.call(0x1001304e, 0x1002df90)
    p.check(0x10013098, "898ec4030000 8b5004 8996c8030000")
    p.call(0x1001310c, 0x10005440)
    p.check(0x10013111, "8b86c0030000 85c0 7446")
    p.check(0x10013125, "8d9ec4030000")
    p.call(0x10013147, 0x1002e210)
    p.check(0x100141e6, "a802 7431")
    p.call(0x10014212, 0x10012f50)
    p.call(0x10013744, 0x10012f50)
    p.check(0x100130ce, "89bec0030000")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gfx", type=Path)
    dll = PE(parser.parse_args().gfx, "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f")
    verify_inventory(dll)
    dll.done()
    print("B84_INVENTORY_BUBBLE_STATIC_OK")

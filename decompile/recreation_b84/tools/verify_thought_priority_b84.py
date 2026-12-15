"""Read-only static check of original Build 84 world speech priority and lifetime."""
import argparse
from pathlib import Path
from verify_input_b84 import PE


def verify_game(p):
    # Both Look paths join at flag=0; Look's EBP is zero from 473339.
    p.check(0x473339, "33ed")
    p.check(0x47349b, "8b0d5c965100")
    p.check(0x4734af, "eb14")
    p.check(0x4734b1, "8b0dd8955100")
    p.check(0x4734c5, "6a01 55")
    p.call(0x47351a, 0x478120)
    p.check(0x473538, "55")
    p.call(0x473555, 0x444d30)

    # Common rejected-recipe branch: text and blank decline use flag 0,
    # but only the non-null key uses the auxiliary speech message.
    p.check(0x44045b, "6a01 6a00 51 85c0 8bc4 747e")
    p.call(0x4404ba, 0x478120)
    p.call(0x440519, 0x477f60)
    p.check(0x478142, "8d442440 50 8d4c2440 51")
    p.call(0x478158, 0x477ed0)
    p.check(0x477f08, "8b442420 8a08 8b54241c 33c0 8a02 51 8bce 50")
    p.call(0x477f1a, 0x477d50)
    p.check(0x477d66, "8a442418")
    p.check(0x477d78, "884604 c7460802000000")
    p.check(0x477da3, "885e24 884e25")
    p.call(0x4781c9, 0x4769b0)
    p.check(0x4779be, "8b5008 0fb64004")
    p.call(0x4779d1, 0x47e520)
    p.call(0x47e563, 0x47e4c0)
    p.check(0x47e4c6, "8a4c2408 884804 8b4c2404 895008")

    # Regular clicks are priority 1, deferred in World+50. Priority 0
    # bypasses the protected node guard and calls its virtual cancel.
    for va in (0x43f659,0x43fb0f,0x440359,0x440418):
        p.call(va, 0x4454a0)
    p.check(0x4454c0, "8b4808 397108 7c0d 8a5904 84db 7406")
    p.check(0x4454da, "85f6 740e 8b4008 397008 7c06 32c0")
    p.check(0x43fa5c, "897e50")
    p.check(0x43fc99, "897750")
    p.check(0x4406ed, "896f50")
    p.check(0x43b0fd, "8b7e50")
    p.check(0x43b120, "ff5008")
    p.check(0x447794, "3bfd 740c")
    p.check(0x447812, "ff520c")
    p.word32(0x4e546c+0xc, 0x476f50)

    # Actor-scoped begin/end packets and cleanup, including exact endpoint.
    p.call(0x477968, 0x476bb0)
    p.call(0x477ada, 0x476da0)
    p.check(0x476f78, "8a4624 84c0")
    p.call(0x476fa5, 0x476da0)
    p.check(0x476de2, "896804 896808 89680c c70048544e00")
    p.word32(0x4e5448+8, 0x476960)
    p.check(0x47698d, "ff90dc000000")


def verify_gfx(p):
    for visitor in (0x100a1938,0x100a1c10):
        p.word32(visitor+0xdc, 0x10028ac0)
    p.word32(0x100a39d0+0xdc, 0x1000ec10)
    p.check(0x10028ae3, "8b4d0c")  # actor/name
    p.check(0x10028b3d, "8b4504 85c0")
    p.check(0x10028b4d, "8b4508 85c0 7479")
    p.call(0x10028b78, 0x10027a70)
    p.check(0x10028b8c, "ff500c")
    p.call(0x10028c44, 0x1002a1b0)
    p.check(0x1002a1d0, "85ed")
    p.check(0x1002a1e8, "c7463400000000")
    p.check(0x1002a21e, "894e34")


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("game", type=Path)
    cli.add_argument("gfx", type=Path)
    args = cli.parse_args()
    exe = PE(args.game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    gfx = PE(args.gfx, "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f")
    verify_game(exe)
    verify_gfx(gfx)
    exe.done()
    gfx.done()
    print("B84_THOUGHT_PRIORITY_STATIC_OK")

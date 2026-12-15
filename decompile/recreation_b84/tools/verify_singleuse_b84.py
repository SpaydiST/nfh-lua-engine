"""Static checks for direct single-use world clicks and product activation; no PE execution."""
import argparse
from pathlib import Path
from verify_input_b84 import PE, dispatch
from verify_right_release_b84 import verify_receiver


def verify_singleuse(exe, loader):
    # No held item + bit 0x80 -> Combine(target, null). Its two point fields are zero.
    exe.check(0x4077d2, "33db")
    exe.check(0x4077ef, "395c2438 0f8405010000")
    exe.check(0x4078fe, "6880000000")
    exe.check(0x407913, "ff5214 3bc3 8d4c2410 0f84cb000000")
    exe.call(0x407922, 0x409760)
    exe.check(0x40796b, "895f08 895f14 895f10 884f18")
    exe.check(0x43fe42, "8b4508 85c0 0f8444030000")
    exe.check(0x440191, "83fe01 0f8580000000")
    exe.check(0x4401d7, "8d4510 8bd9 50")
    exe.call(0x4401fd, 0x4368d0)
    # Recipe lookup, new CombineJob with copied point, wrapped in Approach.
    exe.call(0x436923, 0x43c2c0)
    exe.call(0x436933, 0x448950)
    exe.check(0x436947, "8b4c243c 51")
    exe.call(0x436952, 0x44b540)
    exe.call(0x43698f, 0x44ad10)
    exe.call(0x44a859, 0x445aa0)
    exe.call(0x44b57e, 0x44ade0)
    exe.check(0x44ae04, "8b31 897014 8b4904 894818")
    exe.check(0x44b583, "c706181a4e00")
    exe.word32(0x4e1a18 + 8, 0x44ae60)
    # Single world ingredient: UseJob, then apply on next parent phase.
    exe.check(0x44aece, "8a461c 84c0 0f8528050000")
    exe.check(0x44aee0, "c6461c01")
    exe.call(0x44aef3, 0x449e00)
    exe.call(0x44af13, 0x449ec0)
    exe.check(0x4a7730, "6808814e00 68b0955100")
    exe.wide(0x4e8108, "use")
    exe.check(0x44b1b7, "8b15b0955100")
    exe.call(0x44b1e0, 0x477f60)
    exe.check(0x44b1e8, "6a01")
    exe.check(0x44b205, "e963ffffff")
    exe.call(0x44b171, 0x444d30)
    exe.check(0x44b405, "8d4e14 51")
    exe.call(0x44b41f, 0x449f80)
    exe.call(0x44a064, 0x444b00)
    exe.call(0x44a0d5, 0x438c80)
    exe.call(0x44a20f, 0x444670)
    exe.check(0x444670, "8b442404 8b10 895128 8b4004 89412c")
    # Layer argument; World AddObject starts ms, explicit animation follows it.
    exe.check(0x44a224, "8b4720 50")
    exe.call(0x44a243, 0x43ab40)
    exe.check(0x4a74d0, "68d0184e00 68fc955100")
    exe.wide(0x4e18d0, "ms")
    exe.check(0x43ae7d, "8b0dfc955100")
    exe.call(0x43ae8f, 0x4450a0)
    exe.check(0x44a248, "8b470c 3bc5 7446 55")
    exe.call(0x44a280, 0x4377f0)
    exe.call(0x44a297, 0x449d10)
    exe.call(0x44a2a3, 0x438550)
    loader.check(0x10009f8d, "c7461001000000")
    loader.check(0x10009fbf, "c744242403000000 c744242c00000000")
    loader.check(0x10009fe3, "7d06 8d4c2428 eb0d 83f803 8d4c2424 7c04 8d4c2420 8b09 894e10")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("loader", type=Path)
    args = parser.parse_args()
    exe = PE(args.game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    loader = PE(args.loader, "14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f")
    dispatch(exe)
    verify_receiver(exe)
    before = exe.checks
    verify_singleuse(exe, loader)
    exe.done()
    loader.done()
    print("SINGLEUSE_STATIC_OK:", exe.checks - before, "additional EXE checks;", loader.checks, "loader checks")

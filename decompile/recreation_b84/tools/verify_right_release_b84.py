"""Verify the Build 84 right-button use/combine dispatch and job wrapper; reads PE files only."""
from pathlib import Path
import argparse
from verify_input_b84 import PE, context, dispatch, graphics, route


def verify_receiver(exe):
    # The two live World sinks, not the XML writer tables in verify_input_b84.
    exe.check(0x43711c, "c706 b8074e00")
    exe.check(0x43ea01, "c706 38164e00")
    for vt in (0x4e07b8, 0x4e1638):
        exe.word32(vt + 0x7c, 0x43f5b0)
        exe.word32(vt + 0x108, 0x43fd00)

    # Incoming message pointer; object selection and reachability gates.
    exe.check(0x43f615, "8b7c2454 51 8b4f04")
    exe.call(0x43f659, 0x4454a0)
    exe.call(0x43f694, 0x4484d0)
    for check, mask, factory_call, factory in (
        (0x43f6f1, 0x10, 0x43f712, 0x4753e0),
        (0x43f749, 2,    0x43f7cf, 0x474a20),
        (0x43f825, 0x40, 0x43f89a, 0x473e20),
    ):
        exe.check(check, bytes((0x6a, mask)))
        exe.call(factory_call, factory)
    exe.call(0x43f8cb, 0x473690)
    exe.call(0x43f90d, 0x44ad10)
    exe.check(0x43f93a, "33d2 8a570c 51 52 51 8b4f08")
    exe.check(0x43fd43, "8b6c246c 51 8b4d08")
    exe.check(0x440390, "33c0 8a4518 6a01 50 51 8b4d0c")
    exe.check(0x440665, "33d2 8a5518 6a00 52 8b550c")
    for ctor, enqueue in ((0x43f95f, 0x43f98b), (0x4403b2, 0x4403de), (0x440687, 0x4406b3)):
        exe.call(ctor, 0x472dc0)
        exe.call(enqueue, 0x447730)

    # First update sets actor mode, then pushes the inner job with immediate=true.
    exe.call(0x472e01, 0x472c30)
    exe.call(0x472c79, 0x472be0)
    exe.call(0x472c15, 0x472b30)
    exe.check(0x472baf, "8a4c2428 897e10 884e16")
    exe.check(0x472c1a, "c706 9c524e00")
    exe.word32(0x4e529c + 8, 0x472e90)
    exe.word32(0x4e529c + 12, 0x473030)
    exe.check(0x472ead, "8a4714 84c0 c744242001000000 0f852b010000")
    exe.check(0x472ec0, "8a4f16 8b74242c 8b6c2428 33c0 84c9 0f95c0 894638")
    exe.check(0x472ef5, "6a01 51 8bc4")
    exe.check(0x472f01, "8b4f0c 8bc4 8908 8bce")
    exe.call(0x472f0e, 0x444d30)
    exe.call(0x444d62, 0x478f90)
    exe.check(0x444d67, "8a442424 84c0 7429")
    exe.check(0x444d89, "ff5208 84c0 7408")
    exe.check(0x472fc3, "c6471401")
    exe.call(0x473007, 0x472cb0)
    exe.call(0x473078, 0x472cb0)
    exe.check(0x472cda, "33ed")
    exe.check(0x472d75, "896938")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("gfx", type=Path)
    args = parser.parse_args()
    exe = PE(args.game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    gfx = PE(args.gfx, "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f")
    route(exe)
    context(exe)
    dispatch(exe)
    graphics(gfx)
    previous = exe.checks
    verify_receiver(exe)
    exe.done()
    gfx.done()
    print("RIGHT_RELEASE_OK:", exe.checks - previous, "additional EXE receiver checks")

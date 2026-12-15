"""Check static Build 84 queue replacement on ordinary walking/approach; does not execute PE."""
import argparse
from pathlib import Path
from verify_input_b84 import PE
from verify_right_release_b84 import verify_receiver


def verify_retarget(exe):
    # GoToPos / UseObject / both Combine receivers request priority 1.
    for pref, predicate, insert in (
        (0x43fc34, 0x43fb0f, 0x43fc58), (0x43f967, 0x43f659, 0x43f98b),
        (0x4403ba, 0x440359, 0x4403de), (0x44068f, 0x440418, 0x4406b3),
    ):
        exe.check(pref, "6a01")
        exe.call(predicate, 0x4454a0)
        exe.call(insert, 0x447730)
    exe.call(0x43fbdf, 0x4757a0)
    exe.call(0x43fc2c, 0x472dc0)

    # Read-only gate uses signed priority first; protected equal/higher rejects.
    exe.check(0x4454c0, "8b4808 397108 7c0d 8a5904 84db 7406 8b00 3bc2 75eb")
    exe.check(0x4454da, "85f6 740e 8b4008 397008 7c06 32c0")
    exe.check(0x447778, "397908 7c12 80790400 740c 8b00 3bc6 75e8")
    exe.check(0x44779b, "397808 0f8d38020000")
    exe.check(0x4477e0, "8b442444 3bc5 7409 394608 0f8cda000000")
    exe.check(0x447812, "ff520c")
    exe.call(0x447859, 0x478f50)
    exe.check(0x447932, "6a00")
    exe.call(0x447957, 0x444d30)

    # WalkStep, Move and motion wrapper all interruptible at priority 1.
    exe.check(0x47c7b6, "b201 885004 56 c7400802000000")
    exe.call(0x47d06e, 0x47c7b0)
    exe.check(0x47d073, "c706e8594e00")
    exe.word32(0x4e59e8 + 0x0c, 0x47ca40)
    exe.check(0x47ca62, "8a4116 84c0")
    exe.call(0x47cae5, 0x472120)
    exe.check(0x47cb38, "c70000000000")
    exe.check(0x475561, "b001 884604 c7460802000000")
    exe.word32(0x4e53d0 + 0x0c, 0x44a6b0)
    exe.check(0x472b55, "b803000000 c6460401 894608")
    exe.check(0x44a6d6, "c70000000000")
    exe.check(0x473164, "c70000000000")
    exe.call(0x473078, 0x472cb0)
    exe.check(0x472d75, "896938")
    # Optional wrapper type branch: prove the cue, not its playback.
    exe.check(0x47307d, "8a4615 84c0 0f84d3000000")
    exe.check(0x4730e1, "a1f4a95100")
    exe.check(0x4b1450, "68547c4e00 68f4a95100")
    exe.call(0x4b145a, 0x413f70)
    exe.check(0x4e7c54,"sfx/illegal.wav\0".encode("utf-16le"))
    exe.check(0x43fc07,"33c0 8a4614 55")
    exe.check(0x440395,"6a01")
    exe.check(0x44066a,"6a00")


    # Use and authored object Combine call the retained Approach variant.
    for push, call in ((0x43f8f4, 0x43f90d), (0x440558, 0x440571)):
        exe.check(push, "6a01")
        exe.call(call, 0x44ad10)
    exe.call(0x44ad4c, 0x44abe0)
    exe.check(0x44ac18, "8b442424 8a08")
    exe.call(0x44ac3f, 0x44a710)
    exe.check(0x44a735, "8a442428 884604 c7460802000000")
    exe.check(0x44ac44, "c706e8194e00")
    exe.word32(0x4e19e8 + 0x0c, 0x44a6b0)


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("game", type=Path)
    p = PE(ap.parse_args().game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    verify_receiver(p)
    before = p.checks
    verify_retarget(p)
    p.done()
    print("WALK_RETARGET_STATIC_OK:", p.checks - before, "additional EXE checks")

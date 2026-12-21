"""Static checks for stock Build 84 room-ingredient refusal. No executable loading."""
import argparse
from pathlib import Path
from verify_input_b84 import PE
from verify_right_release_b84 import verify_receiver


def verify_wrong_floor(p):
    # Floor release: held operand + room + placement coordinates + button.
    p.call(0x407afd, 0x409760)
    p.check(0x407b2d, "8d4f08")
    p.call(0x407b34, 0x45f670)
    p.check(0x407b5b, "894704 8b4e10 8a44243c 894f10 8b5614 895714 884718")
    p.check(0x407bd4, "ff5008")
    # World receiver resolves the room, requires the inventory kind (0)
    # and passes a destination slot for the wrong-recipe key.
    p.call(0x43fd61, 0x448d70)
    p.check(0x43fe51, "85c9 0f84c8000000 85f6 0f8552020000")
    p.call(0x43fed1, 0x43e7e0)
    p.call(0x43fedd, 0x4366e0)
    p.call(0x43676d, 0x448950)
    p.check(0x43677d, "0f841f010000")  # no recipe: unrelated branch
    p.call(0x436783, 0x449d00)
    p.check(0x436788, "84c0 7456")
    p.call(0x436795, 0x42d7b0)
    p.call(0x4367a4, 0x41e460)
    p.check(0x4367c5, "891e")  # wrong: no ordinary job
    p.call(0x4367ed, 0x44b540)
    p.call(0x436828, 0x44b9f0)
    p.check(0x440290, "8b442414 85c0 0f94c3")
    p.check(0x440341, "0f84b7000000")
    p.check(0x440406, "6a01")
    p.call(0x440418, 0x4454a0)
    p.check(0x44041f, "0f84b2020000")
    p.call(0x440442, 0x4484d0)
    p.check(0x440449, "0f8488020000")
    # Null key: plain decline. Non-null: declinetext/key/wrong, flags=0.
    p.check(0x440457, "8b442420 6a01 6a00 51 85c0 8bc4 747e")
    p.check(0x440466, "8b1530925100")
    p.check(0x440473, "8b4c2430")
    p.check(0x44047f, "8b15d0925100")
    p.call(0x4404ba, 0x478120)
    p.check(0x4404e4, "8b0dac915100")
    p.call(0x478158, 0x477ed0)
    p.call(0x477f1a, 0x477d50)
    p.check(0x477d78, "884604 c7460802000000")
    p.call(0x4781a8, 0x477e00)
    p.call(0x4781c9, 0x4769b0)
    p.check(0x4a49f0, "68748a4e00 68ac915100")
    p.check(0x4a4a10, "685c8a4e00 68d0925100")
    p.check(0x4a5c30, "6880804e00 6830925100")
    p.wide(0x4e8a74, "decline")
    p.wide(0x4e8a5c, "declinetext")
    p.wide(0x4e8080, "wrong")
    # No object + room: Sequence(WalkToRoom, Use), not Approach.
    p.check(0x440556, "7442")
    p.check(0x44059a, "8b442440 85c0 0f8482000000")
    p.call(0x4405ad, 0x476770)
    p.call(0x4405cb, 0x4764b0)
    p.call(0x4405e6, 0x4766e0)
    p.call(0x440606, 0x4766e0)
    p.word32(0x4e5430+8, 0x476530)
    p.check(0x4765d4, "6a00")
    p.call(0x4765f0, 0x444d30)
    p.word32(0x4e5400+8, 0x4762e0)
    p.check(0x476305, "bb01000000")
    p.check(0x476340, "53")
    p.call(0x476363, 0x475850)
    p.call(0x47637e, 0x444d30)
    p.call(0x477968, 0x476bb0)
    p.call(0x477ada, 0x476da0)


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("game", type=Path)
    p = PE(ap.parse_args().game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    verify_receiver(p)
    before = p.checks
    verify_wrong_floor(p)
    p.done()
    print("WRONG_FLOOR_STATIC_OK:", p.checks - before, "additional EXE checks")

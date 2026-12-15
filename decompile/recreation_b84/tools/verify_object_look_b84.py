"""Verify stock Build 84 ordinary-object approach and LookAt use; static PE only."""
import argparse
from pathlib import Path
from verify_input_b84 import PE
from verify_right_release_b84 import verify_receiver


def verify_look(p):
    p.check(0x4078fe,"6880000000")
    p.check(0x40791c,"0f84cb000000")
    p.call(0x407922,0x409760)
    p.call(0x4079ed,0x4097a0)
    p.call(0x43f8cb,0x473690)
    p.call(0x43f90d,0x44ad10)
    p.call(0x4736c2,0x473240)
    p.check(0x47328e,"c706cc524e00")
    p.word32(0x4e52cc+8,0x4732d0)
    p.call(0x44a859,0x445aa0)
    p.call(0x44aa22,0x4757a0)
    p.call(0x44aa3b,0x444d30)
    p.call(0x473330,0x448bf0)
    p.check(0x473359,"6a20")
    p.call(0x47335b,0x43c2b0)
    p.check(0x473362,"0f8504010000")
    p.check(0x47349b,"8b0d5c965100")
    p.check(0x4734b1,"8b0dd8955100")
    p.check(0x4734c5,"6a01 55")
    p.check(0x4734cd,"8b0d3caa5100")
    p.check(0x4734db,"8b560c 51")
    p.call(0x473500,0x418130)
    p.call(0x47351a,0x478120)
    p.check(0x473538,"55")
    p.call(0x473555,0x444d30)
    p.call(0x478158,0x477ed0)
    p.call(0x477f1a,0x477d50)
    p.check(0x477d78,"884604 c7460802000000")
    p.call(0x4781a8,0x477e00)
    p.check(0x4a7770,"688c194e00 68d8955100")
    p.check(0x4a7790,"689c194e00 685c965100")
    p.check(0x4b19d0,"68448a4e00 683caa5100")
    for address,literal in ((0x4e198c,"lookat"),(0x4e199c,"lookat_inv"),(0x4e8a44,"description")):
        p.check(address,(literal+"\0").encode("utf-16le"))
    p.call(0x477968,0x476bb0)
    p.call(0x477ada,0x476da0)
    p.call(0x476fa5,0x476da0)


if __name__=="__main__":
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("game",type=Path)
    p=PE(ap.parse_args().game,"21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    verify_receiver(p)
    before=p.checks
    verify_look(p)
    p.done()
    print("AUTHORED_LOOK_STATIC_OK:",p.checks-before,"additional EXE checks")

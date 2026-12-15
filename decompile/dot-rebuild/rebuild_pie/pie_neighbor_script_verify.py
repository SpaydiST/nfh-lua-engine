#!/usr/bin/env python3
"""Read-only Build 84 Pie switch and hidden operand checks; original image is never run."""
import argparse
from pathlib import Path
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "rebuild_start"))
from verify_peep_startup import SHA256, verify_image

# Addresses of the little-endian 32-bit jump targets at 0x462b6c. These
# deliberately check that 0 and 1 alias a branch and that 13 is not a loop.
JUMPS = (0x461993, 0x461993, 0x461A04, 0x461AC4, 0x461B61, 0x461E5F, 0x461EEE,
         0x4621F9, 0x462254, 0x46254F, 0x4625AA, 0x4628A2, 0x4628FD, 0x4619EE)
TABLE = {0x462B6C + 4*i: va for i, va in enumerate(JUMPS)}

# ctor sites each push a literal, then the global retaining that string.
# Never interpret a zero-initialized/BSS global as a literal in the on-disk PE.
GLOBALS = [
    (0x4E3AF4, 0x51A130, "kit/applepie"),
    (0x4E3B10, 0x51A168, "kit/microwave"),
    (0x4E3B2C, 0x51A16C, "kit/microwavedirty"),
    (0x4E3B54, 0x51A17C, "kit/whippedcream"),
    (0x4E3B78, 0x51A110, "kit/foamcream"),
    (0x4E1CAC, 0x51A160, "toi/basin"),
    (0x4E3B94, 0x51A124, "toi/aftershave"),
    (0x4E3BB4, 0x51A170, "toi/aftershave_glue"),
    (0x4E3BDC, 0x51A138, "toi/grease"),
    (0x4E3BF4, 0x51A180, "toi/grease_exchanged"),
    (0x4E3C20, 0x51A140, "put_apple_pie"),
    (0x4E3C3C, 0x51A104, "cook"),
    (0x4E3C48, 0x51A12C, "take_apple_pie"),
    (0x4E3C68, 0x51A158, "put_cream"),
    (0x4E3A58, 0x51A13C, "eat"),
    (0x4E3C7C, 0x51A100, "eat_foam"),
    (0x4E3C90, 0x51A134, "shave"),
    (0x4E3C9C, 0x51A108, "shave_glue"),
    (0x4E3CB4, 0x51A184, "grease_hair"),
    (0x4E3CCC, 0x51A11C, "grow_hair"),
    (0x4E3CE0, 0x51A188, "applepie"),
    (0x4E3CF4, 0x51A154, "microwave"),
    (0x4E3D08, 0x51A14C, "whippedcream"),
    (0x4E20F4, 0x51A144, "basin"),
]
LITERALS = {addr: name for addr, _, name in GLOBALS}
CTORS = {}
for i, (literal, address, _) in enumerate(GLOBALS):
    site = 0x4ACE10 + 0x20*i
    CTORS[site] = f"push {literal:#x}"
    CTORS[site+5] = f"push {address:#x}"

CHECKS = [
    ("Pie global literal assignment pairs", 0x4ACE10, 0x4AD100, CTORS),
    ("Pie init and restore before common dispatch", 0x4617A0, 0x461840, {
        0x4617A2: "xor ecx,ecx", 0x4617B4: "mov dword ptr [eax+0xc],ecx",
        0x4617B7: "mov dword ptr [eax+0x10],ecx", 0x4617BA: "mov byte ptr [eax+0x14],cl",
        0x4617BD: "mov byte ptr [eax+0x15],cl", 0x4617E6: "mov eax,dword ptr [ecx+0x10]",
        0x4617ED: "mov dword ptr [ecx+0xc],eax", 0x461828: "call 0x47e120",
    }),
    ("Pie script targets, modes, selectors, callbacks and resume", 0x461940, 0x462B6C, {
        0x461961: "xor ebp,ebp", 0x461977: "cmp eax,0xd",
        0x46198C: "jmp dword ptr [eax*4+0x462b6c]",
        0x4619B2: "mov edx,dword ptr ds:0x51a130", 0x4619B8: "push 0x1",
        0x4619DE: "call 0x479da0", 0x4619E7: "push 0x2",
        0x4619F5: "mov dword ptr [eax+0x80],0x1",
        0x461A46: "mov ecx,dword ptr ds:0x51a130", 0x461A5C: "call 0x477f60",
        0x461AEA: "mov ecx,0x6", 0x461AF4: "mov dword ptr [edx+0x38],ecx",
        0x461AFD: "push 0x1", 0x461B07: "mov ecx,dword ptr ds:0x51a168",
        0x461B1D: "call 0x44ac80", 0x461BC5: "call 0x47a130",
        0x461BDD: "push 0x47b350", 0x461C14: "push 0x0", 0x461C16: "push 0x0",
        0x461C2F: "call 0x47c290", 0x461C63: "push 0x1", 0x461CA5: "call 0x47ae70",
        0x461CAD: "push 0x51a188", 0x461CB6: "call 0x4618b0",
        0x461D2B: "mov ecx,dword ptr ds:0x51a140", 0x461D83: "mov ecx,dword ptr ds:0x51a104",
        0x461DE1: "mov ecx,dword ptr ds:0x51a12c",
        0x461E89: "mov edx,dword ptr ds:0x51a17c", 0x461E8F: "push 0x1",
        0x461EAA: "call 0x44ac80", 0x461F26: "mov dword ptr [ebp+0x38],0x0",
        0x461F5F: "call 0x47a0b0", 0x461F6C: "mov ecx,dword ptr ds:0x51a158",
        0x46203D: "mov ecx,dword ptr ds:0x51a100", 0x462097: "push 0x0", 0x462099: "push 0x2",
        0x4620AF: "call 0x47c290", 0x4620E1: "push 0x51a17c", 0x4620E6: "push 0x51a110",
        0x4620F2: "call 0x451de0", 0x46215B: "mov ecx,dword ptr ds:0x51a13c",
        0x462218: "mov edx,dword ptr ds:0x51a124", 0x46221E: "push 0x1",
        0x4622E7: "mov byte ptr [edi+0x14],al", 0x4622F9: "call 0x451e80",
        0x462391: "call 0x477f60", 0x46243B: "mov byte ptr [edi+0x15],al",
        0x46244A: "call 0x451e80", 0x4624DB: "call 0x477f60",
        0x46256E: "mov edx,dword ptr ds:0x51a160", 0x462574: "push 0x1",
        0x46267A: "push ebp", 0x46267B: "push 0x2", 0x462691: "call 0x47c290",
        0x4626C2: "mov byte ptr [edi+0x14],0x0", 0x4627C1: "push ebp",
        0x4627C2: "push 0x2", 0x4627DB: "call 0x47c290", 0x46280F: "mov byte ptr [edi+0x15],0x0",
        0x4628C1: "mov edx,dword ptr ds:0x51a124", 0x4628C7: "push 0x1",
        0x46295B: "call 0x477f60", 0x4629A4: "call 0x451f10",
        0x462A3F: "call 0x477f60", 0x462A84: "call 0x451f10",
        0x462B1B: "push 0x1", 0x462B1F: "call 0x4706a0",
    }),
    ("Pie dirty microwave optional approach", 0x47AE70, 0x47AF0B, {
        0x47AEBB: "call 0x47aa90", 0x47AEC9: "jne 0x47af0b",
        0x47AECB: "push 0x0", 0x47AEDB: "call 0x44ac80",
    }),
    ("State and resume are distinct fields", 0x4706A0, 0x4706B1, {
        0x4706A8: "mov dword ptr [ecx+0x10],eax", 0x4706AB: "mov dword ptr [ecx+0xc],edx",
    }),
]

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game_exe", type=Path)
    parser.add_argument("--objdump", default="objdump")
    args = parser.parse_args()
    try:
        verify_image(args.game_exe, SHA256, TABLE, LITERALS, CHECKS, args.objdump, "Pie neighbor")
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))

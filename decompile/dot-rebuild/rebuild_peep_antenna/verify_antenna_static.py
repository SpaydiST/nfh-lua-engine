#!/usr/bin/env python3
"""Read-only Build 84 Peep antenna evidence; no original game is launched."""
import argparse
from pathlib import Path
import subprocess
import sys
import struct

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "rebuild_start"))
from verify_peep_startup import SHA256, verify_image

TABLE = {
    0x4E516C: 0x470860, # Peep run slot
    0x4E3788: 0x479660, # set Actor+38
    0x4E1BD8: 0x4792C0, # SwitchObjects callback
    0x4712B4: 0x470FFD, # case 6
    0x4712B8: 0x471080, # case 7
    0x4712BC: 0x471260, # case 8
}
TEXT = {
    0x4E5068: "lir/tv", 0x4E5078: "lir/twistedantenna",
    0x4E4F30: "shout", 0x4E584C: "discover3",
    0x4E595C: "shout0", 0x4E596C: "shout2_extra",
    0x4E5A48: "mr0", 0x4E5A78: "mr1", 0x4E5AD8: "mr3",
}
CHECKS = [
    ("case 6 discovers, case 7 sets movement mode and approaches, case 8 schedules reaction", 0x470860, 0x47129A, {
        0x471014: "mov ecx,dword ptr ds:0x51a634", 0x47102B: "call 0x47a130",
        0x471035: "je 0x471288", 0x471069: "call 0x479ba0",
        0x471098: "call 0x437f70", 0x4710DB: "mov dword ptr [esp+0x1c],0x2",
        0x4710E3: "call 0x45f6b0", 0x47115A: "mov ecx,dword ptr ds:0x51a960",
        0x471171: "call 0x44ac80", 0x4711B4: "call 0x45f6b0",
        0x471249: "call 0x444d30", 0x471280: "call 0x47dc70",
    }),
    ("movement mode callback does not change camera", 0x479660, 0x47966D, {
        0x479660: "mov eax,dword ptr [ecx+0x4]",
        0x479667: "mov dword ptr [ecx+0x38],eax",
    }),
    ("case 8 prelude, reaction selector and flags zero, repair target/layer", 0x47DC70, 0x47DDBA, {
        0x47DCA2: "push 0x47b350", 0x47DCDF: "push 0x0", 0x47DCE1: "push 0x0",
        0x47DCF7: "call 0x47c290", 0x47DD31: "push 0x1",
        0x47DD34: "mov ecx,dword ptr ds:0x51b9d0", 0x47DD3E: "mov edx,dword ptr ds:0x51b9a8",
        0x47DD70: "call 0x47ae70", 0x47DD92: "call 0x444d30",
    }),
    ("conditional repair approach, repair/clean use, replacement callback", 0x47AE70, 0x47B150, {
        0x47AEBB: "call 0x47aa90", 0x47AEDB: "call 0x44ac80", 0x47AFDA: "call 0x477f60",
        0x47B05F: "call 0x477f60", 0x47B0A2: "call 0x47add0", 0x47B0E0: "call 0x47c640",
    }),
    ("native scoring, max timer, shout selection and dirty callback", 0x47BD00, 0x47C0B9, {
        0x47BDC8: "call 0x4439d0", 0x47BDFC: "call 0x438070", 0x47BE1B: "call 0x438b90",
        0x47BE39: "call 0x438550", 0x47BE4F: "call 0x438690",
        0x47BE81: "test byte ptr [edi+0x14],0x2", 0x47BE9C: "push 0x51b584",
        0x47BECA: "lea eax,[edx*4+0x51b5a0]", 0x47BFD3: "test byte ptr [edi+0x14],0x1",
        0x47BFDD: "push 0x47bc90",
    }),
    ("combo baseline and 60-tick pause", 0x438B90, 0x438BC4, {
        0x438B90: "mov eax,dword ptr [ecx+0x84]", 0x438B9A: "mov dword ptr [ecx+0x74],eax",
        0x438BA4: "jb 0x438baa", 0x438BB2: "mov dword ptr [ecx+0x78],0x3c",
        0x438BB9: "mov byte ptr [ecx+0x7c],al",
    }),
    ("replacement removes product, uses base record position and requested layer", 0x4792C0, 0x479412, {
        0x479387: "call 0x438c80", 0x4793BC: "call 0x43ab40",
    }),
    ("place the existing record in old room", 0x43AB40, 0x43AF30, {
        0x43AB7F: "call 0x448bf0", 0x43AC78: "mov byte ptr [ebp+0x14],0x1",
        0x43AC9C: "call 0x444690", 0x43ACB5: "mov dword ptr [ebp+0x10],ecx",
        0x43AE8F: "call 0x4450a0",
    }),
]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game_exe", type=Path)
    parser.add_argument("--objdump", default="objdump")
    args = parser.parse_args()
    verify_image(args.game_exe, SHA256, TABLE, TEXT, CHECKS, args.objdump, "Peep antenna Build 84")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError, struct.error) as error:
        sys.exit(str(error))

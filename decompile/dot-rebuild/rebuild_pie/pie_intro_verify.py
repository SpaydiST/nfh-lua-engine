#!/usr/bin/env python3
"""Verify the additional Build 84 destination branch without launching any game code."""
import argparse
from pathlib import Path
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "rebuild_start"))
from verify_peep_startup import SHA256, verify_image

DISPATCH = [
    ("Woody default literal anc; kit only for tutorial_1", 0x43A0F3, 0x43A20C, {
        0x43A0F3: "push 0x4e0c90", 0x43A0F9: "mov ecx,dword ptr [esi+0x68]",
        0x43A10A: "call 0x413840", 0x43A112: "test al,al", 0x43A114: "je 0x43a1b3",
        0x43A11E: "push 0x4e0c88", 0x43A1B1: "jmp 0x43a1e5",
        0x43A1B7: "push 0x4e0c80", 0x43A207: "call 0x4718b0",
    }),
]

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game_exe", type=Path)
    parser.add_argument("--objdump", default="objdump")
    args = parser.parse_args()
    try:
        verify_image(args.game_exe, SHA256, {},
                     {0x4E0C80: "anc", 0x4E0C88: "kit", 0x4E0C90: "tutorial_1"},
                     DISPATCH, args.objdump, "Build 84 intro dispatch")
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))

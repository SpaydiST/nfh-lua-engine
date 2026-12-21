#!/usr/bin/env python3
"""Read-only successful Woody startup proofs for the hash-pinned Build 84 PE32 pair."""
import argparse
import subprocess
import sys
from pathlib import Path

from verify_peep_startup import (
    CHECKS, LOADER_CHECKS, LOADER_SHA256, LOADER_TABLE, LOADER_TEXT, SHA256, verify_image,
)


SUCCESS = [
    ("Room-only route uses the resolved target and current actor position", 0x475a40, 0x475c78, {
        0x475ad4: "call 0x444b00", 0x475af0: "call 0x444690", 0x475afd: "call 0x448060",
        0x475b8e: "call 0x448d70", 0x475bb8: "call 0x475a40",
    }),
    ("Move advances to named approach then schedules directed pair", 0x475e78, 0x47611b, {
        0x475f50: "call 0x44bc30", 0x475fd4: "call 0x445aa0", 0x475ff7: "call 0x44a630",
        0x476057: "call 0x474a20", 0x476070: "call 0x444d30", 0x476092: "call 0x475480",
        0x4760a5: "call 0x47d030", 0x4760cc: "call 0x444d30",
    }),
    ("SFX 5 levelstart is gated by live World byte", 0x438550, 0x438658, {
        0x4385be: "mov edi,0x5189e4", 0x4385cf: "mov cl,byte ptr [ebx+0x8b]",
        0x4385d7: "je 0x438658", 0x438646: "call dword ptr [edx+0x8]",
    }),
    ("World initializes SFX enable", 0x43b9b0, 0x43ba10, {
        0x43b9d5: "mov byte ptr [esi+0x8b],0x1",
    }),
    ("Event packet suppression only for tutorial_3; actor payload byte zero", 0x471700, 0x471881, {
        0x47175a: "push 0x5", 0x47175e: "call 0x438550", 0x471765: "push 0x4e0af8",
        0x471792: "sete bl", 0x4717a5: "je 0x471881", 0x4717bc: "mov dword ptr [eax],0x4e7990",
        0x47183d: "mov byte ptr [edi+0x8],0x0", 0x471861: "call dword ptr [edx+0x8]",
    }),
    ("Tag dispatch forwards the actor packet to receiver slot +b0", 0x405f60, 0x405fd0, {
        0x405f8d: "call dword ptr [eax+0xb0]",
    }),
    ("A paired Use picks max remaining and queues wait non-immediately", 0x4772f0, 0x477b40, {
        0x477797: "sub eax,edx", 0x4777a3: "jl 0x4777a9", 0x4779d1: "call 0x47e520",
        0x477a46: "push edi", 0x477a62: "call 0x444d30",
    }),
    ("TimedWait completes only when the old count is zero", 0x47e500, 0x47e520, {
        0x47e503: "test eax,eax", 0x47e505: "lea edx,[eax-0x1]", 0x47e50b: "jne 0x47e512",
    }),
]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game_exe", type=Path)
    parser.add_argument("loader_dll", type=Path)
    parser.add_argument("--objdump", default="objdump")
    args = parser.parse_args()
    previous = [0, 1, 2, 4, 12, 14, 15, 16, 17, 19, 20]
    verify_image(args.game_exe, SHA256,
                 {0x4e5268: 0x471a40, 0x4e53d8: 0x475c80, 0x4e7998: 0x405f60, 0x438684: 0x4385be},
                 {0x4e0c80: "anc", 0x4e7c34: "fro", 0x4e0af8: "tutorial_3", 0x4e1020: "sfx/levelstart.wav"},
                 [CHECKS[i] for i in previous] + SUCCESS,args.objdump,"Build 84 successful intro EXE")
    verify_image(args.loader_dll, LOADER_SHA256, LOADER_TABLE, LOADER_TEXT, LOADER_CHECKS,
                 args.objdump,"Build 84 Loader.dll auto timing")


if __name__ == "__main__":
    try:
        main()
    except (OSError,ValueError,subprocess.CalledProcessError) as error:
        sys.exit(str(error))

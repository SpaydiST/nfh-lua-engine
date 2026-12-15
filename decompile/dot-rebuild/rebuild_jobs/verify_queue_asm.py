#!/usr/bin/env python3
"""Read-only branch evidence for the supplied Build 84 PE32 image."""
import argparse
import hashlib
from pathlib import Path
import re
import subprocess
import sys

REFERENCE_SHA256 = "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f"

# Subset of source instructions underpinning behavioral tests, not full-function
# opcode parity. The called Windows game is never executed.
CHECKS = [
    ("four-name identity", 0x471B10, 0x471BB9, {
        0x471B2F: "call 0x413780", 0x471B53: "call 0x413780",
        0x471B77: "call 0x413780", 0x471B9B: "call 0x413780",
    }),
    ("room and proximity gate", 0x471BC0, 0x471E99, {
        0x471C09: "call 0x448bf0", 0x471C17: "test ah,0x1",
        0x471C2F: "je 0x471c60", 0x471C31: "call 0x448d70",
        0x471C60: "call 0x448bf0", 0x471C91: "push 0x20",
        0x471C9E: "je 0x471d63", 0x471CA9: "call 0x444b00",
        0x471CEA: "push 0x4", 0x471CF5: "jne 0x471e47",
        0x471D03: "test al,0x1", 0x471D05: "je 0x471d73",
        0x471D11: "cmp ebp,dword ptr [eax]", 0x471D17: "sete bl",
        0x471D73: "test al,0x4", 0x471D75: "je 0x471db1",
        0x471DAA: "mov al,0x1", 0x471DB1: "test al,0x2",
        0x471DDB: "je 0x471e47", 0x471DF1: "call 0x445aa0",
        0x471E01: "call 0x444690", 0x471E08: "mov ebx,dword ptr [ecx]",
        0x471E0A: "mov eax,dword ptr [esi]", 0x471E0C: "sub eax,ebx",
        0x471E0E: "cdq", 0x471E0F: "xor eax,edx",
        0x471E11: "sub eax,edx", 0x471E13: "cmp eax,0xf",
        0x471E1A: "setl bl", 0x471E82: "xor al,al",
    }),
    ("first match removal", 0x472120, 0x4721E8, {
        0x472175: "call 0x413780", 0x472182: "jne 0x47219e",
        0x472188: "jne 0x472160", 0x4721A7: "mov dword ptr [edx],eax",
    }),
    ("watch scan and delivery", 0x472390, 0x4726C0, {
        0x4723FA: "je 0x472441", 0x472435: "call 0x471bc0",
        0x472456: "cmp ecx,dword ptr [esi+0x18]", 0x472459: "jl 0x4724c2",
        0x47247B: "or ecx,eax", 0x4724AC: "call 0x471bc0",
        0x4724B5: "jne 0x4724c2", 0x4724CE: "call 0x471ea0",
        0x472509: "test al,0x2", 0x47250D: "test ah,0x2",
        0x472515: "or ecx,0x200", 0x472525: "call 0x472350",
        0x472539: "call 0x471f30", 0x472542: "and dword ptr [esi+0x1c],0xfffffdff",
        0x47254C: "test ah,0x10", 0x472553: "je 0x472589",
        0x4725E5: "call 0x448bf0", 0x4725F5: "je 0x47263f",
        0x472620: "call 0x448180", 0x47262B: "jne 0x47263f",
        0x47262F: "mov esi,dword ptr [esi]",
        0x472674: "mov dword ptr [edi+0x24],eax",
    }),
    ("signed and tie-first sort", 0x4729C0, 0x472A80, {
        0x472A26: "cmp dword ptr [esi+0xc],ecx", 0x472A29: "jge 0x472a31",
        0x472A2B: "mov esi,dword ptr [esi]", 0x472A3D: "call 0x472010",
        0x472A4F: "mov dword ptr [esi+0x4],edi",
    }),
    ("sequence pop and return", 0x476530, 0x476620, {
        0x47655A: "jne 0x476572", 0x47655C: "mov al,0x1",
        0x4765D1: "mov dword ptr [ebp+0x14],eax", 0x4765F0: "call 0x444d30",
        0x47660B: "xor al,al",
    }),
]


def disassemble(exe, start, stop, objdump):
    result = subprocess.run(
        [objdump, "-d", "-Mintel", "--no-show-raw-insn", "-j", ".text",
         f"--start-address={start:#x}", f"--stop-address={stop:#x}", str(exe.resolve())],
        check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
    )
    if "file format pei-i386" not in result.stdout:
        raise ValueError("objdump did not return PE32 i386 data")
    instructions = {}
    for line in result.stdout.splitlines():
        match = re.fullmatch(r"\s*([0-9a-fA-F]+):\s+([^\n]+)", line)
        if match:
            addr, instruction = match.groups()
            instructions[int(addr, 16)] = " ".join(instruction.lower().split())
    return instructions


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game_exe", type=Path)
    parser.add_argument("--objdump", default="objdump", help="GNU objdump command (default: objdump)")
    args = parser.parse_args()
    digest = hashlib.sha256(args.game_exe.read_bytes()).hexdigest()
    if digest != REFERENCE_SHA256:
        raise ValueError(f"unrecognized Build 84 SHA-256: {digest}")
    count = 0
    for name, start, stop, checks in CHECKS:
        actual = disassemble(args.game_exe, start, stop, args.objdump)
        for address, expected in checks.items():
            found = actual.get(address)
            if found != expected:
                raise ValueError(f"{name}, {address:#x}: expected {expected!r}, got {found!r}")
            count += 1
        print(f"{name}: {len(checks)} instructions verified")
    print(f"Verified Build 84: {count} static checks; executable not launched.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))

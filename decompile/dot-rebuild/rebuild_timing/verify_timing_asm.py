#!/usr/bin/env python3
"""Read only: compare timing entry/branch evidence with the supplied Build 84 PE32."""
import argparse
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import sys

SHA256 = "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f"
TABLE = {
    0x4E5BBC: 0x47E500,  # base TimedWaitJob virtual run slot
    0x4E5BD4: 0x47E500,  # allocated TimedWaitJob virtual run slot
    0x4E5BD8: 0x44A6B0,  # allocated TimedWaitJob null continuation on interruption
    0x4E5C44: 0x47F4B0,  # allocated ProgressBarJob virtual run slot
    0x4E5C48: 0x47F390,  # allocated ProgressBarJob stop/completion hook
}
CHECKS = [
    ("animation name conditional", 0x4377F0, 0x437964, {
        0x437848: "call 0x413780", 0x437869: "je 0x437951", 0x43787A: "call 0x4450a0",
    }),
    ("actor queue immediate and regular updates", 0x444D30, 0x444F80, {
        0x444D62: "call 0x478f90", 0x444D6D: "je 0x444d98",
        0x444D89: "call dword ptr [edx+0x8]", 0x444D93: "call 0x478f50",
        0x444DCE: "mov al,byte ptr [esi+0x78]", 0x444DDB: "jne 0x444f69",
        0x444E1D: "call dword ptr [edx+0x8]", 0x444E22: "je 0x444e80",
        0x444E27: "call 0x478f50", 0x444E34: "call 0x478eb0",
    }),
    ("head insertion", 0x478F90, 0x479030, {
        0x478FD2: "mov edi,dword ptr [eax]", 0x478FE1: "call 0x445100",
        0x478FF3: "mov dword ptr [edi+0x4],esi", 0x478FF9: "mov dword ptr [eax],esi",
    }),
    ("use action phase", 0x4772F0, 0x477B58, {
        0x47764D: "call 0x4377f0", 0x4776E1: "call 0x4377f0",
        0x477724: "call 0x4729c0", 0x477767: "call 0x4729c0",
        0x477797: "sub eax,edx", 0x4777A3: "jl 0x4777a9",
        0x477837: "call 0x472120", 0x47787A: "call 0x472120",
        0x4778E7: "call 0x4728d0", 0x477962: "jne 0x477ada",
        0x477968: "call 0x476bb0", 0x477975: "je 0x477a7a",
        0x477984: "je 0x4779be", 0x47798C: "je 0x4779be",
        0x4779A7: "call 0x47f660", 0x4779D1: "call 0x47e520",
        0x477A62: "call 0x444d30", 0x477ADA: "call 0x476da0",
    }),
    ("old-count timed wait", 0x47E500, 0x47E517, {
        0x47E500: "mov eax,dword ptr [ecx+0xc]", 0x47E503: "test eax,eax",
        0x47E505: "lea edx,[eax-0x1]", 0x47E508: "mov dword ptr [ecx+0xc],edx",
        0x47E50B: "jne 0x47e512", 0x47E50D: "mov al,0x1", 0x47E512: "xor al,al",
    }),
    ("progress interruption hook", 0x47F390, 0x47F4A6, {
        0x47F435: "mov dword ptr [esi+0x10],0x64",
        0x47F45E: "call dword ptr [eax+0x8]", 0x47F477: "mov dword ptr [edi],0x0",
    }),
    ("live progress and terminal result", 0x47F4B0, 0x47F65C, {
        0x47F507: "call 0x448bf0", 0x47F594: "je 0x47f5e1",
        0x47F599: "cmp eax,dword ptr [edi+0xc]",
        0x47F59C: "lea edx,[eax+0x1]", 0x47F59F: "mov dword ptr [edi+0x10],edx",
        0x47F5A2: "jge 0x47f5e1", 0x47F5BC: "call 0x445aa0",
        0x47F5C3: "mov dword ptr [esi+0x8],ecx", 0x47F5C9: "mov dword ptr [esi+0xc],edx",
        0x47F5D6: "imul eax,eax,0x64", 0x47F5DA: "idiv ecx",
        0x47F5E1: "mov byte ptr [esp+0x13],0x1",
        0x47F5E6: "mov dword ptr [esi+0x10],0x64",
        0x47F647: "mov al,byte ptr [esp+0x13]",
    }),
]


def map_rva(data, va):
    pe, = struct.unpack_from("<I", data, 0x3C)
    if data[pe:pe + 4] != b"PE\0\0":
        raise ValueError("not a PE file")
    machine, count = struct.unpack_from("<HH", data, pe + 4)
    optional_size, = struct.unpack_from("<H", data, pe + 20)
    optional = pe + 24
    magic, = struct.unpack_from("<H", data, optional)
    base, = struct.unpack_from("<I", data, optional + 28)
    if (machine, magic) != (0x14C, 0x10B):
        raise ValueError("not an i386 PE32 file")
    rva = va - base
    for i in range(count):
        section = optional + optional_size + i * 40
        virtual, raw_size, raw_position = struct.unpack_from("<III", data, section + 12)
        if virtual <= rva <= virtual + raw_size - 4:
            return raw_position + rva - virtual
    raise ValueError(f"{va:#x} unmapped")


def disassemble(exe, start, stop, objdump):
    result = subprocess.run(
        [objdump, "-d", "-Mintel", "--no-show-raw-insn", "-j", ".text",
         f"--start-address={start:#x}", f"--stop-address={stop:#x}", str(exe.resolve())],
        check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
    )
    if "file format pei-i386" not in result.stdout:
        raise ValueError("unexpected objdump format")
    output = {}
    for line in result.stdout.splitlines():
        match = re.fullmatch(r"\s*([0-9a-fA-F]+):\s+([^\n]+)", line)
        if match:
            addr, instruction = match.groups()
            output[int(addr, 16)] = " ".join(instruction.lower().split())
    return output


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game_exe", type=Path)
    parser.add_argument("--objdump", default="objdump")
    args = parser.parse_args()
    data = args.game_exe.read_bytes()
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise ValueError("not the verified Build 84 reference")
    for address, expected in TABLE.items():
        actual, = struct.unpack_from("<I", data, map_rva(data, address))
        if actual != expected:
            raise ValueError(f"virtual slot {address:#x}: {actual:#x} != {expected:#x}")
    instruction_count = 0
    for label, start, stop, checks in CHECKS:
        instructions = disassemble(args.game_exe, start, stop, args.objdump)
        for address, expected in checks.items():
            actual = instructions.get(address)
            if actual != expected:
                raise ValueError(f"{label}, {address:#x}: expected {expected!r}, got {actual!r}")
            instruction_count += 1
        print(f"{label}: {len(checks)} instructions verified")
    print(f"Verified Build 84: {instruction_count} instructions and {len(TABLE)} virtual slots; EXE not launched.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError, struct.error) as error:
        sys.exit(str(error))

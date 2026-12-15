#!/usr/bin/env python3
"""Read only: compare World/pacer branch evidence with the supplied Build 84 PE32."""
import argparse
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import sys

SHA256 = "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f"
TABLE = {
    0x513CC0: 12, 0x513CC4: 83,
    0x4E0A80: 0x43AF30, 0x4E0CC0: 0x43AF30, 0x4E0CE8: 0x4397D0,
}
CHECKS = [
    ("gameplay pacing configuration", 0x408210, 0x40828B, {
        0x40823E: "cmp ecx,0x1", 0x408262: "cmp ecx,0x60",
        0x408274: "mov eax,0x3e8", 0x40827A: "idiv ecx",
        0x408280: "mov dword ptr ds:0x513cc0,ecx", 0x408286: "mov ds:0x513cc4,eax",
    }),
    ("unsigned strict deadline and single world call", 0x408C50, 0x40910D, {
        0x408C6E: "call 0x4170b0", 0x408DEA: "call 0x406950",
        0x408E68: "mov edx,dword ptr [edi+0x48]", 0x408E6B: "mov ecx,dword ptr ds:0x513cc4",
        0x408E71: "lea eax,[edx+ecx*1]", 0x408E76: "jae 0x408f1f",
        0x408E7C: "mov dword ptr [edi+0x48],eax",
        0x408E7F: "add eax,ecx", 0x408E83: "jae 0x408e88",
        0x408E85: "mov dword ptr [edi+0x48],ebp",
        0x408EB7: "call dword ptr [edx+0x8]",
    }),
    ("readiness initialization and activation", 0x43B9B0, 0x43BB90, {
        0x43B9CB: "xor ebx,ebx", 0x43BAD5: "mov dword ptr [esi+0x58],ebx",
        0x43BADB: "mov dword ptr [esi+0x54],ebx", 0x43BB4B: "mov byte ptr [esi+0x88],bl",
    }),
    ("ready getter", 0x4397D0, 0x4397D7, {
        0x4397D0: "mov al,byte ptr [ecx+0x88]",
    }),
    ("ready callback sets once", 0x4417A0, 0x44188E, {
        0x4417C9: "call dword ptr [eax+0x30]", 0x4417CE: "jne 0x441879",
        0x4417D9: "mov byte ptr [eax+0x88],0x1",
    }),
    ("world tick, replay EOF and phase order", 0x43AF30, 0x43B430, {
        0x43AF54: "cmp dword ptr [esi+0x38],ebp", 0x43AF7A: "call 0x44cde0",
        0x43AFB6: "jne 0x43b06f", 0x43B046: "call dword ptr [edx+0x8]",
        0x43B06A: "jmp 0x43b411", 0x43B0F8: "call 0x43c650",
        0x43B238: "cmp dword ptr [esi+0x54],ebp", 0x43B245: "call dword ptr [eax+0x28]",
        0x43B259: "call 0x438690", 0x43B2D6: "inc ecx",
        0x43B2D9: "mov dword ptr [esi+0x54],ecx", 0x43B2DC: "je 0x43b399",
        0x43B2EE: "call 0x472390", 0x43B2F5: "call 0x439cd0",
        0x43B2FC: "call 0x438a80", 0x43B39B: "call 0x438280",
        0x43B3B2: "call dword ptr [edx+0x18]", 0x43B3BA: "call dword ptr [eax+0x1c]",
    }),
    ("actor snapshot and terminal mode", 0x439CD0, 0x439E80, {
        0x439D35: "call 0x436fc0", 0x439D57: "jne 0x439d25",
        0x439D72: "call 0x436bb0", 0x439D91: "call 0x444db0",
        0x439DDC: "je 0x439df8", 0x439DE1: "je 0x439df8",
        0x439DED: "mov dword ptr [ebp+0x80],ebx", 0x439DF3: "call 0x437de0",
    }),
    ("timer precedence and report period", 0x438A80, 0x438B8D, {
        0x438ABA: "call 0x437f70",
        0x438AD5: "mov dword ptr [esi+0x78],eax",
        0x438ADF: "mov dword ptr [esi+0x70],eax", 0x438AE4: "mov byte ptr [esi+0x7c],al",
        0x438AE9: "call 0x4381c0", 0x438AF3: "je 0x438b7c",
        0x438AFE: "jbe 0x438b05", 0x438B00: "mov dword ptr [esi+0x58],ecx",
        0x438B07: "mov ecx,0xc", 0x438B0C: "div ecx", 0x438B10: "jne 0x438b79",
        0x438B16: "call 0x4373a0", 0x438B79: "inc dword ptr [esi+0x58]",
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
            raise ValueError(f"PE data word {address:#x}: {actual:#x} != {expected:#x}")
    instruction_count = 0
    for label, start, stop, checks in CHECKS:
        instructions = disassemble(args.game_exe, start, stop, args.objdump)
        for address, expected in checks.items():
            actual = instructions.get(address)
            if actual != expected:
                raise ValueError(f"{label}, {address:#x}: expected {expected!r}, got {actual!r}")
            instruction_count += 1
        print(f"{label}: {len(checks)} instructions verified")
    print(f"Verified Build 84: {instruction_count} instructions and {len(TABLE)} PE data words; EXE not launched.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError, struct.error) as error:
        sys.exit(str(error))

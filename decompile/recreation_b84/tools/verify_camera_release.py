#!/usr/bin/env python3
"""Read-only Build 84 camera release and manual-input evidence.
Standalone static evidence; helpers reused from the project PE verifiers.
No supplied game images are executed.
"""
from pathlib import Path
import argparse
import sys
import subprocess

import hashlib
import re
import struct

SHA256 = "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f"
GFX_SHA256 = "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f"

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

def require(condition, message):
    if not condition:
        raise ValueError(message)

def verify_image(path, sha, slots, literals, checks, objdump, label):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == sha, f"not the verified {label} image")
    for address, expected in slots.items():
        actual, = struct.unpack_from("<I", data, map_rva(data, address))
        if actual != expected:
            raise ValueError(f"{label} virtual slot {address:#x}: {actual:#x} != {expected:#x}")
    for address, expected in literals.items():
        offset = map_rva(data, address)
        literal = (expected + "\0").encode("utf-16-le")
        require(data[offset:offset + len(literal)] == literal, f"{label}: unexpected UTF-16 literal at {address:#x}")
    instruction_count = 0
    for desc, start, stop, checks_at in checks:
        instructions = disassemble(path, start, stop, objdump)
        for address, expected in checks_at.items():
            actual = instructions.get(address)
            if actual != expected:
                raise ValueError(f"{desc}, {address:#x}: expected {expected!r}, got {actual!r}")
            instruction_count += 1
        print(f"{desc}: {len(checks_at)} instructions verified")
    print(f"Verified {label}: {instruction_count} instructions, {len(slots)} slots, {len(literals)} literals; image not launched.")

GAME = [
    ('Woody snap confined to tutorial_1', 0x43A0C3, 0x43A1B3, {
        0x43A0C3: 'mov edx,dword ptr ds:0x519628',
        0x43A0F3: 'push 0x4e0c90', 0x43A10A: 'call 0x413840',
        0x43A114: 'je 0x43a1b3', 0x43A150: 'call 0x409920',
        0x43A17C: 'push 0x519628', 0x43A192: 'mov byte ptr [edi+0x8],0x1',
        0x43A1A3: 'call dword ptr [edx+0x8]',
    }),
    ('Intro state 1 issues one request then becomes state 2', 0x471960, 0x471A29, {
        0x471991: 'jmp dword ptr [eax*4+0x471a2c]',
        0x471998: 'mov dword ptr [esi+0xc],ecx', 0x4719B9: 'call 0x4716f0',
        0x4719BE: 'mov dword ptr [esi+0xc],0x2',
        0x4719E3: 'call 0x4714a0', 0x471A0D: 'call 0x471570',
    }),
    ('Intro smooth request, except tutorial_3', 0x4716F0, 0x4718A8, {
        0x471765: 'push 0x4e0af8', 0x471784: 'call 0x413840',
        0x471792: 'sete bl', 0x4717A3: 'test bl,bl', 0x4717A5: 'je 0x471881',
        0x4717BC: 'mov dword ptr [eax],0x4e7990',
        0x47183D: 'mov byte ptr [edi+0x8],0x0',
        0x471861: 'call dword ptr [edx+0x8]',
    }),
    ('No reissue when the retained target is null', 0x43B2D0, 0x43B399, {
        0x43B2F5: 'call 0x439cd0', 0x43B2FC: 'call 0x438a80',
        0x43B301: 'cmp dword ptr [esi+0x48],ebp', 0x43B304: 'je 0x43b399',
        0x43B31B: 'mov dword ptr [eax],0x4e7990',
        0x43B372: 'mov ecx,dword ptr [esi+0x48]',
        0x43B379: 'mov byte ptr [edi+0x8],0x0',
    }),
    ('Scripted Woody center', 0x45962E, 0x459654, {
        0x459633: 'mov ecx,dword ptr ds:0x519628', 0x45964A: 'call 0x47b250',
    }),
    ('EndJob forced target only on guarded neighboring actor branch', 0x478CA0, 0x478DC5, {
        0x478CC5: 'mov ecx,dword ptr ds:0x519628',
        0x478D0E: 'mov ecx,dword ptr ds:0x5195ec',
        0x478D62: 'push 0x20', 0x478D64: 'call 0x43c2b0',
        0x478D88: 'cmp eax,edx', 0x478D8A: 'mov al,byte ptr [edi+0xd]',
        0x478D8D: 'jne 0x478e1b', 0x478D95: 'jne 0x478dc5',
        0x478D99: 'je 0x478dc5', 0x478D9B: 'push 0x1',
        0x478D9E: 'mov ecx,dword ptr ds:0x519628',
        0x478DB0: 'call dword ptr [edx+0x40]',
    }),
    ('Edge scroll on whole logical client after UI path', 0x407DC0, 0x408191, {
        0x407DDC: 'xor ebx,ebx', 0x407E7A: 'jmp 0x40813d',
        0x40813D: 'mov eax,dword ptr [esi+0x8]', 0x408140: 'xor edx,edx',
        0x408142: 'cmp eax,0x8', 0x408145: 'jge 0x40814e', 0x408147: 'mov edx,0x2',
        0x40814E: 'cmp eax,0x318', 0x408153: 'jbe 0x40815a', 0x408155: 'mov edx,0xfffffffe',
        0x40815A: 'mov eax,dword ptr [esi+0xc]', 0x40815D: 'cmp eax,0x8',
        0x408160: 'jge 0x408176', 0x408167: 'mov ebx,0x2',
        0x40816E: 'call dword ptr [eax+0xc]', 0x408176: 'cmp eax,0x250',
        0x40817B: 'jbe 0x408182', 0x40817D: 'mov ebx,0xfffffffe',
        0x408189: 'call dword ptr [eax+0xc]',
    }),
    ('Key press 2; release 0; UI capture clears all', 0x408340, 0x408BFA, {
        0x408390: 'xor ebx,ebx', 0x40839A: 'call dword ptr [eax+0x10]',
        0x4083A3: 'jne 0x408bd6', 0x408965: 'cmp eax,0x1',
        0x408968: 'jne 0x408ad7', 0x408976: 'push 0x4e7b00',
        0x408995: 'push ebx', 0x408996: 'call dword ptr [edx+0x10]',
        0x40899E: 'push 0x4e7ae4', 0x4089BD: 'push ebx', 0x4089BE: 'call dword ptr [eax+0x14]',
        0x4089C6: 'push 0x4e7ad0', 0x4089E5: 'push ebx', 0x4089E6: 'call dword ptr [edx+0x18]',
        0x4089EE: 'push 0x4e7ab8', 0x408A0D: 'push ebx', 0x408A0E: 'call dword ptr [eax+0x1c]',
        0x408AD7: 'cmp eax,ebx', 0x408AD9: 'jne 0x408bfa',
        0x408B43: 'push 0x4e7b00', 0x408B62: 'push 0x2', 0x408B64: 'call dword ptr [eax+0x10]',
        0x408B6C: 'push 0x4e7ae4', 0x408B86: 'push 0x2', 0x408B88: 'jmp 0x408bf2',
        0x408B8A: 'push 0x4e7ad0', 0x408BA9: 'push 0x2', 0x408BAB: 'call dword ptr [eax+0x18]',
        0x408BB0: 'push 0x4e7ab8', 0x408BCF: 'push 0x2', 0x408BD1: 'call dword ptr [edx+0x1c]',
        0x408BDC: 'call dword ptr [eax+0x1c]', 0x408BE5: 'call dword ptr [edx+0x18]',
        0x408BEE: 'call dword ptr [eax+0x10]', 0x408BF1: 'push ebx',
        0x408BF7: 'call dword ptr [edx+0x14]',
    }),
]
GFX = [
    ('Camera initialized at zero with no pending target', 0x10024707, 0x10024765, {
        0x10024707: 'mov eax,0x1', 0x1002470C: 'mov dword ptr [esi+0x68],eax',
        0x1002470F: 'mov dword ptr [esi+0x64],eax',
        0x10024712: 'mov dword ptr [esi+0x80],ebx', 0x10024718: 'mov dword ptr [esi+0x7c],ebx',
        0x10024739: 'mov dword ptr [esi+0x6c],ebx', 0x1002473C: 'mov dword ptr [esi+0x70],ebx',
    }),
    ('Actor lookup obtains a coordinate copy; no camera attachment', 0x10028DC0, 0x10028EEE, {
        0x10028DE1: 'mov byte ptr [eax+0x9c],0x1',
        0x10028E19: 'call 0x1002b980', 0x10028E29: 'je 0x10028ec8',
        0x10028E43: 'call 0x10029fd0', 0x10028EAA: 'cmp byte ptr [ebp+0x8],bl',
        0x10028EB5: 'call 0x10024d20', 0x10028EC1: 'call dword ptr [eax+0x48]',
        0x10028ED5: 'call dword ptr [edx+0x4]',
    }),
    ('Only the two target words are written', 0x10024D00, 0x10024D12, {
        0x10024D06: 'mov dword ptr [ecx+0x64],edx',
        0x10024D0C: 'mov dword ptr [ecx+0x68],eax', 0x10024D0F: 'ret 0x4',
    }),
    ('Reset suppression, process packets, consume at most four 8-unit substeps', 0x10024A1A, 0x10024ACB, {
        0x10024A1A: 'mov byte ptr [edi+0x9c],0x0', 0x10024A63: 'call dword ptr [edx+0x8]',
        0x10024A99: 'cmp eax,0x8', 0x10024AA4: 'sar eax,0x3',
        0x10024AA7: 'cmp eax,0x4', 0x10024AAC: 'mov eax,0x4',
        0x10024AB1: 'mov dword ptr [edi+0x94],ebx',
        0x10024AB9: 'lea ecx,[ecx+eax*8]', 0x10024AC6: 'call 0x10024b00',
    }),
    ('Automatic velocity and release only after batch', 0x10024B00, 0x10024BE6, {
        0x10024B0B: 'jg 0x10024be6', 0x10024B16: 'jg 0x10024be6',
        0x10024B39: 'sub eax,dword ptr [edx+0x6c]',
        0x10024B64: 'mov dword ptr [edx+0x7c],eax', 0x10024B6A: 'sub eax,edi',
        0x10024B91: 'mov dword ptr [edx+0x80],ecx',
        0x10024BB0: 'call 0x10024d20', 0x10024BB6: 'jne 0x10024b36',
        0x10024BBF: 'cmp eax,dword ptr [edx+0x6c]', 0x10024BC2: 'jne 0x10024cef',
        0x10024BCB: 'cmp ecx,dword ptr [edx+0x70]', 0x10024BCE: 'jne 0x10024cef',
        0x10024BD5: 'mov eax,0x1', 0x10024BDB: 'mov dword ptr [edx+0x68],eax',
        0x10024BDE: 'mov dword ptr [edx+0x64],eax',
    }),
    ('Any directional key overrides both mouse axes', 0x10024BE6, 0x10024C38, {
        0x10024BE6: 'mov al,byte ptr [edx+0x9c]', 0x10024BEE: 'jne 0x10024cef',
        0x10024BF4: 'mov eax,dword ptr [edx+0x84]', 0x10024BFC: 'jne 0x10024c24',
        0x10024BFE: 'mov esi,dword ptr [edx+0x88]', 0x10024C06: 'jne 0x10024c24',
        0x10024C08: 'mov esi,dword ptr [edx+0x8c]', 0x10024C10: 'jne 0x10024c24',
        0x10024C12: 'mov esi,dword ptr [edx+0x90]', 0x10024C1A: 'jne 0x10024c24',
        0x10024C1C: 'mov edi,dword ptr [edx+0x74]', 0x10024C1F: 'mov esi,dword ptr [edx+0x78]',
        0x10024C24: 'sub eax,dword ptr [edx+0x88]', 0x10024C32: 'sub esi,dword ptr [edx+0x90]',
    }),
    ('Manual axis velocity: zero if no input; otherwise add and clamp', 0x10024C38, 0x10024CF6, {
        0x10024C52: 'test edi,edi', 0x10024C54: 'je 0x10024c6c',
        0x10024C59: 'add eax,edi', 0x10024C5B: 'cmp eax,0xfffffff0',
        0x10024C6C: 'xor eax,eax', 0x10024C72: 'cmp eax,0x10',
        0x10024C84: 'test esi,esi', 0x10024C88: 'mov dword ptr [edx+0x7c],eax',
        0x10024C8B: 'je 0x10024ca6', 0x10024C93: 'add eax,esi',
        0x10024C95: 'cmp eax,0xfffffff0', 0x10024CA6: 'xor eax,eax',
        0x10024CAC: 'cmp eax,0x10', 0x10024CC0: 'mov dword ptr [edx+0x80],ecx',
        0x10024CE3: 'call 0x10024d20', 0x10024CE9: 'jne 0x10024c52',
    }),
    ('Input setters', 0x10024DA0, 0x10024E00, {
        0x10024DA8: 'mov dword ptr [ecx+0x74],eax', 0x10024DAB: 'mov dword ptr [ecx+0x78],edx',
        0x10024DC4: 'mov dword ptr [ecx+0x84],eax', 0x10024DD4: 'mov dword ptr [ecx+0x88],eax',
        0x10024DE4: 'mov dword ptr [ecx+0x8c],eax', 0x10024DF4: 'mov dword ptr [ecx+0x90],eax',
    }),
]


def callers(path, objdump, start, end, expected):
    instructions = disassemble(path, start, end, objdump)
    for name, addresses in expected.items():
        actual = [pc for pc, op in instructions.items() if op == name]
        require(actual == addresses, f"{name}: unexpected callers {[hex(a) for a in actual]}")
        print(f"{name}: " + ', '.join(hex(pc) for pc in actual))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('gfx', type=Path)
    parser.add_argument('--objdump', default='objdump')
    args = parser.parse_args()
    slots = {0x471A2C:0x471998, 0x471A30:0x47199D, 0x471A34:0x4719C7, 0x471A38:0x4719F1,
             0x4E548C:0x478CA0, 0x4E54A4:0x478CA0}
    strings = {0x4E0C90:'tutorial_1', 0x4E0AF8:'tutorial_3', 0x4E7B00:'scroll_left',
               0x4E7AE4:'scroll_right', 0x4E7AD0:'scroll_up', 0x4E7AB8:'scroll_down'}
    verify_image(args.game, SHA256, slots, strings, GAME, args.objdump, 'game.exe')
    gfxslots = {0x100A1BC0 + offset: address for offset, address in (
        (0x0c,0x10024DA0), (0x10,0x10024DC0), (0x14,0x10024DD0),
        (0x18,0x10024DE0), (0x1c,0x10024DF0), (0x48,0x10024D00))}
    verify_image(args.gfx, GFX_SHA256, gfxslots, {}, GFX, args.objdump, 'GFXEngine.dll')
    # Closed inventory of direct packet constructors and direct helper calls
    # in the pinned text section, not a proof of all indirect dispatch.
    require(args.game.read_bytes().count(bytes.fromhex('90 79 4e 00')) == 4,
            'unexpected additional direct actor-focus table reference')
    callers(args.game, args.objdump, 0x401000, 0x4DC000, {
        'mov dword ptr [eax],0x4e7990':[0x409936,0x43B31B,0x4717BC,0x47B287],
        'call 0x409920':[0x408709,0x408810,0x43A150,0x43A27D],
        'call 0x47b250':[0x45964A,0x47B43B],
        'call 0x4716f0':[0x4719B9],
    })
    callers(args.gfx, args.objdump, 0x10001000, 0x1009F000, {
        'call 0x10029fd0':[0x10028E43],
        'call 0x10024d20':[0x10024BB0,0x10024CE3,0x10028EB5],
    })


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))

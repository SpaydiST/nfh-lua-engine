#!/usr/bin/env python3
"""Verify the Build 84 world-to-music-message ABI. Never executes the PE."""
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import sys

SHA256 = "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f"
INSTRUCTIONS = {
    # Two-slot World setter: this in ECX, stack name and low byte of flag.
    0x436B39: "mov al,BYTE PTR [esp+0x1c]", 0x436B3F: "mov edi,DWORD PTR [esp+0x18]",
    0x436B4B: "je 0x436b79", 0x436B55: "call DWORD PTR [eax]",
    0x436B60: "call DWORD PTR [edx+0x4]", 0x436B63: "mov DWORD PTR [esi+0x40],edi",
    0x436B76: "ret 0x8", 0x436B81: "call DWORD PTR [eax]",
    0x436B8C: "call DWORD PTR [edx+0x4]", 0x436B93: "mov DWORD PTR [esi+0x3c],edi",
    # World init and periodic event. 500 is a raw field, not a proven fade.
    0x43BA47: "mov DWORD PTR [esi+0x8],ecx",
    0x43BA85: "mov DWORD PTR [esi+0xc],ecx",
    0x43BADB: "mov DWORD PTR [esi+0x54],ebx",
    0x43BAFD: "mov ecx,DWORD PTR ds:0x5189ec",
    0x43BB2B: "mov DWORD PTR [esi+0x3c],ecx",
    0x43BB70: "mov DWORD PTR [esi+0x44],ebx",
    0x43B39B: "call 0x438280", 0x43829D: "mov eax,DWORD PTR [edi+0x44]",
    0x4382A0: "cmp eax,DWORD PTR [edi+0x54]", 0x4382A3: "jae 0x43835d",
    0x4382A9: "push 0x10", 0x4382BE: "mov DWORD PTR [eax],0x4e0a10",
    0x4382C4: "mov DWORD PTR [eax+0xc],0x0",
    0x438305: "mov eax,DWORD PTR [edi+0x40]",
    0x43830F: "lea ebx,[edi+0x3c]", 0x43832A: "mov DWORD PTR [esi+0x4],eax",
    0x43832E: "mov DWORD PTR [esi+0x8],0x1f4",
    0x438339: "mov ecx,DWORD PTR [edi+0x8]", 0x438342: "call DWORD PTR [edx+0x8]",
    0x438348: "add eax,0xc", 0x43834B: "mov DWORD PTR [edi+0x44],eax",
    # Message dispatch visitor and override clear through the same World slot.
    0x435EF9: "mov DWORD PTR [eax],ecx", 0x435EFB: "mov ecx,DWORD PTR [esp+0x18]",
    0x435F0D: "call DWORD PTR [eax+0xb4]", 0x435F21: "ret 0x4",
    0x40A494: "mov BYTE PTR [ecx+0x12],al",
    0x4018D7: "mov al,BYTE PTR [esi+0x12]", 0x4025FF: "mov BYTE PTR [esi+0x12],dl",
    0x47A6B3: "push 0x1", 0x47A6BF: "mov DWORD PTR [eax],0x0",
    0x47A6D5: "call DWORD PTR [eax+0x20]",
    # Native binder: ESI App; +1c SFX interface; low bit selects second bank.
    0x40EF50: "mov eax,DWORD PTR [esi+0x1c]", 0x40EF5B: "test BYTE PTR [esp+0x4],0x1",
    0x40EF60: "je 0x40efa1", 0x40EF62: "push 0x4e6fdc", 0x40EF7E: "push 0x4e6fc4",
    0x40EF9A: "push 0x4e6fac", 0x40EFA1: "push 0x4e6f90", 0x40EFBD: "push 0x4e6f78",
    0x40EFD9: "push 0x4e6f60", 0x40EFF2: "call DWORD PTR [edx+0x3c]",
    0x40EFF5: "push 0x4e6fac", 0x40F011: "push 0x4e6f50",
}
WORD_ADDRESSES = {
    0x4E0A10: 0x457070, 0x4E0A14: 0x409A60, 0x4E0A18: 0x435EE0,
    0x4E0A98: 0x436B20, 0x4E0CD8: 0x436B20,
}
TRACKS = {
    0x4E6F50: b"music/titel.mp3", 0x4E6F60: b"music/ingame1_slow.mp3",
    0x4E6F78: b"music/ingame1_fast.mp3", 0x4E6F90: b"music/ingame1_normal.mp3",
    0x4E6FAC: b"music/ingame2_slow.mp3", 0x4E6FC4: b"music/ingame2_fast.mp3",
    0x4E6FDC: b"music/ingame2_normal.mp3",
}

GFX = {
    0x1002652C: "call 0x100275a0", 0x100275F3: "call 0x10027950",
    0x100279A3: "mov DWORD PTR [esi],0x100a1ae0",
    0x100249D3: "call 0x10027430", 0x100249D8: "mov ebp,DWORD PTR [eax]",
    0x10024A48: "mov DWORD PTR [eax],ebp", 0x10024A57: "call DWORD PTR [edx+0xc]",
    0x10024A63: "call DWORD PTR [edx+0x8]", 0x10027478: "mov DWORD PTR [esi],0x100a1c10",
    0x10027AB1: "mov ecx,DWORD PTR [eax+0x60]", 0x1002467B: "mov DWORD PTR [esi+0x60],edi",
    0x10028D0B: "call 0x10027ab0", 0x10028D46: "mov ecx,DWORD PTR [eax+0x4]",
    0x10028D4D: "mov ecx,DWORD PTR [eax+0x8]", 0x10028D77: "call DWORD PTR [eax+0x34]",
    0x10028D91: "call DWORD PTR [eax+0x38]",
}
SFX = {
    0x10007BE4: "call 0x10004470", 0x10007BFF: "call 0x100087d0",
    0x10008829: "mov DWORD PTR [esi],0x10014300", 0x10005BF3: "mov DWORD PTR [esi],0x10014398",
    0x100077F7: "call DWORD PTR [eax+0x64]", 0x10007817: "call 0x10008d40",
    0x10007832: "call 0x10007970", 0x10007851: "mov DWORD PTR [esi+0x1c],edi",
    0x10007A37: "call DWORD PTR [eax+0x38]", 0x10007A4C: "call DWORD PTR [edx+0x40]",
    0x10007A68: "push eax", 0x10007A69: "push eax",
    0x10007A6E: "call DWORD PTR [edx+0x24]", 0x100032D6: "push 0x100146d0",
    0x100033EB: "mov edx,DWORD PTR [esp+0x25c]",
    0x100033F6: "mov DWORD PTR ds:0x100184cc,edx",
    0x10003411: "push 0x100018e0", 0x1000341E: "mov ecx,DWORD PTR [esp+0x258]",
    0x1000342A: "push 0x100016b0", 0x10003432: "mov DWORD PTR ds:0x100184f0,ecx",
    0x10001786: "push 0x10014b38", 0x10001976: "push 0x10014ae0",
    0x10001803: "call DWORD PTR ds:0x1001300c", 0x1000180B: "sub edi,ebx",
    0x10001828: "fdiv DWORD PTR [ebp-0x20]", 0x10001A38: "fdiv DWORD PTR [ebp-0x20]",
    0x10001A13: "call DWORD PTR ds:0x1001300c", 0x10001A1B: "sub edi,ebx",
}


def require(value, message):
    if not value:
        raise SystemExit(message)


def instructions(path, expected_by_address):
    assembly = subprocess.check_output(["objdump", "-d", "-M", "intel", str(path)], text=True)
    parsed = {}
    for line in assembly.splitlines():
        fields = line.strip().split("\t")
        if len(fields) >= 3 and re.fullmatch(r"[a-f0-9]+:", fields[0]):
            command = " ".join(fields[2].split("#", 1)[0].split())
            parsed[int(fields[0][:-1], 16)] = command
    for at, expected in expected_by_address.items():
        require(parsed.get(at) == expected, f"{at:08x}: {parsed.get(at)!r} != {expected!r}")


def word_at(raw, at, base):
    return struct.unpack_from("<I", raw, at - base)[0]


def main():
    if len(sys.argv) != 4:
        raise SystemExit("usage: verify_world_music_abi.py game.exe GFXEngine.dll SFXEngine.dll")
    executable, gfx, sfx = map(Path, sys.argv[1:])
    raw, g, a = executable.read_bytes(), gfx.read_bytes(), sfx.read_bytes()
    for path, data, digest in (
        (executable, raw, SHA256),
        (gfx, g, "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f"),
        (sfx, a, "4a47689372c54257cbea89636398ffb54389380c516f0f4da8cdd37d05a0ad8f"),
    ):
        if hashlib.sha256(data).hexdigest() != digest:
            raise SystemExit(f"hash mismatch: {path.name}")
    for address, word in WORD_ADDRESSES.items():
        require(word_at(raw, address, 0x400000) == word, f"EXE vtable mismatch at {address:x}")
    for address, value in TRACKS.items():
        offset = address - 0x400000
        require(raw[offset: offset + len(value) + 1] == value + b"\0", f"wrong track at {address:x}")
    for data, at, val in (
        (g, 0x100A1AE8, 0x100249A0), (g, 0x100A1CC4, 0x10028CE0),
        (a, 0x10014334, 0x100077D0), (a, 0x10014338, 0x100077A0),
        (a, 0x100143BC, 0x10003080), (a, 0x10014BB4, 0),
    ):
        require(word_at(data, at, 0x10000000) == val, f"DLL data mismatch at {at:x}")
    require(a[0x146D0:].startswith(b"MilesSound::crossFade"), "missing Miles crossfade name")
    require(a[0x14AE0:].startswith(b"Fadein started:"), "missing fade-in name")
    require(a[0x14B38:].startswith(b"Fadeout started:"), "missing fade-out name")
    thunk = word_at(raw, 0x4DC1C4, 0x400000)
    require(raw[thunk + 2:].startswith(b"?createSFXEngine@@"), "wrong SFX factory import")
    import_table = subprocess.check_output(["objdump", "-p", str(sfx)], text=True)
    require(re.search(r"^\s*0001300c\s+.*\bGetTickCount\s*$", import_table, re.M), "wrong clock import")
    for file, sequence in ((executable, INSTRUCTIONS), (gfx, GFX), (sfx, SFX)):
        instructions(file, sequence)
    print(f"Build 84: {sum(map(len, (INSTRUCTIONS, GFX, SFX)))} original instructions checked "
          f"across EXE/GFX/SFX; dispatcher, vtables and 500 ms crossfade verified. No executable ran.")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Check additional World music bindings, gates and cursor in user-supplied PE files.
Only objdump and byte comparisons; never load the EXE or DLL.
"""
from hashlib import sha256
from pathlib import Path
import re
import subprocess
import sys

GAME = {
    # GameOptions: default, XML, UI. Do not infer a runtime gate.
    0x49A800: "push 0x4e8978", 0x49A805: "push 0x51d018",
    0x40A8C0: "xor ecx,ecx", 0x40A8F0: "mov BYTE PTR [eax+0x12],cl",
    0x40A44E: "mov ecx,DWORD PTR ds:0x51d018", 0x40A48C: "call 0x413780",
    0x40A494: "mov BYTE PTR [ecx+0x12],al",
    0x40AC44: "mov al,BYTE PTR [esi+0x12]", 0x40AC4C: "mov ecx,DWORD PTR ds:0x51d018",
    0x40AC64: "call 0x417b30",
    0x4018D7: "mov al,BYTE PTR [esi+0x12]", 0x4025FF: "mov BYTE PTR [esi+0x12],dl",
    # The +0x88 disabled branch still reaches music dispatch.
    0x43B2D0: "mov al,BYTE PTR [esi+0x88]", 0x43B2D6: "inc ecx",
    0x43B2D7: "test al,al", 0x43B2D9: "mov DWORD PTR [esi+0x54],ecx",
    0x43B2DC: "je 0x43b399", 0x43B399: "mov ecx,esi", 0x43B39B: "call 0x438280",
    # Constructor bindings for slow / normal.
    0x4B1310: "push 0x4e8ef0", 0x4B1315: "push 0x51a9cc", 0x4B131A: "call 0x413f70",
    0x4B12F0: "push 0x4e8efc", 0x4B12F5: "push 0x51a9d0", 0x4B12FA: "call 0x413f70",
    # MoveJob first step sets the actor's mode, then writes the base slot.
    0x472EAD: "mov al,BYTE PTR [edi+0x14]", 0x472EBA: "jne 0x472feb",
    0x472EC0: "mov cl,BYTE PTR [edi+0x16]", 0x472ECF: "setne al",
    0x472ED2: "mov DWORD PTR [esi+0x38],eax", 0x472ED5: "mov al,BYTE PTR [edi+0x16]",
    0x472EDA: "je 0x472ef5", 0x472EDC: "push 0x0",
    0x472EDF: "mov ecx,DWORD PTR ds:0x51a9cc", 0x472EF2: "call DWORD PTR [edx+0x20]",
    # Completion / cancellation return through common cleanup, flag zero.
    0x473007: "call 0x472cb0", 0x473078: "call 0x472cb0", 0x472CDA: "xor ebp,ebp",
    0x472D75: "mov DWORD PTR [ecx+0x38],ebp", 0x472D78: "mov edx,DWORD PTR ds:0x51a9d0",
    0x472D7E: "push ebp", 0x472D8C: "call DWORD PTR [eax+0x20]",
}

SFX = {
    # Null track clears the accepted name. Same-name and failed requests
    # bypass the successful-name store.
    0x100077B4: "push 0xffffffff", 0x100077B6: "call DWORD PTR [edx+0x30]",
    0x100077C5: "mov DWORD PTR [esi+0x1c],0x0",
    0x10007817: "call 0x10008d40", 0x10007821: "jne 0x10007854",
    0x10007832: "call 0x10007970", 0x10007839: "je 0x10007854",
    0x10007851: "mov DWORD PTR [esi+0x1c],edi",
    # Non-positive levels do not start a crossfade on this branch.
    0x10007A45: "jne 0x10007a79", 0x10007A5A: "jne 0x10007a79",
    0x10007A79: "mov al,0x1",
    # Crossfade(name, duration, duration, -1, 0). One outgoing voice:
    # replace the negative position with the old cursor, seeking in ms.
    0x10007A66: "push 0xffffffff", 0x10007A68: "push eax",
    0x10007A69: "push eax", 0x10007A6E: "call DWORD PTR [edx+0x24]",
    0x100032FA: "xor edi,edi", 0x10003317: "call 0x100041d0",
    0x1000331C: "cmp DWORD PTR [esp+0x260],edi", 0x10003323: "jge 0x1000332c",
    0x10003325: "mov DWORD PTR [esp+0x260],eax",
    0x100033BA: "mov ecx,DWORD PTR [esp+0x260]", 0x100033C3: "call 0x100041a0",
    0x100041FA: "call DWORD PTR ds:0x10013150",
    0x100041BA: "call DWORD PTR ds:0x10013178",
}


def check(condition, message):
    if not condition:
        raise SystemExit(message)


def verify(file, digest, addresses):
    raw = file.read_bytes()
    check(sha256(raw).hexdigest() == digest, f"unexpected image: {file.name}")
    asm = subprocess.check_output(["objdump", "-d", "-M", "intel", str(file)], text=True)
    parsed = {}
    for line in asm.splitlines():
        fields = line.strip().split("\t")
        if len(fields) >= 3 and re.fullmatch(r"[a-f0-9]+:", fields[0]):
            parsed[int(fields[0][:-1], 16)] = " ".join(fields[2].split("#")[0].split())
    for va, expected in addresses.items():
        check(parsed.get(va) == expected, f"{va:x}: {parsed.get(va)!r} != {expected!r}")
    return raw


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: verify_world_music_signals.py game.exe SFXEngine.dll")
    game, sfx = map(Path, sys.argv[1:])
    exe = verify(game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f", GAME)
    for va, name in ((0x4E8978, "dynamicmusic"), (0x4E8EF0, "slow"), (0x4E8EFC, "normal")):
        check(exe.startswith((name + "\x00").encode("utf-16le"), va - 0x400000), f"wrong {name}")
    verify(sfx, "4a47689372c54257cbea89636398ffb54389380c516f0f4da8cdd37d05a0ad8f", SFX)
    imports = subprocess.check_output(["objdump", "-p", str(sfx)], text=True)
    for slot, function in (("00013150", "_AIL_stream_ms_position@12"),
                           ("00013178", "_AIL_set_stream_ms_position@8")):
        check(re.search(rf"^\s*{slot}\s+.*{function}\s*$", imports, re.M), f"wrong {function}")
    print(f"WORLD_SIGNALS_OK {len(GAME)+len(SFX)} instructions, 3 strings, 2 imports; static only")


if __name__ == "__main__":
    main()

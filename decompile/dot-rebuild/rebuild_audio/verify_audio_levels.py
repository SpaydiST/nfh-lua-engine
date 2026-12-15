#!/usr/bin/env python3
"""Read only the supplied Build 84 PE files; never load or run the game."""
from pathlib import Path
import re
import struct
import subprocess
import sys

from verify_world_music_signals import check, verify


GAME = {
    # Two independent stored percentages and two mute flags.
    0x40A8C0: "xor ecx,ecx",
    0x40A8D6: "mov DWORD PTR [eax+0x8],0x60",
    0x40A8DD: "mov DWORD PTR [eax+0xc],0x40",
    0x40A8E4: "mov BYTE PTR [eax+0x10],cl",
    0x40A8E7: "mov BYTE PTR [eax+0x11],cl",
    # Preview fields 4..7, not the settings object itself.
    0x402692: "mov al,BYTE PTR [ebp+0x5]", 0x402695: "xor ebx,ebx",
    0x40269D: "jne 0x4026a3", 0x40269F: "movsx ebx,BYTE PTR [ebp+0x4]",
    0x4026B8: "call 0x40f030", 0x4026CF: "mov al,BYTE PTR [ebp+0x7]",
    0x4026D4: "je 0x4026da", 0x4026D6: "xor ebx,ebx",
    0x4026DA: "movsx ebx,BYTE PTR [ebp+0x6]", 0x4026F2: "call 0x40f070",
    # Startup and dispatch to the sound engine.
    0x40ED25: "cmp BYTE PTR [eax+0x11],bl", 0x40ED2A: "xor eax,eax",
    0x40ED2E: "mov eax,DWORD PTR [eax+0xc]", 0x40ED34: "call 0x40f070",
    0x40ED3C: "cmp BYTE PTR [eax+0x10],bl", 0x40ED41: "mov ebx,DWORD PTR [eax+0x8]",
    0x40ED44: "call 0x40f030",
    0x40F04E: "fdiv DWORD PTR ds:0x4e8f10", 0x40F057: "call DWORD PTR [eax+0x14]",
    0x40F060: "mov DWORD PTR [ecx+0x8],eax",
    0x40F08F: "fdiv DWORD PTR ds:0x4e8f10", 0x40F098: "call DWORD PTR [edx+0x10]",
}
SFX = {
    # Music -> stream-level changes, master -> Miles driver bus.
    0x1000756C: "call DWORD PTR [eax+0x3c]",
    0x100039B7: "push 0xffffffff", 0x100039B9: "mov DWORD PTR [ecx+0x50],eax",
    0x100039BC: "call DWORD PTR [edx+0x44]", 0x1000355D: "call 0x10003e90",
    0x10003E99: "mov DWORD PTR [esi+0x24],ecx",
    0x10003EAC: "push ecx", 0x10003EAD: "push ecx",
    0x10003EB9: "call DWORD PTR ds:0x10013198",
    0x1000762C: "call DWORD PTR [eax+0x34]",
    0x100034F4: "call DWORD PTR ds:0x100131a0",
    # Additional zero-crossing policy in the original backend.
    0x100075A2: "push 0x1f4", 0x100075B4: "call 0x10007970",
    0x100075EB: "mov DWORD PTR [esp+0x4],0xffffffff",
    0x100075F3: "jmp DWORD PTR [edx+0x30]",
}


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: verify_audio_levels.py game.exe SFXEngine.dll")
    game, sound = map(Path, sys.argv[1:])
    exe = verify(game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f", GAME)
    dll = verify(sound, "4a47689372c54257cbea89636398ffb54389380c516f0f4da8cdd37d05a0ad8f", SFX)
    check(struct.unpack_from("<f", exe, 0xE8F10)[0] == 100.0, "wrong volume divisor")
    for address, target in ((0x14310, 0x10007540), (0x14314, 0x10007600),
                            (0x143C8, 0x10002200), (0x143CC, 0x100034E0),
                            (0x143D4, 0x100039B0), (0x143DC, 0x10003530)):
        check(struct.unpack_from("<I", dll, address)[0] == target, f"wrong SFX slot {address:x}")
    imports = subprocess.check_output(["objdump", "-p", str(sound)], text=True)
    for slot, function in (("00013198", "_AIL_set_stream_volume_levels@12"),
                           ("000131a0", "_AIL_set_digital_master_volume_level@8")):
        check(re.search(rf"^\s*{slot}\s+.*{function}\s*$", imports, re.M), f"wrong {function}")
    print(f"AUDIO_LEVELS_OK {len(GAME)+len(SFX)} instructions, 6 vtable slots, 2 imports; static only")


if __name__ == "__main__":
    main()

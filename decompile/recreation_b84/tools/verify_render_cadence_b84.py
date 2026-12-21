#!/usr/bin/env python3
"""Check the two clocks of the supplied Build 84; never load/run native code."""
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import sys
from collections import Counter

GAME = {
    # Message loop, idle gate and dispatch to the active view and Present.
    0x4129E3: "call 0x412910", 0x4129FC: "call DWORD PTR [edx+0xc]",
    0x412A01: "jne 0x412a05", 0x412A03: "call edi",
    0x412A07: "call 0x412910", 0x412529: "call 0x410070",
    0x4100A2: "call 0x40ff90", 0x4100AE: "call 0x402d30",
    0x4100BE: "call DWORD PTR [eax+0x1c]", 0x4100CB: "cmp BYTE PTR [edi+0x98],bl",
    0x4100D7: "mov ecx,DWORD PTR [edi+0x20]",
    0x4100DC: "call DWORD PTR [edx+0x3c]", 0x4100E6: "call 0x402d30",
    0x40EECA: "push 0x3c", 0x40EED2: "call 0x402cc0",
    0x41A80B: "call DWORD PTR ds:0x4dc234", 0x41A81E: "call DWORD PTR ds:0x4dc230",
    0x41A83B: "call 0x428d70", 0x41A85F: "call 0x423680", 0x41A88B: "call 0x4237b0",
    0x41A890: "mov eax,DWORD PTR [esi+0x4b4]", 0x41A89C: "call eax",
    # Input::frame: the one World poll, then graphics on either path.
    0x4170B0: "jmp DWORD PTR ds:0x4dc070",
    0x408C6E: "call 0x4170b0", 0x408C73: "mov ebp,eax",
    0x408E6B: "mov ecx,DWORD PTR ds:0x513cc4", 0x408E71: "lea eax,[edx+ecx*1]",
    0x408E76: "jae 0x408f1f", 0x408E7C: "mov DWORD PTR [edi+0x48],eax",
    0x408E7F: "add eax,ecx", 0x408E83: "jae 0x408e88",
    0x408E85: "mov DWORD PTR [edi+0x48],ebp", 0x408EB7: "call DWORD PTR [edx+0x8]",
    0x408EF0: "mov BYTE PTR [edi+0x50],0x1", 0x408F1F: "mov BYTE PTR [edi+0x50],bl",
    0x408F29: "mov al,BYTE PTR [edi+0x50]", 0x408F30: "push eax",
    0x408F31: "push ebp", 0x408F3A: "mov ecx,DWORD PTR [edi+0x24]",
    0x408F43: "call DWORD PTR [edx+0x8]", 0x4090FF: "mov al,0x1",
    # Normal walk step publishes integral X,Y via the shared World setter.
    0x47CF93: "call 0x437550", 0x437709: "call 0x444670",
    0x43771F: "mov DWORD PTR [eax],0x4e0974",
    0x4377A5: "mov DWORD PTR [esi+0x8],ecx", 0x4377AC: "mov DWORD PTR [esi+0xc],edx",
    0x4377C0: "call DWORD PTR [edx+0x8]", 0x435C8D: "call DWORD PTR [eax+0x154]",
}
GFX = {
    # Independent 8 ms camera worker and same-pass drawing.
    0x10024A00: "mov al,BYTE PTR [esp+0x38]", 0x10024A06: "mov ebx,DWORD PTR [esp+0x34]",
    0x10024A12: "mov DWORD PTR [edi+0x98],ebx",
    0x10024A8F: "mov ecx,DWORD PTR [edi+0x94]", 0x10024A97: "sub eax,ecx",
    0x10024A99: "cmp eax,0x8", 0x10024A9C: "jl 0x10024acb",
    0x10024AA4: "sar eax,0x3", 0x10024AA7: "cmp eax,0x4",
    0x10024AAC: "mov eax,0x4", 0x10024AB1: "mov DWORD PTR [edi+0x94],ebx",
    0x10024AB9: "lea ecx,[ecx+eax*8]", 0x10024ABC: "mov DWORD PTR [edi+0x94],ecx",
    0x10024AC6: "call 0x10024b00", 0x10024ACB: "mov edx,DWORD PTR [esp+0x38]",
    0x10024AD0: "call 0x10025060", 0x10024AF8: "ret 0x10",
    # The draw passes use the Boolean to step authored sprite frames.
    0x10025098: "mov eax,DWORD PTR [esp+0x18]", 0x100250B8: "call 0x1002a790",
    0x10025172: "call 0x1002a790", 0x1002A7FB: "mov ecx,DWORD PTR [ebp+0x4]",
    0x1002A7FE: "mov eax,DWORD PTR [ebp+0x8]",
    0x1002A824: "mov al,BYTE PTR [esp+0x54]", 0x1002A832: "je 0x1002a849",
    0x1002A834: "call 0x10029880", 0x1002A840: "call 0x10029920",
    0x1002A84C: "call 0x10029900",
    0x1002988D: "inc eax", 0x10029892: "mov DWORD PTR [ecx+0x14],eax",
    0x100298A0: "mov DWORD PTR [ecx+0x14],0x0",
    0x100287EA: "lea eax,[esi+0x8]", 0x100287ED: "call 0x10029fb0",
    0x10029FB5: "mov DWORD PTR [esi+0x4],ecx", 0x10029FBB: "mov DWORD PTR [esi+0x8],edx",
    0x10029FBE: "call 0x1002a0e0",
}

def require(condition, message):
    if not condition:
        raise SystemExit(message)

def image(path, expected):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == expected, f"hash mismatch: {path.name}")
    return data

def verify_opcodes(path, checks):
    parsed = {}
    raw = subprocess.check_output(["objdump", "-d", "-M", "intel", str(path)], text=True)
    for line in raw.splitlines():
        fields = line.strip().split("\t")
        if len(fields) >= 3 and re.fullmatch(r"[a-f0-9]+:", fields[0]):
            parsed[int(fields[0][:-1], 16)] = " ".join(fields[2].split("#", 1)[0].split())
    for address, expected in checks.items():
        require(parsed.get(address) == expected, f"{address:08x}: {parsed.get(address)!r} != {expected!r}")

def swizzle_check(data, base, words):
    for address, expected in words.items():
        require(struct.unpack_from("<I", data, address - base)[0] == expected, f"word mismatch {address:x}")

def example(poll_ms):
    """Illustration only: synthetic host polling, not a native benchmark."""
    last = 0
    ticks = []
    for now in range(poll_ms, 12001, poll_ms):
        next_tick = last + 83
        if now > next_tick:
            last = now if now > next_tick + 83 else next_tick
            ticks.append(now)
    return Counter(b - a for a, b in zip(ticks, ticks[1:]))

def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: verify_render_cadence_b84.py game.exe GFXEngine.dll")
    game, gfx = map(Path, sys.argv[1:])
    a = image(game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    b = image(gfx, "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f")
    swizzle_check(a, 0x400000, {
        0x4E6D50: 0x4124F0, 0x4E79B8: 0x408C50, 0x4E79DC: 0x408C50,
        0x4DCC74: 0x41A800, 0x513CC0: 12, 0x513CC4: 83, 0x4E097C: 0x435C60,
    })
    swizzle_check(b, 0x10000000, {0x100A1AE8: 0x100249A0, 0x100A1D64: 0x10028790})
    for offset, key in ((0xDC070, b"GetTickCount"), (0xDC1F8, b"WaitMessage"),
                        (0xDC234, b"GetCursorPos"), (0xDC230, b"MapWindowPoints")):
        thunk = struct.unpack_from("<I", a, offset)[0]
        require(a[thunk + 2:].startswith(key + b"\0"), "unexpected IAT name")
    verify_opcodes(game, GAME)
    verify_opcodes(gfx, GFX)
    a, b = example(1), example(16)
    require(a == {83: 143} and b == {80: 116, 96: 27}, "clock example regression")
    print(f"Native cadence: {len(GAME)} EXE + {len(GFX)} GFX instructions verified; 9 PE words and 4 imports.")
    print("Capture-free ideal polling example, 1ms:", dict(a), "; 16ms:", dict(b))

if __name__ == "__main__":
    main()

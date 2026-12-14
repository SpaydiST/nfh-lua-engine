#pragma once
// Per-build native addresses. Build 78 is the original verified layout; Build 84
// (JoWooD 1.0.0.84) shares the GFXEngine code but has relocated functions and
// vtables, and its engine object grew by one DWORD before the reference count.
namespace Layers99 {
struct Addr {
    // GFXEngine.dll RVAs
    DWORD update, hit, clear, release, move, remove, create, hitTest, lookup, drawObject;
    DWORD updateReturnBegin, updateReturnEnd;
    DWORD refCountIndex;                 // DWORD index of the engine reference count
    struct Slot { DWORD slot; int kind; };
    Slot slots[13];
    // game.exe RVAs
    DWORD gameTableA, gameTableB, beginFn, endFn, painter;
    DWORD painterLo, painterHi; unsigned painterCount;
    unsigned drawSlot, hardwareSlot;      // painter vtable: software and hardware draw
    // Loader.dll RVAs
    DWORD loaderSlot, loaderLoad;
    // game.exe RVA: engine string from a wchar_t* (object effects look objects up by name)
    DWORD gameString;
};
enum Kind { KUpdate, KHit, KClear, KRelease, KMove, KRemove, KCreate };
static const Addr addr78 = {
    0x24aa0,0x259e0,0x26540,0x272b0,0x26410,0x28540,0x27f70,0x29b40,0x2b4e0,0x2a1b0,
    0x2517a,0x252e8, 0x34,
    {{0xa8188,KUpdate},{0xa8368,KUpdate},{0xa81a8,KHit},{0xa8388,KHit},{0xa81b8,KClear},{0xa8398,KClear},
     {0xa8184,KRelease},{0xa81b4,KMove},{0xa8394,KMove},{0xa82c0,KRemove},{0xa8070,KRemove},{0xa833c,KCreate},{0xa80ec,KCreate}},
    0xe5728,0xe56b0,0x660b0,0x65c90,0x786c0, 0xeba94,0xedc40,87, 6,7,
    0x2767c,0x4230,
    0x12db0
};
static const Addr addr84 = {
    0x249a0,0x25910,0x26470,0x27710,0x26340,0x289a0,0x283d0,0x2a140,0x2b980,0x2a790,
    0x2507a,0x251e8, 0x35,
    {{0xa1ae8,KUpdate},{0xa1bc8,KUpdate},{0xa1b08,KHit},{0xa1be8,KHit},{0xa1b18,KClear},{0xa1bf8,KClear},
     {0xa1ae4,KRelease},{0xa1b14,KMove},{0xa1bf4,KMove},{0xa1d14,KRemove},{0xa1a3c,KRemove},{0xa1d90,KCreate},{0xa1ab8,KCreate}},
    0xdcc38,0xdcbc0,0x26dd0,0x269b0,0x2d800, 0xdedb0,0xe0060,47, 7,8,
    0x276cc,0x4330,
    0x13f70
};
static const Addr* A=&addr78;
}

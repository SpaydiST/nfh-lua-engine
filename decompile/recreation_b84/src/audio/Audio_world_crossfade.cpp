// Neighbours from Hell Build 84. Evidence-lifted pseudocode for three PE images.
// No original C++ names are implied. This file is NOT part of the rebuilt host.
// See ../../WORLD_MUSIC_B84.md and ../../tools/verify_world_music_abi.py.
#include <cstddef>
#include <cstdint>

namespace native_b84_music {

using u32 = std::uint32_t;
using ref32 = u32; // Native x86 interface or retained string pointer.
struct WorldMusicFields {
    u32 world_vtable;
    ref32 unknown04;
    ref32 outgoing_messages;             // +0x08
    std::uint8_t opaque0c[0x30];
    ref32 base;                          // +0x3c
    ref32 override_track;                // +0x40
    u32 next_after_frame;                // +0x44
    std::uint8_t opaque48[12];
    u32 current_frame;                   // +0x54
};
struct MusicStateMessage {
    u32 vtable;                          // 0x004e0a10
    ref32 track;                         // retained naming object, not a file path
    u32 transition_ms;                   // propagated into BOTH fade durations
    u32 reference_count;
};
static_assert(offsetof(WorldMusicFields, outgoing_messages) == 8);
static_assert(offsetof(WorldMusicFields, base) == 0x3c);
static_assert(offsetof(WorldMusicFields, override_track) == 0x40);
static_assert(offsetof(WorldMusicFields, next_after_frame) == 0x44);
static_assert(offsetof(WorldMusicFields, current_frame) == 0x54);
static_assert(sizeof(MusicStateMessage) == 0x10);
static_assert(offsetof(MusicStateMessage, track) == 4);
static_assert(offsetof(MusicStateMessage, transition_ms) == 8);
static_assert(offsetof(MusicStateMessage, reference_count) == 0xc);

// Named boundaries stand for native virtual calls. The original EH and
// temporary reference cleanup are not reproduced here; see each address.
extern ref32 retain_gfx_sfx(ref32 gfx);                          // GFX 0x10027ab0, gfx+0x60
extern void call_sfx_34(ref32 sfx, ref32 track, u32 transition); // virtual slot +0x34
extern void call_sfx_38(ref32 sfx);                              // virtual slot +0x38
extern void release(ref32 object);

// game.exe 0x00435ee0, event slot +8: passes the event (ECX at entry) as the
// argument to visitor slot +0xb4. The GFX visitor resolves to 0x10028ce0.

// GFXEngine.dll 0x10028ce0; visitor+4 is the GFX object set at 0x10027b27.
// The initial availability probe is released before taking the dispatch ref.
bool receive_music_state(ref32 gfx, const MusicStateMessage& event) {
    auto probe = retain_gfx_sfx(gfx);
    if (!probe) return false;
    release(probe);
    const auto sfx = retain_gfx_sfx(gfx);
    if (event.track) call_sfx_34(sfx, event.track, event.transition_ms);
    else call_sfx_38(sfx);
    release(sfx);
    return true;
}

extern bool backend_operational(ref32 miles);   // Miles +0x64
extern bool same_track_name(ref32 a, ref32 b);   // SFX 0x10008d40
extern bool resolve_and_crossfade(ref32 sfx, ref32 track, u32 transition_ms); // 0x10007970
extern ref32 retain(ref32 object);

// SFXEngine.dll 0x100077d0 (SFX vtable +0x34).
void request_named_music(ref32 sfx, ref32 miles, ref32& remembered_track,
                         ref32 requested, u32 transition_ms) {
    if (!backend_operational(miles) || same_track_name(requested, remembered_track))
        return;
    if (!resolve_and_crossfade(sfx, requested, transition_ms))
        return;
    if (requested) retain(requested);
    if (remembered_track) release(remembered_track);
    remembered_track = requested;
}

// SFXEngine.dll 0x10007970: checks the backend, resolves the name in the map
// at SFX+0x10 and rejects the sentinel at +0x14 (no matching entry). It tests
// two Miles gain queries (+0x38 and +0x40) against 0.0. When a normal requested
// transition reaches Miles, the single duration word is pushed twice at
// 0x10007a68/69 to Miles slot +0x24 -> 0x10003080 crossFade.
// No claim that every request actually opens a stream: the original also
// coalesces repeated names and can reject a transition or remember it silently.

// SFXEngine.dll 0x10003080: uses the two duration arguments to start
// workers 0x100018e0 (fade-in) and 0x100016b0 (fade-out) in the two-stream path.
// Verified interpolation section in both workers uses GetTickCount elapsed,
// normalized by duration, then affine interpolation of volume.
float linear_volume(float initial, float target, u32 elapsed, u32 duration) {
    return initial + (target - initial) * (static_cast<float>(elapsed) / static_cast<float>(duration));
}

} // namespace native_b84_music

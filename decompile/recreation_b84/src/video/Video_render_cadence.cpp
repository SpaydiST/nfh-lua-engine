// Neighbours from Hell Build 84; x86 evidence reconstruction only.
// Code here documents native contracts. It is not linked into the rebuilt
// host and does not change scenario data or claim recompilable game sources.
#include <cstddef>
#include <cstdint>

namespace native_b84_cadence {

using u32 = std::uint32_t;
using i32 = std::int32_t;
using ref32 = u32;

// Outgoing presentation pass, caller game.exe 0x408f22..43. Low byte of
// the third stack word carries the World-step Boolean.
struct GfxPassArgs {
    ref32 input_list; // from Input+0x10; exact class not restored here
    u32 wall_ms;      // GetTickCount sample, held in EBP in caller
    u32 world_stepped;
    ref32 context;    // copied from ESI in caller; may be null
};
static_assert(sizeof(GfxPassArgs) == 16);
static_assert(offsetof(GfxPassArgs, world_stepped) == 8);

// EXE 0x408dea..408eb7: gate then strict unsigned deadline. Caller makes
// at most one World step; it does not perform catch-up ticks in a loop.
bool world_step_due(u32& last_ms, u32 wall_ms, u32 interval_ms,
                    bool gate_open) {
    if (!gate_open) return false;
    const auto first = last_ms + interval_ms;
    if (wall_ms <= first) return false;
    last_ms = wall_ms > first + interval_ms ? wall_ms : first;
    return true;
}

// GFXEngine.dll 0x10024a8f..0x10024ad0. A signed delta feeds the period
// check; subtraction and addition use x86 32-bit modular arithmetic.
u32 camera_substeps(u32& camera_clock, u32 wall_ms) {
    const auto delta = wall_ms - camera_clock;
    if ((delta & 0x80000000u) != 0 || delta < 8) return 0;
    const auto steps = delta / 8;
    if (steps > 4) {
        camera_clock = wall_ms;
        return 4;
    }
    camera_clock += steps * 8;
    return steps;
}

// GFXEngine.dll 0x10029880, called by 0x1002a834 only if the pass allows it.
// Nonempty tracks use a valid cursor (-1 through count-1). The caller
// separately selects the image and reads the new cue only on success.
bool advance_sprite_row(i32& cursor, i32 count, bool loop) {
    if (count == 0) return false;
    ++cursor;
    if (cursor != count) return true;
    if (loop) {
        cursor = 0;
        return true;
    }
    --cursor;
    return false;
}

// Position setter 0x10029fb0, triggered by the World movement message via
// 0x435c60 → GFX:0x10028790. The two integers are stored without blending.
// 0x1002a0e0 then recomputes the optional camera-center offset.
struct Point {
    i32 x;
    i32 y;
};
struct SpritePositionFields {
    ref32 unknown00;
    i32 local_x;
    i32 local_y;
};
static_assert(offsetof(SpritePositionFields, local_x) == 4);
static_assert(offsetof(SpritePositionFields, local_y) == 8);
void write_sprite_position(SpritePositionFields& sprite, const Point& from) {
    sprite.local_x = from.x;
    sprite.local_y = from.y;
    // 0x1002a0e0 (ESI carries sprite): dependent center fields are updated.
}

} // namespace native_b84_cadence

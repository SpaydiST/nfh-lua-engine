// Neighbours from Hell Build 84 GFXEngine.dll: camera anchor lifetime.
// C++-style lift of the audited x86 behavior, excluded from the runtime.
#include <algorithm>
#include <cstddef>
#include <cstdint>

namespace native_b84_camera {

using i32 = std::int32_t;
using ref32 = std::uint32_t;
struct Point { i32 x, y; };
struct GfxCameraSegment {
    std::uint8_t opaque00[0x64];
    Point target;         // +0x64/+0x68; positive component = no smooth target
    Point current;        // +0x6c/+0x70
    Point mouse_input;    // +0x74/+0x78
    Point velocity;       // +0x7c/+0x80
    i32 left, right, up, down; // +0x84 through +0x90
    std::uint32_t substep_clock;    // +0x94
    std::uint32_t wall_ms;          // +0x98
    std::uint8_t received_focus; // +0x9c
    std::uint8_t opaque9d[3];
    i32 world_width, world_height; // +0xa0/+0xa4
};
static_assert(offsetof(GfxCameraSegment, target) == 0x64);
static_assert(offsetof(GfxCameraSegment, current) == 0x6c);
static_assert(offsetof(GfxCameraSegment, received_focus) == 0x9c);
static_assert(offsetof(GfxCameraSegment, world_width) == 0xa0);
struct FocusPacket {
    ref32 vtable;
    ref32 actor_name;
    std::uint8_t snap;
};
static_assert(offsetof(FocusPacket, snap) == 8);

Point clamp_to_world(const GfxCameraSegment& camera, Point point) {
    return {std::min(0, std::max(800 - camera.world_width, point.x)),
            std::min(0, std::max(512 - camera.world_height, point.y))};
}
void write_clamped_current(GfxCameraSegment& camera, Point requested) {
    // 0x10024d20 stores just the shared offset. Consumers apply it to
    // drawing; this routine does not iterate or transform sprite records.
    camera.current = clamp_to_world(camera, requested);
}
extern bool copy_camera_anchor_by_name(ref32 name, Point* out);

// GFX:0x10028dc0: the actor lookup and reference are local to this packet.
// Even a packet with no target sets the pass marker before the lookup.
void handle_packet(GfxCameraSegment& camera, const FocusPacket& event) {
    camera.received_focus = 1;
    Point target{};
    if (!copy_camera_anchor_by_name(event.actor_name, &target)) return;
    target = clamp_to_world(camera, target);
    if (event.snap) {
        write_clamped_current(camera, target); // 0x10024d20, does not clear a prior target
    } else {
        camera.target = target;             // 0x10024d00 (X/Y only)
    }
}

i32 clamp_velocity(i32 v) {
    if (v < -16) return -16;
    if (v > 16) return 16;
    return v;
}

// GFX:0x10024b00. The caller budgets 8 ms substeps independently of
// the World clock. Current position/camera transforms update together.
void camera_steps(GfxCameraSegment& camera, unsigned steps) {
    if (camera.target.x <= 0 && camera.target.y <= 0) {
        for (unsigned i = 0; i < steps; ++i) {
            camera.velocity = {clamp_velocity(camera.target.x-camera.current.x),
                               clamp_velocity(camera.target.y-camera.current.y)};
            write_clamped_current(camera, {camera.current.x+camera.velocity.x,
                                           camera.current.y+camera.velocity.y});
        }
        if (camera.current.x == camera.target.x && camera.current.y == camera.target.y)
            camera.target = {1,1}; // 0x10024bdb/0x10024bde, no release event
        return;
    }
    if (camera.received_focus) return;
    const auto input = (camera.left || camera.right || camera.up || camera.down)
        ? Point{camera.left-camera.right,camera.up-camera.down} : camera.mouse_input;
    for (unsigned i = 0; i < steps; ++i) {
        camera.velocity = {
            input.x ? clamp_velocity(camera.velocity.x+input.x) : 0,
            input.y ? clamp_velocity(camera.velocity.y+input.y) : 0,
        };
        write_clamped_current(camera, {camera.current.x+camera.velocity.x,
                                       camera.current.y+camera.velocity.y});
    }
}

// World+0x48 is an independent retained focus reference in game.exe.
// A non-null reference causes a NEW packet after actor/timer processing
// during an enabled World tick (0x43b301..0x43b38a), never on paint alone.
// That repeat is not part of this GFX object and ordinary walks do not set it.

} // namespace native_b84_camera

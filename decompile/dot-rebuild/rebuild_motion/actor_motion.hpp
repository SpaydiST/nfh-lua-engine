#ifndef NFH_B84_ACTOR_MOTION_HPP
#define NFH_B84_ACTOR_MOTION_HPP

#include "../rebuild_core/room_routing.hpp"

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nfh::b84::motion {

using routing::Point;
using routing::RoomId;

// Level layout path1/path2 (room-local coordinates, not screen coordinates).
struct RoomWalkPath { Point path1, path2; };

// The room/hit selection is already resolved. This is the non-door click
// projection used by GoToPos; only the click X is retained.
[[nodiscard]] Point projectRoomClick(const RoomWalkPath& path, Point room_click) noexcept;

enum class Direction : std::uint8_t { minus_y, plus_x, plus_y, minus_x };
enum class MoveMode : std::uint8_t { normal, sneak, mr, mrwc, bowling, skate, piewalk };

struct AnimationSpeed {
    std::int32_t speed = 0; // Coordinate units per logic update, not per second.
    std::int32_t start = 0; // First-step X correction when facing the same way.
    std::int32_t noise = 0;
};

class SpeedTable {
public:
    void set(std::string animation, AnimationSpeed speed);
    [[nodiscard]] std::optional<AnimationSpeed> lookup(std::string_view animation) const;

private:
    std::map<std::string, AnimationSpeed, std::less<>> entries_;
};

struct Actor {
    routing::ActorLocation location;
    MoveMode mode = MoveMode::normal;
    std::string animation;
    bool paused = false;
};

// One pending WalkStepJob. Construct a fresh one for a new leg/point.
struct WalkStep {
    Point target;
    bool first_update = true;
    bool emitted_noise = false;
};

struct AnimationRequest {
    std::string_view name; // View of a static animation ID.
    std::int32_t frame;
};

enum class StepStatus { moving, arrived, paused, missing_speed, invalid_mode };

struct MotionTick {
    StepStatus status = StepStatus::moving;
    std::optional<Direction> direction;
    std::optional<AnimationRequest> move_animation;
    std::optional<std::int32_t> noise;
    bool wrote_position = false;
    std::optional<AnimationRequest> idle_animation;
};

// On success, original notification order: move anim (if changed), noise (if
// first positive), set position, idle anim (if reached and changed).
[[nodiscard]] MotionTick tickWalkStep(Actor& actor, WalkStep& step,
                                     const RoomWalkPath& room_path,
                                     const SpeedTable& speeds);

struct PlannedWalk {
    routing::RouteStatus status = routing::RouteStatus::unreachable;
    std::vector<RoomId> rooms; // Because MoveJob retains room names, not cost nodes.
    std::optional<Point> final_point;
};

[[nodiscard]] PlannedWalk planWalk(const routing::RoomGraph& graph,
                                   const Actor& actor, const routing::Goal& goal);

struct DoorLeg {
    RoomId origin, destination;
    routing::DoorId departure, arrival;
};

// Resolve at execution, in definition order. Not necessarily the edge that
// won routing's weight comparison when parallel links name the same room.
[[nodiscard]] std::optional<DoorLeg> resolveDoorLeg(const routing::RoomGraph& graph,
                                                   RoomId from, RoomId to);
[[nodiscard]] Point doorApproach(const routing::RoomGraph& graph,
                                const DoorLeg& leg, std::string_view actor_name);
[[nodiscard]] Point doorExit(const routing::RoomGraph& graph,
                            const DoorLeg& leg, std::string_view actor_name);

} // namespace nfh::b84::motion

#endif

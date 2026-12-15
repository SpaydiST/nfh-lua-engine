#include "actor_motion.hpp"

#include <algorithm>
#include <array>
#include <utility>

namespace nfh::b84::motion {
namespace {

// Real Build 84 initializers, 0x4b8a70..0x4b8cba. Rows are actor+0x38 mode;
// columns are directional tables 0x51b5f0, 0x51b648, 0x51b90c, 0x51b628.
constexpr std::array<std::array<std::string_view, 4>, 7> animations{{
    {"mg0", "mg1", "mg2", "mg3"},
    {"sn0", "sn1", "sn2", "sn3"},
    {"mr0", "mr1", "mr2", "mr3"},
    {"mrwc0", "mrwc1", "mrwc2", "mrwc3"},
    {"mgbowling1", "mgbowling1", "mgbowling1", "mgbowling1"},
    {"skate1", "skate1", "skate1", "skate1"},
    {"piewalk0", "piewalk1", "piewalk2", "piewalk3"},
}};
constexpr std::array<std::string_view, 4> idle_names{"ms0", "ms1", "ms2", "ms3"};

constexpr std::int32_t signedWord(std::uint32_t word) noexcept {
    const auto value = static_cast<std::int64_t>(word);
    return static_cast<std::int32_t>(value < (std::int64_t{1} << 31)
                                      ? value : value - (std::int64_t{1} << 32));
}

constexpr std::int32_t addWord(std::int32_t a, std::int32_t b) noexcept {
    return signedWord(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

constexpr std::int32_t subtractWord(std::int32_t a, std::int32_t b) noexcept {
    return signedWord(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}

std::optional<AnimationRequest> playIfChanged(Actor& actor, std::string_view name,
                                                std::int32_t frame) {
    if (actor.animation == name) return std::nullopt;
    actor.animation.assign(name);
    return AnimationRequest{name, frame};
}

std::size_t idleDirection(std::size_t mode, std::string_view current) {
    // 0x47c7f0 checks movement/idle pairs in this precise order.
    // In bowling/skate, an animation matches all four; index zero wins.
    for (std::size_t i = 0; i < idle_names.size(); ++i)
        if (current == animations[mode][i] || current == idle_names[i]) return i;
    return 1;
}

} // namespace

Point projectRoomClick(const RoomWalkPath& path, Point room_click) noexcept {
    // 0x43fa70 uses these two ordered comparisons, even for inverted bounds.
    return {std::min(std::max(room_click.x, path.path1.x), path.path2.x), path.path1.y};
}

void SpeedTable::set(std::string animation, AnimationSpeed speed) {
    entries_.insert_or_assign(std::move(animation), speed);
}

std::optional<AnimationSpeed> SpeedTable::lookup(std::string_view animation) const {
    const auto it = entries_.find(animation);
    if (it == entries_.end()) return std::nullopt;
    return it->second;
}

MotionTick tickWalkStep(Actor& actor, WalkStep& step, const RoomWalkPath& room_path,
                        const SpeedTable& speeds) {
    MotionTick result;
    if (actor.paused) {
        result.status = StepStatus::paused;
        return result;
    }
    const auto mode = static_cast<std::size_t>(actor.mode);
    if (mode >= animations.size()) {
        result.status = StepStatus::invalid_mode;
        return result;
    }

    Point p = actor.location.position;
    auto& direction = result.direction;
    std::int32_t vertical_target = step.target.y;
    if (p.x != step.target.x && p.y != room_path.path1.y) {
        vertical_target = room_path.path1.y;
        direction = p.y < vertical_target ? Direction::plus_y : Direction::minus_y;
    } else if (p.x != step.target.x) {
        direction = p.x < step.target.x ? Direction::plus_x : Direction::minus_x;
    } else if (p.y != step.target.y) {
        direction = p.y < vertical_target ? Direction::plus_y : Direction::minus_y;
    }

    if (direction) {
        const auto index = static_cast<std::size_t>(*direction);
        const auto motion_id = animations[mode][index];
        const auto speed = speeds.lookup(motion_id);
        if (!speed) {
            // The original leaves the destination tuple untouched on a miss;
            // it may contain old/uninitialized stack data. Don't invent speed.
            result.status = StepStatus::missing_speed;
            return result;
        }
        switch (*direction) {
            case Direction::plus_y:
                p.y = std::min(addWord(p.y, speed->speed), vertical_target);
                break;
            case Direction::minus_y:
                p.y = std::max(subtractWord(p.y, speed->speed), vertical_target);
                break;
            case Direction::plus_x:
                if (step.first_update && actor.animation == "ms1") p.x = addWord(p.x, speed->start);
                p.x = std::min(addWord(p.x, speed->speed), step.target.x);
                break;
            case Direction::minus_x:
                if (step.first_update && actor.animation == "ms3") p.x = subtractWord(p.x, speed->start);
                p.x = std::max(subtractWord(p.x, speed->speed), step.target.x);
                break;
        }
        result.move_animation = playIfChanged(actor, motion_id, -1);
        if (!step.emitted_noise && speed->noise > 0) {
            result.noise = speed->noise;
            step.emitted_noise = true;
        }
    }

    actor.location.position = p;
    result.wrote_position = true; // 0x437550 also notifies when already at target.
    step.first_update = false;
    if (p == step.target) {
        result.status = StepStatus::arrived;
        result.idle_animation = playIfChanged(actor, idle_names[idleDirection(mode, actor.animation)], 0);
    }
    return result;
}

PlannedWalk planWalk(const routing::RoomGraph& graph, const Actor& actor, const routing::Goal& goal) {
    const auto route = routing::findRoute(graph, actor.location, goal);
    PlannedWalk walk{route.status, {}, goal.position};
    walk.rooms.reserve(route.steps.size());
    for (const auto& step : route.steps) walk.rooms.push_back(step.room);
    return walk;
}

std::optional<DoorLeg> resolveDoorLeg(const routing::RoomGraph& graph, RoomId from, RoomId to) {
    if (from.value >= graph.roomCount() || to.value >= graph.roomCount() || from == to)
        return std::nullopt;
    for (const auto& link : graph.room(from).outgoing) {
        if (link.destination == to) return DoorLeg{from, to, link.departure_door, link.arrival_door};
    }
    return std::nullopt;
}

Point doorApproach(const routing::RoomGraph& graph, const DoorLeg& leg, std::string_view actor_name) {
    return graph.door(leg.departure).hotspotFor(actor_name);
}

Point doorExit(const routing::RoomGraph& graph, const DoorLeg& leg, std::string_view actor_name) {
    std::string key(actor_name);
    key += "_out"; // 0x4741e0 → 0x4449d0, with "_" at 0x4e1878 and "out" at 0x4e5314.
    return graph.door(leg.arrival).hotspotFor(key);
}

} // namespace nfh::b84::motion

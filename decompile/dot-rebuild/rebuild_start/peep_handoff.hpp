#ifndef NFH_B84_PEEP_HANDOFF_HPP
#define NFH_B84_PEEP_HANDOFF_HPP

#include "peep_startup.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nfh::b84::rebuild::startup {

struct ScenePoint {
    std::int32_t x, y;
    friend constexpr bool operator==(ScenePoint a, ScenePoint b) noexcept {
        return a.x == b.x && a.y == b.y;
    }
};

struct IntroEndObservation {
    // All fields refer to the same observed actor/world snapshot.
    bool saw_intro_normal_context = false;
    bool intro_job_retired = false;
    std::optional<std::uint32_t> frame;
    timed::Name actor;
    timed::Name room;
    std::optional<ScenePoint> position;
    timed::Name animation;
};

enum class PoseStatus { intro_incomplete, evidence_missing, disagrees, verified };
struct BoundIntroPose {
    std::uint32_t observed_frame;
    std::u16string actor;
    std::u16string room;
    ScenePoint position;
    std::u16string animation;
};
struct PoseHandoff {
    PoseStatus status;
    std::optional<BoundIntroPose> pose;
};

// Scope: observed unchanged placement after the supplied archive's confirmed
// missing-'anc' branch. Elapsed duration is not assumed; "normal" witnesses
// the branch, not an input gate.
inline PoseHandoff bind_observed_peep_intro_end(const IntroEndObservation& input) {
    if (!input.saw_intro_normal_context || !input.intro_job_retired) {
        return {PoseStatus::intro_incomplete, std::nullopt};
    }
    if (!input.frame || !input.actor || !input.room || !input.position || !input.animation) {
        return {PoseStatus::evidence_missing, std::nullopt};
    }
    if (*input.actor != u"woody" || *input.room != supplied_peep_woody.room ||
        !(*input.position == ScenePoint{supplied_peep_woody.x, supplied_peep_woody.y}) ||
        *input.animation != u"start") {
        return {PoseStatus::disagrees, std::nullopt};
    }
    return {PoseStatus::verified, BoundIntroPose{
        *input.frame, *input.actor, *input.room, *input.position, *input.animation}};
}

// 0x4454a0, for cutoff 1 used by the click handler. Callers must observe the
// list head-to-tail: an interruptible head alone doesn't rule out a blocker below.
// Missing/invalid job words are not readable native states in this adapter.
inline std::optional<bool> can_interrupt_at_one(
    const std::vector<std::optional<timed::JobTraits>>& observed_head_to_tail) {
    for (const auto& job : observed_head_to_tail) {
        if (!job) return std::nullopt;
        if (timed::signed_bits(job->priority) < 1) return true;
        if (job->flags == 0) return false;
    }
    return true;
}

inline constexpr std::u16string_view first_departure = u"room3/room2";
inline constexpr std::u16string_view first_arrival = u"room2/room3";
inline constexpr std::u16string_view first_destination = u"room2";
inline constexpr ScenePoint first_door_approach{282, 413};
inline constexpr ScenePoint first_door_exit{518, 420};

struct FirstDoorFacts {
    // Resolved named request in the player's effective room, not pixel hit testing.
    std::optional<bool> resolved_target;
    std::optional<bool> priority_one_allows;
    std::optional<std::uint32_t> target_flags;
    // Result of lookup 0x44bce0 against the actual room's directed neighbor list.
    enum class Neighbor { unobserved, absent, exact_first_leg, another_leg };
    Neighbor neighbor = Neighbor::unobserved;
};
enum class DoorInputStatus {
    not_this_door,
    pose_unverified,
    observation_missing,
    target_missing,
    defer_latest,
    different_action,
    approach_only,
    request_paired_transition
};

struct DoorIntent {
    DoorInputStatus status;
    std::optional<ScenePoint> departure_approach;
    // These are a read-only request for the paired continuation, not a transfer.
    std::optional<ScenePoint> arrival_while_roomless;
    std::u16string_view arrival_door{};
    std::u16string_view final_room{};
    int enter_action_ticks = 0;
    int leave_action_ticks = 0;
};

// 0x43f5b0 named-object branch, immediately after the verified intro handoff.
// Require a fresh input and observation; neither intro completion nor lookup
// success automatically queues a walk. Room ref exists in this valid handoff,
// so 0x4484d0's room-present branch returns true without running a graph search.
inline DoorIntent plan_first_named_door(const PoseHandoff& freshly_bound_pose,
                                          std::u16string_view requested,
                                          const FirstDoorFacts& target) {
    const auto simple = [](DoorInputStatus status) -> DoorIntent {
        return {status, std::nullopt, std::nullopt};
    };
    if (requested != first_departure) return simple(DoorInputStatus::not_this_door);
    if (freshly_bound_pose.status != PoseStatus::verified || !freshly_bound_pose.pose) {
        return simple(DoorInputStatus::pose_unverified);
    }
    if (!target.resolved_target) return simple(DoorInputStatus::observation_missing);
    if (!*target.resolved_target) return simple(DoorInputStatus::target_missing);
    if (!target.priority_one_allows) return simple(DoorInputStatus::observation_missing);
    if (!*target.priority_one_allows) return simple(DoorInputStatus::defer_latest);
    if (!target.target_flags) return simple(DoorInputStatus::observation_missing);
    // 0x10 branch takes precedence over door-family bit 0x2.
    if ((*target.target_flags & 0x10u) != 0 || (*target.target_flags & 0x2u) == 0) {
        return simple(DoorInputStatus::different_action);
    }
    switch (target.neighbor) {
    case FirstDoorFacts::Neighbor::unobserved:
        return simple(DoorInputStatus::observation_missing);
    case FirstDoorFacts::Neighbor::another_leg:
        return simple(DoorInputStatus::different_action);
    case FirstDoorFacts::Neighbor::absent:
        return {DoorInputStatus::approach_only, first_door_approach, std::nullopt};
    case FirstDoorFacts::Neighbor::exact_first_leg:
        // Authored explicit time fields. These are not an additive delay or
        // a capture of the live Loader.dll-emitted runtime values.
        return {DoorInputStatus::request_paired_transition, first_door_approach, first_door_exit,
                first_arrival, first_destination, 18, 23};
    }
    return simple(DoorInputStatus::observation_missing);
}

} // namespace nfh::b84::rebuild::startup

#endif

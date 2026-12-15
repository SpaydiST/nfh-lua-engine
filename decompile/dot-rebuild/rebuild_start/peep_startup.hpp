#ifndef NFH_B84_PEEP_STARTUP_HPP
#define NFH_B84_PEEP_STARTUP_HPP

#include "../rebuild_timing/animation_timing.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string_view>
#include <utility>

namespace nfh::b84::rebuild::startup {

namespace timed = nfh::b84::rebuild::timing;

struct AssetPlacement {
    std::u16string_view room;
    std::int32_t x, y, layer;
};

// Verified metadata of the supplied modified archive. No coordinates are inferred
// from room offsets, and this value does not apply or move a host actor.
inline constexpr AssetPlacement supplied_peep_woody{u"room3", 364, 375, 4};
inline constexpr std::u16string_view default_target = u"anc";

enum class RoomEvidence { unknown, exact_name_absent, present };
enum class Signal {
    start_route_request, // intended name 'anc'; a successful movement is outside this adapter
    event_sfx_5,
    actor_message_4e7990_flag_0,
    normal_world_context,
    missing_idle_rng_observation
};

struct Hooks {
    std::function<void(Signal, timed::EntityId)> emit;
    std::function<std::uint32_t()> world_frame;
    // The host can provide the observed native range(2) result; absent data
    // are not substituted with a deterministic choice between 'idle1' and 'idle2'.
    std::function<std::optional<unsigned>()> idle_choice;
};

struct IntroEvidence {
    RoomEvidence destination = RoomEvidence::unknown;
    bool literal_peep_woody = false;
    // Caller confirms the expected action records; pass live durations separately.
    bool supplied_start_decline_actions = false;
    bool actor_has_no_used_object = false;
};

struct WoodyDurations {
    // All zeros are the legacy replay XML projection. Use the archive binder
    // for Loader.dll-emitted timings; these are job ticks, not wall time.
    std::int32_t decline = 0, start = 0, idle1 = 0, idle2 = 0;
};

struct IdleEligibility {
    bool actor_update_performed = false;
    bool is_woody = false;
    bool actor_has_no_used_object = false;
    bool is_tutorial_1_through_4 = false;
    // Caller confirms the expected idle action records.
    bool supplied_generic_idle_actions = false;
};

namespace detail {

using timed::Name;

inline void emit(const Hooks& hooks, Signal signal, timed::EntityId actor) {
    if (hooks.emit) hooks.emit(signal, actor);
}

inline timed::ActorJobQueue::Job self_use(timed::EntityId actor, Name begin, Name after,
                                          std::int32_t duration, timed::JobTraits traits) {
    return std::make_shared<timed::UseTimingJob>(
        actor, 0, false, traits,
        [actor, begin = std::move(begin), after = std::move(after), duration](bool) {
            timed::ResolvedAction entry;
            entry.object = actor;
            entry.actor_begin = begin;
            entry.actor_after = after;
            entry.duration = duration;
            return timed::ResolvedUsePhase{{std::move(entry)}, std::nullopt};
        });
}

class MissingRoomMove final : public timed::ActorJob {
public:
    explicit MissingRoomMove(timed::EntityId actor, std::int32_t decline)
        : timed::ActorJob({1, 2}), actor_(actor), decline_(decline) {}

    timed::Step run(timed::ActorJobQueue& jobs, timed::TimingHost&) override {
        if (failed_) return timed::Step::complete;
        // Exact target cannot be reached for the verified missing-room case.
        // 0x475c80 sets +0x16, non-immediately queues the Woody 'decline' UseJob.
        failed_ = true;
        jobs.push(self_use(actor_, std::u16string(u"decline"), std::u16string(u"ms2"), decline_, {1, 2}));
        return timed::Step::running;
    }

private:
    timed::EntityId actor_;
    std::int32_t decline_;
    bool failed_ = false;
};

class WalkToMissingRoom final : public timed::ActorJob {
public:
    explicit WalkToMissingRoom(timed::EntityId actor, std::int32_t decline)
        : timed::ActorJob({1, 2}), actor_(actor), decline_(decline) {}

    timed::Step run(timed::ActorJobQueue& jobs, timed::TimingHost& host) override {
        if (started_) return timed::Step::complete;
        started_ = true;
        // 0x4762e0 starts MoveJob through the immediate branch of 0x444d30,
        // even though the resolved-room lookup produced no result.
        jobs.queue_and_run_immediately(std::make_shared<MissingRoomMove>(actor_, decline_), host);
        return timed::Step::running;
    }

private:
    timed::EntityId actor_;
    std::int32_t decline_;
    bool started_ = false;
};

class WoodyIntro final : public timed::ActorJob {
public:
    WoodyIntro(timed::EntityId actor, Hooks hooks, WoodyDurations durations)
        : timed::ActorJob({0, 1}), actor_(actor), hooks_(std::move(hooks)), durations_(durations) {}
    timed::Step run(timed::ActorJobQueue& jobs, timed::TimingHost&) override {
        switch (state_) {
        case 0:
            state_ = 1;
            return timed::Step::running;
        case 1:
            // 0x4716f0: queue WalkToRoomJob, post event sound 5, then for Peep
            // post actor-tagged message vtable 0x4e7990 with byte +8 cleared.
            jobs.push(std::make_shared<WalkToMissingRoom>(actor_, durations_.decline));
            emit(hooks_, Signal::start_route_request, actor_);
            emit(hooks_, Signal::event_sfx_5, actor_);
            emit(hooks_, Signal::actor_message_4e7990_flag_0, actor_);
            state_ = 2;
            return timed::Step::running;
        case 2:
            jobs.push(self_use(actor_, std::u16string(u"start"), std::nullopt, durations_.start, {0, 2}));
            state_ = 3;
            return timed::Step::running;
        default:
            // 0x471570 -> World slot +0x20: assigns 'normal' to World+0x3c.
            // No animation named 'normal' is requested here.
            emit(hooks_, Signal::normal_world_context, actor_);
            return timed::Step::complete;
        }
    }

private:
    timed::EntityId actor_;
    Hooks hooks_;
    WoodyDurations durations_;
    unsigned state_ = 0;
};

class WoodyIdle final : public timed::ActorJob {
public:
    WoodyIdle(timed::EntityId actor, Hooks hooks, WoodyDurations durations)
        : timed::ActorJob({1, 1}), actor_(actor), hooks_(std::move(hooks)), durations_(durations) {}
    timed::Step run(timed::ActorJobQueue& jobs, timed::TimingHost&) override {
        const auto now = hooks_.world_frame();
        if (!anchor_) anchor_ = now;
        if (*anchor_ + 360u >= now) return timed::Step::running;

        const auto choice = hooks_.idle_choice ? hooks_.idle_choice() : std::nullopt;
        if (!choice || *choice > 1u) {
            // Deliberate evidence boundary rather than a guessed native RNG path.
            if (!signalled_missing_rng_) emit(hooks_, Signal::missing_idle_rng_observation, actor_);
            signalled_missing_rng_ = true;
            return timed::Step::running;
        }
        signalled_missing_rng_ = false;
        anchor_ = now;
        jobs.push(self_use(actor_, std::u16string(*choice == 0 ? u"idle1" : u"idle2"),
                           std::u16string(u"ms2"), *choice == 0 ? durations_.idle1 : durations_.idle2,
                           {1, 2}));
        return timed::Step::running;
    }

private:
    timed::EntityId actor_;
    Hooks hooks_;
    WoodyDurations durations_;
    std::optional<std::uint32_t> anchor_;
    bool signalled_missing_rng_ = false;
};

} // namespace detail

// The adapter can be installed from the actor-placement handler, not on arbitrary
// frames. It refuses to invent geometry when the exact target room actually exists.
inline bool install_peep_woody_intro(timed::ActorJobQueue& jobs, timed::EntityId actor,
                                     const IntroEvidence& evidence, Hooks hooks = {},
                                     WoodyDurations durations = {}) {
    if (durations.decline < 0 || durations.start < 0 || !evidence.literal_peep_woody || !evidence.supplied_start_decline_actions ||
        !evidence.actor_has_no_used_object ||
        evidence.destination != RoomEvidence::exact_name_absent) return false;
    jobs.push(std::make_shared<detail::WoodyIntro>(actor, std::move(hooks), durations));
    return true;
}

// Call once after the modeled actor update. Native 0x444db0 checks the actual
// queue size, not head nullness. It does not execute the newly appended idle job
// until the next eligible update.
inline bool queue_idle_if_eligible(timed::ActorJobQueue& jobs, timed::EntityId actor,
                                   const IdleEligibility& evidence, Hooks hooks,
                                   WoodyDurations durations = {}) {
    if (durations.idle1 < 0 || durations.idle2 < 0 || !evidence.actor_update_performed || !evidence.is_woody ||
        !evidence.actor_has_no_used_object || evidence.is_tutorial_1_through_4 ||
        !evidence.supplied_generic_idle_actions || jobs.size() != 0 || !hooks.world_frame) return false;
    jobs.push(std::make_shared<detail::WoodyIdle>(actor, std::move(hooks), durations));
    return true;
}

} // namespace nfh::b84::rebuild::startup

#endif

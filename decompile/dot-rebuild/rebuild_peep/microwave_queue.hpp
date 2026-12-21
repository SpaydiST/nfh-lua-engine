#pragma once

#include "microwave_reaction.hpp"
#include "../rebuild_timing/animation_timing.hpp"

#include <functional>

namespace nfh84::peep::microwave {
namespace jobs = nfh::b84::rebuild::timing;

struct Point {
    std::int32_t x{}, y{};
};
struct MotionFacts {
    // Supply registered world names and room-local points in the same room.
    std::string_view target, actorRoom, targetRoom;
    bool targetActive{};
    std::optional<Point> actorPoint, liveContact;
};
[[nodiscard]] std::optional<Point> movementDestination(Kind, const MotionFacts&) noexcept;

// Exact safe subset only. A nonempty nested stack needs the original slot
// checks, interruption callbacks and replacement handling; do not pretend
// it is safe merely because the active motion says "walk".
[[nodiscard]] inline bool safeAtStockHead(const jobs::ActorJobQueue& queue,
                                          const jobs::ActorJobQueue::Job& stockPeep,
                                          bool actorPaused) noexcept {
    return !actorPaused && stockPeep && queue.size() == 1 && queue.head() == stockPeep;
}

struct QueueBindings {
    // Gate on exact active dirty incarnation + stock actor identity. This
    // guard is tested on each continuation, not a way to fake a Use completion.
    std::function<bool()> matchesLiveTarget;
    std::function<bool(const jobs::TimingHost&)> matchesActor;
    // Create unstarted, actual child jobs; no effects during preparation.
    std::function<jobs::ActorJobQueue::Job(const Child&)> makeMovement;
    std::function<std::shared_ptr<jobs::UseTimingJob>(const Child&)> makeUse;
    std::function<jobs::ActorJobQueue::Job()> makePrelude;
    std::function<jobs::ActorJobQueue::Job(std::string_view, int, int)> makeReaction;
    // This deferred callback must identity-check and swap both active records.
    std::function<bool(std::string_view, std::string_view)> restore;
};

// Pure preparation: neither start a child nor resume the stock script here.
// The dispatcher sets stock Peep state to its saved resume only after this
// succeeds, then pushes the returned outer sequence as non-immediate.
[[nodiscard]] jobs::ActorJobQueue::Job buildReactionSequence(const Plan&, const QueueBindings&);
} // namespace nfh84::peep::microwave

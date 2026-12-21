#pragma once

#include "../rebuild_episodes/episode_states.hpp"
#include "../rebuild_timing/animation_timing.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string_view>

namespace nfh::b84::rebuild::peep_neighbor {
namespace jobs = nfh::b84::rebuild::timing;

enum class JobKind { enterAfterApproach, use, approach, reactionPrelude47b350,
                     trickReaction, removeAfterReaction, walkToRoom, restoreOrdinarySofa };
struct Request {
    JobKind kind{};
    std::string_view target;
    std::string_view actionOrFallback;
};
enum class Status { blockedByObservation, unsupportedBranch, unresolvedChild, wrongActor, dispatched };

struct Plan {
    Status status{Status::unsupportedBranch};
    nfh84::episodes::Peep next{};
    std::string_view cameraTopic; // message at 0x437f70, not a movement job
    std::array<Request,4> children{};
    std::size_t count{};
};

// This native presence query needs a resolved object record, but does not
// test its room or use a renderer/scene membership bit.
constexpr std::optional<bool> activeFromFlags(std::optional<std::uint32_t> flags) noexcept {
    return flags ? std::optional<bool>{(*flags & 0x20u) != 0} : std::nullopt;
}

// Pure plan projection. Only the stock Peep program's ordinary sofa/sit,
// bins/window, glue, fartbag, and return branches are modeled. No scoring here.
// Live state 2 uses 0x47a130: active normal wins even if alternate is also active.
// Without a normal observation, use the legacy fact-only branch projection.
Plan project(nfh84::episodes::Peep current, const nfh84::episodes::PeepFacts& facts,
             std::optional<bool> normalSofaActive = {}) noexcept;

// Persistent job seeded by the real actor factory, i.e. NOT a script step
// command. Resolve builds real jobs without side effects before dispatch. A
// missing child blocks the whole batch; a null job is never treated as success.
// The runtime owns all actor movement, action, callback and score effects.
class StockPeepJob final : public jobs::ActorJob {
public:
    using Observe = std::function<nfh84::episodes::PeepFacts()>;
    using Resolve = std::function<jobs::ActorJobQueue::Job(const Request&)>;
    using PublishTopic = std::function<void(std::string_view)>;
    using ChildBatch = std::array<jobs::ActorJobQueue::Job,4>;
    // Live integration passes a real GlueReactionRuntime batch materializer.
    // Once supplied, an unavailable glue batch does not fall back to resolving
    // individual, potentially synthetic reaction descriptors.
    using ResolveGlue = std::function<std::optional<ChildBatch>()>;
    using ResolveFartbag = std::function<std::optional<ChildBatch>()>;
    using ObserveNormalSofa = std::function<std::optional<bool>()>;
    struct ResolvedBranch {
        unsigned next, resume;
        std::string_view topic;
        jobs::ActorJobQueue::Job child;
    };
    using ResolveAntenna=std::function<std::optional<ResolvedBranch>(unsigned)>;

    StockPeepJob(jobs::EntityId actor, Observe observe, Resolve resolve, PublishTopic topic,
                 ResolveGlue resolveGlue = {}, ResolveFartbag resolveFartbag = {},
                 ObserveNormalSofa observeNormalSofa = {}, ResolveAntenna resolveAntenna = {});
    jobs::Step run(jobs::ActorJobQueue&, jobs::TimingHost&) override;

    const nfh84::episodes::Peep& state() const noexcept { return state_; }
    Status lastStatus() const noexcept { return status_; }
    // Called only by the owning World at the verified behavior-dispatch gate.
    void resumeForSharedBehavior() noexcept { nfh84::episodes::restoreForSharedBehavior(state_); }

private:
    jobs::EntityId actor_;
    nfh84::episodes::Peep state_{};
    Status status_ = Status::blockedByObservation;
    Observe observe_;
    Resolve resolve_;
    PublishTopic topic_;
    ResolveGlue resolveGlue_;
    ResolveFartbag resolveFartbag_;
    ObserveNormalSofa observeNormalSofa_;
    ResolveAntenna resolveAntenna_;
};
} // namespace nfh::b84::rebuild::peep_neighbor

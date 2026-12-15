#pragma once

#include "peep_stock_object_jobs.hpp"

namespace nfh::b84::rebuild::peep_neighbor {
struct FartbagSofaPair {
    SofaMarker ordinary;
    SofaMarker replacement;
};

enum class FartbagEventKind {
    preludeVisitor68, actorMessageB0, unresolvedPreludeCondition,
    useCompleted, award, extendCombo, eventSfx, musicCue, leaveCompleted,
    shoutTopic, resultDirty, restoredOrdinary
};
struct FartbagEvent {
    FartbagEventKind kind{};
    jobs::EntityId actor{};
    GlueIdentity replacement;
    std::string_view name;
    std::optional<ReactionAward> award;
    std::uint32_t numeric{}; // Combo duration or SFX ID.
    bool comboPreviouslyActive{};
};

class FartbagReactionRuntime {
public:
    virtual ~FartbagReactionRuntime() = default;
    // Both registered identities with actual room-local geometry and flags.
    virtual std::optional<FartbagSofaPair> sofaPair() const = 0;
    virtual std::optional<ComboObservation> combo() const = 0;
    virtual std::optional<bool> legacyPreludeFollowsActor(jobs::EntityId) const { return {}; }
    virtual jobs::ActorJobQueue::Job makeUse(const GlueUse&) = 0;
    // Atomic world mutation guarded by the two observed generations and
    // rooms. Restore the *retained ordinary pose/origin*, not the product
    // point; use native restore layer 1 and idle animation "ms"; retire the
    // variant but keep its world registration.
    virtual bool restoreOrdinarySofa(const FartbagSofaPair&) = 0;
    virtual void emit(const FartbagEvent&) = 0;
};

using FartbagJobBatch = std::array<jobs::ActorJobQueue::Job,4>;
// Pure preparation only. The stock scheduler must dispatch these children in
// order and keep runtime, sofa and scorer alive until canceled or drained.
[[nodiscard]] std::optional<FartbagJobBatch> buildFartbagReactionBatch(
    jobs::EntityId stockNeighborActor, FartbagReactionRuntime&, SofaUsage&, ReactionScorer&);
} // namespace nfh::b84::rebuild::peep_neighbor

#pragma once

#include "../rebuild_timing/animation_timing.hpp"
#include "reaction_scorer.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace nfh::b84::rebuild::peep_neighbor {
namespace jobs = nfh::b84::rebuild::timing;

struct GlueIdentity {
    jobs::EntityId object{};
    std::uint64_t incarnation{}; // runtime generation, prevents reusing stale queued bindings
    friend bool operator==(GlueIdentity a, GlueIdentity b) noexcept {
        return a.object == b.object && a.incarnation == b.incarnation;
    }
    friend bool operator!=(GlueIdentity a, GlueIdentity b) noexcept { return !(a == b); }
};
struct ComboObservation {
    std::uint32_t remaining{};       // World +0x70
    std::uint32_t defaultDuration{}; // World +0x84
};

enum class GlueEventKind {
    preludeVisitor68, actorMessageB0, unresolvedPreludeCondition,
    useCompleted, award, extendCombo, eventSfx, musicCue, shoutTopic,
    resultDirty, retired
};
struct GlueEvent {
    GlueEventKind kind{};
    jobs::EntityId actor{};
    GlueIdentity identity;
    std::string_view name;
    std::optional<ReactionAward> award;
    std::uint32_t numeric{}; // combo duration or SFX ID
    bool comboPreviouslyActive{};
};

struct GlueUse {
    jobs::EntityId actor{};
    jobs::EntityId target{};
    std::string_view objectName, actionName;
};

class GlueReactionRuntime {
public:
    virtual ~GlueReactionRuntime() = default;
    // The active exact-name product identity (including its placement lifetime).
    // If the original marker is inactive, keep it registered for ApproachJob;
    // this lookup is deliberately just for the active replacement.
    virtual std::optional<GlueIdentity> activeGlue() const = 0;
    virtual std::optional<ComboObservation> combo() const = 0;
    // Native 0x47b415 reads a byte of the Room+4 name pointer. A portable
    // runtime can report unknown rather than invent a room flag.
    virtual std::optional<bool> legacyPreludeFollowsActor(jobs::EntityId) const { return {}; }

    // Create the actual UseJob for the exact target and the stock actor, or
    // return null. Do not start it here, inject "finished", or fake its timing.
    virtual jobs::ActorJobQueue::Job makeUse(const GlueUse&) = 0;
    // Apply the native removal subset only if the incarnation still matches.
    // Keep typed identity, room and last point in the registered object map.
    virtual bool deactivateGlue(GlueIdentity) = 0;
    // Consume real-path event notifications; this bridge does not simulate the
    // renderer/audio/message sink. Do not reenter the actor queue from here.
    virtual void emit(const GlueEvent&) = 0;
};

using GlueJobBatch = std::array<jobs::ActorJobQueue::Job, 4>;
inline constexpr std::string_view gluedBinoculars = "kit/binoculars_glue";

// Resolve the stock Peep state-4 sequence's ordered four children together.
// This function itself does not affect the player, world, score or queue.
// The caller owns runtime/scorer lifetimes until all jobs are canceled/drained.
[[nodiscard]] std::optional<GlueJobBatch> buildGlueReactionBatch(
    jobs::EntityId stockNeighborActor, GlueReactionRuntime&, ReactionScorer&);
} // namespace nfh::b84::rebuild::peep_neighbor

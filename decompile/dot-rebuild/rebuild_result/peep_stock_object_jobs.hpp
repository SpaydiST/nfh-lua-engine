#pragma once

#include "../rebuild_timing/animation_timing.hpp"
#include "peep_glue_reaction.hpp" // shared typed actor/object/action request

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

namespace nfh::b84::rebuild::peep_neighbor {
namespace jobs = nfh::b84::rebuild::timing;

inline constexpr std::string_view ordinarySofaName = "lir/sofa";
inline constexpr std::string_view fartbagSofaName = "lir/sofa_fartbag";

struct SofaPosition {
    std::string room;
    jobs::Point point{};
    friend bool operator==(const SofaPosition& a, const SofaPosition& b) noexcept {
        return a.room == b.room && a.point.x == b.point.x && a.point.y == b.point.y;
    }
};
struct SofaMarker {
    jobs::EntityId object{};
    std::uint64_t incarnation{};
    std::uint32_t flags{}; // actual GLObject flags, including active 0x20
    SofaPosition contact, neighborOut;
};

class StockSofaRuntime {
public:
    virtual ~StockSofaRuntime() = default;
    virtual std::optional<SofaPosition> observeActor(jobs::EntityId) const = 0;
    virtual std::optional<SofaMarker> ordinarySofa() const = 0;
    // Inactive ordinary marker retains its authored room/contact; the live
    // replacement has its own position and may have a different exit point.
    virtual std::optional<SofaMarker> fartbagSofa() const { return {}; }
    virtual jobs::ActorJobQueue::Job makeApproach(jobs::EntityId, const SofaMarker&) = 0;
    virtual jobs::ActorJobQueue::Job makeUse(const GlueUse&) = 0;
    // Commit local relocation only if the expected live position still matches.
    // False means no change. Used binding is cleared at the same job boundary.
    virtual bool setActorPosition(jobs::EntityId, const SofaPosition& expected, const SofaPosition& target) = 0;
    // Caller owns the real actor flag. This must not alter other flags.
    virtual void setActorBit4(jobs::EntityId, bool) = 0;
};

enum class SofaPhase { free, approaching, entering, seated, usingSeat, leaving };
enum class SofaBlock { none, wrongActor, missingObject, moved, wrongPhase, unresolvedChild, relocateFailed };

// Scoped to the stock neighbor in one run. Used name is only updated by
// executed jobs. All built jobs share this state; runtime outlives the queue.
class SofaUsage {
public:
    SofaUsage(jobs::EntityId stockNeighborActor, StockSofaRuntime&);

    [[nodiscard]] jobs::ActorJobQueue::Job enterAfterApproach();
    [[nodiscard]] jobs::ActorJobQueue::Job sit(std::string_view action);
    [[nodiscard]] jobs::ActorJobQueue::Job leave();
    // Native nested leave uses the named replacement and clears an existing
    // used-sofa binding even if that binding was made before replacement.
    bool readyForFartbag(GlueIdentity replacement) const;
    [[nodiscard]] jobs::ActorJobQueue::Job prepareFartbagLeave(GlueIdentity replacement);
    using MoveFactory = std::function<jobs::ActorJobQueue::Job()>;
    // Use this overload when constructing the child reserves movement state.
    [[nodiscard]] jobs::ActorJobQueue::Job leaveBefore(MoveFactory makeMove,bool ordinaryStockApproach=false);
    [[nodiscard]] jobs::ActorJobQueue::Job leaveBefore(jobs::ActorJobQueue::Job move);

    SofaPhase phase() const noexcept;
    SofaBlock blocker() const noexcept;
    std::optional<jobs::EntityId> usedObject() const noexcept;
    std::string_view usedObjectName() const noexcept;

private:
    [[nodiscard]] jobs::ActorJobQueue::Job createLeave(
        std::optional<GlueIdentity> replacement, jobs::ActorJobQueue::Job preparedUse);
    struct State;
    std::shared_ptr<State> state_;
};
} // namespace nfh::b84::rebuild::peep_neighbor

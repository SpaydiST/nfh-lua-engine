#ifndef NFH_B84_STOCK_PEEP_NEIGHBOR_HPP
#define NFH_B84_STOCK_PEEP_NEIGHBOR_HPP

#include "actor_motion.hpp"
#include "interaction_reach.hpp"
#include "../rebuild_timing/animation_timing.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

namespace nfh::b84::motion {

namespace nt = rebuild::timing;
struct StockNeighborGoal {
    std::string room;
    std::optional<routing::Point> contact; // Empty means room-only native goal.
};
enum class StockNeighborPhase { idle, queued, walking, waiting_for_door, roomless, arrived, failed };
enum class StockNeighborFailure { none, no_route, unavailable_door, missing_speed, invalid_lease, pose_mismatch, abandoned };

struct StockNeighborSnapshot {
    std::optional<std::string> room;
    routing::Point position;
    nt::Name animation;
    StockNeighborPhase phase;
    StockNeighborFailure failure;
    std::optional<routing::Point> target;
    MoveMode mode = MoveMode::normal;
};

// Lookup returns the actual word for a known, correctly placed door; nullopt
// is unknown, not inactive. The sampled graph never assumes activity.
using NeighborDoorFlags = std::function<std::optional<std::uint32_t>(std::string_view door, std::string_view room)>;
struct NeighborDoorLease {
    nt::EntityId departure, arrival;
    // Must retain a host-owned reservation until destruction. A null handle is
    // invalid. The host can keep shared data alive with the deleter's capture.
    std::shared_ptr<void> reservation;
};
using NeighborDoorLeaseProvider = std::function<std::optional<NeighborDoorLease>(const AuthoredDoorLeg&, nt::EntityId)>;

class StockNeighborApproachJob;

// Narrow Build 84 Peep adapter for the canonical `neighbor`. The host owns the
// outer routine, actor's head-queue scheduling and world observations. It may
// queue repeated goals on this same actor; do not make a new binding per phase.
class StockPeepNeighbor {
public:
    [[nodiscard]] static std::optional<StockPeepNeighbor> bind(const nfh84::config::Layout&,
        const nfh84::assets::ObjectIndex& generic, const nfh84::assets::ObjectIndex& episode);
    StockPeepNeighbor(StockPeepNeighbor&&) noexcept = default;
    StockPeepNeighbor& operator=(StockPeepNeighbor&&) noexcept = default;
    StockPeepNeighbor(const StockPeepNeighbor&) = delete;
    StockPeepNeighbor& operator=(const StockPeepNeighbor&) = delete;

    [[nodiscard]] StockNeighborSnapshot snapshot() const;
    // Call from TimingHost::set_animation for this actor; clears on null.
    // Returns false if the name cannot be represented by this ASCII subset.
    bool setScheduledPose(const nt::Name&);
    // The host checks that the live target/engagement are authentic. This
    // applies only the two supplied Peep sofa exits in lir, not arbitrary
    // target coordinates or room changes. Only call at the native Leave edge.
    bool applySofaLeave(std::string_view target, routing::Point expectedActorPosition,
                        routing::Point observedObjectAnchor);
    // Portable stock callback subset of 0x479660 on a stable actor. Both
    // accepted native values have complete speed rows; no other mode is guessed.
    bool setNativeMotionMode(std::uint32_t mode) noexcept;
    // Explicit named hotspots, not fallback anchors; authored markers
    // intentionally survive replacement of a live target.
    [[nodiscard]] std::optional<AuthoredApproach> authoredContact(std::string_view name) const;
    // Plan from current room/position when first run. Called at most once per
    // outstanding job; a dropped job releases any held lease. For current-room
    // goals, no door lookup or lease callback is required. An empty lease while
    // both active bits remain set leaves a pending (not successful) job.
    [[nodiscard]] nt::ActorJobQueue::Job makeApproach(StockNeighborGoal, nt::EntityId,
        NeighborDoorFlags = {}, NeighborDoorLeaseProvider = {});

private:
    struct State;
    friend class StockNeighborApproachJob;
    explicit StockPeepNeighbor(std::shared_ptr<State> state) : state_(std::move(state)) {}
    std::shared_ptr<State> state_;
};

} // namespace nfh::b84::motion
#endif

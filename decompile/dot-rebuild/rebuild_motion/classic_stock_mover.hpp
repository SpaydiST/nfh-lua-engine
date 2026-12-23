#pragma once

#include "stock_peep_neighbor.hpp" // shared goal/snapshot and door lease contracts
#include "../rebuild_bnd/bnd.hpp"

namespace nfh::b84::motion {

// Actual World record supplied by the host. A retained used/marker record
// may be inactive. Shape and authored room are checked by the mover; the host
// must check World identity, generation and activity when the caller needs it.
struct ClassicStockTarget {
    std::string name, room;
    routing::Point anchor;
};

class ClassicStockApproachJob;
class ClassicStockMover {
public:
    [[nodiscard]] static std::optional<ClassicStockMover> bind(
        const nfh::bnd::Archive&, std::string_view stage);
    // Same walking, door and Use jobs for any classic house, bound to the
    // level's own files: every neighbor hotspot, door link and speed row.
    // The room of a target is the one its live record reports. `why` names
    // the first authored fact that stopped the binding.
    [[nodiscard]] static std::optional<ClassicStockMover> bindGeneral(
        const nfh::bnd::Archive&, std::string_view stage, std::string* why = nullptr);
    ClassicStockMover(ClassicStockMover&&) noexcept = default;
    ClassicStockMover& operator=(ClassicStockMover&&) noexcept = default;
    ClassicStockMover(const ClassicStockMover&) = delete;
    ClassicStockMover& operator=(const ClassicStockMover&) = delete;

    [[nodiscard]] StockNeighborSnapshot snapshot() const;
    bool setScheduledPose(const nt::Name&);
    // Narrow native +0x38 mode write. Sofa alone has mrwc (3); Pie alone
    // has piewalk (6). The host resets 6 to 0 at Pie state 6 before cream.
    bool setNativeMotionMode(std::uint32_t) noexcept;
    [[nodiscard]] std::optional<AnimationSpeed> authoredSpeed(std::string_view) const;
    [[nodiscard]] std::optional<AuthoredApproach> authoredContact(std::string_view) const;
    [[nodiscard]] std::optional<AuthoredApproach> liveContact(const ClassicStockTarget&) const;
    // GoToObjX preserves the actor's current Y and uses the named target X,
    // unlike a floor click. Returns no request for a different room.
    [[nodiscard]] std::optional<StockNeighborGoal> goToObjectX(const ClassicStockTarget&) const;
    [[nodiscard]] std::optional<AuthoredDoorLeg> authoredLeg(std::string_view from,
                                                             std::string_view to) const;

    // Mode 6 is bounded to local KIT point goals; no carrying through doors.
    [[nodiscard]] nt::ActorJobQueue::Job makeApproach(StockNeighborGoal, nt::EntityId,
        NeighborDoorFlags = {}, NeighborDoorLeaseProvider = {});
    // Only after the owner has proved an interruptible queue prefix and
    // prepared its replacement. Rejects a different leaf or any door phase.
    [[nodiscard]] bool interruptLocalWalk(const nt::ActorJobQueue::Job& current) noexcept;
    // EnterJob itself doesn't reposition the actor. Validate the already
    // reached marker, selected target/room and native Enter definition before
    // the host performs the actual engagement and timed Use. A native fallback
    // may use the retained base marker even when its own hotspot differs.
    [[nodiscard]] bool canEnter(const AuthoredApproach& reachedMarker,
                                const ClassicStockTarget& selected) const;
    // At the Leave edge the host confirms actual engagement (its record may
    // be retained/inactive). Auto-Leave uses the engaged record. An explicit
    // native LeaveJob may instead name the same authored object's base form.
    // This writes only neighbor_out of the LeaveJob subject, before timed Use.
    bool applyLeave(const ClassicStockTarget& used);
    bool applyLeave(const ClassicStockTarget& engaged, const ClassicStockTarget& leaveTarget);
    // General binding only. Steps to neighbor_out where the object has one.
    bool leaveAt(const ClassicStockTarget& used);
    // World::setObjectRoomAndNotify + setObjectPositionAndNotify (0x462ca0).
    bool relocate(std::string_view room, routing::Point position);

private:
    struct State;
    friend class ClassicStockApproachJob;
    explicit ClassicStockMover(std::shared_ptr<State> s) : state_(std::move(s)) {}
    std::shared_ptr<State> state_;
};

} // namespace nfh::b84::motion

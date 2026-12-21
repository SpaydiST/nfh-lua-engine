#pragma once
#include "../rebuild_motion/interaction_reach.hpp"
#include <optional>
#include <string>
#include <utility>
namespace nfh::rebuild {
enum class DoorGate { ready, observation_missing, wrong_position, engaged, inactive, busy, pending };
struct DoorObservation {
    std::string room;
    b84::routing::Point actorPosition;
    // Runtime-observed flags, not inferred from doorleft/doorright XML.
    std::optional<std::uint32_t> departureFlags, arrivalFlags;
    std::optional<bool> actorUsingObject;
};
enum class DoorPhase { idle, enter_pending, leave_pending };
struct DoorTransfer {
    std::string departure, arrival, newRoom;
    b84::routing::Point exit;
};
// Conservative host handshake for the supported successful path, NOT a full
// native WalkToRoomJob. A scheduler must execute and attest enter/leave;
// the data pair's timing alone never causes a room change.
class DoorHandshake {
public:
    explicit DoorHandshake(b84::motion::AuthoredDoorLeg authored) : authored_(std::move(authored)) {}
    DoorGate begin(const DoorObservation& observation) {
        if(phase_!=DoorPhase::idle)return DoorGate::pending;
        const auto gate=check(observation);
        if(gate==DoorGate::ready)phase_=DoorPhase::enter_pending;
        return gate;
    }
    const b84::motion::AuthoredDoorLeg& authored() const noexcept { return authored_; }
    DoorPhase phase() const noexcept { return phase_; }
    // Success instructs the host to reserve both endpoints, relocate at the
    // actor_out coordinate and queue the target leave action. No side effect.
    std::optional<DoorTransfer> onEnterFinished(const DoorObservation& fresh,
                                                bool observedEnterCompletion) {
        if(phase_!=DoorPhase::enter_pending || !observedEnterCompletion || check(fresh)!=DoorGate::ready)
            return std::nullopt;
        DoorTransfer transfer{authored_.departure.name,authored_.arrival.name,
                              authored_.arrival.room,authored_.arrival.exit};
        phase_=DoorPhase::leave_pending;
        return transfer;
    }
    // Success authorizes releasing the host's reservation, if still owned by
    // this transfer. Door flags themselves are never written here.
    bool onLeaveFinished(bool observedLeaveCompletion) noexcept {
        if(phase_!=DoorPhase::leave_pending||!observedLeaveCompletion)return false;
        phase_=DoorPhase::idle;return true;
    }
private:
    DoorGate check(const DoorObservation& x) const noexcept {
        if(x.room!=authored_.departure.room||x.actorPosition!=authored_.departure.approach)
            return DoorGate::wrong_position;
        if(!x.departureFlags||!x.arrivalFlags||!x.actorUsingObject)
            return DoorGate::observation_missing;
        if(*x.actorUsingObject)return DoorGate::engaged;
        // A conservative development gate, not a reconstruction of every
        // native route/encounter branch. 0x20 active; 0x08 busy.
        if(!(*x.departureFlags&0x20u)||!(*x.arrivalFlags&0x20u))return DoorGate::inactive;
        if((*x.departureFlags|*x.arrivalFlags)&0x08u)return DoorGate::busy;
        return DoorGate::ready;
    }
    b84::motion::AuthoredDoorLeg authored_;
    DoorPhase phase_=DoorPhase::idle;
};
}

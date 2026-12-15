#include "door_handshake.hpp"
#include <cassert>
#include <iostream>

int main(){
    using namespace nfh::rebuild;
    DoorHandshake a({{"a/b","a",{9,9},{12,15},{10,15},{}},
                     {"b/a","b",{31,25},{32,26},{33,26},{}},1000});
    assert(a.begin({"a",{12,15},{},{},false})==DoorGate::observation_missing);
    assert(a.begin({"a",{12,15},0x20,0x20,true})==DoorGate::engaged);
    assert(a.begin({"a",{12,15},0x20,0,false})==DoorGate::inactive);
    assert(a.begin({"a",{12,15},0x20,0x28,false})==DoorGate::busy);
    assert(a.begin({"b",{12,15},0x20,0x20,false})==DoorGate::wrong_position);
    assert(a.begin({"a",{12,16},0x20,0x20,false})==DoorGate::wrong_position);
    const DoorObservation valid{"a",{12,15},0x20,0x20,false};
    assert(a.begin(valid)==DoorGate::ready && a.phase()==DoorPhase::enter_pending);
    assert(a.begin(valid)==DoorGate::pending);
    assert(!a.onEnterFinished(valid,false));
    assert(!a.onLeaveFinished(true));
    assert(!a.onEnterFinished({"a",{12,15},0x28,0x20,false},true));
    assert(a.phase()==DoorPhase::enter_pending);
    const auto transfer=a.onEnterFinished(valid,true);
    assert(transfer && transfer->newRoom=="b" && transfer->departure=="a/b" && transfer->arrival=="b/a");
    assert((transfer->exit==nfh::b84::routing::Point{33,26}));
    assert(a.phase()==DoorPhase::leave_pending && !a.onEnterFinished(valid,true));
    assert(!a.onLeaveFinished(false) && a.onLeaveFinished(true) && a.phase()==DoorPhase::idle);
    std::cout<<"Explicit live gate, order and no stale/missing-observation teleport verified\n";
}

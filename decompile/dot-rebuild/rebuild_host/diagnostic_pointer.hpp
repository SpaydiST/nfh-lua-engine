#pragma once
#include "diagnostic_actions.hpp"
#include "host_media.hpp"
#include <cstdint>

namespace nfh::rebuild {
// 0x407ee3..0x407f08, Input+0x58. Called on ordinary left releases
// *after* GUI and focus ownership, *before* finding a target. The original
// compares an unsigned wrapping sum, not a time difference.
class LeftWorldReleaseGate {
public:
    bool accept(std::uint64_t scene,std::uint32_t now,std::uint32_t interval) noexcept {
        if(scene_!=scene){scene_=scene;last_=0;}
        if(static_cast<std::uint32_t>(last_+interval)>now)return false;
        last_=now;
        return true;
    }
private:
    std::uint64_t scene_=0;
    std::uint32_t last_=0;
};

enum class WorldButton { left, right };
struct FloorMove {
    b84::routing::Point roomLocal;
    FloorPace pace;
};
// Only after picking with the *full* point: GoToPosMsg +0x0c/+0x10 and +0x14,
// door=0. The receiver at 0x43fba5 substitutes path1.y, not cursor Y.
constexpr FloorMove floorMove(scene_media::PointI local,WorldButton button) noexcept {
    return {{local.x,0},button==WorldButton::right?FloorPace::sneak:FloorPace::walk};
}

// 4077cc..4077e6: get then clear the HUD slot even if validation fails.
// This consumes no stock. Run only on a world release accepted by the UI,
// camera and debounce gates; never let a string_view dangle after clearing.
inline std::string takeWorldSelection(const RunSession& s,std::string& slot) {
    std::string held;
    held.swap(slot);
    if(!held.empty() && s.heldItem(held)<=0)held.clear();
    return held;
}

enum class DiagnosticPointerResult { unavailable, ambiguous, no_action, walk, action, illegal };
struct DiagnosticPointerDispatch {
    DiagnosticPointerResult result;
    std::string label;
};

inline DiagnosticPointerDispatch dispatchDiagnosticPointer(RunSession& s,const HostMedia& media,
        scene_media::PointI local,std::string_view selectedItem={},WorldButton button=WorldButton::left) {
    using Result=DiagnosticPointerResult;
    using Status=HostMedia::PointerTarget::Status;
    const auto* actor=s.actor();
    const auto* room=s.data().observedRoom();
    if(!media.boundTo(s) || !actor || !actor->actor() || !room || actor->room()!=room->name ||
       s.startupPending() || s.terminalReport())return {Result::unavailable,{}};
    const auto h=media.pointerTarget(local);
    switch(h.status) {
    case Status::unavailable:return {Result::unavailable,{}};
    case Status::ambiguous:return {Result::ambiguous,{}};
    case Status::object: {
        const auto row=diagnosticClickAction(s,h.object,selectedItem);
        if(row && dispatchDiagnosticAction(s,*row,button==WorldButton::right?FloorPace::sneak:FloorPace::walk))return {Result::action,row->label};
        break;
    }
    case Status::floor:
        if(selectedItem.empty() && s.hidePhase()!=b84::motion::HidePhase::inside){
            const auto request=floorMove(local,button);
            if(s.clickWalk(request.roomLocal,request.pace))return {Result::walk,{}};
        }
        break;
    case Status::none:break;
    }
    return {Result::no_action,{}};
}
}

#pragma once
#include "diagnostic_actions.hpp"
#include "host_media.hpp"

namespace nfh::rebuild {
enum class DiagnosticPointerResult { unavailable, ambiguous, no_action, walk, action };
struct DiagnosticPointerDispatch {
    DiagnosticPointerResult result;
    std::string label;
};

inline DiagnosticPointerDispatch dispatchDiagnosticPointer(RunSession& s,const HostMedia& media,
        scene_media::PointI local,std::string_view selectedItem={}) {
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
        if(row && dispatchDiagnosticAction(s,*row))return {Result::action,row->label};
        break;
    }
    case Status::floor:
        if(selectedItem.empty() && s.hidePhase()!=b84::motion::HidePhase::inside && s.clickWalk({local.x,local.y}))
            return {Result::walk,{}};
        break;
    case Status::none:break;
    }
    return {Result::no_action,{}};
}
}

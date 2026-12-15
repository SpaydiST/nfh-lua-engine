#pragma once
#include "episode_ui.hpp"
#include "diagnostic_actions.hpp"

namespace nfh::rebuild::ui {
// Read the same model for drawing and input; never advance the clock or
// calculate an independent game score from item installations.
inline Snapshot snapshot(State& state,const RunSession& session,const std::string& notice) {
    Snapshot out;
    out.stage=session.data().activeId();
    out.status=notice;
    if(state.page==Page::options || state.page==Page::title ||
       state.page==Page::splash || state.page==Page::credits)return out;
    if(state.page==Page::selection || state.page==Page::pause) {
        if(out.status.empty())out.status=state.page==Page::selection?
            "Enter: play   O: options   Esc: main menu   F2: diagnostics":
            "Esc: resume   R: restart   O: options";
        return out;
    }
    // A terminal dialog covers the play field, not the HUD. Carry the
    // same bindings, inventory and frozen clock into the terminal frame.
    const auto& timer=session.sceneTimers();
    out.time=ui::timer(timer.elapsed,timer.limit);
    out.items=nfh::rebuild::diagnosticItems(session);
    out.bindings=session.bindings();
    state.reconcile(out.items);
    if(const auto* report=session.terminalReport(); report && session.resultReady()) {
        using Save=nfh::b84::rebuild::StageSaveStatus;
        using Mode=nfh84::rules::Mode;
        const auto& notice=report->notice;
        out.points=notice.quota;out.tricks=notice.distinctTricks;
        out.outcome=notice.won?"success":notice.mode==Mode::timeout?"timeover":"failed";
        out.status=notice.mode==Mode::caught?"Caught.":"";
        const auto appendStatus=[&](const std::string& value){
            if(!out.status.empty())out.status+=' ';
            out.status+=value;
        };
        if(report->save==Save::failed)appendStatus("Could not save result: "+report->saveError);
        if(report->save==Save::written)appendStatus("Result saved.");
        if(report->save==Save::no_directory||report->save==Save::no_profile)appendStatus("Result not saved.");
        return out;
    }
    const auto score=[&](const auto& n){out.points=n.points;out.tricks=n.count;};
    if(const auto n=session.stockNeighbor())score(*n);
    else if(const auto n=session.mailNeighbor())score(*n);
    else if(const auto n=session.sofaNeighbor())score(*n);
    if(state.mouse.hot.command==Command::item)out.status=state.mouse.hot.name;
    else if(!state.selectedItem.empty())out.status="Use "+state.selectedItem+" with ...";
    else if(!session.walkPacerEnabled())out.status="Paused. Space: run   F6: step   Esc: menu";
    else if(out.status.empty())out.status="Click: move / use    Right-click: actions    Esc: menu";
    return out;
}
} // namespace nfh::rebuild::ui

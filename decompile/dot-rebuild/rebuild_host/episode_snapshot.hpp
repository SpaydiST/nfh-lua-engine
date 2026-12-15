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
    out.status.clear(); // Debug messages belong to the separate developer view.
    // A terminal dialog covers the play field, not the HUD. Carry the
    // same bindings, inventory and frozen clock into the terminal frame.
    const auto& timer=session.sceneTimers();
    out.time=ui::timer(timer.elapsed,timer.limit);
    out.items=nfh::rebuild::diagnosticItems(session);
    out.bindings=session.bindings();
    out.neighborTopic=session.neighborTopic();
    const auto wrong=session.activeWrongThought();
    out.wrongThought=!wrong.empty();
    out.lookTarget=out.wrongThought?wrong:session.activeLookDescription();
    state.reconcile(out.items);
    if(const auto* report=session.terminalReport(); report && session.resultReady()) {
        using Mode=nfh84::rules::Mode;
        const auto& notice=report->notice;
        out.points=notice.quota;out.tricks=notice.distinctTricks;
        out.outcome=notice.won?"success":notice.mode==Mode::timeout?"timeover":"failed";
        return out;
    }
    const auto score=[&](const auto& n){out.points=n.points;out.tricks=n.count;};
    if(const auto n=session.stockNeighbor())score(*n);
    else if(const auto n=session.mailNeighbor())score(*n);
    else if(const auto n=session.sofaNeighbor())score(*n);
    return out;
}
} // namespace nfh::rebuild::ui

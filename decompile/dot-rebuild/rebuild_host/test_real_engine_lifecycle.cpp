#include "diagnostic_pointer.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error The engine lifecycle checks require assertions.
#endif

namespace {
using namespace nfh::rebuild;
using Hide=nfh::b84::motion::HidePhase;
using Point=nfh::b84::routing::Point;

void until(RunSession& s,unsigned end) {
    assert(s.sceneFrame()<=end);
    while(s.sceneFrame()<end) {
        const auto frame=s.sceneFrame();
        s.advanceScene();
        assert(s.sceneFrame()==frame+1 && !s.terminalReport());
    }
}

unsigned count(const RunSession& s,TraceKind kind) {
    return static_cast<unsigned>(std::count_if(s.trace().begin(),s.trace().end(),
        [kind](const TraceRow& r){return r.kind==kind;}));
}

void leaseIdentity(const RunSession& s) {
    auto doors=LiveDoors::load(s.data().active()->layout);
    assert(doors && doors->reserve("anc/kit","kit/anc",1) && doors->reserve("anc/toi","toi/anc",1));
    // A caller retaining two reservations cannot splice their endpoints.
    assert(!doors->release("anc/kit","toi/anc",1) && !doors->release("kit/anc","anc/toi",1));
    assert(!doors->release("anc/kit","kit/anc",2) && !doors->reserve("kit/anc","anc/kit",2));
    for(auto key:{"anc/kit","kit/anc","anc/toi","toi/anc"})assert(doors->busy(key));
    assert(doors->release("kit/anc","anc/kit",1));
    assert(!doors->release("anc/kit","kit/anc",1) && doors->reserve("kit/anc","anc/kit",2));
    assert(!doors->release("kit/anc","anc/kit",1));
    assert(doors->release("anc/toi","toi/anc",1) && doors->release("anc/kit","kit/anc",2));
    for(auto key:{"anc/kit","kit/anc","anc/toi","toi/anc"})assert(!doors->busy(key));
}

void pacedInput(RunSession& s,const std::filesystem::path& data) {
    assert(s.openStage("level_peep")==OpenStage::opened);
    auto media=HostMedia::bind(s,data);
    assert(media);
    auto ready=media->synchronize();
    assert(ready && *ready && ready->journal.size()==s.activations().size());
    std::uint8_t pixel[4]{};
    // No alpha policy required: this probe follows the clocks and cues only.
    scene_media::PlaybackDraw pass{true,{0,0},{1,1},{pixel,sizeof pixel,0,4},{0,0,1,1}};
    unsigned steps=0,declines=0;
    std::uint32_t now=1000;
    s.enableWalkPacer(now);
    assert(!s.pollWalk(now+83) && !s.sceneFrame());
    for(unsigned frame=1;frame<=35;++frame) {
        now+=1000; // A delayed timer advances once, including non-walk ticks.
        const auto before=s.activations().size();
        assert(!s.pollWalk(now) && s.sceneFrame()==frame);
        assert(!s.pollWalk(now) && s.sceneFrame()==frame);
        auto update=media->synchronize();
        assert(update && *update && update->journal.size()==s.activations().size()-before);
        const auto draw=media->draw(pass);
        assert(draw && *draw);
        const auto v=std::find_if(draw->frames.begin(),draw->frames.end(),
            [](const auto& r){return r.instance=="woody";});
        assert(v!=draw->frames.end() && v->frame);
        // The start animation begins before control returns (frame 33);
        // its final frame must hold without replaying the step cue.
        const auto clip=frame<4 || frame==23 ? "ms2" : frame<23 ? "decline" : "start";
        const auto index=frame<4 ? frame-1 : frame<23 ? frame-4 : frame==23 ? 0u : std::min(frame-24,8u);
        assert(v->frame->clip==clip && v->frame->index==index);
        for(const auto& cue:draw->cues)if(cue.instance=="woody") {
            if(media->hasSoundArchive())assert(cue.pcm);
            if(cue.member=="sfx/wod_step2a.wav") {
                assert(frame==26);
                ++steps;
            } else {
                assert(cue.member=="sfx/wod_nono.wav" && frame==(declines ? 16u : 4u));
                ++declines;
            }
        }
        const auto unchanged=media->synchronize();
        assert(unchanged && *unchanged && unchanged->journal.empty());
        auto repaint=pass;
        repaint.advance=false;
        const auto still=media->draw(repaint);
        assert(still && *still && still->cues.empty());
    }
    assert(steps==1 && declines==2);
    assert(std::count_if(s.soundRequests().begin(),s.soundRequests().end(),
        [](const auto& r){return r.event==5u;})==1);
    s.disableWalkPacer();
    assert(!s.pollWalk(now+10000) && s.sceneFrame()==35);
    using Result=DiagnosticPointerResult;
    assert(dispatchDiagnosticPointer(s,*media,{450,420}).result==Result::walk);
    assert(s.advanceWalkOnce() && s.actor()->target());
    const auto old=s.actor()->target();
    assert(s.edgeWalk(false) && s.actor()->target() && s.actor()->target()!=old);
    const auto goal=*s.actor()->target();
    const auto serial=s.sceneSerial();
    assert(s.openStage("missing")==OpenStage::not_in_catalog);
    assert(s.sceneSerial()==serial && s.actor()->target()==goal && media->boundTo(s));
    for(unsigned i=0;i<100 && s.actor()->target();++i)assert(s.advanceWalkOnce());
    assert(!s.actor()->target() && s.actor()->actor()->location.position==goal);
    const auto frame=s.sceneFrame();
    assert(!s.advanceWalkOnce() && s.sceneFrame()==frame && count(s,TraceKind::path_request)==2);
}

void cancelledJobs(RunSession& s) {
    const auto restart=[&]{
        const auto old=s.sceneSerial();
        assert(s.openStage("level_mail")==OpenStage::opened);
        assert(s.sceneSerial()==old+1 && !s.sceneFrame() && !s.walkPacerEnabled());
        assert(s.startupPending() && !s.arkCommandPending() && !s.doorCommandPending() &&
               !s.hideCommandPending() && !s.combineCommandPending() && s.hidePhase()==Hide::free);
        assert(s.trace().size()==1 && s.trace()[0].kind==TraceKind::stage_open);
        assert(!s.doorBusy("anc/fro") && !s.doorBusy("fro/anc") && !s.doorBusy("anc/kit"));
        assert(diagnosticItems(s).empty() && diagnosticActions(s).empty());
    };
    restart();
    leaseIdentity(s);
    until(s,22);
    assert(s.doorBusy("anc/fro") && s.doorBusy("fro/anc") && !s.classicWoody()->room);
    restart(); // The classic intro has a live door child and a lease.
    until(s,56);
    assert(s.inspectRoom("kit") && !s.useNamedHideout() && !s.hideCommandPending());
    assert(s.inspectRoom("anc") && s.useNamedHideout());
    for(unsigned i=0;i<100 && s.hideCommandPending();++i)s.advanceScene();
    assert(s.hidePhase()==Hide::inside && !s.inspectRoom("kit"));
    const auto leave=diagnosticClickAction(s,"anc/wardrobe");
    assert(leave && leave->kind==DiagnosticActionKind::leave && dispatchDiagnosticAction(s,*leave));
    assert(s.hideCommandPending());

    std::optional<DiagnosticAction> previous;
    for(const unsigned stop:{75u,94u,116u,132u,133u}) {
        restart();
        until(s,56);
        assert(diagnosticItems(s).empty() && s.activeMailObject("anc/mailbox")==true);
        if(previous)assert(previous->frame==s.sceneFrame() && !dispatchDiagnosticAction(s,*previous));
        previous=diagnosticClickAction(s,"anc/ark");
        assert(previous && dispatchDiagnosticAction(s,*previous) && !s.useNamedArk());
        until(s,std::min(stop,95u));
        assert(count(s,TraceKind::ark_transfer)==(stop>=94 ? 1u : 0u));
        assert(s.heldItem("mousetrap")==int(stop>=94));
        if(stop<95) {
            assert(s.arkCommandPending());
            continue; // Before transfer, or after transfer before the parent finalizes.
        }
        assert(!s.arkCommandPending() && s.combineNamed("anc/mailbox","mousetrap"));
        until(s,stop);
        assert(count(s,TraceKind::combine_started)==1 && !s.combineNamed("anc/mailbox","mousetrap"));
        assert(s.combineCommandPending()==(stop<133) && s.heldItem("mousetrap")==int(stop<133));
        assert(count(s,TraceKind::combine_committed)==(stop==133 ? 1u : 0u));
        assert(s.activeMailObject("anc/mailbox")==(stop<133));
        s.enableWalkPacer(1000);
    }
    until(s,145);
    assert(!s.heldItem("mousetrap") && count(s,TraceKind::combine_committed)==1);
    restart();
}

// Reverse of test_real_pie_door_contention: Woody waits behind the stock
// neighbor. Neither the reservation nor either pose is injected by the test.
void playerWait(RunSession& s) {
    for(bool complete:{false,true}) {
        assert(s.openDiagnosticPie()==OpenStage::opened);
        assert(!s.doorBusy("anc/kit") && !s.doorBusy("kit/anc"));
        until(s,100);
        assert(s.walkToInteraction("anc/kit"));
        until(s,443);
        assert(!s.pieNeighbor()->actor.room && s.doorBusy("anc/kit"));
        assert(s.actor()->actor()->animation=="ms0" && s.routeToAdjacentRoom("kit"));
        const Point approach=s.actor()->actor()->location.position;
        until(s,444); // First immediate walk to the current point retains the parent.
        assert(s.actor()->actor()->animation=="ms0");
        const auto first=s.activations().size();
        for(unsigned f=445;f<=466;++f) {
            until(s,f);
            assert(s.doorCommandPending() && !s.inDoorPair() && !s.clickWalk({100,390}));
            assert(s.actor()->room()=="anc" && s.actor()->actor()->location.position==approach);
            assert(s.actor()->actor()->animation=="ms3" && !s.actor()->target());
            assert(s.doorBusy("anc/kit")==s.doorBusy("kit/anc"));
            assert(s.doorBusy("anc/kit")==(f!=466)); // Neighbor runs second.
        }
        assert(std::count_if(s.activations().begin()+first,s.activations().end(),[](const auto& a){
            return a.packet.object==u"woody" && a.packet.animation==u"ms3" && a.packet.frame==0;
        })==1);
        until(s,467);
        assert(s.inDoorPair() && !s.actor() && s.doorBusy("kit/anc") && s.doorBusy("anc/kit"));
        assert(count(s,TraceKind::door_pair_started)==1 && !count(s,TraceKind::door_committed));
        if(!complete)continue; // Retire the scene with a player-owned lease.
        until(s,493);
        assert(!s.doorCommandPending() && s.actor()->room()=="kit" && !s.doorBusy("anc/kit") &&
               !s.doorBusy("kit/anc") && count(s,TraceKind::door_committed)==1);
    }
}
}

int main(int argc,char** argv) {
    if(argc!=2)return 2;
    RunSession s(argv[1],true);
    pacedInput(s,argv[1]);
    cancelledJobs(s);
    playerWait(s);
    std::cout<<"ENGINE_LIFECYCLE_OK delayed_polls=35 timed_cues=3 retarget=1 lease_identity=1 "
                "restart=mid_intro,leave,take,transfer,install,door player_wait=22 commits=1\n";
}

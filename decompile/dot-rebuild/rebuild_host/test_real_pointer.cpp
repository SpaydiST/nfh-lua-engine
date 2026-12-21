#include "diagnostic_pointer.hpp"
#include "diagnostic_pick_order.hpp"
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error Pointer verification requires assertions.
#endif

namespace {
using namespace nfh::rebuild;
using Status=HostMedia::PointerTarget::Status;
using nfh::b84::scene_render::PointI;

void tick(RunSession& s,unsigned n){
    while(n--)s.advanceScene();
}
void drain(RunSession& s){
    const auto busy=[&]{return s.doorCommandPending() || s.arkCommandPending() || s.hideCommandPending() ||
        s.combineCommandPending() || (s.actor() && s.actor()->target().has_value());};
    assert(busy());
    for(int count=0;count<800 && busy();++count)s.advanceScene();
    assert(!busy() && !s.terminalReport());
}
void hit(const HostMedia& m,PointI p,std::string_view expected){
    const auto h=m.pointerTarget(p);
    if(h.status!=Status::object || h.object!=expected)std::cerr<<"point="<<p.x<<','<<p.y<<" expected="<<expected
        <<" got="<<h.object<<" status="<<static_cast<int>(h.status)<<'\n';
    assert(h.status==Status::object && h.object==expected);
}
void click(RunSession& s,const HostMedia& m,PointI p,std::string_view object,
        DiagnosticActionKind kind,std::string_view item={}){
    hit(m,p,object);
    const auto row=diagnosticClickAction(s,m.pointerTarget(p).object,item);
    assert(row && row->kind==kind);
    const auto sent=dispatchDiagnosticPointer(s,m,p,item);
    assert(sent.result==DiagnosticPointerResult::action && sent.label==row->label);
    assert(!dispatchDiagnosticAction(s,*row));
    drain(s);
}
void releaseGate(){
    LeftWorldReleaseGate gate;
    assert(!gate.accept(11,499,500));      // constructor zero, not a "first click" exception
    assert(gate.accept(11,500,500));
    assert(!gate.accept(11,999,500));
    assert(gate.accept(11,1000,500));      // equality; reject didn't re-arm
    assert(gate.accept(12,1010,500));      // new episode, same window
    assert(gate.accept(12,1050,40));       // current user setting, not a cached constant
    assert(gate.accept(12,0xfffffffeu,3));
    assert(gate.accept(12,0xffffffffu,3)); // 32-bit sum wraps to 1, elapsed is only 1
    assert(!gate.accept(12,1,3));
    assert(gate.accept(12,2,3));
    constexpr auto left=floorMove({-34,76},WorldButton::left);
    constexpr auto right=floorMove({530,407},WorldButton::right);
    static_assert(left.roomLocal==nfh::b84::routing::Point{-34,0} && left.pace==FloorPace::walk);
    static_assert(right.roomLocal==nfh::b84::routing::Point{530,0} && right.pace==FloorPace::sneak);
}

void floorSneak(const std::filesystem::path& data){
    using Pace=nfh::b84::motion::MoveMode;
    using Result=DiagnosticPointerResult;
    using Step=nfh::b84::motion::StepStatus;
    RunSession s(data,true);
    assert(s.openStage("level_peep")==OpenStage::opened);
    auto media=HostMedia::bind(s,data);
    assert(media);
    const auto right=[&](PointI p,std::string_view item=""){
        return dispatchDiagnosticPointer(s,*media,p,item,WorldButton::right).result;
    };
    const auto live=[&]()->const auto&{return *s.actor()->actor();};
    assert(right({530,420})==Result::unavailable);
    tick(s,33);
    assert(right({530,420},"egg")==Result::no_action);
    assert(right({250,330},"egg")==Result::no_action && !s.doorCommandPending());
    assert(right({450,380})==Result::no_action); // empty hand on this room's wall
    assert(!s.actor()->target() && live().mode==Pace::normal);
    assert(right({530,407})==Result::walk);
    assert((s.actor()->target()==nfh::b84::routing::Point{530,420}));
    assert(live().mode==Pace::normal); // not before first job tick
    const auto& queue=s.scriptQueue();
    assert(queue.watches().size()==3 && queue.watches().front().message==u"alarm");
    assert(queue.sorted().empty());
    const auto clip=[&](const char* name){
        auto update=media->synchronize(scene_media::Alpha::straight);
        assert(update && *update);
        std::uint8_t pixel[4]{};
        const auto pass=media->draw({true,{0,0},{1,1},{pixel,sizeof pixel,0,4},{0,0,1,1}});
        assert(pass && *pass);
        const auto it=std::find_if(pass->frames.begin(),pass->frames.end(),
            [](const auto& f){return f.instance=="woody";});
        assert(it!=pass->frames.end() && it->frame && it->frame->clip==name);
        if(media->hasGraphicsArchive())assert(it->queued && it->media==scene_media::MediaError::none);
    };
    // These are the supplied mod's actual speeds, not inferred stock constants.
    auto step=s.advanceScene();
    assert(step && !step->noise && live().mode==Pace::sneak && live().location.position.y==420);
    clip("sn2");
    step=s.advanceScene();
    assert(step && !step->noise && live().mode==Pace::sneak && live().location.position.x==479);
    clip("sn1");
    step=s.advanceScene();
    assert(step && step->status==Step::arrived && !step->noise && live().location.position.x==530);
    assert(!s.actor()->target() && live().mode==Pace::normal);
    clip("ms1");
    assert(right({280,420})==Result::walk);
    step=s.advanceScene();
    assert(step && !step->noise && live().mode==Pace::sneak && live().location.position.x==415);
    clip("sn3");
    assert(dispatchDiagnosticPointer(s,*media,{530,420}).result==DiagnosticPointerResult::walk);
    assert(live().mode==Pace::normal);
    step=s.advanceScene();
    assert(step && step->noise==1 && live().location.position.x==432);
    clip("mg1");
    assert(queue.sorted().size()==1 && queue.sorted().front().name==u"room3" &&
           queue.sorted().front().key==1 && queue.sorted().front().flags==0x100u);
    step=s.advanceScene();
    assert(step && !step->noise && queue.sorted().size()==1 && queue.pending().empty());
    assert(right({280,420})==Result::walk);
    assert(queue.sorted().empty()); // old noise removed before next script tick
    step=s.advanceScene();
    assert(step && !step->noise && live().mode==Pace::sneak && queue.sorted().empty());
    assert(s.clickWalk({530,420},FloorPace::walk));
    step=s.advanceScene();
    assert(step && step->noise && !queue.sorted().empty());
    drain(s);
    assert(queue.sorted().empty()); // arrival cleanup
    assert(s.clickWalk({280,420},FloorPace::walk));
    step=s.advanceScene();
    assert(step && step->noise && !queue.sorted().empty());
    assert(s.openStage("level_peep")==OpenStage::opened);
    assert(queue.sorted().empty() && queue.watches().size()==3);
    assert(right({530,420})==Result::unavailable);
    tick(s,33);
    assert(live().mode==Pace::normal && !s.actor()->target());
    // Trigger a real terminal event on an in-progress leg, with no writes.
    assert(s.openStage("level_mail")==OpenStage::opened);
    tick(s,56);
    while(!s.terminalReport() && s.sceneFrame()<3601){
        const int to=live().location.position.x>=470?100:840;
        assert(s.clickWalk({to,420},FloorPace::sneak));
        s.advanceScene();
    }
    assert(s.terminalReport() && live().mode==Pace::normal && !s.actor()->target());
    assert(!s.clickWalk({100,420},FloorPace::sneak));
    std::cout<<"FLOOR_SNEAK_OK sn2,sn1,sn3,ms1,mg1 release,noise,retarget,restart,terminal="<<s.sceneFrame()<<'\n';
}

void rightActions(const std::filesystem::path& data){
    using Result=DiagnosticPointerResult;
    using Pace=nfh::b84::motion::MoveMode;
    RunSession s(data,true);
    assert(s.openStage("level_peep")==OpenStage::opened);
    auto media=HostMedia::bind(s,data);assert(media);
    tick(s,33);
    const auto right=[&](PointI p,std::string& slot){
        const auto item=takeWorldSelection(s,slot);
        assert(slot.empty());
        return dispatchDiagnosticPointer(s,*media,p,item,WorldButton::right).result;
    };
    std::string slot;
    const auto live=[&]()->const auto&{return *s.actor()->actor();};
    assert(right({250,330},slot)==Result::action && s.doorCommandPending());
    assert(!s.playerSneaking());
    auto first=s.advanceScene();
    assert(first && !first->noise && live().mode==Pace::sneak && s.playerSneaking());
    bool withinDoor=false;
    for(unsigned n=0;n<150 && s.doorCommandPending();++n){
        if(s.inDoorPair()){
            withinDoor=true;
            assert(!s.actor() && s.playerSneaking());
        }
        const auto step=s.advanceScene();
        assert(!step || !step->noise);
    }
    assert(withinDoor && !s.doorCommandPending() && s.actor()->room()=="room2" && !s.playerSneaking());
    assert(s.openStage("level_mail")==OpenStage::opened);
    media=HostMedia::bind(s,data);assert(media);
    tick(s,56);
    // Remote preflight never binds or commands the actor.
    assert(!diagnosticRemoteClickAction(s,"kit","kit/microwave","egg"));
    assert(!diagnosticRemoteClickAction(s,"fake","anc/ark") && s.actor()->room()=="anc");
    assert(right({660,340},slot)==Result::action && s.arkCommandPending() && !s.playerSneaking());
    assert(!s.heldItem("mousetrap"));
    bool child=false;
    for(unsigned n=0;n<120 && s.arkCommandPending();++n){
        auto move=s.advanceScene();
        assert(!move || !move->noise);
        if(s.arkCommandPending()){
            assert(s.playerSneaking());
            if(!s.actor()->target())child=true;
        }
    }
    assert(child && s.heldItem("mousetrap")==1 && !s.playerSneaking());
    slot="mousetrap";
    assert(right({-1,-1},slot)==Result::no_action && slot.empty() && s.heldItem("mousetrap")==1);
    assert(!s.combineCommandPending() && !s.actor()->target() && !s.playerSneaking());
    slot="mousetrap";
    assert(right({880,330},slot)==Result::action && s.combineCommandPending());
    assert(slot.empty() && s.heldItem("mousetrap")==1 && !s.playerSneaking());
    first=s.advanceScene();
    assert(first && !first->noise && s.playerSneaking());
    drain(s);
    assert(!s.heldItem("mousetrap") && !s.playerSneaking() && !s.activeMailObject("anc/mailbox").value());
    slot="mousetrap";
    assert(takeWorldSelection(s,slot).empty() && slot.empty());
    assert(s.openStage("level_mail")==OpenStage::opened);
    media=HostMedia::bind(s,data);assert(media);
    tick(s,56);
    assert(right({660,340},slot)==Result::action);
    s.advanceScene();
    assert(s.playerSneaking());
    assert(s.openStage("level_mail")==OpenStage::opened && !s.playerSneaking());
    tick(s,56);
    assert(live().mode==Pace::normal && !s.actor()->target() && !s.heldItem("mousetrap"));
    std::cout<<"RIGHT_ACTIONS_OK door, take, invalid slot clear, owned-item combine, normal restoration, restart\n";
}

}

int main(int argc,char** argv){
    if(argc!=2)return 2;
    const std::filesystem::path data(argv[1]);
    releaseGate();
    floorSneak(data);
    rightActions(data);
    RunSession s(data,true);
    assert(s.openStage("level_peep")==OpenStage::opened);
    auto peep=HostMedia::bind(s,data);
    assert(peep);
    tick(s,33);
    hit(*peep,{233,251},"room3/room2");
    hit(*peep,{269,445},"room3/room2");
    assert(peep->pointerTarget({270,445}).object!="room3/room2");
    assert(peep->pointerTarget({-9000,-9000}).status==Status::none);
    assert(peep->pointerTarget({450,420}).status==Status::floor);
    assert(peep->pointerTarget({450,380}).status==Status::none); // Authored wall.
    assert(dispatchDiagnosticPointer(s,*peep,{450,420},"egg").result==DiagnosticPointerResult::no_action);
    assert(dispatchDiagnosticPointer(s,*peep,{450,420}).result==DiagnosticPointerResult::walk);
    drain(s);
    click(s,*peep,{250,330},"room3/room2",DiagnosticActionKind::route);
    assert(s.actor()->room()=="room2");
    assert(s.openStage("level_mail")==OpenStage::opened);
    assert(peep->pointerTarget({250,330}).status==Status::unavailable);
    auto mail=HostMedia::bind(s,data);
    assert(mail);
    tick(s,56);
    hit(*mail,{880,330},"anc/mailbox"); // Earlier authored object beats the overlapping door.
    assert(dispatchDiagnosticPointer(s,*mail,{880,330}).result==DiagnosticPointerResult::no_action);
    const auto records=s.drawRecords();
    const auto mailbox=std::find_if(records.begin(),records.end(),[](const auto& a){return a.name=="anc/mailbox";});
    const auto door=std::find_if(records.begin(),records.end(),[](const auto& a){return a.name=="anc/fro";});
    assert(mailbox!=records.end() && door!=records.end() && mailbox->gfxOrder && door->gfxOrder &&
           *mailbox->gfxOrder<*door->gfxOrder);
    // Rendering uses FIFO just like the native picker (not its reverse),
    // and does not move unranked records to make up an actor ordering.
    auto unknown=*mailbox;
    unknown.name="unranked-actor";
    unknown.gfxOrder.reset();
    std::vector<PeepSceneRecords::Record> scrambled{*door,unknown,*mailbox};
    orderRankedDrawRecords(scrambled);
    assert(scrambled[0].name==mailbox->name && scrambled[1].name==unknown.name && scrambled[2].name==door->name);
    assert(s.inspectRoom("kit"));
    hit(*mail,{300,300},"kit/microwave"); // Initial microwave / candlebox overlap.
    assert(dispatchDiagnosticPointer(s,*mail,{300,300}).result==DiagnosticPointerResult::unavailable);
    assert(s.inspectRoom("anc"));
    assert(!diagnosticClickAction(s,"anc/mailbox","mousetrap"));
    // Take and exact use-with routed through the same coordinate/action path as Win32.
    click(s,*mail,{660,340},"anc/ark",DiagnosticActionKind::take);
    assert(s.heldItem("mousetrap")==1);
    assert(dispatchDiagnosticPointer(s,*mail,{880,330},"marker",WorldButton::right).result
           ==DiagnosticPointerResult::no_action);
    assert(!s.combineCommandPending() && s.heldItem("mousetrap")==1);
    assert(!diagnosticClickAction(s,"anc/mailbox"));
    assert(!diagnosticClickAction(s,"anc/mailbox","marker"));
    click(s,*mail,{880,330},"anc/mailbox",DiagnosticActionKind::combine,"mousetrap");
    assert(s.heldItem("mousetrap")==0);
    assert(mail->pointerTarget({865,330}).object!="anc/mailbox");
    assert(s.openStage("level_sofa")==OpenStage::opened);
    auto sofa=HostMedia::bind(s,data);
    assert(sofa);
    tick(s,56);
    assert(s.inspectRoom("lir"));
    hit(*sofa,{440,330},"lir/sofa");
    hit(*sofa,{371,410},"lir/sofa");
    assert(sofa->pointerTarget({400,330}).object!="lir/sofa");
    assert(!diagnosticClickAction(s,"lir/sofa","saw")); // Inspection cannot operate another room.
    std::cout<<"POINTER_OK authored inclusive regions, room route, stock, use-with, initial same-layer order, stale scene and double-region sofa\n";
}

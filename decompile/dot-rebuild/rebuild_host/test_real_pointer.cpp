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
}

int main(int argc,char** argv){
    if(argc!=2)return 2;
    const std::filesystem::path data(argv[1]);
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

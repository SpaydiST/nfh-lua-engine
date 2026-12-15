#include "world_pointer.hpp"
#include "../rebuild_scene_render/scene_camera.hpp"
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error Cross-room pointer verification needs assertions.
#endif

using namespace nfh::rebuild;
using Status=HostMedia::WorldTarget::Status;
using Result=DiagnosticPointerResult;
using Point=scene_media::PointI;

static void tick(RunSession& s,unsigned n){
    while(n--){
        assert(!s.terminalReport());
        s.advanceScene();
    }
}
static void drain(RunSession& s){
    const auto busy=[&]{return s.doorCommandPending() || s.arkCommandPending() || s.combineCommandPending() ||
        s.hideCommandPending() || (s.actor() && s.actor()->target());};
    assert(busy());
    for(unsigned n=0;n<1000 && busy();++n)tick(s,1);
    assert(!busy() && !s.terminalReport());
}
int main(int argc,char** argv){
    if(argc!=2 && argc!=4)return 2;
    const std::filesystem::path data=argv[1],graphics=argc==4?argv[2]:"",sound=argc==4?argv[3]:"";
    RunSession s(data,true);
    const auto bind=[&](const std::string& stage){
        assert(s.openStage(stage)==OpenStage::opened);
        auto m=HostMedia::bind(s,data,graphics,sound);
        assert(m && m->hasGraphicsArchive() && m->hasSoundArchive());
        assert(m->worldPointerTarget({450,545}).status==Status::unavailable);
        tick(s,stage=="level_peep"?33:56);
        return m;
    };
    auto m=bind("level_peep");
    assert(m->worldPointerTarget({-1,200}).status==Status::none);
    assert(m->worldPointerTarget({3526,200}).status==Status::none);
    assert(m->worldPointerTarget({3370,290}).object=="room3/room2");
    assert(m->worldPointerTarget({3500,280}).status==Status::none);
    assert(m->worldPointerTarget({3500,280},true).status==Status::illegal);
    assert(dispatchWorldPointer(s,*m,{3500,280},"egg").result==Result::illegal);
    auto floor=m->worldPointerTarget({2100,380});
    assert(floor.status==Status::floor && floor.room=="room1" && floor.local.x==757 &&
           floor.local.y==420 && floor.hotspot.x==347 && floor.hotspot.y==410);
    assert(dispatchWorldPointer(s,*m,{2100,380},"egg").result==Result::no_action);
    assert(!s.doorCommandPending());
    assert(dispatchWorldPointer(s,*m,{2100,380},{},WorldButton::right).result==Result::walk);
    assert(s.actor()->room()=="room3" && s.data().observedRoom()->name=="room3");
    tick(s,1);
    assert(s.playerSneaking());
    const auto floorBusy=[&]{return s.doorCommandPending() || (s.actor() && s.actor()->target());};
    for(unsigned n=0;n<1000 && floorBusy();++n){
        tick(s,1);
        if(floorBusy())assert(s.playerSneaking());
    }
    assert(!floorBusy() && s.actor()->room()=="room1" && !s.playerSneaking());
    assert((s.actor()->actor()->location.position==nfh::b84::routing::Point{757,420}));
    // A remote door with a wall below the pixel is roomGoto, not use-door.
    const auto remote=m->worldPointerTarget({3370,290});
    assert(remote.status==Status::roomGoto && remote.room=="room3" && remote.object.empty());
    assert(m->worldPointerTarget({3370,290},true).object=="room3/room2");
    assert(dispatchWorldPointer(s,*m,{3370,290}).result==Result::walk);
    drain(s);
    assert(s.actor()->room()=="room3");
    assert((s.actor()->actor()->location.position==s.trace().back().position.value()));
    assert(s.trace().back().kind==TraceKind::door_committed);

    // Start from the same clock phase, not after the neighbor has moved
    // through the test corridor during a previous replay.
    m=bind("level_peep");
    // The final floor leg owns its pace; a later left click can replace it.
    assert(dispatchWorldPointer(s,*m,{2100,380},{},WorldButton::right).result==Result::walk);
    for(unsigned n=0;n<500 && (!s.actor() || s.actor()->room()!="room1" ||
                              s.doorCommandPending());++n)tick(s,1);
    assert(s.actor() && s.actor()->room()=="room1" && s.actor()->target() && s.playerSneaking());
    assert(s.clickWalk({500,0}));
    tick(s,1);
    assert(!s.playerSneaking());
    m=bind("level_peep");

    // Replacing a scene in the middle of a pair destroys the route as well.
    assert(dispatchWorldPointer(s,*m,{2100,380}).result==Result::walk);
    for(unsigned n=0;n<80 && !s.inDoorPair();++n)tick(s,1);
    assert(s.inDoorPair() && !s.actor());
    assert(dispatchWorldPointer(s,*m,{2100,380},{},WorldButton::right).result==Result::walk);
    auto retired=std::move(m);
    m=bind("level_peep");
    assert(dispatchWorldPointer(s,*retired,{2100,380}).result==Result::unavailable);
    assert(s.actor()->room()=="room3" && !s.doorCommandPending());
    tick(s,8);
    assert(s.actor()->room()=="room3" && !s.actor()->target() && !s.playerSneaking());
    m=bind("level_peep");
    // A replacement floor click supersedes the older multi-room route
    // but waits for both departure/arrival reservations to be released.
    assert(dispatchWorldPointer(s,*m,{2100,380}).result==Result::walk);
    assert(s.doorCommandPending() && !s.inDoorPair());
    const Point one{3040,380},last{3150,380};
    assert(m->worldPointerTarget(one).status==Status::floor && m->worldPointerTarget(one).room=="room2");
    assert(m->worldPointerTarget(last).status==Status::floor && m->worldPointerTarget(last).room=="room2");
    assert(dispatchWorldPointer(s,*m,one).result==Result::walk); // approach too
    for(unsigned n=0;n<80 && !s.inDoorPair();++n)tick(s,1);
    assert(s.inDoorPair() && !s.actor() && s.data().observedRoom()->name=="room3");
    assert(s.doorBusy("room3/room2") && s.doorBusy("room2/room3"));
    assert(dispatchWorldPointer(s,*m,last,{},WorldButton::right).result==Result::walk);
    // Invalid releases cannot overwrite a valid buffer.
    assert(dispatchWorldPointer(s,*m,one,"egg").result==Result::no_action);
    assert(dispatchWorldPointer(s,*m,{99999,0}).result==Result::no_action);
    assert(s.inDoorPair() && s.doorBusy("room3/room2") && s.doorBusy("room2/room3"));
    for(unsigned n=0;n<80 && s.inDoorPair();++n)tick(s,1);
    assert(s.actor() && s.actor()->room()=="room2" && !s.doorCommandPending());
    assert(!s.doorBusy("room3/room2") && !s.doorBusy("room2/room3"));
    assert((s.actor()->target()==nfh::b84::routing::Point{398,420}));
    tick(s,1);
    assert(s.playerSneaking());
    drain(s);
    assert((s.actor()->actor()->location.position==nfh::b84::routing::Point{398,420}));
    assert(std::count_if(s.trace().begin(),s.trace().end(),
        [](const auto& t){return t.kind==TraceKind::door_committed;})==1);
    m=bind("level_peep");
    assert(dispatchWorldPointer(s,*m,{2100,380}).result==Result::walk);
    for(unsigned n=0;n<80 && !s.inDoorPair();++n)tick(s,1);
    // Predict the arrival-room classification for a click back through
    // the same pair; it may reacquire the old lease only after commit.
    const auto back=m->worldPointerTarget({3320,290});
    assert(back.status==Status::object && back.room=="room2" && back.object=="room2/room3");
    assert(dispatchWorldPointer(s,*m,{3320,290}).result==Result::action);
    assert(s.doorBusy("room3/room2") && s.doorBusy("room2/room3"));
    drain(s);
    assert(s.actor()->room()=="room3" && !s.doorBusy("room3/room2") && !s.doorBusy("room2/room3"));
    assert(std::count_if(s.trace().begin(),s.trace().end(),
        [](const auto& t){return t.kind==TraceKind::door_committed;})==2);

    m=bind("level_peep");
    // The buffered object is selected while there is no visible Woody.
    // The ordinary real-world route starts from the committed door exit.
    assert(dispatchWorldPointer(s,*m,{2100,380}).result==Result::walk);
    for(unsigned n=0;n<80 && !s.inDoorPair();++n)tick(s,1);
    assert(s.inDoorPair() && !s.actor());
    assert(dispatchWorldPointer(s,*m,{450,545}).result==Result::action);
    assert(s.heldItem("egg")==0);
    drain(s);
    assert(s.actor()->room()=="ancy" && s.sceneFrame()==347 && s.heldItem("egg")==1);
    assert(std::count_if(s.trace().begin(),s.trace().end(),
        [](const auto& t){return t.kind==TraceKind::door_committed;})==4);
    m=bind("level_peep");
    scene_media::SceneCamera camera;
    assert(camera.bindScene({800,512},s.data().active()->layout,*s.data().observedRoom()));
    camera.inspect({2726,0});
    camera.pointer(Point{1,599});
    for(int i=0;i<60;++i)camera.advance(32);
    camera.clearInput();
    const auto projected=camera.worldPoint({450,321});
    assert(projected && projected->x==450 && projected->y==545);
    const auto ark=m->worldPointerTarget(*projected);
    assert(ark.status==Status::object && ark.room=="ancy" && ark.object=="anc/ark");
    assert(dispatchWorldPointer(s,*m,*projected,"superglue").result==Result::no_action);
    assert(!s.doorCommandPending() && s.heldItem("egg")==0);
    assert(dispatchWorldPointer(s,*m,*projected).result==Result::action);
    camera.arrow(scene_media::SceneCamera::Arrow::right,true);
    for(int i=0;i<60;++i)camera.advance(32);
    assert(camera.adjustment().x==-2726);
    drain(s);
    assert(s.actor()->room()=="ancy" && s.sceneFrame()==347 && s.heldItem("egg")==1);
    assert(std::count_if(s.trace().begin(),s.trace().end(),
        [](const auto& t){return t.kind==TraceKind::door_committed;})==4);
    // Verified Peep scene: a remote held action must persist its named
    // target, consume inventory only through the usual installation path.
    for(unsigned i=0;i<1000 && s.stockNeighbor()->actor.room!="room1";++i)tick(s,1);
    const auto couch=m->worldPointerTarget({670,310},true);
    assert(couch.status==Status::object && couch.room=="lir" && couch.object=="lir/sofa");
    const auto livingFloor=m->worldPointerTarget({700,385});
    assert(livingFloor.status==Status::floor && livingFloor.room=="lir");
    assert(dispatchWorldPointer(s,*m,{700,385}).result==Result::walk);
    for(unsigned n=0;n<80 && !s.inDoorPair();++n)tick(s,1);
    assert(s.inDoorPair() && !s.actor());
    assert(dispatchWorldPointer(s,*m,{670,310},"fartbag").result==Result::action);
    assert(s.heldItem("fartbag")==1 && s.inDoorPair());
    drain(s);
    assert(s.heldItem("fartbag")==0 && s.actor()->room()=="lir");

    auto mail=bind("level_mail");
    const auto microwave=mail->worldPointerTarget({917,199});
    assert(microwave.room=="kit" && microwave.object=="kit/microwave");
    assert(dispatchWorldPointer(s,*mail,{917,199},"egg").result==Result::no_action);
    assert(!s.doorCommandPending() && s.actor()->room()=="anc");
    // Replay the authored Mail hide/wait window by clicks. The next
    // two scenes test an actual remote take, not just hover classification.
    const auto worldAction=[&](HostMedia& h, Point pt,std::string_view item={}){
        const auto row=dispatchWorldPointer(s,h,pt,item);
        assert(row.result==Result::action);
        drain(s);
    };
    worldAction(*mail,{985,517});
    worldAction(*mail,{1205,507},"mousetrap");
    worldAction(*mail,{780,448},"marker");
    worldAction(*mail,{694,497});
    // Re-emerge after the neighbor has left the hall.
    while(s.sceneFrame()<513)tick(s,1);
    worldAction(*mail,{694,497});
    worldAction(*mail,{1270,220});
    assert(s.actor()->room()=="kit" && s.heldItem("egg")==1);
    worldAction(*mail,{917,215},"egg");
    assert(s.heldItem("egg")==0);

    auto sofa=bind("level_sofa");
    const auto sofaHit=sofa->worldPointerTarget({444,225});
    assert(sofaHit.status==Status::object && sofaHit.room=="lir" && sofaHit.object=="lir/sofa");
    worldAction(*sofa,{1270,220});
    assert(s.actor()->room()=="kit" && s.heldItem("egg")==1);
    worldAction(*sofa,{917,215},"egg");
    assert(s.sceneFrame()==196 && s.heldItem("egg")==0);
    std::cout<<"WORLD_POINTER_OK multi-hop=4 take=347 combine=1 floor=sneak wall=room-only rebind=1 mouse+arrow=1 remote-fridge=mail,sofa door-buffer=1\n";
}

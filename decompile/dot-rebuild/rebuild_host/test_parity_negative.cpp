// Build 84 negative path audit. Exercise the actual hosted scenes; no OS device.
#include "world_pointer.hpp"
#include <cassert>
#include <filesystem>
#include <iostream>

#ifdef NDEBUG
#error Run the parity audit with assertions.
#endif

using namespace nfh::rebuild;
using Result=DiagnosticPointerResult;
using Point=scene_media::PointI;
using Status=HostMedia::WorldTarget::Status;

static void check(const std::filesystem::path& data, const std::string& stage, Point target,
                  const std::string& object, const std::string& absent, unsigned expected){
    RunSession s(data,true);
    assert(s.openStage(stage)==OpenStage::opened);
    auto media=HostMedia::bind(s,data,{},{});
    assert(media && media->hasGraphicsArchive() && media->hasSoundArchive());
    for(unsigned i=0;i<100 && s.startupPending();++i)s.advanceScene();
    assert(!s.startupPending() && s.actor() && !s.terminalReport());
    auto hit=media->worldPointerTarget(target);
    assert(hit.status==Status::object && hit.object==object);
    auto stale=hit;
    ++stale.incarnation;
    const auto frame=s.sceneFrame();
    const auto serial=s.sceneSerial();
    assert(WorldPointer::deliver(s,stale,{},FloorPace::walk).result==Result::no_action);
    assert(s.activeLookDescription().empty() && !s.lookCommandPending());
    assert(s.heldItem(absent)==0);
    assert(dispatchWorldPointer(s,*media,target,absent).result==Result::no_action);
    assert(!s.doorCommandPending() && !s.combineCommandPending() && !s.actor()->target());
    assert(!s.terminalReport() && s.sceneFrame()==frame && !s.heldItem(absent));
    if(stage=="level_peep"){
        for(auto door:{"room3/room2","room2/room1"}){
            assert(s.useNamedDoor(door));
            for(unsigned i=0;i<600 && s.doorCommandPending();++i)s.advanceScene();
            assert(!s.doorCommandPending());
        }
    }else if(stage=="level_sofa")assert(s.routeToAdjacentRoom("lir"));
    else assert(s.edgeWalk(false));
    for(unsigned i=0;i<2000 && !s.terminalReport();++i)s.advanceScene();
    const auto* report=s.terminalReport();
    assert(report && report->notice.mode==nfh84::rules::Mode::caught && !report->profileResult);
    assert(report->notice.distinctTricks==0 && report->notice.quota==0 && s.sceneFrame()==expected);
    assert(s.openStage(stage)==OpenStage::opened && s.sceneSerial()!=serial && !s.terminalReport());
    assert(s.sceneFrame()==0 && s.activeLookDescription().empty() && !media->boundTo(s));
    assert(!s.combineCommandPending() && !s.lookCommandPending() && !s.heldItem(absent));
    std::cout<<"GATE_NEGATIVE_OK "<<stage<<" stale="<<object<<" absent="<<absent
             <<" quota=0 distinct=0 caught="<<expected<<" restart=1\n";
}

int main(int argc,char** argv){
    if(argc!=2)return 2;
    check(argv[1],"level_peep",{670,310},"lir/sofa","fartbag",305);
    check(argv[1],"level_mail",{1205,507},"anc/mailbox","mousetrap",217);
    check(argv[1],"level_sofa",{917,215},"kit/microwave","egg",132);
}


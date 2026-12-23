// Whole-sequence traces that the focused tests only sample:
//  - one door crossing turned back after every elapsed tick (PARITY J04);
//  - the neighbor's thought icon from the first topic to a restart (N06).
#include "host_media.hpp"
#include "episode_snapshot.hpp"
#include "world_pointer.hpp"
#include "../rebuild_audio/event_audio.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error Traces require enabled assertions.
#endif

namespace fs=std::filesystem;
namespace sr=nfh::b84::scene_render;
using namespace nfh::rebuild;
namespace {
struct Row { std::optional<std::size_t> out,in; std::string outArt,inArt; std::vector<std::string> cues; bool woody=false; };

// E:4776b8 starts both quiet clips of the return leg at duration-1-elapsed.
// From there each clip runs one frame a tick and sounds only its own tagged
// frames; a clip that is already over stays on its bare door.
void turnBack(const fs::path& data,unsigned elapsed){
    RunSession s(data,false);
    assert(s.openStage("level_mail")==OpenStage::opened);
    const auto h=HostMedia::bind(s,data);
    assert(h && h->hasGraphicsArchive() && h->hasSoundArchive());
    while(s.startupPending())s.advanceScene();
    std::vector<std::uint8_t> pixels(64u*64u*4u);
    const sr::PlaybackDraw pass{true,{0,-104},{64,64},{pixels.data(),pixels.size(),0,64*4},{0,0,64,64}};
    const auto tick=[&]{
        s.advanceScene();
        const auto ready=h->synchronize(sr::Alpha::straight);
        assert(ready && *ready);
        const auto drawn=h->draw(pass);
        assert(drawn && *drawn);
        Row row;
        for(const auto& f:drawn->frames){
            if(f.instance=="woody")row.woody=f.queued;
            if(!f.frame)continue;
            if(f.instance=="anc/toi"){row.out=f.frame->index;row.outArt=f.frame->clip;}
            if(f.instance=="toi/anc"){row.in=f.frame->index;row.inArt=f.member;}
        }
        for(const auto& c:drawn->cues)if(c.instance=="anc/toi"||c.instance=="toi/anc"){assert(c.pcm);row.cues.push_back(c.instance+" "+c.member);}
        return row;
    };
    assert(dispatchWorldPointer(s,*h,{190,600}).result==DiagnosticPointerResult::walk);
    Row row;
    for(unsigned n=0;n<150&&!s.inDoorPair();++n)row=tick();
    assert(s.inDoorPair() && row.outArt=="woody_enter" && row.out==0u && !row.woody);
    for(unsigned n=0;n<elapsed;++n)row=tick();
    assert(s.inDoorPair());
    assert(dispatchWorldPointer(s,*h,{510,600}).result==DiagnosticPointerResult::walk);
    const auto anims=s.data().levelData().read("generic/anims.xml");
    // The entry clip that was playing lasts 24 ticks, the exit clip 25.
    constexpr std::size_t duration=24,leaveTicks=25,enterFrames=16,closeAt=14,openAt=1;
    const std::size_t start=duration-1-elapsed;
    std::vector<std::string> heard,expected;
    if(start<=openAt)expected.push_back("toi/anc sfx/door_open1.wav");
    if(start<=closeAt)expected.push_back("anc/toi sfx/door_close1.wav");
    std::size_t t=0;
    for(;;++t){
        row=tick();
        if(!s.inDoorPair())break;
        assert(!row.woody && row.outArt=="woody_leave" && row.out==start+t);
        const auto quiet=start+t;
        assert(row.in==std::min(quiet,enterFrames-1));
        if(quiet>=enterFrames)assert(row.inArt=="doorright/w_enter_0000.tga");
        heard.insert(heard.end(),row.cues.begin(),row.cues.end());
    }
    heard.insert(heard.end(),row.cues.begin(),row.cues.end());
    assert(heard==expected && t==leaveTicks-start && row.woody && s.actor()->room()=="anc");
    assert(!s.doorBusy("anc/toi") && !s.doorBusy("toi/anc"));
}

// 437f70 posts the icon and its timer (World+6c). An empty icon is posted by
// 438a9b, when a nonzero timer runs out, and by the alarm search 47a690, which
// Peep, Mail and Sofa never start (NEIGHBOR_ICONS_B84.md). Neither the capture (440d40) nor the end jobs
// (478500/478870) post an icon, so the last topic stays up under the result.
void topics(const fs::path& data,const std::string& stage,std::vector<std::string> doors){
    RunSession s(data,true);
    assert(s.openStage(stage)==OpenStage::opened && s.neighborTopic().empty());
    const auto h=HostMedia::bind(s,data);
    nfh::b84::audio::EventAudio audio;
    const auto heard=[&]{
        std::vector<std::string> out;
        for(const auto& e:audio.drain(s.sceneSerial(),s.soundRequests(),s.data().levelData(),h->soundSource().get(),true))out.push_back(e.member);
        return out;
    };
    std::vector<std::pair<unsigned,std::string>> shown;
    const auto step=[&]{
        s.advanceScene();
        if(shown.empty()?!s.neighborTopic().empty():s.neighborTopic()!=shown.back().second)
            shown.emplace_back(s.sceneFrame(),s.neighborTopic());
    };
    while(s.startupPending())step();
    if(doors.empty())assert(s.edgeWalk(false));
    for(const auto& d:doors){
        assert(stage=="level_peep"?s.useNamedDoor(d):s.routeToAdjacentRoom(d));
        while(s.doorCommandPending()&&!s.terminalReport())step();
    }
    while(!s.terminalReport()){assert(s.sceneFrame()<2000);step();}
    const auto verdict=s.sceneFrame();
    const auto before=heard();
    assert(std::find(before.begin(),before.end(),"music/jingle_caught.mp3")==before.end());
    assert(!s.resultReady() && !shown.empty());
    const auto held=s.neighborTopic();
    const auto changes=shown.size();
    s.advanceScene();
    const auto jingle=heard();
    assert(jingle.size()==1 && jingle[0]=="music/jingle_caught.mp3");
    while(!s.resultReady()){assert(s.sceneFrame()<verdict+400);assert(heard().empty());step();if(!s.resultReady())assert(s.neighborTopic()==held);}
    assert(heard()==std::vector<std::string>{"sfx/applause.wav"} && shown.size()==changes && s.neighborTopic()==held);
    std::cout<<"TOPIC_TRACE_OK "<<stage;
    for(const auto& [f,name]:shown)std::cout<<' '<<name<<'@'<<f;
    std::cout<<" caught@"<<verdict<<" jingle@"<<verdict+1<<" result@"<<s.sceneFrame()<<'\n';
    assert(s.openStage(stage)==OpenStage::opened && s.neighborTopic().empty() && s.soundRequests().empty() && !s.resultReady());
}

// 444db0/479040: Woody's empty queue gets the idle job, which waits 360 world
// ticks, draws range(2) from World+8c and plays that gesture. The same
// generator serves the event sounds, so it is replayed here in post order.
void idle(const fs::path& data,const std::string& stage,std::uint32_t seed){
    RunSession s(data,false);
    s.seedPresentation(seed);
    assert(s.openStage(stage)==OpenStage::opened);
    while(s.startupPending())s.advanceScene();
    nfh::b84::rebuild::tick::WorldRandom same(seed);
    std::size_t sounds=0,seen=s.activations().size();
    const auto settle=[&](std::uint32_t before){
        for(;sounds<s.soundRequests().size() && s.soundRequests()[sounds].logicFrame<before;++sounds)
            if(s.soundRequests()[sounds].event)assert(s.soundRequests()[sounds].roll==same.next());
    };
    struct Pose { std::uint32_t frame; std::string name; };
    std::vector<Pose> poses;
    const auto step=[&]{
        s.advanceScene();
        for(;seen<s.activations().size();++seen){
            const auto& a=s.activations()[seen];
            if(a.packet.object==u"woody" && a.packet.animation)poses.push_back({a.logicFrame,{a.packet.animation->begin(),a.packet.animation->end()}});
        }
    };
    const auto queued=s.sceneFrame(); // the intro emptied the queue here
    auto anchor=queued+1;
    std::string names;
    for(unsigned n=0;n<4;++n){
        const auto chosen=anchor+361;
        settle(chosen);
        const bool second=same.next()%2u;
        const auto ticks=second?21u:30u; // <action> length: clip frames minus one
        poses.clear();
        while(s.sceneFrame()<chosen+ticks+2)step();
        assert(poses.size()==2);
        assert(poses[0].frame==chosen+1 && poses[0].name==(second?"idle2":"idle1"));
        assert(poses[1].frame==chosen+ticks+2 && poses[1].name=="ms2");
        names+=second?'2':'1';
        anchor=chosen;
    }
    // An order in the middle of a gesture replaces it and restarts the wait.
    while(s.actor()->actor()->animation=="ms2")step();
    step();step();
    poses.clear();
    assert(s.edgeWalk(true) || s.edgeWalk(false));
    step();
    assert(!poses.empty() && !(poses[0].name.rfind("idle",0)==0));
    while(s.actor()->target())step();
    poses.clear();
    auto stopped=s.sceneFrame(); // or the update whose last step puts him at rest
    while(poses.empty() || poses.back().name=="ms2"){
        if(!poses.empty())stopped=poses.back().frame;
        assert(s.sceneFrame()<stopped+400);
        step();
    }
    assert(poses.back().name.rfind("idle",0)==0 && poses.back().frame==stopped+363);
    if(stage=="level_mail"){
        // Actor+30 is the wardrobe he stands in: no gesture while hidden.
        assert(s.useNamedHideout());
        while(s.hideCommandPending())step();
        poses.clear();
        const auto inside=s.sceneFrame();
        while(s.sceneFrame()<inside+800)step();
        assert(poses.empty());
    }
    std::cout<<"WOODY_IDLE_OK "<<stage<<" seed="<<seed<<" gestures="<<names<<" period=361\n";
}
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    for(const auto seed:{1u,2u,3u})for(const auto* stage:{"level_peep","level_mail","level_sofa"})idle(argv[1],stage,seed);
    topics(argv[1],"level_peep",{"room3/room2","room2/room1"});
    topics(argv[1],"level_mail",{});
    topics(argv[1],"level_sofa",{"lir"});
    for(unsigned elapsed=0;elapsed<23;++elapsed)turnBack(argv[1],elapsed);
    std::cout<<"DOOR_TURN_OK every elapsed tick 0..22: both clips, cues and length\n";
}

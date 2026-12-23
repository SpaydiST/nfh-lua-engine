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

// 437f70 posts the icon and its timer (World+6c); only 438a9b clears it, when
// a nonzero timer runs out. Neither the capture (440d40) nor the end jobs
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
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    topics(argv[1],"level_peep",{"room3/room2","room2/room1"});
    topics(argv[1],"level_mail",{});
    topics(argv[1],"level_sofa",{"lir"});
    for(unsigned elapsed=0;elapsed<23;++elapsed)turnBack(argv[1],elapsed);
    std::cout<<"DOOR_TURN_OK every elapsed tick 0..22: both clips, cues and length\n";
}

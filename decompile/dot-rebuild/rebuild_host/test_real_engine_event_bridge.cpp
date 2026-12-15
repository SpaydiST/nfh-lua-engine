#include "diagnostic_pointer.hpp"
#include "../rebuild_audio/event_audio.hpp"

#include <cassert>
#include <filesystem>
#include <iostream>
#include <vector>

#ifdef NDEBUG
#error Run the engine audio bridge regression with assertions.
#endif

int main(int argc,char** argv){
    using namespace nfh::rebuild;
    using nfh::b84::audio::EventAudio;
    using nfh::b84::audio::EventHit;
    using Result=DiagnosticPointerResult;
    if(argc!=2 && argc!=4)return 2;
    const std::filesystem::path data=argv[1], graphics=argc==4?argv[2]:"", sound=argc==4?argv[3]:"";
    RunSession s(data,true);
    assert(s.openDiagnosticPie()==OpenStage::opened);
    auto media=HostMedia::bind(s,data,graphics,sound);
    assert(media && media->soundSource().get());
    EventAudio audio;
    const auto drain=[&](bool enabled=true){
        assert(media->boundTo(s));
        return audio.drain(s.sceneSerial(),s.soundRequests(),s.data().levelData(),media->soundSource().get(),enabled);
    };
    const auto advance=[&](unsigned frame){
        while(s.sceneFrame()<frame){s.advanceScene();}
        return drain();
    };
    // These are actual simulated commands and event producers, not a supplied fake journal.
    auto intro=advance(56);
    assert(intro.size()==1 && intro.front().member=="sfx/levelstart.wav" && intro.front().pcm);
    assert(drain().empty());
    assert(dispatchDiagnosticPointer(s,*media,{660,340}).result==Result::action);
    assert(advance(95).empty() && s.heldItem("superglue")==1);
    assert(dispatchDiagnosticPointer(s,*media,{55,320}).result==Result::action);
    assert(advance(158).empty() && s.actor()->room()=="toi");
    assert(dispatchDiagnosticPointer(s,*media,{455,325},"superglue").result==Result::action);
    assert(advance(178).empty() && s.heldItem("superglue")==1);
    auto installed=advance(179);
    assert(installed.size()==1 && installed[0].logicFrame==179 && installed[0].member=="sfx/install1.wav" &&
           installed[0].pcm && !s.heldItem("superglue"));
    assert(drain().empty());
    assert(advance(696).empty());
    auto reaction=advance(697);
    assert(reaction.size()==2 && reaction[0].logicFrame==697 && reaction[1].logicFrame==697 &&
           reaction[0].member=="sfx/big1.wav" && reaction[0].pcm &&
           reaction[1].member=="music/jingle_joke.mp3" && reaction[1].music);
    assert(drain().empty());
    // Drain while muted after a scene reset. The intro cue must not leak on unmute.
    assert(s.openDiagnosticPie()==OpenStage::opened && !media->boundTo(s));
    media=HostMedia::bind(s,data,graphics,sound);
    assert(media && media->soundSource().get());
    while(s.sceneFrame()<56)s.advanceScene();
    assert(drain(false).empty() && drain(true).empty());
    assert(!s.terminalReport());
    std::cout<<"ENGINE_EVENT_BRIDGE_OK intro=1 install=1 reaction=2 stale=0 muted_replay=0\n";
}

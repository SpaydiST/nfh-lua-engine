#include "diagnostic_pointer.hpp"
#include "world_music_bridge.hpp"
#include "../rebuild_audio/event_audio.hpp"

#include <algorithm>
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
    {
        EventAudio campaign;
        const auto start=[&](const char* id,bool enabled){
            const auto prior=s.sceneSerial();
            assert(s.openStage(id)==OpenStage::opened && s.sceneSerial()!=prior);
            auto source=HostMedia::bind(s,data,graphics,sound);
            assert(source && source->boundTo(s) && source->soundSource().get());
            const auto drain=[&](bool play){
                return campaign.drain(s.sceneSerial(),s.soundRequests(),s.data().levelData(),
                                      source->soundSource().get(),play);
            };
            nfh::b84::audio::WorldMusic music;
            assert(s.sceneFrame()==0 && drain(true).empty() && !worldMusicTick(music,s));
            s.enableWalkPacer(1000);
            assert(!s.pollWalk(1001) && s.sceneFrame()==0 && drain(true).empty());
            (void)s.pollWalk(1084);
            assert(s.sceneFrame()==1 && !s.soundRequests().empty());
            const auto first=worldMusicTick(music,s);
            assert(first && first->track==nfh::b84::audio::MusicTrack::normal && first->transitionMs==500);
            const auto& cue=s.soundRequests().front();
            assert(cue.logicFrame==0 && !cue.event && cue.exactMusic=="music/jingle_levelstart.mp3");
            const auto heard=drain(enabled);
            if(enabled){
                assert(!heard.empty() && heard[0].logicFrame==0 && heard[0].music &&
                       heard[0].member=="music/jingle_levelstart.mp3");
            }else assert(heard.empty());
            assert(drain(true).empty());
            s.disableWalkPacer();
            assert(!s.pollWalk(6500) && s.sceneFrame()==1 && drain(true).empty());
            for(unsigned i=0;i<60;++i){
                s.advanceScene();
                const auto message=worldMusicTick(music,s);
                assert(bool(message)==((s.sceneFrame()-1u)%13u==0u));
                if(message)assert(message->track==nfh::b84::audio::MusicTrack::normal);
            }
            const auto& journal=s.soundRequests();
            assert(std::count_if(journal.begin(),journal.end(),[](const auto& r){
                return r.exactMusic=="music/jingle_levelstart.mp3";})==1);
            assert(std::count_if(journal.begin(),journal.end(),[](const auto& r){
                return r.event==5u;})==1);
        };
        start("level_mail",true);
        start("level_mail",true); // restart, new scene serial
        start("level_sofa",false);
        start("level_peep",true);
        std::cout<<"CAMPAIGN_AUDIO_START_OK normal=3 muted=1 duplicate=0 late=0\n";
    }
    {
        nfh::b84::audio::WorldMusic music;
        assert(s.openStage("level_peep",true,RunSession::IntroGate::waitForPresentation)==OpenStage::opened);
        const auto serial=s.sceneSerial();
        for(unsigned n=1;n<=19;++n){
            assert(s.pollEpisodeIntro(serial,n*100u) && s.sceneFrame()==n);
            const auto request=worldMusicTick(music,s);
            assert(bool(request)==(n==1 || n==14));
            if(request)assert(request->track==nfh::b84::audio::MusicTrack::normal);
        }
        assert(s.acknowledgeEpisodeIntro(serial));
        for(unsigned n=20;n<=27;++n){
            s.advanceScene();
            assert(s.sceneFrame()==n && bool(worldMusicTick(music,s))==(n==27));
        }
        assert(std::count_if(s.soundRequests().begin(),s.soundRequests().end(),[](const auto& event){
            return event.exactMusic=="music/jingle_levelstart.mp3";})==1);
        std::cout<<"INTRO_MUSIC_OK before=1,14 enabled=27 jingle=1\n";
    }
    {
        nfh::b84::audio::WorldMusic music;
        assert(s.openStage("level_peep")==OpenStage::opened);
        auto world=HostMedia::bind(s,data,graphics,sound);
        assert(world);
        for(unsigned n=1;n<=53;++n){
            if(n==40)assert(dispatchDiagnosticPointer(s,*world,{530,407},"",WorldButton::right).result==Result::walk);
            s.advanceScene();
            const auto request=worldMusicTick(music,s);
            assert(bool(request)==((n-1)%13==0));
            using Track=nfh::b84::audio::MusicTrack;
            if(request)assert(request->transitionMs==500 && request->track==(n==40?Track::slow:Track::normal));
        }
        std::cout<<"REAL_POINTER_MUSIC_OK frames=1,14,27:normal 40:slow 53:normal\n";
    }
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
    nfh::b84::audio::WorldMusic diagnostic;
    assert(!worldMusicTick(diagnostic,s));
    assert(intro.size()==1 && intro.front().member=="sfx/levelstart.wav" && intro.front().pcm);
    assert(drain().empty());
    assert(dispatchDiagnosticPointer(s,*media,{660,340}).result==Result::action);
    assert(advance(95).empty() && s.heldItem("superglue")==1);
    assert(dispatchDiagnosticPointer(s,*media,{55,320}).result==Result::action);
    assert(advance(158).empty() && s.actor()->room()=="toi");
    assert(dispatchDiagnosticPointer(s,*media,{455,325},"superglue").result==Result::action);
    assert(advance(178).empty() && s.heldItem("superglue")==1);
    auto installed=advance(179);
    // One World generator: level start, this install, one idle gesture of
    // the waiting Woody, then the reaction. Default seed 0x1105.
    nfh::b84::rebuild::tick::WorldRandom random;
    (void)random.next();
    const auto install="sfx/install"+std::to_string(random.next()%2+1)+".wav";
    (void)random.next();
    const auto big="sfx/big"+std::to_string(random.next()%3+1)+".wav";
    assert(installed.size()==1 && installed[0].logicFrame==179 && installed[0].member==install &&
           installed[0].pcm && !s.heldItem("superglue"));
    assert(drain().empty());
    assert(advance(696).empty());
    auto reaction=advance(697);
    assert(reaction.size()==2 && reaction[0].logicFrame==697 && reaction[1].logicFrame==697 &&
           reaction[0].member==big && reaction[0].pcm &&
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

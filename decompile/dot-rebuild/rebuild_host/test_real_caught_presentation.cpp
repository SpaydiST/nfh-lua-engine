#include "host_media.hpp"
#include "episode_snapshot.hpp"
#include "../rebuild_audio/event_audio.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error Run the caught presentation regression with assertions.
#endif

using namespace nfh::rebuild;
namespace fs=std::filesystem;
namespace audio=nfh::b84::audio;

static void check(const fs::path& data,const fs::path& graphics,const fs::path& sound,
                  std::string stage,unsigned seed,std::string kill,unsigned frames,unsigned cues){
    RunSession s(data,true);
    assert(s.openStage(stage)==OpenStage::opened);
    s.seedPresentation(seed);
    auto media=HostMedia::bind(s,data,graphics,sound);
    assert(media && media->hasGraphicsArchive() && media->hasSoundArchive());
    audio::EventAudio audio;
    const auto drain=[&]{
        return audio.drain(s.sceneSerial(),s.soundRequests(),s.data().levelData(),media->soundSource().get(),true);
    };
    for(unsigned i=0;i<100 && s.startupPending();++i)s.advanceScene();
    if(stage=="level_peep"){
        for(auto door:{"room3/room2","room2/room1"}){
            assert(s.useNamedDoor(door));
            for(unsigned i=0;i<600 && s.doorCommandPending();++i)s.advanceScene();
            assert(!s.doorCommandPending());
        }
    }else if(stage=="level_sofa")assert(s.routeToAdjacentRoom("lir"));
    else assert(s.edgeWalk(false)); // Approach Neighbor from the opposite side.
    for(unsigned i=0;i<2000 && !s.terminalReport();++i)s.advanceScene();
    const auto* report=s.terminalReport();
    assert(report && report->notice.mode==nfh84::rules::Mode::caught && !report->profileResult);
    assert(!s.resultReady() && !s.caughtPresentationActive() && !s.clickWalk({400,400}));
    for(const auto& hit:drain())assert(hit.member!="music/jingle_caught.mp3");
    ui::State hud;
    hud.page=ui::Page::play;
    assert(ui::snapshot(hud,s,"").outcome.empty());
    auto sync=[&]{const auto r=media->synchronize(scene_media::Alpha::straight);assert(r && *r);};
    sync();
    const auto verdict=s.sceneFrame();
    // The capture takes the next draw after every event sound so far.
    nfh::b84::rebuild::tick::WorldRandom same(seed);
    for(const auto& r:s.soundRequests())if(r.event)assert(r.roll==same.next());
    assert(kill=="kill"+std::to_string(same.next()%3+1));
    std::vector<std::uint8_t> pixels(800u*512*4);
    scene_media::PlaybackDraw pass{true,{},{800,512},{pixels.data(),pixels.size(),0,800*4},{0,0,800,512}};
    unsigned fearFrames=0,killFrames=0,fearCues=0,killCues=0,firstKill=0;
    std::string fear;
    std::uint32_t now=1000;
    s.enableWalkPacer(now);
    for(unsigned i=0;i<600 && !s.resultReady();++i){
        s.pollWalk(now+=84);
        assert(s.sceneFrame()==verdict+i+1 && s.terminalReport()==report);
        assert(s.caughtPresentationActive()==!s.resultReady());
        const auto events=drain();
        if(!i)assert(events.size()==1 && events[0].music && events[0].member=="music/jingle_caught.mp3");
        else if(s.resultReady())assert(events.size()==1 && events[0].pcm && events[0].member=="sfx/applause.wav");
        else assert(events.empty());
        assert(drain().empty());
        sync();
        const auto& rooms=s.data().active()->layout.rooms;
        const auto room=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){return r.name==s.actor()->room();});
        assert(room!=rooms.end());
        const auto at=s.actor()->actor()->location.position;
        pass.target_adjustment={400-room->offset.x-at.x,420-room->offset.y-at.y};
        const auto draw=media->draw(pass);
        assert(draw && *draw);
        for(const auto& f:draw->frames){
            if(!f.frame || !f.progressed)continue;
            const auto& clip=f.frame->clip;
            if(f.instance=="woody" && (clip=="fear1" || clip=="fear3")){
                if(!fearFrames)fear=clip;
                assert(fear==clip && f.frame->index==fearFrames && f.queued && f.media==scene_media::MediaError::none);
                ++fearFrames;
            }else if(f.instance=="neighbor" && clip.find("kill")==0){
                if(!killFrames)firstKill=s.sceneFrame();
                assert(fearFrames==9 && clip==kill && f.frame->index==killFrames);
                assert(f.queued && f.media==scene_media::MediaError::none);
                ++killFrames;
            }
        }
        for(const auto& c:draw->cues){
            if(c.instance=="neighbor" && c.frame.clip==kill){assert(c.pcm);++killCues;}
            if(c.instance=="woody" && c.frame.clip==fear){assert(c.pcm);++fearCues;}
        }
        if(killFrames){
            assert(s.actor()->actor()->animation=="inv");
            for(const auto& f:draw->frames)if(f.instance=="woody")assert(!f.queued);
        }
        if(killFrames==1){
            assert(ui::snapshot(hud,s,"").outcome.empty());
            pass.advance=false;
            const auto repaint=media->draw(pass);
            assert(repaint && *repaint && repaint->cues.empty());
            pass.advance=true;
            s.disableWalkPacer();
            s.pollWalk(now+=1000);
            assert(s.sceneFrame()==firstKill && drain().empty());
            s.enableWalkPacer(now);
        }
    }
    const auto end=s.sceneFrame();
    std::cout<<stage<<" "<<verdict<<" "<<fear<<":"<<fearFrames<<"/"<<fearCues<<" "<<kill<<":"<<killFrames
             <<"/"<<killCues<<" first="<<firstKill<<" end="<<end<<std::endl;
    assert(s.resultReady() && !s.caughtPresentationActive() && !s.advanceScene() && s.sceneFrame()==end);
    assert(fear==(stage=="level_mail"?"fear1":"fear3"));
    assert(ui::snapshot(hud,s,"").outcome=="failed");
    assert(fearFrames==9 && fearCues==2 && killFrames==frames && killCues==cues);
    assert(end==firstKill+frames+(stage=="level_peep"?0u:1u));
    assert(s.openStage(stage)==OpenStage::opened && s.sceneFrame()==0 && s.soundRequests().empty());
    assert(!s.terminalReport() && !s.caughtPresentationActive() && !s.resultReady() && !media->boundTo(s));
}

int main(int argc,char** argv){
    if(argc!=2 && argc!=4)return 2;
    const fs::path data=argv[1],graphics=argc==4?argv[2]:"",sound=argc==4?argv[3]:"";
    using Random=nfh::b84::rebuild::tick::WorldRandom;
    assert(Random(1).next()==0xe2450886u && Random(2).next()==0x108f949fu && Random(5).next()==0x1fa4282fu);
    const nfh::b84::motion::RoomWalkPath path{{50,300},{450,300}};
    assert(CaughtPresentation::stagingPoint(path,200,200,true).x==165);
    assert(CaughtPresentation::stagingPoint(path,200,200,false).x==235);
    assert(CaughtPresentation::stagingPoint(path,50,52,false).x==50);
    assert(CaughtPresentation::stagingPoint(path,450,448,true).x==450);
    check(data,graphics,sound,"level_peep",3,"kill1",60,14);
    check(data,graphics,sound,"level_mail",1,"kill2",76,21);
    check(data,graphics,sound,"level_sofa",5,"kill3",68,20);
    std::cout<<"CAUGHT_PRESENTATION_OK verdict, EndJobs, sprites, PCM, jingles, frozen result, restart\n";
}

#include "host_media.hpp"
#include "../rebuild_sofa/sofa_noise.hpp"
#include "../rebuild_jobs/walk_room_noise.hpp"
#include <algorithm>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>

#ifdef NDEBUG
#error Sofa verification requires enabled assertions.
#endif

namespace fs=std::filesystem;
namespace r=nfh::b84::scene_render;
using namespace nfh::rebuild;
using namespace nfh::b84::rebuild;
using nfh84::rules::Mode;

namespace {
void introAndMedia(const fs::path& data){
    RunSession s(data,true);
    assert(s.openStage("level_sofa")==OpenStage::opened && s.startupPending() && s.sofaNeighbor());
    assert(!s.mailNeighbor() && !s.stockNeighbor());
    assert(s.sofaNeighbor()->actor.room=="lir" && s.classicWoody()->room=="fro");
    assert(s.activeSofaObject("lir/sofa")==true && s.activeSofaObject("lir/tv")==true);
    assert(!s.useNamedAntenna() && !s.useNamedArk());
    auto media=HostMedia::bind(s,data);
    assert(media);
    const bool gfx=media->hasGraphicsArchive(), sound=media->hasSoundArchive();
    assert(gfx || media->graphicsSource().status==nfh::bnd::MediaStatus::missing);
    assert(sound || media->soundSource().status==nfh::bnd::MediaStatus::missing);
    // The test viewport deliberately contains both rooms, not a camera guess.
    std::vector<std::uint8_t> pixels(1800u*768u*4u,0x3c);
    const r::PlaybackDraw pass{true,{0,0},{1800,768},{pixels.data(),pixels.size(),0,1800*4},{0,0,1800,768}};
    bool neighborPcm=false,woodyPcm=false,sofaPcm=false;
    for(unsigned frame=0;frame<56;++frame){
        assert(s.sceneFrame()==frame && !s.terminalReport());
        const auto before=media->synchronize(r::Alpha::straight);
        assert(before && *before);
        const auto drawn=media->draw(pass);
        assert(drawn && *drawn);
        if(frame==0){
            for(const auto& [id,resource]:std::initializer_list<std::pair<std::string_view,std::string_view>>{
                    {"neighbor","neighbor/n_ms2_0000.tga"},{"woody","woody/w_ms2_0004.tga"},
                    {"lir/sofa","lir/sofa/sofa_ms.tga"}}){
                const auto f=std::find_if(drawn->frames.begin(),drawn->frames.end(),
                    [key=id](const auto& candidate){return candidate.instance==key;});
                assert(f!=drawn->frames.end() && f->member==resource && f->queued==gfx);
                assert(f->media==(gfx?r::MediaError::none:r::MediaError::archive_unavailable));
            }
            assert(std::any_of(pixels.begin(),pixels.end(),[](auto v){return v!=0x3c;})==gfx);
        }
        const auto& noise=s.scriptQueue().sorted();
        if(frame>=3 && frame<22){
            assert(noise.size()==1 && noise.front().name==u"fro" && noise.front().key==1 &&
                   noise.front().flags==0x100u);
        }else assert(noise.empty());
        if(frame==22)assert(!s.classicWoody()->room && s.doorBusy("fro/anc"));
        for(const auto& c:drawn->cues){
            if(!c.pcm)continue;
            assert(c.media==r::MediaError::none && c.pcm->pcm.frames && c.pcm->pcm.sample_bytes);
            if(c.instance=="neighbor" && c.member=="sfx/na_step1.wav")neighborPcm=true;
            if(c.instance=="woody" && c.member=="sfx/wod_step1a.wav")woodyPcm=true;
            if(c.instance=="lir/sofa" && c.member=="sfx/na_sitsdown1.wav")sofaPcm=true;
        }
        s.advanceScene();
    }
    assert(neighborPcm==sound && woodyPcm==sound && sofaPcm==sound);
    assert(!s.startupPending() && s.actor()->room()=="anc" && s.sofaNeighbor()->fault.empty());
    assert(s.openStage("level_mail")==OpenStage::opened && !s.sofaNeighbor() && s.mailNeighbor());
    assert(!media->synchronize() && !media->draw(pass));
    std::cout<<"SOFA_INTRO_OK 56 frames, graphics="<<(gfx?"Woody+Neighbor+sofa":"metadata")
             <<" PCM="<<(sound?"both actors+seat":"not mounted")<<" reload-safe\n";
}

struct Run {
    RunSession scene;
    explicit Run(const fs::path& data,std::optional<fs::path> profile={}):scene(data,true,profile){
        assert(scene.openStage("level_sofa")==OpenStage::opened && scene.sofaNeighbor());
        until(56);
        assert(scene.actor()->room()=="anc" && !scene.startupPending());
    }
    void tick(){
        assert(!scene.terminalReport());
        const auto t=scene.sceneFrame();
        scene.advanceScene();
        const auto npc=scene.sofaNeighbor();
        assert(scene.sceneFrame()==t+1 && npc && npc->fault.empty() &&
               npc->status!=shs::RuntimeStatus::blocked &&
               npc->actor.failure==nfh::b84::motion::StockNeighborFailure::none);
    }
    void until(unsigned frame){
        while(scene.sceneFrame()<frame)tick();
        assert(scene.sceneFrame()==frame);
    }
    void drain(){
        const auto busy=[this]{return scene.arkCommandPending() || scene.doorCommandPending() ||
            scene.combineCommandPending() || scene.hideCommandPending();};
        for(unsigned n=0;n<512 && busy();++n)tick();
        assert(!busy() && !scene.terminalReport());
    }
    void room(std::string_view name){
        assert(scene.routeToAdjacentRoom(name));drain();
        assert(scene.actor() && scene.actor()->room()==name);
    }
    void take(std::string_view from,std::string_view item){
        assert(scene.heldItem(item)==0 && scene.useClassicContainer(from));
        drain();
        assert(scene.heldItem(item)==1);
    }
    void combine(std::string_view from,std::string_view item,std::string_view to){
        assert(scene.combineNamed(from,item));
        assert(scene.heldItem(item)==1 && scene.activeSofaObject(from)==true);
        assert(!scene.combineNamed(from,item) && !scene.useNamedHideout());
        drain();
        assert(scene.heldItem(item)==0 && scene.activeSofaObject(from)==false &&
               scene.activeSofaObject(to)==true && !scene.combineNamed(from,item));
    }
};

void expectMicrowaveWatch(const ScriptQueue& queue,bool armed){
    assert(queue.watches().size()==(armed?4u:3u) && queue.pending().empty());
    const auto& last=queue.watches().back();
    if(armed){
        assert(last.message==u"dirty_microwave" && last.route_actor==u"neighbor" &&
               last.probe_actor==u"neighbor" && last.probe_target==u"kit/microwavedirty" &&
               last.key==-1 && last.flags==0x1002u);
    }else{
        assert(last.message==u"wakeup" && last.route_actor==u"chili" && !last.probe_target);
    }
}

void microwave(const fs::path& data){
    Run run(data);
    auto& s=run.scene;
    expectMicrowaveWatch(s.scriptQueue(),true);
    run.room("kit");
    assert(!s.combineNamed("kit/microwave","egg"));
    run.take("kit/fridge","egg");
    assert(!s.combineNamed("kit/beer","egg") && s.heldItem("egg")==1);
    run.combine("kit/microwave","egg","kit/microwavedirty");
    assert(s.sceneFrame()==196 && !s.sofaNeighbor()->points);
    expectMicrowaveWatch(s.scriptQueue(),true);
    run.room("anc");
    run.until(276);
    const auto at=s.sofaNeighbor();
    assert(at->actor.room=="kit" && at->actor.position==(nfh::b84::routing::Point{295,420}) &&
           at->state.state==3 && at->state.resume==2 && !at->points);
    // First same-room hit: actor (295,420), neighbor hotspot (298,395).
    // No earlier delivery against an inactive object, sprite anchor or other room.
    expectMicrowaveWatch(s.scriptQueue(),true);
    run.until(277);
    expectMicrowaveWatch(s.scriptQueue(),false);
    assert(s.sofaNeighbor()->state.state==2 && !s.sofaNeighbor()->points);
    run.until(296);
    assert(!s.sofaNeighbor()->points);
    run.tick();
    assert(s.sofaNeighbor()->points==10 && s.sofaNeighbor()->count==1);
    run.until(381);
    assert(s.activeSofaObject("kit/microwave")==true && s.activeSofaObject("kit/microwavedirty")==false);
    assert(std::any_of(s.activations().begin(),s.activations().end(),[](const auto& a){
        return a.packet.object==u"kit/microwave" && a.packet.animation==u"ms" && a.incarnation==1;
    }));
    run.until(900);
    assert(s.sofaNeighbor()->count==1 && s.sofaNeighbor()->state.intactVisits>=2);
    expectMicrowaveWatch(s.scriptQueue(),false);
    assert(s.openStage("level_sofa")==OpenStage::opened);
    expectMicrowaveWatch(s.scriptQueue(),true);
    std::cout<<"SOFA_MICROWAVE_OK egg -> nearobj -> reaction 297 -> restore 381 -> resumes beer route\n";
}

// Use the original generic rules with a deliberately artificial loud
// room source and simulated recipient. This checks delivery, not NPC AI.
void noiseRoutingFixture(std::string_view xml){
    struct Gate {
        bool dogPresent=false;
        std::optional<GateObject> find_object(const Name& n) const {
            if(n==u"neighbor")return GateObject{1,1u,0x20u,0};
            if(n==u"dog" && dogPresent)return GateObject{2,2u,0x20u,0};
            return {};
        }
        std::optional<RoomId> find_room(const Name& n) const {
            if(n==u"boiler")return 2;
            if(n==u"hall")return 1;
            return {};
        }
        std::int32_t hotspot_x(const GateObject&,const Name&) const {return 0;}
    } gate;
    ScriptQueue q;
    assert(attachGenericNoiseWatches(q,xml) && !attachGenericNoiseWatches(q,xml));
    WalkRoomNoise walking(&q);
    bool busy=true;
    unsigned alarms=0,wakeups=0;
    const auto turn=[&]{
        q.tick_world(gate,[&](const BehaviorRecord& row){
            if(row.message==u"alarm"){
                ++alarms;
                assert(row.route_actor==u"neighbor" && row.probe_target==u"boiler" &&
                       row.key==2 && (row.flags&~0x200u)==0x2104u);
                return busy?Delivery::deferred:Delivery::accepted;
            }
            assert(row.message==u"wakeup" && row.route_actor==u"dog" && row.probe_target==u"boiler" &&
                   (row.flags&~0x200u)==0x2101u);
            ++wakeups;
            return Delivery::accepted;
        });
    };
    q.insert_sorted({u"missing-room",2,0x100u});
    turn(); // the room name must resolve, even for the house rule
    assert(!alarms && !wakeups && q.pending().empty());
    assert(q.remove_first_by_name(u"missing-room"));
    q.insert_sorted({u"boiler",2,0x100u});
    walking.publish("hall",1);
    walking.publish("hall",1);
    assert(q.sorted().size()==2);
    gate.dogPresent=true;
    turn(); // lower first key blocks alarm; wakeup still reaches its own room
    assert(!alarms && wakeups==1 && q.pending().empty());
    walking.clear();
    turn();
    assert(alarms==1 && wakeups==2 && q.pending().size()==1);
    assert(q.remove_first_by_name(u"boiler"));
    turn(); // busy recipient defers, even after the source goes quiet
    assert(alarms==2 && wakeups==2 && q.pending().size()==1);
    busy=false;
    turn();
    assert(alarms==3 && wakeups==2 && q.pending().empty());
    turn();
    assert(alarms==3 && wakeups==2);
    std::cout<<"ROOM_NOISE_ROUTING_OK native rules, synthetic sources and recipient, retry after source removal\n";
}

void sawAndRepair(const fs::path& data){
    Run run(data);
    auto& s=run.scene;
    const auto& scripts=s.scriptQueue();
    assert(scripts.sorted().empty());
    expectMicrowaveWatch(scripts,true);
    auto watch=scripts.watches().begin();
    assert(watch->message==u"alarm" && watch->route_actor==u"neighbor" && watch->probe_actor==u"neighbor" &&
           !watch->probe_target && watch->key==2 && watch->flags==0x2004u);
    for(const auto* name:{u"dog",u"chili"}){
        ++watch;
        assert(watch->message==u"wakeup" && watch->route_actor==name && watch->probe_actor==name &&
               !watch->probe_target && watch->key==1 && watch->flags==0x2001u);
    }
    ScriptQueue other;
    auto bytes=s.data().levelData().read("generic/trigger.xml");
    std::string source(bytes.begin(),bytes.end());
    noiseRoutingFixture(source);
    const auto threshold=source.find("noise=\"2\"");
    assert(threshold!=std::string::npos);
    source[threshold+7]='1';
    assert(!shs::attachNoiseWatches(other,source) && other.watches().empty());

    // Let the first trip finish. Cooking the egg before the second trip
    // leaves time for the full saw job and escape, even with catches enabled.
    run.take("anc/ark","saw");
    assert(!s.combineNamed("lir/sofa","saw"));
    run.until(390);
    run.room("kit");
    run.take("kit/fridge","egg");
    run.combine("kit/microwave","egg","kit/microwavedirty");
    run.room("anc");
    run.until(612);
    run.room("lir");
    assert(s.sceneFrame()==692 && !s.combineNamed("lir/sofa","egg") && s.combineNamed("lir/sofa","saw"));
    run.until(705);
    // The approach is still active at 705. At 706 its room key has
    // been replaced by Use's distinct object key, never both at once.
    assert(scripts.sorted().size()==1 && scripts.sorted().front().name==u"lir" &&
           scripts.sorted().front().key==1 && scripts.sorted().front().flags==0x100u &&
           s.heldItem("saw")==1 && s.activeSofaObject("lir/sofa")==true);
    auto media=HostMedia::bind(s,data);
    assert(media);
    std::vector<std::uint8_t> pixels(1024u*768u*4u);
    const r::PlaybackDraw pass{true,{0,0},{1024,768},{pixels.data(),pixels.size(),0,1024*4},{0,0,1024,768}};
    bool sawCue=false;
    for(unsigned frame=706;frame<=886;++frame){
        run.tick();
        assert(s.sceneFrame()==frame && s.combineCommandPending() && s.heldItem("saw")==1);
        assert(scripts.sorted().size()==1 && scripts.pending().empty() && scripts.watches().size()==3);
        const auto& entry=scripts.sorted().front();
        assert(entry.name==u"lir/sofa" && entry.key==1 && !entry.flags);
        assert(!s.combineNamed("lir/sofa","saw") && !s.routeToAdjacentRoom("anc"));
        if(frame>726)continue;
        auto synced=media->synchronize(r::Alpha::straight);
        assert(synced && *synced);
        auto drawn=media->draw(pass);
        assert(drawn && *drawn);
        if(frame==706){
            const auto first=std::find_if(drawn->frames.begin(),drawn->frames.end(),
                [](const auto& f){return f.instance=="lir/sofa";});
            assert(first!=drawn->frames.end() && first->member=="lir/sofa/w_saw_sofa_0000.tga" &&
                   first->queued==media->hasGraphicsArchive());
        }
        for(const auto& cue:drawn->cues)if(cue.instance=="lir/sofa" && cue.member=="sfx/wod_saw2.wav"){
            assert(bool(cue.pcm)==media->hasSoundArchive());
            if(cue.pcm)assert(cue.media==r::MediaError::none && cue.pcm->pcm.frames && cue.pcm->pcm.sample_bytes);
            sawCue=true;
        }
    }
    assert(sawCue && s.sofaNeighbor()->points==10 && s.sofaNeighbor()->count==1);
    run.tick();
    assert(s.sceneFrame()==887 && scripts.sorted().empty() && !s.combineCommandPending() && !s.heldItem("saw"));
    assert(s.activeSofaObject("lir/sofa")==false && s.activeSofaObject("lir/sofa_broken")==true);
    const auto rows=s.drawRecords();
    const auto product=std::find_if(rows.begin(),rows.end(),[](const auto& row){return row.name=="lir/sofa_broken";});
    assert(product!=rows.end() && product->active && product->layer==1 && product->animation==u"ms" &&
           product->incarnation==1 && product->room=="lir");
    const auto activated=[&](unsigned frame,const char16_t* name,const char16_t* pose,unsigned generation){
        return std::any_of(s.activations().begin(),s.activations().end(),[&](const auto& a){
            return a.logicFrame==frame && a.packet.object==name && a.packet.animation==pose &&
                   a.packet.frame==0 && a.incarnation==generation;
        });
    };
    assert(activated(706,u"woody",u"inv",0) && activated(706,u"lir/sofa",u"woody_saw",0));
    assert(activated(887,u"woody",u"smile",0) && activated(887,u"lir/sofa",u"ms",0));
    assert(activated(887,u"lir/sofa_broken",u"ms",product->incarnation));
    assert(!s.combineNamed("lir/sofa","saw") && s.sofaNeighbor()->points==10);
    run.room("anc");
    run.until(1006);
    assert(s.sofaNeighbor()->points==10);
    run.tick();
    assert(s.sofaNeighbor()->points==38 && s.sofaNeighbor()->count==2);
    run.until(1142);
    assert(activated(1009,u"lir/sofa_broken",u"neighbor_fall",1) && activated(1093,u"neighbor",u"use_low",0));
    assert(activated(1142,u"lir/sofa",u"ms",1) && s.activeSofaObject("lir/sofa")==true &&
           s.activeSofaObject("lir/sofa_broken")==false && !s.combineNamed("lir/sofa","saw"));
    assert(!s.terminalReport() && scripts.pending().empty() && scripts.sorted().empty());
    std::cout<<"SOFA_SAW_OK noise=1@706..886 installed=887 layer=1 reaction=1007 fall=1009 restored=1142"
             <<" graphics="<<media->hasGraphicsArchive()<<" PCM="<<media->hasSoundArchive()<<'\n';
}

void caughtBeforeSawCommit(const fs::path& data){
    Run run(data);
    auto& s=run.scene;
    run.take("anc/ark","saw");
    run.until(190);
    run.room("lir");
    assert(s.combineNamed("lir/sofa","saw"));
    run.until(398);
    assert(!s.terminalReport() && s.scriptQueue().sorted().size()==1);
    run.tick();
    assert(s.terminalReport() && s.terminalReport()->notice.mode==Mode::caught && s.sceneFrame()==399);
    assert(!s.advanceScene() && s.heldItem("saw")==1 && s.activeSofaObject("lir/sofa")==true);
    assert(s.caughtPresentationActive() && !s.resultReady());
    assert(!s.activeSofaObject("lir/sofa_broken").value_or(false) && !s.sofaNeighbor()->points);
    // Restart during the ending: no stale action, noise or end job survives.
    assert(s.openStage("level_sofa")==OpenStage::opened && s.sofaNeighbor() && !s.terminalReport());
    assert(s.scriptQueue().sorted().empty() && s.scriptQueue().pending().empty() &&
           !s.combineCommandPending() && !s.heldItem("saw"));
    expectMicrowaveWatch(s.scriptQueue(),true);
}

void winAndSave(const fs::path& data,const fs::path& profile){
    Run run(data,profile);
    auto& s=run.scene;
    run.room("toi");
    run.take("toi/firstaid","laxative");
    run.take("toi/paperbracket","toiletpaper");
    run.combine("toi/toilet","toiletpaper","toi/toiletstuffed");
    run.room("anc");
    run.room("lir");
    assert(s.useNamedAntenna());
    run.drain();
    assert(s.activeSofaObject("lir/twistedantenna")==true && !s.useNamedAntenna() && !s.sofaNeighbor()->points);
    run.room("anc");run.room("kit");
    assert(s.sofaNeighbor()->points==15 && s.sofaNeighbor()->count==1);
    run.combine("kit/beer","laxative","kit/laxativebeer");
    assert(s.activeSofaObject("lir/tv")==true && s.sofaNeighbor()->points==15);
    run.room("anc");
    assert(s.useNamedHideout());run.drain();
    assert(s.hidePhase()==nfh::b84::motion::HidePhase::inside && !s.edgeWalk(true));
    run.until(1068);
    assert(s.sofaNeighbor()->actor.room=="anc" && s.actor()->room()=="anc" && !s.terminalReport());
    assert(s.sofaNeighbor()->points==33 && s.sofaNeighbor()->count==2);
    run.until(1192);
    assert(s.sofaNeighbor()->points==46 && s.sofaNeighbor()->count==3);
    run.until(1215);
    assert(s.sofaNeighbor()->points==59 && s.sofaNeighbor()->count==4 && !s.terminalReport());
    run.until(1312);
    const auto* report=s.terminalReport();
    assert(s.reactionPreludes()==4); // one 47b350 per trick: the camera moves once each
    assert(report && report->notice.won && report->notice.mode==Mode::won &&
           report->notice.frame==1312 && report->notice.elapsed<3600 &&
           report->notice.quota==59 && report->notice.distinctTricks==4);
    assert(report->profileResult==ApplyWorldResult::applied && report->save==StageSaveStatus::written);
    UserData reopened(s.data().catalog());
    assert(reopened.load(profile));
    const auto* sofa=reopened.findLevel("level_sofa");
    assert(sofa && sofa->quota==59 && sofa->score==4 && sofa->state==LevelState::finished);
    assert(!s.advanceScene() && s.sceneFrame()==1312);
    std::ifstream original(profile/"userdata.ngh",std::ios::binary);
    const std::string sentinel((std::istreambuf_iterator<char>(original)),{});
    assert(sentinel=="untouched fixture");
    std::cout<<"SOFA_SESSION_WIN_OK frame=1312 quota=59 distinct=4 rebuilt profile saved/reopened\n";
}
} // namespace

int main(int argc,char** argv){
    if(argc!=2)return 2;
    const fs::path data(argv[1]);
    // Run in a fresh test directory. Never target a real game profile.
    const auto profile=fs::current_path()/"sofa-test-profile";
    assert(fs::create_directory(profile));
    {std::ofstream f(profile/"userdata.ngh",std::ios::binary);f<<"untouched fixture";assert(f.good());}
    introAndMedia(data);
    Run caught(data,profile);
    caught.room("lir");
    caught.tick();
    const auto* lost=caught.scene.terminalReport();
    assert(lost && lost->notice.mode==Mode::caught && lost->notice.frame==132 &&
           lost->notice.quota==0 && !lost->profileResult && lost->save==StageSaveStatus::not_needed);
    microwave(data);
    sawAndRepair(data);
    caughtBeforeSawCommit(data);
    winAndSave(data,profile);
}

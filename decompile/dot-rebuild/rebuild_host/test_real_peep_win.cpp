#include "run_session.hpp"
#ifdef NFH_PEEP_RELEASE_MEDIA
#include "host_media.hpp"
#endif
#include <cassert>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>

#ifdef NDEBUG
#error The Peep win verification requires enabled assertions.
#endif

int main(int argc,char** argv){
    namespace fs=std::filesystem;
    using namespace nfh::rebuild;
    using namespace nfh::b84::rebuild;
    using nfh84::rules::Mode;
    const bool missingRecipe=argc==3 && std::string_view(argv[2])=="missing-recipe";
    if(argc==3 && std::string_view(argv[2])=="optional-triggers"){
        RunSession session{fs::path(argv[1]),true};
        assert(session.openStage("level_peep")==OpenStage::opened);
        assert(!session.startupPending() && session.actor() && session.stockNeighbor());
        assert(session.actor()->room()=="room3" && session.actor()->actor()->location.position.x==374);
        assert(session.edgeWalk(true) && session.actor()->target());
        const auto goal=*session.actor()->target();
        for(unsigned i=0;i<100 && session.actor()->target();++i)session.advanceScene();
        assert(!session.actor()->target() && session.actor()->actor()->location.position==goal && goal.x>374);
        return 0;
    }
    if(argc!=2 && !missingRecipe)return 2;
    // The test runner supplies a fresh working directory, never the source
    // data dir. The original-format sentinel is neither opened nor changed by
    // the rebuilt profile writer.
    const auto profileDir=fs::current_path()/"peep-win-profile";
    assert(fs::create_directory(profileDir));
    {std::ofstream f(profileDir/"userdata.ngh",std::ios::binary);f<<"untouched fixture";assert(f.good());}
    RunSession s{fs::path(argv[1]),true,profileDir};
    assert(s.openStage("level_peep")==OpenStage::opened);
#ifdef NFH_PEEP_RELEASE_MEDIA
    namespace render=nfh::b84::scene_render;
    auto media=HostMedia::bind(s,fs::path(argv[1]));
    assert(media && media->hasGraphicsArchive() && media->hasSoundArchive());
    std::vector<std::uint8_t> pixels(512u*512u*4u,24);
    const render::PlaybackDraw pass{true,{0,0},{512,512},{pixels.data(),pixels.size(),0,512*4},{0,0,512,512}};
#endif
    const auto tick=[&]{
        assert(!s.terminalReport());
        const auto frame=s.sceneFrame();
        s.advanceScene();
        assert(s.sceneFrame()==frame+1);
        if(const auto* report=s.terminalReport())assert(report->notice.mode==Mode::won);
    };
    const auto drain=[&](auto pending){
        for(unsigned n=0;n<800 && pending() && !s.terminalReport();++n)tick();
        assert(!pending() && !s.terminalReport());
    };
    const auto door=[&](auto target){assert(s.useNamedDoor(target));drain([&]{return s.doorCommandPending();});};
    const auto combine=[&](auto target,auto item){
        assert(s.combineNamed(target,item));drain([&]{return s.combineCommandPending();});
    };
    const auto waitNeighbor=[&](std::string_view room){
        for(unsigned i=0;i<1200 && s.stockNeighbor()->actor.room!=room && !s.terminalReport();++i)tick();
        assert(!s.terminalReport() && s.stockNeighbor()->actor.room==room);
    };
    for(unsigned i=0;i<33;++i)tick();
    door("room3/room2");door("room2/room1");door("room1/room4");door("fro/anc");
    assert(s.useNamedArk());drain([&]{return s.arkCommandPending();});
    assert(s.sceneFrame()==347 && s.heldItem("egg")==1 && s.heldItem("fartbag")==1 && s.heldItem("superglue")==1);
    waitNeighbor("room1");
    const auto installed=[&](std::string_view name,int layer) {
        const auto objects=s.drawRecords();
        const auto found=std::find_if(objects.begin(),objects.end(),[&](const auto& r){return r.name==name;});
        assert(found!=objects.end() && found->active && found->incarnation==1 && found->layer==layer &&
               found->animation==u"ms");
        const auto key=PeepSceneRecords::toName(name);
        assert(std::any_of(s.activations().begin(),s.activations().end(),[&](const auto& a){
            return a.packet.object==key && a.packet.animation==u"ms" && a.packet.frame==0 && a.incarnation==1;
        }));
#ifdef NFH_PEEP_RELEASE_MEDIA
        auto frozen=media->synchronize(render::Alpha::straight);
        assert(frozen && *frozen);
        const auto drawn=media->draw(pass);
        assert(drawn && *drawn);
        const auto graphic=std::find_if(drawn->frames.begin(),drawn->frames.end(),[&](const auto& r){return r.instance==name;});
        if(graphic==drawn->frames.end() || graphic->member.empty() || !graphic->queued)
            std::cerr<<"Release graphics not queued for: "<<name<<'\n';
        assert(graphic!=drawn->frames.end() && !graphic->member.empty() && graphic->queued &&
               graphic->media==render::MediaError::none);
#endif
    };
    door("anc/lir");combine("lir/sofa","fartbag");installed("lir/sofa_fartbag",1);
    assert(s.useNamedAntenna());drain([&]{return s.combineCommandPending();});installed("lir/twistedantenna",3);
    door("lir/anc");
    // Default `end` click is different from the active directed room route.
    assert(!s.useNamedDoor("anc/fro"));
    assert(s.routeToAdjacentRoom("room4"));drain([&]{return s.doorCommandPending();});
    assert(s.sceneFrame()==573 && s.actor()->room()=="room4");
    assert(s.walkToInteraction("room4/room1"));drain([&]{return s.actor() && s.actor()->target().has_value();});
    waitNeighbor("lir");
    assert(s.sceneFrame()==786);
    door("room4/room1");door("room1/kit");combine("kit/microwave","egg");installed("kit/microwavedirty",1);
    door("kit/room1");
    if(missingRecipe){
        assert(s.heldItem("superglue")==1 && !s.combineNamed("kit/binoculars","superglue") &&
               s.heldItem("superglue")==1 && !s.combineCommandPending());
        door("room1/room2");
        assert(s.actor()->room()=="room2");
        return 0;
    }
    combine("kit/binoculars","superglue");installed("kit/binoculars_glue",1);door("room1/room2");
    assert(s.sceneFrame()==1087 && s.actor()->room()=="room2");
    assert(s.heldItem("egg")==0 && s.heldItem("fartbag")==0 && s.heldItem("superglue")==0);
    for(unsigned i=0;i<1200 && !s.terminalReport();++i)tick();
    const auto* report=s.terminalReport();
    assert(s.reactionPreludes()==4); // one 47b350 per trick: the camera moves once each
    assert(report && report->notice.mode==Mode::won && report->notice.won);
    // Both generic alternate wins (quota100 or time expiry) are excluded.
    assert(report->notice.frame==1697 && report->notice.elapsed<3600 && report->notice.quota==97 && report->notice.distinctTricks==4);
    assert(report->profileResult==ApplyWorldResult::applied && report->save==PeepSaveStatus::written);
    UserData reopened(s.data().catalog());
    assert(reopened.load(profileDir));
    const auto* peep=reopened.findLevel("level_peep");
    assert(peep && peep->quota==97 && peep->score==4 && peep->state==LevelState::perfect);
    std::ifstream original(profileDir/"userdata.ngh",std::ios::binary);
    std::string sentinel((std::istreambuf_iterator<char>(original)),{});
    assert(sentinel=="untouched fixture");
    assert(!s.advanceScene() && s.sceneFrame()==1697);
#ifdef NFH_PEEP_RELEASE_MEDIA
    std::cout<<"REAL_PEEP_INSTALLED_MEDIA_OK four replacement sprites loaded at their native effective layers\n";
#endif
    std::cout<<"REAL_PEEP_WIN_OK frame="<<report->notice.frame<<" progress="<<peep->quota
             <<" distinct="<<peep->score<<" rebuilt profile saved/reopened; not a native Windows verdict\n";
}

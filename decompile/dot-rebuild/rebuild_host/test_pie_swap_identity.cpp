#include "pie_kitchen_prelude.hpp"
#include <cassert>
#include <filesystem>
#include <iostream>

#ifdef NDEBUG
#error Pie identity tests require assertions.
#endif

// Inject at the registry boundary to cover all branch combinations and stale
// identities independently from Woody's inventory and input timing.
namespace {
using namespace nfh::rebuild;
namespace b=nfh::b84::rebuild;
namespace tick=b::tick;
namespace jt=b::timing;
using Id=jt::EntityId;
using Name=jt::Name;
using Phase=PieKitchenPrelude::Phase;
struct Host final:tick::TickHost {
    ClassicSceneRegistry& registry;
    PieKitchenPrelude& stock;
    Host(ClassicSceneRegistry& r,PieKitchenPrelude& s):registry(r),stock(s){}
    Name name(Id id)const override{return PeepSceneRecords::toName(registry.get(id)->name);}
    Name animation(Id id)const override{
        if(id==stock.actorId())return stock.observation().actor.animation;
        return registry.get(id)->animation;
    }
    void set_animation(Id id,const Name& pose)override{
        if(id==stock.actorId())stock.setPose(pose);
        else assert(registry.setPose(id,pose));
    }
    std::vector<Name> seen;
    void emit_animation(const jt::AnimationActivation& a)override{
        if(a.object!=u"neighbor")return;
        for(auto name:{u"shavingfoam",u"spit",u"shout2",u"shout2_extra",u"stickyaftershave",
                       u"deohair",u"whippedcream",u"eatcake",u"shave",u"deo"})
            if(a.animation==name)seen.push_back(a.animation);
    }
    std::optional<b::GateObject> find_object(const Name&)const override{return {};}
    std::optional<b::RoomId> find_room(const Name&)const override{return {};}
    std::int32_t hotspot_x(const b::GateObject&,const Name&)const override{return 0;}
    jt::Point progress_anchor(Id)const override{return {};}
    void emit_progress(const jt::ProgressUpdate&)override{assert(false);}
    bool route_behavior(tick::WorldTick&,Id,const Name&,const Name&,std::uint32_t)override{
        assert(false);return false;
    }
};

enum class Fault { none, foam, grease, cream, baseGrease };
constexpr unsigned Foam=1, Glue=2, Grease=4;
void run(const nfh::bnd::Archive& archive,unsigned mask,Fault fault){
    const auto text=[&](const char* path){
        const auto data=archive.read(path);
        return std::string(data.begin(),data.end());
    };
    const auto layout=nfh84::config::parseLayout(text("level_pie/level.xml"));
    auto registry=ClassicSceneRegistry::build(layout,
        nfh84::assets::parseObjectsXml(text("generic/objects.xml")),
        nfh84::assets::parseObjectsXml(text("level_pie/objects.xml")));
    auto doors=LiveDoors::load(layout);
    assert(registry && doors);
    auto stock=PieKitchenPrelude::bind(archive,*registry);
    assert(stock);
    std::vector<std::uint32_t> events;
    unsigned jingles=0;
    Host host(*registry,*stock);
    tick::WorldTick world;
    assert(stock->attach(*registry,*doors,world,[&](auto event,auto file){
        if(event){assert(file.empty());events.push_back(*event);}
        else {assert(file=="music/jingle_joke.mp3");++jingles;}
    }));
    auto actor=std::make_shared<tick::TickActor>(stock->actorId());
    actor->jobs.push(stock);
    world.append_actor(actor);
    assert(world.mark_level_ready(host));

    const auto* cream=registry->find("kit/whippedcream");
    const auto* foam=registry->find("kit/foamcream");
    const auto* lotion=registry->find("toi/aftershave");
    const auto* glue=registry->find("toi/aftershave_glue");
    const auto* grease=registry->find("toi/grease");
    const auto* tin=registry->find("toi/grease_exchanged");
    assert(cream && foam && lotion && glue && grease && tin);
    const auto swap=[&](const auto* base,const auto* product) {
        assert(base->active && !product->active && !base->incarnation && !product->incarnation);
        assert(registry->replace(base->id,base->incarnation,product->id,product->incarnation,
            nfh::b84::routing::Point{0,0},1,u"ms"));
        assert(product->incarnation==1 && product->gfxOrder && !base->active && !base->gfxOrder);
    };
    bool bathInstalled=false,stale=false;
    const bool f=mask&Foam,g=mask&Glue,t=mask&Grease;
    const std::int32_t count=f+g+t;
    const std::int32_t points=15*f+20*g+15*t+3*(g&&t);
    std::vector<std::uint32_t> expected;
    if(f)expected.push_back(3);
    if(g)expected.push_back(3);
    if(t)expected.push_back(g?4:3);
    unsigned normalFrames=0,extraFrames=0;
    std::int32_t awards=0;
    for(unsigned n=1;n<3200;++n){
        assert(world.advance(host)==tick::TickResult::advanced);
        const auto now=stock->observation();
        if(now.state==5 && (mask&Foam) && !foam->incarnation){
            assert(stock->canInstallFoam());
            swap(cream,foam);
            assert(!stock->canInstallFoam());
        }
        if(now.state==7 && now.actor.room=="anc" && !bathInstalled){
            assert(stock->canInstallGlue() && stock->canInstallGrease());
            if(mask&Glue)swap(lotion,glue);
            assert(stock->canInstallGrease());
            if(mask&Grease)swap(grease,tin);
            assert(stock->canInstallGrease()==!(mask&Grease) && stock->canInstallGlue()==!(mask&Glue));
            bathInstalled=true;
        }
        if(now.phase==Phase::blocked){
            assert(stale && !now.points && !now.count && !now.dirty && now.presentationPreludes==1);
            assert(events.empty() && !jingles && !now.timers.combo_remaining && !normalFrames && !extraFrames);
            assert(!stock->canInstallFoam() && !stock->canInstallGlue() && !stock->canInstallGrease());
            std::cout<<"PIE_SWAP_STALE_OK fault="<<int(fault)<<" blocked="<<n<<'\n';
            return;
        }
        if(now.state==6)assert(!stock->canInstallFoam());
        if(now.state==8)assert(!stock->canInstallGlue() && !stock->canInstallGrease());
        if(now.state==10){
            assert(!glue->active && !tin->active && !lotion->active && !grease->active);
            assert(!glue->gfxOrder && !tin->gfxOrder && !stock->canInstallGlue() && !stock->canInstallGrease());
        }
        if(now.state==7){
            assert(cream->active && cream->gfxOrder && cream->animation==u"ms" &&
                   !foam->active && !foam->gfxOrder && stock->canInstallFoam());
        }
        const auto& pose=now.actor.animation;
        if(pose==u"shavingfoam" || pose==u"spit" || (now.state==6 && pose==u"shout2")){
            assert(foam->active && foam->gfxOrder && !cream->active && !cream->gfxOrder);
            assert(foam->animation==(pose==u"shavingfoam"?u"inv":u"ms"));
        }
        // Replace either half with the same logical ID, activity and position
        // but a different incarnation after the selection has been latched.
        if(!stale && fault!=Fault::none && (pose==u"spit" || pose==u"deohair")){
            const auto* item=fault==Fault::foam?foam:fault==Fault::cream?cream:
                             fault==Fault::grease?tin:grease;
            const auto active=item->active;
            const auto generation=item->incarnation;
            if(active)assert(registry->remove(item->id,generation));
            assert(registry->place(item->id,generation,f?"kit":"toi",1));
            if(!active)assert(registry->remove(item->id,item->incarnation));
            assert(item->incarnation==generation+1 && item->active==active);
            stale=true;
        }
        if(now.count!=awards){
            assert(!stale && now.count==awards+1 && now.count<=count);
            assert(events.size()==std::size_t(now.count) && jingles==events.size() &&
                   events.back()==expected.at(awards));
            assert(now.timers.combo_baseline==204 && now.timers.combo_remaining==204 &&
                   now.timers.combo_pause==59 && now.timers.combo_flag==(events.back()==4));
            assert(now.dirty==(awards!=0));
            ++awards;
        }
        if(pose==u"shout2")++normalFrames;
        if(pose==u"shout2_extra")++extraFrames;
        if(now.completedCycles==2){
            assert(fault==Fault::none && bathInstalled && now.points==points && now.count==count &&
                   now.dirty==(count!=0) && now.presentationPreludes==std::uint32_t(count));
            assert(cream->active && lotion->active && grease->active &&
                   !foam->active && !glue->active && !tin->active);
            assert(cream->incarnation==f && foam->incarnation==f && lotion->incarnation==2 &&
                   grease->incarnation==2 && glue->incarnation==g && tin->incarnation==t);
            assert(stock->canInstallFoam() && stock->canInstallGlue() && stock->canInstallGrease());
            assert(!now.timers.combo_remaining && !now.timers.combo_pause && !world.mode());
            assert(events==expected && jingles==expected.size());
            assert(normalFrames==26u*(f+g+(t&&!g)) && extraFrames==92u*(g&&t));
            std::vector<Name> clips{f?u"shavingfoam":u"whippedcream",f?u"spit":u"eatcake"};
            if(f)clips.push_back(u"shout2");
            clips.push_back(g?u"stickyaftershave":u"shave");
            if(g)clips.push_back(u"shout2");
            clips.push_back(t?u"deohair":u"deo");
            if(t)clips.push_back(g?u"shout2_extra":u"shout2");
            clips.insert(clips.end(),{u"whippedcream",u"eatcake",u"shave",u"deo"});
            assert(host.seen==clips);
            std::cout<<"PIE_SWAP_IDENTITY_OK mask="<<mask<<" points="<<points
                     <<" count="<<count<<" cycles=2\n";
            return;
        }
    }
    assert(false);
}
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    const auto archive=nfh::bnd::Archive::open(std::filesystem::path(argv[1])/"gamedata.bnd");
    for(unsigned mask=0;mask<8;++mask)run(archive,mask,Fault::none);
    for(auto fault:{Fault::foam,Fault::cream})run(archive,Foam,fault);
    for(auto fault:{Fault::grease,Fault::baseGrease})run(archive,Grease,fault);
}

#include "pie_kitchen_prelude.hpp"
#include <cassert>
#include <filesystem>
#include <iostream>

#ifdef NDEBUG
#error Pie identity tests require assertions.
#endif

// Independent edge fixtures. These exercise the actual neighbor schedule
// without claiming that the current player inventory allows a second glue,
// or that another visible prank is available to start a combo.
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
    void emit_animation(const jt::AnimationActivation&)override{}
    std::optional<b::GateObject> find_object(const Name&)const override{return {};}
    std::optional<b::RoomId> find_room(const Name&)const override{return {};}
    std::int32_t hotspot_x(const b::GateObject&,const Name&)const override{return 0;}
    jt::Point progress_anchor(Id)const override{return {};}
    void emit_progress(const jt::ProgressUpdate&)override{assert(false);}
    bool route_behavior(tick::WorldTick&,Id,const Name&,const Name&,std::uint32_t)override{
        assert(false);return false;
    }
};

enum class Case { normal, combo, stale };
void run(const nfh::bnd::Archive& archive,Case variant){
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
    const auto* base=registry->find("toi/aftershave");
    const auto* product=registry->find("toi/aftershave_glue");
    assert(base && product);
    unsigned installed=0,shaves=0,shouts=0,shoutTick=0,awardTick=0,dirtyTick=0;
    bool stale=false,zeroFinished=false;
    const bool combo=variant==Case::combo;
    const auto expected=combo?23:20;
    unsigned stickyTick=0;
    for(unsigned n=1;n<2600;++n){
        assert(world.advance(host)==tick::TickResult::advanced);
        const auto now=stock->observation();
        if(now.phase==Phase::blocked){
            assert(variant==Case::stale && stale && !now.points && !now.count && !now.dirty);
            assert(events.empty() && !jingles && !now.timers.combo_remaining && !shouts);
            std::cout<<"PIE_GLUE_STALE_OK old=1 new="<<product->incarnation<<" blocked="<<n<<'\n';
            return;
        }
        // Replace *after* the trip to the retained base marker has begun.
        if(now.state==7 && installed==now.completedCycles && now.actor.room=="anc"){
            assert(stock->canInstallGlue() && base->active && !product->active);
            assert(registry->replace(base->id,base->incarnation,product->id,product->incarnation,
                nfh::b84::routing::Point{0,0},1,u"ms"));
            assert(!stock->canInstallGlue() && product->incarnation==++installed);
        }
        if(now.state==8)assert(!stock->canInstallGlue());
        if(now.actor.animation==u"stickyaftershave" && shaves==now.completedCycles){
            ++shaves;
            stickyTick=n;
            assert(!base->active && !product->active && !product->gfxOrder &&
                   !stock->canInstallGlue() && now.presentationPreludes==shaves);
            if(variant==Case::stale){
                // Simulate retirement and a different incarnation of the same
                // key. Both are inactive again: testing !active alone is wrong.
                assert(registry->place(product->id,product->incarnation,"toi",1));
                assert(registry->remove(product->id,product->incarnation));
                assert(product->incarnation==2);
                stale=true;
            }
            if(combo && shaves==1)world.timers().combo_remaining=300;
        }
        if(now.points && !awardTick){
            assert(now.points==expected && now.count==1 && !now.dirty && now.timers.combo_pause==59);
            assert(now.timers.combo_baseline==204 && now.timers.combo_flag==(combo?1:0));
            assert(combo?now.timers.combo_remaining>204:now.timers.combo_remaining==204);
            assert(shaves==1 && stickyTick && !base->active && !product->active);
            assert(events==std::vector<std::uint32_t>{combo?4u:3u} && jingles==1);
            awardTick=n;
        }
        if(now.actor.animation==u"shout2" || now.actor.animation==u"shout2_extra"){
            assert(now.actor.animation==(combo?u"shout2_extra":u"shout2"));
            assert(awardTick && n>awardTick && shaves==1 && !now.dirty);
            if(!shoutTick)shoutTick=n;
            ++shouts;
        }
        if(now.dirty && !dirtyTick){
            assert(shoutTick && shouts==(combo?92u:26u));
            assert(now.actor.animation==(combo?u"ms3":u"ms2"));
            dirtyTick=n;
        }
        if(now.actor.animation==u"deo" && shaves==2 && !zeroFinished){
            // After a zero-amount reaction the parent still resumes once
            // (0x47bd00 returns low byte zero on entry), but has no children.
            assert(n==stickyTick+60);
            zeroFinished=true;
        }
        if(now.completedCycles==2){
            assert(variant!=Case::stale && zeroFinished && installed==2 && shaves==2 && events.size()==1 && jingles==1);
            assert(now.points==expected && now.count==1 && now.dirty && dirtyTick>shoutTick);
            assert(now.presentationPreludes==2 && base->active && !product->active &&
                   base->incarnation==2 && product->incarnation==2 && stock->canInstallGlue());
            assert(!now.timers.combo_remaining && !now.timers.combo_pause && !world.mode());
            std::cout<<"PIE_GLUE_IDENTITY_OK combo="<<combo<<" award="<<awardTick<<" dirty="<<dirtyTick
                     <<" shoutTicks="<<shouts<<" repeatedQuota=0 cycles=2\n";
            return;
        }
    }
    assert(false);
}
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    const auto archive=nfh::bnd::Archive::open(std::filesystem::path(argv[1])/"gamedata.bnd");
    for(const auto scenario:{Case::normal,Case::combo,Case::stale})run(archive,scenario);
}

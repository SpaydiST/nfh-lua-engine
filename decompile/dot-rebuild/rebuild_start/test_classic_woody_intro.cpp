#include "classic_woody_intro.hpp"

#include <iostream>
#include <map>
#include <stdexcept>
#include <vector>

using namespace nfh::b84::rebuild::startup;
using nfh::b84::routing::Point;

#define CHECK(x) do { if(!(x))throw std::runtime_error("failed: " #x); }while(false)

struct Host final : timed::TimingHost {
    std::uint32_t frame=0;
    std::map<timed::EntityId,timed::Name> poses{{1,u"ms2"},{2,u"ms"},{3,u"ms"}};
    std::vector<std::pair<std::uint32_t,timed::AnimationActivation>> activations;
    std::vector<std::pair<std::uint32_t,Signal>> signals;
    timed::Name name(timed::EntityId id) const override {
        if(id==1)return u"woody";
        if(id==2)return u"fro/anc";
        if(id==3)return u"anc/fro";
        return std::nullopt;
    }
    timed::Name animation(timed::EntityId id) const override { return poses.at(id); }
    void set_animation(timed::EntityId id,const timed::Name& pose) override { poses[id]=pose; }
    void emit_animation(const timed::AnimationActivation& a) override { activations.push_back({frame,a}); }
    std::optional<timed::EntityId> find_object(const timed::Name&) const override { return {}; }
    timed::Point progress_anchor(timed::EntityId) const override { return {}; }
    void emit_progress(const timed::ProgressUpdate&) override { throw std::logic_error("unexpected progress"); }
    void insert_sorted(const timed::Name&,std::int32_t,std::uint32_t) override { throw std::logic_error("unexpected sorted cue"); }
    void remove_first_by_name(const timed::Name&) override {}
    void send_behavior(const timed::Name&,const timed::Name&,const timed::Name&) override { throw std::logic_error("unexpected behavior"); }
    void on_use_begin_phase(timed::EntityId id) override{ CHECK(id==1); }
    void on_use_end_phase(timed::EntityId id) override{ CHECK(id==1); }
};

static void check(const nfh::bnd::Archive& archive,std::string_view stage,bool sfx) {
    auto intro=ClassicWoodyIntro::bind(archive,stage);
    CHECK(intro);
    CHECK(intro->snapshot().phase==ClassicIntroPhase::placed && intro->snapshot().room=="fro");
    CHECK(intro->snapshot().position==(Point{380,218}) && intro->snapshot().animation==u"ms2");
    const auto& leg=*intro->transition();
    CHECK(leg.departure.name=="fro/anc" && leg.arrival.name=="anc/fro" && leg.link_cost==1000);
    CHECK(leg.departure.approach==(Point{56,218}) && leg.arrival.exit==(Point{840,420}));

    Host host;
    bool busy=false;
    unsigned acquire=0, release=0, noise=0;
    ClassicIntroHooks hooks;
    hooks.flags=[&](auto door,auto room)->std::optional<std::uint32_t>{
        if((door=="fro/anc" && room=="fro") || (door=="anc/fro" && room=="anc"))return 0x20u | (busy?8u:0u);
        return {};
    };
    hooks.reserve=[&](const auto& bound,timed::EntityId id)->std::optional<ClassicDoorLease>{
        CHECK(id==1 && bound.departure.name=="fro/anc" && bound.arrival.name=="anc/fro");
        CHECK(!busy && host.frame==22 && intro->snapshot().position==(Point{56,218}));
        busy=true;
        ++acquire;
        return ClassicDoorLease{2,3,std::shared_ptr<void>(&release,[&](void*)noexcept{busy=false;++release;})};
    };
    hooks.emit=[&](Signal signal,timed::EntityId id){CHECK(id==1);host.signals.push_back({host.frame,signal});};
    hooks.eventSfxEnabled=sfx;
    hooks.froWalkNoise=[&](timed::EntityId id,Point prior,std::int32_t level){
        CHECK(host.frame==3 && id==1 && prior==(Point{380,218}) && level==1);
        ++noise;
    };
    timed::ActorJobQueue jobs;
    CHECK(!intro->install(jobs,1,false,hooks));
    CHECK(intro->install(jobs,1,true,hooks));
    CHECK(!intro->install(jobs,1,true,hooks));
    for (host.frame=1;host.frame<=56;++host.frame) {
        jobs.update(host);
        const auto now=intro->snapshot();
        if(host.frame==2)CHECK(now.phase==ClassicIntroPhase::route_queued && now.room=="fro");
        if(host.frame==3)CHECK(now.position==(Point{363,218}) && now.animation==u"mg3");
        if(host.frame==21)CHECK(now.position==(Point{57,218}) && now.room=="fro" && !busy);
        if(host.frame>=22 && host.frame<46) {
            CHECK(now.phase==ClassicIntroPhase::roomless && !now.room && now.position==(Point{840,420}) && busy);
            CHECK(now.animation==u"inv");
        }
        if(host.frame==46)CHECK(now.phase==ClassicIntroPhase::start_queued && now.room=="anc" && now.animation==u"ms3" && !busy);
        if(host.frame==47)CHECK(now.phase==ClassicIntroPhase::start_playing && now.animation==u"start");
    }
    CHECK(jobs.size()==0 && noise==1 && acquire==1 && release==1);
    const auto final=intro->snapshot();
    CHECK(final.phase==ClassicIntroPhase::complete && final.room=="anc" && final.position==(Point{840,420}));
    CHECK(final.animation==u"start" && final.layer==4);
    auto expected=std::vector<std::pair<std::uint32_t,Signal>>{{2,Signal::start_route_request}};
    if(sfx)expected.push_back({2,Signal::event_sfx_5});
    expected.push_back({2,Signal::actor_message_4e7990_flag_0});
    expected.push_back({56,Signal::normal_world_context});
    CHECK(host.signals==expected);
    const auto activated=[&](std::uint32_t frame,std::u16string_view id,std::u16string_view animation,std::int32_t first){
        for(const auto& [at,anim]:host.activations)if(at==frame && anim.object==id && anim.animation==animation && anim.frame==first)return true;
        return false;
    };
    CHECK(activated(3,u"woody",u"mg3",-1));
    CHECK(activated(22,u"woody",u"ms3",0) && activated(22,u"woody",u"inv",0));
    CHECK(activated(22,u"fro/anc",u"woody_enter",0) && activated(22,u"anc/fro",u"woody_leave",0));
    CHECK(activated(46,u"woody",u"ms3",0) && activated(47,u"woody",u"start",0));
    CHECK(host.poses[2]==u"ms" && host.poses[3]==u"ms");

    auto blocked=ClassicWoodyIntro::bind(archive,stage);
    CHECK(blocked);
    hooks.flags=[](auto,auto)->std::optional<std::uint32_t>{return std::nullopt;};
    host.poses[1]=u"ms2";
    CHECK(blocked->install(jobs,1,true,hooks));
    for(int i=0;i<5;++i)jobs.update(host);
    CHECK(blocked->snapshot().phase==ClassicIntroPhase::failed && blocked->snapshot().position==(Point{380,218}));
    CHECK(jobs.size()==0 && !busy && acquire==1);
}

int main(int argc,char** argv) {
    try {
        if(argc!=2)throw std::invalid_argument("usage: test_classic_woody_intro gamedata.bnd");
        const auto archive=nfh::bnd::Archive::open(argv[1]);
        CHECK(!ClassicWoodyIntro::bind(archive,"level_peep"));
        check(archive,"level_sofa",true);
        check(archive,"level_mail",false);
        std::cout<<"Sofa + Mail: exact fro→anc Woody intro, 20 walk steps, roomless 22–45, start 47, complete 56, gated SFX\n";
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}

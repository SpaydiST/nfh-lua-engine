#include "../rebuild_start/classic_woody_intro.hpp"

#include <array>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <tuple>
#include <vector>

using namespace nfh::b84::rebuild::startup;
using nfh::b84::routing::Point;
using Phase=ClassicIntroPhase;

#define CHECK(x) do { if(!(x))throw std::runtime_error(std::string("Pie intro: ")+#x); }while(false)

namespace {
struct Host final : timed::TimingHost {
    int tick=0;
    std::array<timed::Name,4> poses={{std::nullopt,u"ms2",u"ms",u"ms"}};
    using Anim=std::tuple<int,timed::Name,timed::Name,int>;
    std::vector<Anim> activations;
    std::vector<int> begins,ends;
    timed::Name name(timed::EntityId id) const override {
        if(id==1)return u"woody";
        if(id==2)return u"fro/anc";
        if(id==3)return u"anc/fro";
        throw std::logic_error("unexpected actor or door");
    }
    timed::Name animation(timed::EntityId id) const override { return poses.at(id); }
    void set_animation(timed::EntityId id,const timed::Name& pose) override { poses.at(id)=pose; }
    void emit_animation(const timed::AnimationActivation& a) override {
        activations.emplace_back(tick,a.object,a.animation,a.frame);
    }
    std::optional<timed::EntityId> find_object(const timed::Name&) const override { return {}; }
    timed::Point progress_anchor(timed::EntityId) const override { throw std::logic_error("unexpected anchor"); }
    void emit_progress(const timed::ProgressUpdate&) override { throw std::logic_error("unexpected progress"); }
    void insert_sorted(const timed::Name&,std::int32_t,std::uint32_t) override { throw std::logic_error("unexpected cue"); }
    void remove_first_by_name(const timed::Name&) override {}
    void send_behavior(const timed::Name&,const timed::Name&,const timed::Name&) override { throw std::logic_error("unexpected behavior"); }
    void on_use_begin_phase(timed::EntityId id) override{ CHECK(id==1); begins.push_back(tick); }
    void on_use_end_phase(timed::EntityId id) override{ CHECK(id==1); ends.push_back(tick); }
};

// delayed: departure busy for one update, then host refuses one reservation.
// All later events must move with actual availability, not a cutscene timer.
void run(const nfh::bnd::Archive& archive,bool delayed,bool missingExit=false) {
    auto intro=ClassicWoodyIntro::bind(archive,"level_pie");
    CHECK(intro && intro->snapshot().phase==Phase::placed);
    const auto& leg=*intro->transition();
    CHECK(leg.departure.name=="fro/anc" && leg.arrival.name=="anc/fro" && leg.link_cost==1000);
    CHECK(leg.departure.anchor==(Point{-344,-202}) && leg.departure.approach==(Point{56,218}));
    CHECK(leg.arrival.anchor==(Point{288,0}) && leg.arrival.exit==(Point{840,420}));

    Host host;
    const int launch=delayed?24:22, arrival=launch+24, done=arrival+10;
    std::vector<std::pair<int,Signal>> events;
    int acquired=0,released=0,noise=0;
    ClassicIntroHooks hooks;
    hooks.flags=[&](auto door,auto room)->std::optional<std::uint32_t>{
        if(door=="fro/anc" && room=="fro")return delayed && host.tick==22?0x28u:0x20u;
        CHECK(door=="anc/fro" && room=="anc");
        if(missingExit)return {};
        return 0x20u;
    };
    hooks.reserve=[&](const auto& bound,timed::EntityId id)->std::optional<ClassicDoorLease>{
        CHECK(id==1 && bound.departure.name=="fro/anc" && bound.arrival.name=="anc/fro");
        CHECK(!acquired && intro->snapshot().position==(Point{56,218}));
        if(delayed && host.tick==23)return {};
        CHECK(host.tick==launch);
        acquired=host.tick;
        return ClassicDoorLease{2,3,std::shared_ptr<void>(&released,[&](void*)noexcept{released=host.tick;})};
    };
    hooks.emit=[&](Signal signal,timed::EntityId id){CHECK(id==1);events.emplace_back(host.tick,signal);};
    if(!delayed)hooks.eventSfxEnabled=true;
    hooks.froWalkNoise=[&](timed::EntityId id,Point prior,std::int32_t level){
        CHECK(host.tick==3 && id==1 && prior==(Point{380,218}) && level==1);
        ++noise;
    };
    timed::ActorJobQueue jobs;
    CHECK(!intro->install(jobs,1,false,hooks));
    CHECK(intro->install(jobs,1,true,hooks));
    CHECK(!intro->install(jobs,1,true,hooks));
    for(host.tick=1;host.tick<=done+1;++host.tick) {
        jobs.update(host);
        const auto now=intro->snapshot();
        CHECK(now.layer==4 && now.animation==host.poses[1]);
        if(missingExit && host.tick==3) {
            CHECK(jobs.size()==0 && now.phase==Phase::failed && now.room=="fro");
            CHECK(now.position==(Point{380,218}) && !noise && !acquired && host.activations.empty());
            return;
        }
        CHECK((jobs.size()==0)==(host.tick>=done));
        if(host.tick<=2) {
            CHECK(now.phase==(host.tick==1?Phase::placed:Phase::route_queued));
            CHECK(now.room=="fro" && now.animation==u"ms2" && now.position==(Point{380,218}));
        } else if(host.tick<22) {
            CHECK(now.phase==Phase::approaching && now.room=="fro" && now.animation==u"mg3");
            CHECK(now.position==(Point{380-17*(host.tick-2),218}));
        } else if(host.tick<launch) {
            CHECK(now.phase==Phase::waiting_for_door && now.room=="fro");
            CHECK(now.position==(Point{56,218}) && now.animation==u"ms3" && !acquired);
        } else if(host.tick<arrival) {
            CHECK(now.phase==Phase::roomless && !now.room && now.animation==u"inv");
            CHECK(now.position==(Point{840,420}) && acquired==launch && !released);
            CHECK(host.poses[2]==u"woody_enter" && host.poses[3]==u"woody_leave");
        } else {
            CHECK(now.room=="anc" && now.position==(Point{840,420}) && released==arrival);
            CHECK(host.poses[2]==u"ms" && host.poses[3]==u"ms");
            CHECK(now.phase==(host.tick==arrival?Phase::start_queued:host.tick<done?Phase::start_playing:Phase::complete));
            CHECK(now.animation==(host.tick==arrival?u"ms3":u"start"));
        }
    }
    CHECK(noise==1);
    auto expected=std::vector<std::pair<int,Signal>>{{2,Signal::start_route_request}};
    if(!delayed)expected.emplace_back(2,Signal::event_sfx_5);
    expected.emplace_back(2,Signal::actor_message_4e7990_flag_0);
    expected.emplace_back(done,Signal::normal_world_context);
    CHECK(events==expected);
    CHECK(host.begins==(std::vector<int>{launch,arrival+1}) && host.ends==(std::vector<int>{arrival,done}));
    const std::vector<Host::Anim> transitions{
        {3,u"woody",u"mg3",-1}, {22,u"woody",u"ms3",0},
        {launch,u"woody",u"inv",0}, {launch,u"fro/anc",u"woody_enter",0}, {launch,u"anc/fro",u"woody_leave",0},
        {arrival,u"fro/anc",u"ms",0}, {arrival,u"woody",u"ms3",0}, {arrival,u"anc/fro",u"ms",0},
        {arrival+1,u"woody",u"start",0}
    };
    CHECK(host.activations==transitions);
}
} // namespace

int main(int argc,char** argv) {
    try {
        if(argc!=2)throw std::invalid_argument("usage: pie_intro_test gamedata.bnd|data-directory");
        std::filesystem::path path(argv[1]);
        if(std::filesystem::is_directory(path))path/="gamedata.bnd";
        const auto archive=nfh::bnd::Archive::open(path);
        CHECK(!ClassicWoodyIntro::bind(archive,"level01"));
        CHECK(!ClassicWoodyIntro::bind(archive,"level_pie/"));
        CHECK(!ClassicWoodyIntro::bind(archive,"level_peep"));
        run(archive,false);
        run(archive,true);
        run(archive,false,true);
        std::cout<<"Pie isolated intro: FRO walk 3-22, roomless 22-45, ANC 46, start 47, complete 56; "
                 <<"contention +2, missing exit blocked, SFX gated.\n";
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}

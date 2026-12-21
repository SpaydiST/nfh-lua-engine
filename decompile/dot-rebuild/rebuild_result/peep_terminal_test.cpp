#include "peep_terminal.hpp"

#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_integration/campaign_catalog.hpp"

#include <chrono>
#include <filesystem>
#include <functional>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
namespace rp=nfh::b84::rebuild;
namespace tk=rp::peep_tick;
namespace jobs=nfh::b84::rebuild::timing;
namespace rd=nfh84::rules;
namespace cfg=nfh84::config;
namespace fs=std::filesystem;
using rd::Mode;

void require(bool ok,const char* exp,int line) {
    if (!ok) throw std::runtime_error(std::to_string(line)+": "+exp);
}
#define CHECK(...) require((__VA_ARGS__),#__VA_ARGS__,__LINE__)

struct Input {
    rp::Catalog catalog{
        {{"tutorial","",rp::SetState::playable},{"set01","",rp::SetState::playable}},
        {{"level_peep","set01",rp::LevelState::playable,4,0,0,50,3600}}
    };
    std::vector<cfg::Trick> tricks{
        {"kit/microwavedirty",{16,0,0,0},{}},{"lir/twistedantenna",{20,0,0,0},{}},
        {"kit/binoculars_glue",{30,0,0,0},{}},{"lir/sofa_fartbag",{25,0,0,0},{}}
    };
};

class Scratch final {
public:
    Scratch() {
        const auto token=std::chrono::steady_clock::now().time_since_epoch().count();
        for (unsigned i=0;i<32;++i) {
            path=fs::temp_directory_path()/("nfh84-terminal-test-"+std::to_string(token)+"-"+std::to_string(i));
            if (fs::create_directory(path)) return;
        }
        throw std::runtime_error("cannot create isolated profile test directory");
    }
    ~Scratch() { std::error_code ec;fs::remove_all(path,ec); }
    Scratch(const Scratch&)=delete;
    Scratch& operator=(const Scratch&)=delete;
    fs::path path;
};

class ActorPass final : public jobs::ActorJob {
public:
    explicit ActorPass(std::function<void()> callback): callback_(std::move(callback)) {}
    jobs::Step run(jobs::ActorJobQueue&,jobs::TimingHost&) override {callback_();return jobs::Step::complete;}
private:
    std::function<void()> callback_;
};

class Fixture final : public tk::TickHost {
public:
    explicit Fixture(const Input& input,bool useTimer=true)
        : scorer(input.tricks),profile(input.catalog) {
        const auto* stage=profile.findLevel("level_peep");
        CHECK(stage && stage->time==3600 && stage->reachable==4 && stage->minquota==50);
        terminal=rp::PeepTerminal::begin(world,*stage,useTimer);
        CHECK(terminal.has_value());
    }
    rp::ReactionScorer scorer;
    rp::UserData profile;
    tk::WorldTick world;
    std::optional<rp::PeepTerminal> terminal;
    std::optional<rp::PeepTerminalPresence> pair=rp::PeepTerminalPresence{{"room3",0x20},{"lir",0x20},false};
    std::optional<fs::path> dir;
    std::vector<std::string> log;
    std::vector<std::uint32_t> reports;
    std::vector<rp::PeepGameOverNotice> notices;
    std::function<void(const rp::PeepGameOverNotice&)> noticeCheck;

    void actor(jobs::EntityId id,std::function<void()> fn={}) {
        auto a=std::make_shared<tk::TickActor>(id);
        if(fn) a->jobs.push(std::make_shared<ActorPass>(std::move(fn)));
        world.append_actor(std::move(a));
    }
    void apply(std::string_view trick) {
        CHECK(scorer.recordReaction({trick,false}).has_value()); // actor fixture event, not real input
    }
    void three() {
        apply("kit/microwavedirty");apply("lir/twistedantenna");apply("kit/binoculars_glue");
        CHECK(scorer.score().progress==66 && scorer.distinctCount()==3);
    }
    Mode mode() const {return static_cast<Mode>(world.mode());}

    std::int32_t evaluate_terminal_mode(tk::WorldTick& w,std::int32_t previous) override {
        log.push_back("evaluate");
        return terminal->evaluate(w,previous,scorer,pair);
    }
    void on_after_actor_update(tk::WorldTick&,jobs::EntityId id) override {
        log.push_back("actor"+std::to_string(id));
    }
    void on_terminal_mode_changed(tk::WorldTick& w,std::int32_t mode) override {
        const bool changed=terminal->onModeChanged(w,mode,scorer,&profile,dir,[&](const auto& notice) {
            log.push_back("notice");
            notices.push_back(notice);
            if(noticeCheck)noticeCheck(notice);
        });
        CHECK(changed);
    }
    void on_timer_report(tk::WorldTick&,std::uint32_t elapsed,std::uint32_t) override {
        reports.push_back(elapsed);log.push_back("timers");
    }
    void on_finalize(tk::WorldTick&) override {log.push_back("finalize");}
    jobs::Name name(jobs::EntityId id) const override {return id==1?u"neighbor":u"woody";}
    jobs::Name animation(jobs::EntityId) const override {return {};}
    void set_animation(jobs::EntityId,const jobs::Name&) override {}
    void emit_animation(const jobs::AnimationActivation&) override {}
    std::optional<rp::GateObject> find_object(const jobs::Name&) const override {return {};}
    std::optional<rp::RoomId> find_room(const jobs::Name&) const override {return {};}
    std::int32_t hotspot_x(const rp::GateObject&,const jobs::Name&) const override {return 0;}
    jobs::Point progress_anchor(jobs::EntityId) const override {return {};}
    void emit_progress(const jobs::ProgressUpdate&) override {}
    bool route_behavior(tk::WorldTick&,jobs::EntityId,const jobs::Name&,const jobs::Name&,std::uint32_t) override {
        return false;
    }
};

void fourthActorOrdering(const Input& input,bool neighborLast) {
    Scratch slot;
    Fixture f(input);
    f.dir=slot.path;
    // The original file is not accessed even when a sibling save exists.
    const auto legacy=slot.path/"userdata.ngh";
    {std::ofstream marker(legacy);marker<<"test-sentinel";}
    const auto originalProfile=f.profile.writeXml();
    f.noticeCheck=[&](const auto& n) {
        CHECK(n.won && n.mode==Mode::won && n.quota==91 && n.distinctTricks==4);
        CHECK(n.musicCue=="music/jingle_success_normal.mp3");
        CHECK(n.frame==(neighborLast?3u:2u) && n.elapsed==(neighborLast?1u:0u));
        CHECK(f.profile.writeXml()==originalProfile && !fs::exists(slot.path/rp::UserData::filename));
    };
    f.three();
    // Before readiness neither the actor nor elapsed time advances, even
    // though World frame/finalization do. Timer preset is 3600, not seconds.
    if(neighborLast)f.actor(2);
    f.actor(1,[&]{f.apply("lir/sofa_fartbag");f.scorer.markResultDirty();});
    if(!neighborLast)f.actor(2);
    CHECK(f.world.timers().limit==3600 && f.world.timers().elapsed==0);
    f.world.advance(f);
    CHECK(f.log==std::vector<std::string>{"finalize"});
    CHECK(f.world.timers().elapsed==0 && f.scorer.distinctCount()==3);
    CHECK(f.world.mark_level_ready(f));
    CHECK(!f.world.mark_level_ready(f));
    f.log.clear();
    f.world.advance(f);
    if(neighborLast) {
        CHECK(f.log==std::vector<std::string>({"evaluate","actor2","evaluate","actor1","timers","finalize"}));
        CHECK(f.mode()==Mode::running && f.scorer.score().dirty && !f.terminal->report());
        f.log.clear();
        f.world.advance(f);
        CHECK(f.log==std::vector<std::string>({"evaluate","actor2","actor1","notice","finalize"}));
    } else {
        CHECK(f.log==std::vector<std::string>({"evaluate","actor1","evaluate","actor2","notice","timers","finalize"}));
    }
    CHECK(f.mode()==Mode::won && !f.scorer.score().dirty && f.notices.size()==1);
    CHECK(f.terminal->report()->profileResult==rp::ApplyWorldResult::applied);
    CHECK(f.terminal->report()->save==rp::PeepSaveStatus::written);
    CHECK(f.profile.findLevel("level_peep")->state==rp::LevelState::perfect);
    rp::UserData reread(input.catalog);
    CHECK(reread.load(slot.path) && reread.findLevel("level_peep")->score==4 &&
          reread.findLevel("level_peep")->quota==91);
    std::ifstream in(legacy);
    std::string mark; in>>mark;
    CHECK(mark=="test-sentinel");
    CHECK(!f.terminal->onModeChanged(f.world,5,f.scorer,&f.profile,f.dir));
    f.world.advance(f);
    CHECK(f.notices.size()==1);
}

void catchPriority(const Input& input) {
    Fixture f(input);
    const auto original=f.profile.writeXml();
    f.three();
    f.actor(1,[&]{
        // Already-earned fourth event completes inside this actor queue.
        f.apply("lir/sofa_fartbag");f.scorer.markResultDirty();
        f.pair->neighbor.room="room3"; // a real host would observe this room transition
    });
    f.actor(2,[&]{f.pair->woody.room="room2";}); // after the native candidate was chosen
    CHECK(f.world.mark_level_ready(f));
    f.world.advance(f);
    CHECK(f.mode()==Mode::caught && !f.scorer.score().dirty && f.notices.size()==1);
    CHECK(!f.notices[0].won && f.notices[0].musicCue=="music/jingle_caught.mp3");
    CHECK(!f.terminal->report()->profileResult && f.profile.writeXml()==original);

    for(unsigned i=0;i<4;++i) {
        Fixture e(input);
        e.actor(1);e.pair->neighbor.room="room3";
        if (i==1)e.pair->woody.flags|=4u;
        if (i==2)e.pair->neighbor.flags|=4u;
        if (i==3)e.pair->neighborFrozen=true;
        CHECK(e.world.mark_level_ready(e));
        e.world.advance(e);
        CHECK(e.mode()==(i ? Mode::running : Mode::caught));
    }
}

void strictTimeout(const Input& input,bool above) {
    Fixture f(input);
    f.actor(1);
    f.apply("kit/binoculars_glue"); // 30, or 55 with the second reaction
    if(above)f.apply("lir/sofa_fartbag");
    f.scorer.markResultDirty();
    CHECK(f.world.mark_level_ready(f));
    f.world.timers().elapsed=3600;
    f.world.advance(f);
    CHECK(f.mode()==Mode::running && f.world.timers().elapsed==3601 &&
          f.reports==std::vector<std::uint32_t>{3600u});
    f.world.advance(f);
    CHECK(f.mode()==(above ? Mode::won : Mode::timeout) && f.notices[0].elapsed==3601);
    CHECK(f.world.timers().elapsed==3601); // clamps then still increments
    CHECK(f.profile.findLevel("level_peep")->state==(above ? rp::LevelState::finished : rp::LevelState::playable));
    CHECK(f.terminal->report()->save==(above?rp::PeepSaveStatus::no_directory:rp::PeepSaveStatus::not_needed));
}

void missingAndDisabledTimer(const Input& input) {
    Fixture f(input,false);
    f.actor(1);
    CHECK(f.world.mark_level_ready(f));
    CHECK(f.world.timers().limit==0 && f.world.timers().elapsed==0);
    f.three();f.apply("lir/sofa_fartbag");f.scorer.markResultDirty();
    f.pair.reset();
    f.world.advance(f);
    CHECK(f.mode()==Mode::running && f.world.timers().elapsed==0 && f.reports.empty());
    CHECK(f.terminal->missingPresence() && f.scorer.score().dirty);
    // Exact known rooms are now different. Do not have to fake a hidden Woody.
    f.pair=rp::PeepTerminalPresence{{"room3",0x20},{"lir",0x20},false};
    f.world.advance(f);
    CHECK(f.mode()==Mode::won && !f.terminal->missingPresence() && f.world.timers().elapsed==0);
}

void persistencePolicies(const Input& input) {
    Scratch slot;
    Fixture broken(input);
    broken.dir=slot.path/"not-created";
    broken.actor(1);broken.three();broken.apply("lir/sofa_fartbag");broken.scorer.markResultDirty();
    CHECK(broken.world.mark_level_ready(broken));
    // Directly claiming a terminal result without a computed candidate does
    // not write notice or file, even if caller forged World's initial mode.
    broken.world.set_initial_mode(5);
    CHECK(!broken.terminal->onModeChanged(broken.world,5,broken.scorer,&broken.profile,broken.dir));
    broken.world.set_initial_mode(0);
    broken.world.advance(broken);
    CHECK(broken.mode()==Mode::won && broken.notices.size()==1);
    CHECK(broken.terminal->report()->save==rp::PeepSaveStatus::failed);
    CHECK(!broken.terminal->report()->saveError.empty() && broken.profile.findLevel("level_peep")->quota==91);

    Fixture old(input);
    CHECK(old.profile.applyResolvedWorldRecord("level_peep",95,4,rp::LevelState::perfect));
    old.dir=slot.path;
    old.actor(1);old.three();old.apply("lir/sofa_fartbag");old.scorer.markResultDirty();
    CHECK(old.world.mark_level_ready(old));
    old.world.advance(old);
    CHECK(old.mode()==Mode::won && old.terminal->report()->profileResult==rp::ApplyWorldResult::below_best);
    CHECK(!fs::exists(slot.path/rp::UserData::filename) && old.profile.findLevel("level_peep")->quota==95);

    Fixture tie(input);
    CHECK(tie.profile.applyResolvedWorldRecord("level_peep",91,2,rp::LevelState::perfect));
    tie.dir=slot.path;
    tie.actor(1);tie.three();tie.apply("lir/sofa_fartbag");tie.scorer.markResultDirty();
    CHECK(tie.world.mark_level_ready(tie));
    tie.world.advance(tie);
    CHECK(tie.mode()==Mode::won && tie.terminal->report()->profileResult==rp::ApplyWorldResult::applied);
    CHECK(tie.profile.findLevel("level_peep")->score==4 && tie.terminal->report()->save==rp::PeepSaveStatus::written);
}

Input readActual(const fs::path& path) {
    const auto archive=nfh::bnd::Archive::open(path);
    const auto text=[&](const char* name) {
        const auto raw=archive.read(name);return std::string(raw.begin(),raw.end());
    };
    const auto leveldata=text("leveldata.xml");
    return {nfh::rebuild::readCampaignCatalog(leveldata),cfg::parseTricks(text("level_peep/tricks.xml"))};
}
}
int main(int argc,char** argv) {
    try {
        if (argc>2) return 2;
        const auto input=argc==2 ? readActual(argv[1]) : Input{};
        fourthActorOrdering(input,false);
        fourthActorOrdering(input,true);
        catchPriority(input);
        strictTimeout(input,false);
        strictTimeout(input,true);
        missingAndDisabledTimer(input);
        persistencePolicies(input);
        std::cout<<"PEEP_TERMINAL_OK pre-actor/ready/clock/catch/notice/persistence; "
                 <<(argc==2?"actual archive metadata":"portable fixture")<<"\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr<<e.what()<<'\n';
        return 1;
    }
}

#include "peep_antenna.hpp"
#include "../rebuild_bnd/bnd.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <vector>

using namespace nfh::b84::rebuild;
namespace ant = peep_antenna;
namespace jt = timing;

#define CHECK(expr) do { \
    if (!(expr)) { std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
                  std::exit(EXIT_FAILURE); } \
} while (false)

struct TestHost;
class ObservedApproach final : public jt::ActorJob {
public:
    ObservedApproach(TestHost& sink, std::uint8_t expectedMode) : host_(sink), mode_(expectedMode) {}
    jt::Step run(jt::ActorJobQueue&, jt::TimingHost&) override;
private:
    TestHost& host_;
    std::uint8_t mode_;
    unsigned calls_ = 0;
};

struct TestHost final : ant::Runtime, jt::TimingHost {
    bool tv = false;
    std::optional<ant::Target> target{ant::Target{2,1,"lir",ant::object_anchor}};
    ant::ActorPosition position{"lir",{500,410}};
    std::uint8_t mode = 0;
    ant::Combo oldCombo{0,280};
    ReactionScorer* scorer = nullptr;
    jt::Name pose;
    ant::Id actor = 1;
    unsigned clock = 0, repairFinishes = 0, restores = 0, approachCalls = 0;
    std::vector<std::pair<std::uint8_t,unsigned>> modeTrace;
    std::vector<std::pair<std::u16string,unsigned>> animationTrace;
    std::vector<std::pair<ant::Event,unsigned>> trace;
    std::optional<bool> controlPrelude;

    std::optional<bool> baseActive() const override {return tv;}
    std::optional<ant::Target> activeTwisted() const override {return target;}
    std::optional<ant::ActorPosition> actorPosition(ant::Id id) const override {
        return id == actor ? std::optional{position} : std::nullopt;
    }
    std::optional<ant::Combo> combo() const override {return oldCombo;}
    std::optional<bool> legacyPreludeFollowsActor(ant::Id) const override {return controlPrelude;}
    bool setMoveMode(ant::Id id, std::uint8_t next) override {
        if (id != actor) return false;
        mode = next;
        modeTrace.emplace_back(mode,clock);
        return true;
    }
    ant::Job approach(ant::Id id,const ant::Target& req,ant::Point p) override {
        CHECK(id == actor && target == std::optional{req} && p == ant::neighbor_contact);
        return std::make_shared<ObservedApproach>(*this,mode);
    }
    bool restoreBase(const ant::Target& req,std::int32_t layer) override {
        CHECK(!tv && target == std::optional{req} && layer == 1 && pose == jt::Name{u"ms0"});
        CHECK(position.point == ant::neighbor_contact && repairFinishes == 1);
        CHECK(scorer && scorer->distinctCount() == 1 && scorer->score().progress >= 20);
        tv = true;
        target.reset();
        ++restores;
        return true;
    }
    void emit(const ant::Event& e) override {trace.emplace_back(e,clock);}

    jt::Name name(jt::EntityId id) const override {return id == actor ? jt::Name{u"neighbor"} :
        (id == 2 ? jt::Name{u"lir/twistedantenna"} : jt::Name{});}
    jt::Name animation(jt::EntityId id) const override {return id == actor ? pose : jt::Name{};}
    void set_animation(jt::EntityId id,const jt::Name& current) override {
        CHECK(id == actor); pose = current;
    }
    void emit_animation(const jt::AnimationActivation& e) override {
        CHECK(e.object == jt::Name{u"neighbor"} && e.animation && e.frame == 0);
        animationTrace.emplace_back(*e.animation,clock);
    }
    std::optional<jt::EntityId> find_object(const jt::Name&) const override {return {};}
    jt::Point progress_anchor(jt::EntityId) const override {return {0,0};}
    void emit_progress(const jt::ProgressUpdate&) override {CHECK(false);}
    void insert_sorted(const jt::Name&,std::int32_t,std::uint32_t) override {CHECK(false);}
    void remove_first_by_name(const jt::Name&) override {}
    void send_behavior(const jt::Name&,const jt::Name&,const jt::Name&) override {CHECK(false);}
    void on_use_begin_phase(jt::EntityId id) override {CHECK(id == actor);}
    void on_use_end_phase(jt::EntityId id) override {
        CHECK(id == actor);
        const auto repair = std::find_if(animationTrace.crbegin(),animationTrace.crend(),
            [](const auto& pair){return pair.first == u"use_mid";});
        if (repair != animationTrace.crend() && clock - repair->second == 24) ++repairFinishes;
    }
};

jt::Step ObservedApproach::run(jt::ActorJobQueue&,jt::TimingHost&) {
    // Fixture executes a real child with ticks but is not native motion geometry.
    CHECK(host_.mode == mode_ || (mode_ == 0 && host_.mode == 2));
    ++host_.approachCalls;
    if (++calls_ != 3) return jt::Step::running;
    host_.position = {"lir",ant::neighbor_contact};
    return jt::Step::complete;
}

void drain(TestHost& host, jt::ActorJobQueue& q, unsigned limit = 160) {
    for (unsigned n = 0; n < limit && q.size() != 0; ++n){
        ++host.clock;
        q.update(host);
    }
    CHECK(q.size() == 0);
}

unsigned frameOf(const TestHost& host, ant::EventKind kind) {
    const auto i = std::find_if(host.trace.begin(),host.trace.end(),[&](const auto& p){return p.first.kind==kind;});
    CHECK(i != host.trace.end());
    return i->second;
}
unsigned frameOf(const TestHost& host, std::u16string_view animation) {
    const auto i = std::find_if(host.animationTrace.begin(),host.animationTrace.end(),
        [&](const auto& p){return p.first==animation;});
    CHECK(i != host.animationTrace.end());
    return i->second;
}
const ant::Event& event(const TestHost& host,ant::EventKind kind) {
    const auto i = std::find_if(host.trace.begin(),host.trace.end(),[&](const auto& p){return p.first.kind==kind;});
    CHECK(i != host.trace.end());
    return i->first;
}

void runFirst(const ant::Profile& profile, const std::vector<nfh84::config::Trick>& tricks,
              bool activeCombo,bool moveAfterReaction) {
    ReactionScorer scorer(tricks);
    TestHost host;
    host.scorer = &scorer;
    host.oldCombo.remaining = activeCombo ? 301u : 0u; // native max must preserve longer timer
    host.controlPrelude = activeCombo ? std::optional<bool>{true} : std::nullopt;
    jt::ActorJobQueue q;
    host.tv = true;
    const auto absent = ant::prepare(6,1,profile,host,scorer);
    CHECK(absent.status == ant::Status::returnToSofa && absent.next == 1 && absent.resume == 6 && !absent.job);
    host.tv = false;
    const auto phase6 = ant::prepare(6,1,profile,host,scorer);
    CHECK(phase6.status == ant::Status::planned && phase6.next == 7 && phase6.resume == 6 && phase6.job);
    q.push(phase6.job);
    drain(host,q);
    CHECK(host.clock == 8 && frameOf(host,u"discover3") == 1);
    CHECK(host.trace.empty() && scorer.distinctCount() == 0);
    const auto phase7 = ant::prepare(7,1,profile,host,scorer);
    CHECK(phase7.status == ant::Status::planned && phase7.next == 8 && phase7.resume == 7 &&
          phase7.scriptTopic == "shout" && phase7.job);
    q.push(phase7.job);
    drain(host,q);
    CHECK(host.approachCalls == 3 && host.position.point == ant::neighbor_contact);
    CHECK(host.modeTrace.size() == 2 && host.modeTrace[0].first == 2 && host.modeTrace[1].first == 0);
    CHECK(host.modeTrace[0].second < host.modeTrace[1].second && host.trace.empty());
    if (moveAfterReaction) host.position.point = {690,417}; // request case8 independently of case7 result
    const auto phase8 = ant::prepare(8,1,profile,host,scorer);
    CHECK(phase8.status == ant::Status::planned && phase8.next == 1 && phase8.resume == 8 && phase8.job);
    const auto before = host.clock;
    q.push(phase8.job);
    CHECK(scorer.distinctCount() == 0 && !host.tv);
    drain(host,q);
    CHECK(host.tv && host.restores == 1 && scorer.distinctCount() == 1 && scorer.score().dirty);
    CHECK(scorer.score().progress == (activeCombo ? 23 : 20));
    CHECK(host.approachCalls == (moveAfterReaction ? 6u : 3u));
    using K = ant::EventKind;
    CHECK(frameOf(host,K::preludeVisitor68) == before + 2);
    CHECK(frameOf(host,K::award) == before + 3);
    CHECK(frameOf(host,K::award) == frameOf(host,K::comboTimer));
    CHECK(frameOf(host,K::award) == frameOf(host,K::eventSfx));
    CHECK(frameOf(host,K::award) == frameOf(host,K::musicCue));
    CHECK(frameOf(host,K::award) < frameOf(host,K::shoutTopic));
    CHECK(frameOf(host,K::shoutTopic) < frameOf(host,activeCombo ? u"shout2_extra" : u"shout0"));
    CHECK(frameOf(host,K::resultDirty) < frameOf(host,u"use_mid"));
    CHECK(frameOf(host,u"use_mid") + 25 == frameOf(host,K::restored)); // repair +24, then callback next tick
    const auto timer = event(host,K::comboTimer).timer;
    CHECK(timer && timer->remaining == (activeCombo ? 301u : 280u) &&
          timer->baseline == 280 && timer->pausedFor == 60 && timer->wasActive == activeCombo);
    CHECK(event(host,K::eventSfx).number == (activeCombo ? 4u : 3u));
    CHECK(event(host,K::award).award && event(host,K::award).award->base == 20);
    CHECK(frameOf(host,activeCombo ? K::actorMessageB0 : K::unresolvedPreludeCondition) == before + 2);
}

void noRepeatRewardAndNoStaleRepair(const ant::Profile& profile, const std::vector<nfh84::config::Trick>& tricks) {
    ReactionScorer scorer(tricks);
    CHECK(scorer.recordReaction({ant::twisted,false})->base == 20);
    TestHost host;
    host.scorer = &scorer;
    host.position.point = ant::neighbor_contact;
    jt::ActorJobQueue q;
    const auto repeat = ant::prepare(8,1,profile,host,scorer);
    q.push(repeat.job);
    drain(host,q);
    CHECK(host.tv && host.restores == 1 && !scorer.score().dirty && scorer.score().progress == 20);
    CHECK(host.trace.size() == 3); // prelude, unproven condition, replacement; no repeated effects
    CHECK(frameOf(host,ant::EventKind::restored) > frameOf(host,u"use_mid"));

    TestHost stale;
    ReactionScorer unscored(tricks);
    stale.scorer = &unscored;
    const auto plan = ant::prepare(8,1,profile,stale,unscored);
    CHECK(plan.job);
    ++stale.target->incarnation;
    q.push(plan.job);
    drain(stale,q);
    CHECK(stale.trace.empty() && unscored.score().progress == 0 && !stale.tv);
    stale.target.reset();
    CHECK(ant::prepare(6,1,profile,stale,unscored).status == ant::Status::blocked);
}

int main(int argc,char** argv) {
    if (argc != 2) return 2;
    const auto data=nfh::bnd::Archive::open(argv[1]);
    const auto read=[&](const char* n){const auto bytes=data.read(n);return std::string(bytes.begin(),bytes.end());};
    auto go=read("generic/objects.xml"),ga=read("generic/anims.xml");
    auto eo=read("level_peep/objects.xml"),ea=read("level_peep/anims.xml");
    auto c=read("level_peep/combine.xml"),t=read("level_peep/tricks.xml"),l=read("level_peep/level.xml");
    const auto bind=[&]{return ant::bindProvidedProfile(go,ga,eo,ea,c,t,l);};
    const auto profile=bind();
    CHECK(profile && profile->discover() == 6 && profile->install() == 11 && profile->repair() == 23 &&
          profile->ordinaryShout() == 25 && profile->comboShout() == 91 &&
          profile->installedLayer() == 12 && profile->restoredLayer() == 1);
    for(auto* xml:{&go,&ga,&eo,&ea,&c,&t,&l}) {
        xml->front() ^= 1;
        CHECK(!bind());
        xml->front() ^= 1;
    }
    const auto trickRows=nfh84::config::parseTricks(t);
    runFirst(*profile,trickRows,false,false);
    runFirst(*profile,trickRows,true,true);
    noRepeatRewardAndNoStaleRepair(*profile,trickRows);
    std::cout << "Peep antenna: ordinary, combo, repeat and stale cases passed on the pinned BND\n";
}

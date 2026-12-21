#include "peep_fartbag_reaction.hpp"
#include "peep_stock_neighbor.hpp"

#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_start/live_action_duration.hpp"

#include <algorithm>
#include <filesystem>
#include <functional>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
namespace pn=nfh::b84::rebuild::peep_neighbor;
namespace jobs=nfh::b84::rebuild::timing;
namespace cfg=nfh84::config;
namespace asset=nfh84::assets;
using nfh::b84::rebuild::ReactionScorer;
using Kind=pn::FartbagEventKind;
using Job=jobs::ActorJobQueue::Job;
using Step=jobs::Step;
using JobKind=pn::JobKind;
void check(bool yes,const char* expr,int line) {
    if (!yes) throw std::runtime_error(std::to_string(line)+": "+expr);
}
#define CHECK(...) check((__VA_ARGS__),#__VA_ARGS__,__LINE__)

class FixtureJob final : public jobs::ActorJob {
public:
    using Run=std::function<Step(jobs::ActorJobQueue&,jobs::TimingHost&)>;
    FixtureJob(Run run):run_(std::move(run)) {}
    Step run(jobs::ActorJobQueue& q,jobs::TimingHost& host) override { return run_(q,host); }
private:
    Run run_;
};

struct FixtureData {
    std::vector<cfg::Trick> tricks{{"lir/sofa_fartbag",{25,0,0,0},{}}};
    pn::SofaPosition approach{"lir",{685,395}}, exit{"lir",{355,442}};
    std::int32_t enter=10,leave=10,surprise=17,shout0=25,shoutExtra=91;
    std::uint32_t angry=280;
};

class Fixture final : public pn::StockSofaRuntime,public pn::FartbagReactionRuntime,public jobs::TimingHost {
public:
    explicit Fixture(const FixtureData& d)
        :data(d), ordinary{2,4,0x20,d.approach,d.approach}, variant{3,5,0,d.exit,d.exit},
         sofa(1,*this), scorer(d.tricks) {}

    const FixtureData& data;
    pn::SofaMarker ordinary,variant;
    pn::SofaUsage sofa;
    ReactionScorer scorer;
    pn::SofaPosition pose{"lir",{167,429}};
    std::uint32_t remaining=0,tick=0;
    bool canLeave=true,canShout=true,canSwitch=true,turnInstalled=false;
    std::map<jobs::EntityId,jobs::Name> animations;
    struct Event {
        std::string name;
        std::uint32_t t;
    };
    std::vector<Event> log;

    void trace(std::string msg) { log.push_back({std::move(msg),tick}); }
    bool install() {
        if (!(ordinary.flags&0x20u) || (variant.flags&0x20u)) return false;
        ordinary.flags&=~0x20u;
        variant.flags|=0x20u;
        ++variant.incarnation;
        turnInstalled=true;
        return true;
    }
    void advance(jobs::ActorJobQueue& q) {
        ++tick;
        q.update(*this);
    }
    std::optional<pn::SofaPosition> observeActor(jobs::EntityId actor) const override {
        return actor==1 ? std::optional{pose} : std::nullopt;
    }
    std::optional<pn::SofaMarker> ordinarySofa() const override { return ordinary; }
    std::optional<pn::SofaMarker> fartbagSofa() const override { return variant; }
    std::optional<pn::FartbagSofaPair> sofaPair() const override { return pn::FartbagSofaPair{ordinary,variant}; }
    std::optional<pn::ComboObservation> combo() const override { return pn::ComboObservation{remaining,data.angry}; }
    Job makeApproach(jobs::EntityId actor,const pn::SofaMarker& marker) override {
        CHECK(actor==1 && marker.object==ordinary.object && marker.contact==data.approach);
        return std::make_shared<FixtureJob>([this,started=false](auto&,auto&) mutable {
            if (!started) {
                started=true;
                trace("approach.begin");
                return Step::running;
            }
            // Harness for the already-separated production movement port.
            pose=data.approach;
            trace("approach.end");
            return Step::complete;
        });
    }
    Job makeUse(const pn::GlueUse& req) override {
        CHECK(req.actor==1);
        const auto id=req.target;
        const auto action=std::string(req.actionName);
        if (action=="leave" && !canLeave) return {};
        if ((action=="shout0" || action=="shout2_extra") && !canShout) return {};
        const auto expected=id==1 ? "neighbor" : id==2 ? "lir/sofa" : "lir/sofa_fartbag";
        CHECK(req.objectName==expected && (id==1 || id==2 || id==3));
        jobs::ResolvedAction definition;
        definition.object=id;
        definition.actor_begin=std::u16string(action.begin(),action.end());
        if (action=="enter") definition.duration=data.enter;
        else if (action=="leave") definition.duration=data.leave;
        else if (action=="surprise") definition.duration=data.surprise;
        else if (action=="shout0") definition.duration=data.shout0;
        else if (action=="shout2_extra") definition.duration=data.shoutExtra;
        else return {};
        const auto actual=std::make_shared<jobs::UseTimingJob>(req.actor,0,false,jobs::JobTraits{1,2},
            [definition](bool){ return jobs::ResolvedUsePhase{{definition},{}}; });
        return std::make_shared<FixtureJob>([this,actual,action,id,started=false](auto& q,auto& host) mutable {
            const auto key=std::to_string(id)+"."+action;
            if (!started) {
                started=true;
                trace(key+".begin");
                if (action=="leave") {
                    CHECK(id==3 && !sofa.usedObject() && sofa.phase()==pn::SofaPhase::leaving);
                    CHECK(pose==data.exit);
                } else if (action=="enter") {
                    CHECK(sofa.usedObject()==id && sofa.phase()==pn::SofaPhase::entering);
                    CHECK(pose==data.approach);
                } else if (action=="surprise") {
                    CHECK(id==3 && sofa.usedObject() && sofa.phase()==pn::SofaPhase::seated);
                    CHECK(pose==data.approach);
                }
            }
            const auto step=actual->run(q,host);
            if (step==Step::complete) trace(key+".end");
            return step;
        });
    }
    bool setActorPosition(jobs::EntityId id,const pn::SofaPosition& expected,
                          const pn::SofaPosition& target) override {
        CHECK(id==1 && expected==pose && target==data.exit && pose.room==target.room);
        CHECK(!sofa.usedObject());
        trace("leave.relocate");
        pose=target;
        return true;
    }
    void setActorBit4(jobs::EntityId id,bool set) override {
        CHECK(id==1 && !set);
        trace("leave.bit4");
    }
    bool restoreOrdinarySofa(const pn::FartbagSofaPair& expected) override {
        CHECK(!(ordinary.flags&0x20u) && (variant.flags&0x20u) && expected.ordinary.incarnation==ordinary.incarnation);
        CHECK(expected.replacement.incarnation==variant.incarnation && expected.ordinary.contact==data.approach);
        CHECK(pose==data.exit && !sofa.usedObject() && sofa.phase()==pn::SofaPhase::free);
        if (!canSwitch) return false;
        variant.flags&=~0x20u;
        ordinary.flags|=0x20u;
        ++ordinary.incarnation;
        trace("restore.cas");
        return true;
    }
    void emit(const pn::FartbagEvent& event) override {
        CHECK(event.actor==1 && event.replacement.object==3 && event.replacement.incarnation==variant.incarnation);
        switch (event.kind) {
        case Kind::preludeVisitor68: trace("prelude"); break;
        case Kind::actorMessageB0: CHECK(false); break;
        case Kind::unresolvedPreludeCondition: trace("prelude.unknown"); break;
        case Kind::useCompleted: trace("surprise.callback"); break;
        case Kind::award:
            CHECK(event.award && event.award->base==25 && event.award->first);
            CHECK(scorer.score().progress==25+event.award->bonus && !scorer.score().dirty);
            trace("award");
            break;
        case Kind::extendCombo:
            CHECK(event.numeric==data.angry && event.comboPreviouslyActive==(remaining!=0));
            remaining=event.numeric;
            trace("combo");
            break;
        case Kind::eventSfx: CHECK(event.numeric==3 || event.numeric==4); trace("sfx"); break;
        case Kind::musicCue: CHECK(event.name=="music/jingle_joke.mp3"); trace("music"); break;
        case Kind::leaveCompleted: trace("leave.callback"); break;
        case Kind::shoutTopic: CHECK(!sofa.usedObject() && pose==data.exit); trace("shout.topic"); break;
        case Kind::resultDirty: CHECK(scorer.score().dirty); trace("dirty"); break;
        case Kind::restoredOrdinary: trace("restore.callback"); break;
        }
    }
    jobs::Name name(jobs::EntityId id) const override {
        if (id==1) return u"neighbor";
        if (id==2) return u"lir/sofa";
        return u"lir/sofa_fartbag";
    }
    jobs::Name animation(jobs::EntityId id) const override {
        const auto it=animations.find(id);return it==animations.end()?jobs::Name{}:it->second;
    }
    void set_animation(jobs::EntityId id,const jobs::Name& p) override {animations[id]=p;}
    void emit_animation(const jobs::AnimationActivation&) override {}
    std::optional<jobs::EntityId> find_object(const jobs::Name&) const override {return {};}
    jobs::Point progress_anchor(jobs::EntityId) const override {return {};}
    void emit_progress(const jobs::ProgressUpdate&) override {}
    void insert_sorted(const jobs::Name&,std::int32_t,std::uint32_t) override {}
    void remove_first_by_name(const jobs::Name&) override {}
    void send_behavior(const jobs::Name&,const jobs::Name&,const jobs::Name&) override {}
    void on_use_begin_phase(jobs::EntityId) override {}
    void on_use_end_phase(jobs::EntityId) override {}
};

std::size_t next(const Fixture& f,std::size_t at,std::string_view event) {
    for (;at<f.log.size();++at) if (f.log[at].name==event) return at;
    throw std::runtime_error("missing event: "+std::string(event));
}

void drain(jobs::ActorJobQueue& q,Fixture& f) {
    for (unsigned i=0;q.size() && i<1000;++i) f.advance(q);
    CHECK(q.size()==0);
}

std::shared_ptr<pn::StockPeepJob> schedule(Fixture& f,jobs::ActorJobQueue& q) {
    auto job=std::make_shared<pn::StockPeepJob>(1,[&] {
        return nfh84::episodes::PeepFacts{(f.variant.flags&0x20u)!=0,{}, {},false};
    },[&](const pn::Request& r)->Job {
        if (r.kind!=JobKind::enterAfterApproach || (f.turnInstalled && (f.ordinary.flags&0x20u))) return {};
        return f.sofa.enterAfterApproach();
    },pn::StockPeepJob::PublishTopic{},pn::StockPeepJob::ResolveGlue{},[&] {
        return pn::buildFartbagReactionBatch(1,f,f.sofa,f.scorer);
    },[&] {return std::optional{(f.ordinary.flags&0x20u)!=0};});
    q.push(job);
    return job;
}

void nativeSequence(const FixtureData& data,bool installBefore,bool combo) {
    Fixture f(data);
    jobs::ActorJobQueue q;
    CHECK(!pn::buildFartbagReactionBatch(1,f,f.sofa,f.scorer));
    if (installBefore) CHECK(f.install());
    f.remaining=combo?70u:0u;
    const auto script=schedule(f,q);
    for (unsigned i=0;i<1000 && f.sofa.phase()!=pn::SofaPhase::seated;++i) f.advance(q);
    CHECK(f.sofa.phase()==pn::SofaPhase::seated && (f.sofa.usedObject()==(installBefore?3u:2u)));
    CHECK(f.pose==data.approach && f.scorer.score().progress==0);
    if (!installBefore) CHECK(f.install());
    f.canLeave=false;
    for (unsigned i=0;i<100;++i) f.advance(q);
    CHECK(script->state().state==1 && f.scorer.score().progress==0 && f.sofa.usedObject());
    f.canLeave=true;
    f.canShout=false;
    for (unsigned i=0;i<4;++i) f.advance(q);
    CHECK(f.scorer.score().progress==0 && f.sofa.usedObject());
    f.canShout=true;
    f.canSwitch=false;
    for (unsigned i=0;i<500;++i) f.advance(q);
    CHECK(f.scorer.score().progress==(combo?28:25) && f.scorer.distinctCount()==1 && f.scorer.score().dirty);
    CHECK(f.variant.flags&0x20u);
    f.canSwitch=true;
    for (unsigned i=0;i<100 && (f.variant.flags&0x20u);++i) f.advance(q);
    CHECK((f.ordinary.flags&0x20u)!=0 && (f.variant.flags&0x20u)==0);
    CHECK(f.sofa.phase()==pn::SofaPhase::free && !f.sofa.usedObject() && f.pose==data.exit);
    CHECK(f.ordinary.contact==data.approach && f.variant.contact==data.exit);

    auto i=next(f,0,"approach.begin");
    i=next(f,i+1,"approach.end");
    auto begin=next(f,i+1,installBefore?"3.enter.begin":"2.enter.begin");
    i=next(f,begin+1,installBefore?"3.enter.end":"2.enter.end");
    CHECK(f.log[i].t-f.log[begin].t>=static_cast<std::uint32_t>(data.enter));
    i=next(f,i+1,"prelude");
    begin=next(f,i+1,"3.surprise.begin");
    i=next(f,begin+1,"3.surprise.end");
    CHECK(f.log[i].t-f.log[begin].t>=static_cast<std::uint32_t>(data.surprise));
    i=next(f,i+1,"surprise.callback");
    i=next(f,i+1,"award");
    i=next(f,i+1,"combo");
    i=next(f,i+1,"leave.relocate");
    begin=next(f,i+1,"3.leave.begin");
    i=next(f,begin+1,"3.leave.end");
    CHECK(f.log[i].t-f.log[begin].t>=static_cast<std::uint32_t>(data.leave));
    i=next(f,i+1,"leave.callback");
    i=next(f,i+1,"shout.topic");
    begin=next(f,i+1,combo?"1.shout2_extra.begin":"1.shout0.begin");
    i=next(f,begin+1,combo?"1.shout2_extra.end":"1.shout0.end");
    CHECK(f.log[i].t-f.log[begin].t>=static_cast<std::uint32_t>(combo?data.shoutExtra:data.shout0));
    i=next(f,i+1,"dirty");
    i=next(f,i+1,"restore.cas");
    (void)next(f,i+1,"restore.callback");

    // Reinstallation legitimately reuses the active name but not its old
    // incarnation. Native second use advances quota index, does leave and
    // switch, and must not emit a second award, combo, shout or dirty.
    CHECK(f.install());
    f.scorer.acknowledgeResultCheck();
    f.log.clear();
    jobs::ActorJobQueue againQueue;
    auto again=schedule(f,againQueue);
    for (unsigned k=0;k<256 && (f.variant.flags&0x20u);++k) f.advance(againQueue);
    CHECK(again && !(f.variant.flags&0x20u));
    CHECK(f.scorer.score().progress==(combo?28:25) && f.scorer.distinctCount()==1 && !f.scorer.score().dirty);
    i=next(f,0,"3.surprise.end");
    i=next(f,i+1,"3.leave.end");
    (void)next(f,i+1,"restore.callback");
    CHECK(std::none_of(f.log.begin(),f.log.end(),[](const auto& e){
        return e.name=="award" || e.name=="shout.topic" || e.name=="dirty" || e.name=="combo";
    }));
}

void staleNoAward(const FixtureData& data) {
    Fixture f(data);
    jobs::ActorJobQueue q;
    CHECK(f.install());
    q.push(f.sofa.enterAfterApproach());
    drain(q,f);
    const auto a=pn::buildFartbagReactionBatch(1,f,f.sofa,f.scorer);
    CHECK(a.has_value());
    ++f.variant.incarnation; // queued children may not act on this replacement
    for (const auto& child:*a) { q.push(child); drain(q,f); }
    CHECK(f.scorer.score().progress==0 && f.scorer.distinctCount()==0 && (f.variant.flags&0x20u));
}

FixtureData readActual(const std::filesystem::path& path) {
    const auto archive=nfh::bnd::Archive::open(path);
    const auto text=[&](const char* name) {
        const auto raw=archive.read(name);return std::string(raw.begin(),raw.end());
    };
    const auto genericObjects=text("generic/objects.xml"), levelObjects=text("level_peep/objects.xml");
    const auto genericAnims=text("generic/anims.xml"), levelAnims=text("level_peep/anims.xml");
    const auto duration=nfh::b84::rebuild::startup::bind_peep_live_action_timings(
        genericObjects,genericAnims,levelObjects,levelAnims);
    CHECK(duration.has_value());
    const auto layout=cfg::parseLayout(text("level_peep/level.xml"));
    CHECK(layout.angryTime==280);
    const auto objects=asset::parseObjectsXml(levelObjects);
    const auto generic=asset::parseAnimsXml(genericAnims);
    const auto episode=asset::parseAnimsXml(levelAnims);
    const auto* ordinary=objects.object("lir/sofa");
    const auto* variant=objects.object("lir/sofa_fartbag");
    CHECK(ordinary && variant && ordinary->gfxKey=="lir/sofa" && variant->gfxKey==ordinary->gfxKey);
    for (const auto* d:{ordinary,variant}) for (const auto* h:{"neighbor","neighbor_out"}) {
        const auto i=std::find_if(d->hotspots.begin(),d->hotspots.end(),[&](const auto& x){return x.name==h;});
        CHECK(i!=d->hotspots.end() && i->offset && i->offset->x==355 && i->offset->y==442);
    }
    int issued=0;
    for (const auto& room:layout.rooms) for (const auto& p:room.placements) {
        CHECK(p.name!="lir/sofa_fartbag");
        if (p.name=="lir/sofa") {
            CHECK(p.position && p.position->x==330 && p.position->y==-47 && room.name=="lir");
            ++issued;
        }
    }
    CHECK(issued==1);
    const auto liveTicks=[&](const char* name) {
        const auto* action=variant->uniqueAction(name,"neighbor");
        CHECK(action && !action->explicitTicks);
        return nfh::b84::rebuild::startup::resolve_live_action_duration(*action,"neighbor","lir/sofa",generic,episode);
    };
    CHECK(liveTicks("enter")==duration->sofa_enter && liveTicks("surprise")==duration->sofa_surprise &&
          liveTicks("leave")==duration->sofa_leave);
    CHECK(duration->sofa_surprise==17 && duration->sofa_enter==10 && duration->sofa_leave==10);
    CHECK(duration->neighbor.at("shout0")==25 && duration->neighbor.at("shout2_extra")==91);
    const auto tricks=cfg::parseTricks(text("level_peep/tricks.xml"));
    const auto row=std::find_if(tricks.begin(),tricks.end(),[](const auto& r){return r.name=="lir/sofa_fartbag";});
    CHECK(row!=tricks.end());
    ReactionScorer scorer(tricks);
    const auto quote=scorer.quoteReaction({"lir/sofa_fartbag",false});
    CHECK(quote && quote->award.base==25 && quote->angryTime==-1);
    return {tricks,{"lir",{685,395}},{"lir",{355,442}},*liveTicks("enter"),*liveTicks("leave"),
        *liveTicks("surprise"),duration->neighbor.at("shout0"),duration->neighbor.at("shout2_extra"),
        static_cast<std::uint32_t>(layout.angryTime)};
}

void selection() {
    const auto plan=pn::project({2,1,1},{true,{},{},{}},false);
    CHECK(plan.status==pn::Status::dispatched && plan.next.state==1 && plan.count==4);
    CHECK(plan.children[3].kind==JobKind::restoreOrdinarySofa);
    const auto normal=pn::project({2,1,1},{true,{},{},{}},true);
    CHECK(normal.status==pn::Status::dispatched && normal.children[0].actionOrFallback=="sit_remo");
    CHECK(pn::project({2,1,1},{false,{},{},{}},false).status==pn::Status::blockedByObservation);
}
}
int main(int argc,char** argv) {
    try {
        if (argc>2) return 2;
        const auto data=argc==2?readActual(argv[1]):FixtureData{};
        selection();
        nativeSequence(data,true,false);
        nativeSequence(data,false,true);
        staleNoAward(data);
        std::cout<<"PEEP_FARTBAG_REACTION_OK real child timing, nested leave, score and restore; "
                 <<(argc==2?"actual archive metadata":"portable fixture")<<"\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr<<e.what()<<'\n';
        return 1;
    }
}

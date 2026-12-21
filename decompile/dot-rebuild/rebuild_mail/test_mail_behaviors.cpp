#include "mail_behaviors.hpp"

#include <cassert>
#include <iostream>
#include <map>
#include <utility>

namespace {
using namespace nfh84::mail;
using Job=jt::ActorJobQueue::Job;
using Step=jt::Step;
using K=NoticeKind;
constexpr jt::EntityId actorId=1;

jt::Name wide(const std::optional<std::string>& s) {
    return s ? jt::Name(std::u16string(s->begin(),s->end())) : std::nullopt;
}
class Fn final : public jt::ActorJob {
public:
    using F=std::function<Step(jt::ActorJobQueue&,jt::TimingHost&)>;
    explicit Fn(F f):fn_(std::move(f)){}
    Step run(jt::ActorJobQueue& q,jt::TimingHost& h) override {return fn_(q,h);}
private:
    F fn_;
};

struct TestWorld final : BehaviorRuntime, jt::TimingHost {
    struct Event {unsigned tick; Notice notice;};
    using P=nfh84::config::Point;
    SharedTrick kind;
    const SharedDescriptor& spec;
    std::map<std::string,Record,std::less<>> records;
    const Identity neighbor{actorId,0}, base{2,0}, variant{3,1};
    P point{}, contact{};
    std::string room, targetRoom;
    std::string soapName;
    bool flag4=false, comboWasActive=false, moveFails=false, missingShout=false;
    std::uint32_t mode=0;
    std::map<jt::EntityId,jt::Name> animations;
    std::vector<BehaviorMove> moves;
    std::vector<RestoreRequest> restores;
    std::vector<Event> events;
    unsigned tick=0;
    int starts=0, ends=0;

    explicit TestWorld(SharedTrick k)
        :kind(k),spec(descriptor(k)),contact(k==SharedTrick::mum ? P{435,390}:P{298,395}),room(spec.room),targetRoom(spec.room) {
        point=contact;
        records.emplace("neighbor",Record{neighbor,true});
        records.emplace(spec.normal,Record{base,false});
        records.emplace(spec.variant,Record{variant,true});
        animations.emplace(actorId,u"mg1");
    }

    SharedDescriptor sharedDescriptor(SharedTrick k) const noexcept override {
        auto result=descriptor(k);
        if(k==kind && !soapName.empty())result.variant=soapName;
        return result;
    }
    bool removeSoap(jt::EntityId actor,SharedTrick k,Identity v) override {
        auto it=records.find(soapName);
        if(actor!=actorId || kind!=k || it==records.end() || it->second.identity!=v || room!=targetRoom)return false;
        it->second.active=false;
        return true;
    }
    std::optional<Record> observe(std::string_view s) const override {
        const auto i=records.find(s);
        return i==records.end() ? std::nullopt : std::optional{i->second};
    }
    Job makeApproach(const ContactRequest&) override {assert(false);return {};}
    bool atContact(const ContactRequest&) const override {assert(false);return false;}
    Job makeEnter(const UseRequest&) override {assert(false);return {};}
    bool entered(const UseRequest&) const override {assert(false);return false;}
    bool setMotionMode(jt::EntityId,std::uint32_t) override {assert(false);return false;}
    std::optional<Combo> combo() const override {return Combo{comboWasActive,180};}
    std::optional<Motion> motionFor(jt::EntityId actor,SharedTrick k,Identity v) const override {
        if(actor!=actorId || k!=kind || observe(sharedDescriptor(k).variant)->identity!=v) return {};
        return Motion{neighbor,v,room,targetRoom,point,contact,flag4,mode,*animation(actorId)};
    }
    Job makeBehaviorMove(const BehaviorMove& m) override {
        assert(m.actor==actorId && m.target==observe(spec.variant)->identity && m.targetName==spec.variant && m.room==room);
        moves.push_back(m);
        return std::make_shared<Fn>([this,m,first=true](auto&,auto&) mutable {
            if(first){first=false;return Step::running;}
            if(!moveFails) point=m.destination;
            // Moving subsequently changes the pose; doubletake must keep the
            // class observed when the actual behavior was dispatched.
            animations[actorId]=u"ms3";
            return Step::complete;
        });
    }
    bool arrived(const BehaviorMove& dest) const override {
        return !moveFails && point.x==dest.destination.x && point.y==dest.destination.y;
    }
    std::shared_ptr<jt::UseTimingJob> makeUse(const UseRequest& r) override {
        const auto& d=r.action.definition;
        assert(r.actor==actorId && r.target==observe(r.action.target)->identity);
        if(missingShout && d.name=="shout0_medium") return {};
        if(d.name=="clean") assert(point.x==contact.x && point.y==contact.y);
        const jt::ResolvedUsePhase phase{{{r.target.id,wide(d.actorBegin),wide(d.actorAfter),
            wide(d.objectBegin),wide(d.objectAfter),{}, {},r.action.logicDelay,0}},{}};
        return std::make_shared<jt::UseTimingJob>(r.actor,0,false,jt::JobTraits{0,2},
            [phase](bool){return phase;});
    }
    bool restore(const RestoreRequest& req) override {
        assert(req.layer==1 && req.outgoing==spec.variant && req.incoming==spec.normal &&
               req.replaced==observe(spec.variant)->identity && req.ordinary==observe(spec.normal)->identity);
        restores.push_back(req);
        records.at(std::string(req.outgoing)).active=false;
        auto& next=records.at(std::string(req.incoming));
        next.active=true;
        ++next.identity.incarnation;
        return true;
    }
    void emit(const Notice& n) override {events.push_back({tick,n});}

    jt::Name name(jt::EntityId id) const override {
        for(const auto& [n,r]:records) if(r.identity.id==id) return wide(n);
        return {};
    }
    jt::Name animation(jt::EntityId id) const override {
        const auto i=animations.find(id);
        return i==animations.end() ? jt::Name{} : i->second;
    }
    void set_animation(jt::EntityId id,const jt::Name& a) override {animations[id]=a;}
    void emit_animation(const jt::AnimationActivation&) override {}
    std::optional<jt::EntityId> find_object(const jt::Name&) const override {return {};}
    jt::Point progress_anchor(jt::EntityId) const override {return {};}
    void emit_progress(const jt::ProgressUpdate&) override {}
    void insert_sorted(const jt::Name&,std::int32_t,std::uint32_t) override {assert(false);}
    void remove_first_by_name(const jt::Name&) override {}
    void send_behavior(const jt::Name&,const jt::Name&,const jt::Name&) override {assert(false);}
    void on_use_begin_phase(jt::EntityId) override {++starts;}
    void on_use_end_phase(jt::EntityId) override {++ends;}

    void frame(jt::ActorJobQueue& q) {++tick;q.update(*this);}
    unsigned at(K e,std::string_view name={}) const {
        for(const auto& v:events) if(v.notice.kind==e && (name.empty() || v.notice.name==name)) return v.tick;
        return 0;
    }
    std::uint32_t numeric(K e) const {
        for(const auto& v:events) if(v.notice.kind==e)return v.notice.numeric;
        return 0;
    }
};

void drive(TestWorld& world,jt::ActorJobQueue& queue) {
    for(int i=0;i<500 && queue.size();++i) world.frame(queue);
    assert(queue.size()==0);
}
}

int main(int argc,char** argv) {
    if(argc!=2 && argc!=3) return 2;
    const auto p=Profile::bind(nfh::bnd::Archive::open(argv[1]));
    assert(p);
    {
        TestWorld w(SharedTrick::mum);
        OnceNear near(*p,w.kind);
        ReactionScorer scorer(p->allAuthoredTricks());
        w.point.x=w.contact.x-15;
        w.point.y=w.contact.y+30;
        assert(!near.poll(actorId,w) && near.status()==TriggerStatus::armed);
        w.point.x=w.contact.x-14;
        w.flag4=true;
        assert(!near.poll(actorId,w));
        w.flag4=false;
        w.room="kit";
        assert(!near.poll(actorId,w));
        w.room="anc";
        assert(near.poll(actorId,w) && near.status()==TriggerStatus::pending);
        assert(!near.poll(actorId,w));
        w.point.x=w.contact.x+47; // native pending message does not re-sample X.
        auto candidate=near.prepare(actorId,w,scorer);
        auto duplicate=near.prepare(actorId,w,scorer);
        assert(candidate && duplicate && w.events.empty() && scorer.distinctCount()==0);
        auto job=near.accept(std::move(*candidate));
        assert(job && job->traits().flags==0 && job->traits().priority==2 &&
               !near.accept(std::move(*duplicate)) && near.status()==TriggerStatus::spent);
        jt::ActorJobQueue q;
        q.push(job);
        assert(scorer.score().progress==0);
        drive(w,q);
        assert(w.moves.size()==2 && w.moves[0].kind==MoveKind::objectX &&
               w.moves[0].destination.x==435 && w.moves[0].destination.y==420 &&
               w.moves[1].kind==MoveKind::fullContact && w.moves[1].destination.y==390);
        assert(scorer.distinctCount()==1 && scorer.score().progress==10 && scorer.score().dirty);
        assert(w.at(K::useCompleted,"doubletake1") && !w.at(K::useCompleted,"doubletake3") &&
               w.at(K::useCompleted,"doubletake1") < w.at(K::award) &&
               w.at(K::award) < w.at(K::useCompleted,"shout0_medium") &&
               w.at(K::useCompleted,"shout0_medium") < w.at(K::resultDirty) &&
               w.at(K::resultDirty) < w.at(K::useCompleted,"clean") &&
               w.at(K::useCompleted,"clean") < w.at(K::restored));
        assert(w.numeric(K::eventSfx)==2 && w.numeric(K::extendCombo)==180 &&
               w.restores.size()==1 && w.starts==3 && w.ends==3);
    }
    {
        TestWorld w(SharedTrick::microwave);
        w.comboWasActive=true;
        w.animations[actorId]=u"mr3";
        w.mode=2;
        OnceNear near(*p,w.kind);
        ReactionScorer scorer(p->allAuthoredTricks());
        assert(near.poll(actorId,w));
        auto candidate=near.prepare(actorId,w,scorer);
        assert(candidate);
        jt::ActorJobQueue q;
        q.push(near.accept(std::move(*candidate)));
        drive(w,q);
        assert(w.moves.size()==1 && w.moves[0].destination.x==298 && w.moves[0].destination.y==395);
        assert(scorer.distinctCount()==1 && scorer.score().progress==13 && scorer.score().dirty);
        assert(w.at(K::useCompleted,"doubletake3") && w.at(K::useCompleted,"shout2_extra") &&
               w.numeric(K::eventSfx)==4 && w.restores.size()==1);
    }
    {
        TestWorld w(SharedTrick::mum);
        OnceNear near(*p,w.kind);
        ReactionScorer scorer(p->allAuthoredTricks());
        assert(near.poll(actorId,w));
        auto& current=w.records.at(std::string(w.spec.variant));
        ++current.identity.incarnation;
        w.point.x=w.contact.x+47;
        assert(!near.prepare(actorId,w,scorer)); // old identity cannot be passed to a job
        assert(near.bindQueuedName(actorId,w));   // authenticated delivery resolves the name
        const auto generation=current.identity.incarnation;
        auto candidate=near.prepare(actorId,w,scorer);
        assert(candidate && scorer.distinctCount()==0);
        jt::ActorJobQueue q;
        auto job=near.accept(std::move(*candidate));
        assert(job && !near.bindQueuedName(actorId,w));
        q.push(job);
        drive(w,q);
        assert(scorer.distinctCount()==1 && scorer.score().progress==10 && w.restores.size()==1 &&
               w.restores[0].replaced.incarnation==generation);
    }
    for (int failure=0;failure<4;++failure) {
        TestWorld w(SharedTrick::microwave);
        OnceNear near(*p,w.kind);
        ReactionScorer scorer(p->allAuthoredTricks());
        assert(near.poll(actorId,w));
        auto candidate=near.prepare(actorId,w,scorer);
        assert(candidate);
        if(failure==0) {
            near.consumeUnhandled();
            assert(!near.accept(std::move(*candidate)) && scorer.distinctCount()==0);
            continue;
        }
        w.moveFails=failure==1;
        w.missingShout=failure==2;
        jt::ActorJobQueue q;
        q.push(near.accept(std::move(*candidate)));
        for(int i=0;i<500 && q.size();++i) {
            w.frame(q);
            if(failure==3 && w.starts==1 && w.ends==0 && w.observe(w.spec.variant)->identity.incarnation==1)
                ++w.records.at(std::string(w.spec.variant)).identity.incarnation;
        }
        assert(q.size()==0 && scorer.distinctCount()==0 && !scorer.score().dirty &&
               w.restores.empty() && !w.at(K::award));
    }
    {
        const auto synthetic=R"(<triggers><actor name="neighbor">
            <behavior name="soap_on_floor"><trigger object="anc/groundsoap" position="nearobj" type="once"/></behavior>
            </actor></triggers>)";
        std::string xml=synthetic;
        if(argc==3){
            const auto mod=nfh::bnd::Archive::open(argv[2]);
            const auto bytes=mod.read("level_mail/trigger.xml");
            xml.assign(bytes.begin(),bytes.end());
        }
        const auto rows=nfh84::config::parseNearObjectOnceTriggers(xml);
        const auto rule=std::find_if(rows.begin(),rows.end(),[](const auto& r){
            return r.actor=="neighbor" && r.behavior=="soap_on_floor" && r.object=="anc/groundsoap";
        });
        assert(rule!=rows.end());
        TestWorld w(SharedTrick::toiletSoap);
        w.soapName=rule->object;
        w.records.erase(std::string(w.spec.variant));
        w.records.emplace(w.soapName,Record{w.variant,true});
        w.targetRoom="anc";
        OnceNear near(*p,w.kind);
        ReactionScorer scorer({nfh84::config::Trick{w.soapName,{10,0,0,0},{}}});
        assert(!near.poll(actorId,w)); // same x, old room: must not fire
        w.room=w.targetRoom;
        assert(near.poll(actorId,w));
        auto candidate=near.prepare(actorId,w,scorer);
        assert(candidate && !w.at(K::award));
        jt::ActorJobQueue q;
        q.push(near.accept(std::move(*candidate)));
        drive(w,q);
        assert(scorer.distinctCount()==1 && scorer.score().progress==10 &&
               !w.observe(w.soapName)->active && w.at(K::award,w.soapName));
        assert(!near.poll(actorId,w));
        std::cout << "MAIL_RELOCATED_SOAP_OK old_room_ignored=1 new_room_awarded_once=1\n";
    }
    std::cout << "MAIL_SHARED_OK mum=10 microwave_combo=13 strict_near=1 actual_doubletake=1 clean_restore=1 stale_denied=1\n";
}

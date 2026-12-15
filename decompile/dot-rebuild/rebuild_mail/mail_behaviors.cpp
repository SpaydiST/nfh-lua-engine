#include "mail_behaviors.hpp"

#include <array>
#include <functional>
#include <utility>
#include <vector>

namespace nfh84::mail {
namespace {
using sv=std::string_view;
using Job=jt::ActorJobQueue::Job;
using Step=jt::Step;
using Notice=NoticeKind;
constexpr sv neighbor="neighbor";
constexpr SharedDescriptor mum{"mum_smeared","anc/mum_smeared","anc/mum","anc",10,1};
constexpr SharedDescriptor microwave{"dirty_microwave","kit/microwavedirty","kit/microwave","kit",10,1};
constexpr SharedDescriptor toiletSoap{"soap_on_floor","toi/groundsoap","","toi",10,0};
constexpr SharedDescriptor kitchenSoap{"soap_on_floor","kit/groundsoap","","kit",10,0};
constexpr SharedDescriptor toilet{"stuffed_toilet","toi/toiletstuffed","toi/toilet","toi",10,1};
bool equal(config::Point a,config::Point b) noexcept {return a.x==b.x && a.y==b.y;}

// 0x47c7f0; indexes 0..6 in each column are move modes. The comparisons
// run in class order, including when a bowling/skating alias repeats.
std::optional<int> motionClass(const Motion& motion) noexcept {
    using U=std::u16string_view;
    constexpr std::array<std::array<U,7>,4> move{{
        {u"mg0",u"sn0",u"mr0",u"mrwc0",u"mgbowling1",u"skate1",u"piewalk0"},
        {u"mg1",u"sn1",u"mr1",u"mrwc1",u"mgbowling1",u"skate1",u"piewalk1"},
        {u"mg2",u"sn2",u"mr2",u"mrwc2",u"mgbowling1",u"skate1",u"piewalk2"},
        {u"mg3",u"sn3",u"mr3",u"mrwc3",u"mgbowling1",u"skate1",u"piewalk3"},
    }};
    constexpr std::array<U,4> stand{u"ms0",u"ms1",u"ms2",u"ms3"};
    const auto m=motion.actorMotionMode;
    if(m>=7 || motion.actorAnimation.empty()) return {};
    for(unsigned i=0;i<move.size();++i)
        if(motion.actorAnimation==move[i][m] || motion.actorAnimation==stand[i]) return static_cast<int>(i);
    return 1;
}

bool matches(const Motion& m,jt::EntityId actor,Identity variant) noexcept {
    return m.actor.id==actor && m.variant==variant && !m.targetFlag4 &&
           !m.targetRoom.empty() && m.actorRoom==m.targetRoom;
}
struct Flow {
    const Profile& profile;
    SharedTrick kind;
    const SharedDescriptor spec;
    BehaviorRuntime& runtime;
    ReactionScorer& scorer;
    Motion pre;
    Identity ordinary;
    std::function<bool()> accepted;
    bool failed=false;
    jt::EntityId actor() const noexcept {return pre.actor.id;}

    std::optional<Motion> live(const jt::TimingHost& host) const {
        if(failed || !accepted() || host.name(actor())!=jt::Name{u"neighbor"}) return {};
        const auto guy=runtime.observe(neighbor), replace=runtime.observe(spec.variant);
        const auto base=spec.normal.empty()?std::optional<Record>{}:runtime.observe(spec.normal);
        const auto now=runtime.motionFor(actor(),kind,pre.variant);
        if(!guy || !guy->active || guy->identity!=pre.actor ||
           !replace || !replace->active || replace->identity!=pre.variant ||
           (!spec.normal.empty() && (!base || base->active || base->identity!=ordinary)) ||
           !now || now->actor!=pre.actor || !matches(*now,actor(),pre.variant) || now->targetRoom!=pre.targetRoom ||
           !equal(now->contact,pre.contact)) return {};
        return now;
    }

    void emit(Notice n,sv name={},std::optional<ReactionAward> award={},std::uint32_t numeric=0,bool combo=false) {
        runtime.emit({n,actor(),name,award,numeric,combo});
    }
};
using F=std::shared_ptr<Flow>;
class Child final : public jt::ActorJob {
public:
    using Fn=std::function<Step(jt::ActorJobQueue&,jt::TimingHost&)>;
    explicit Child(Fn fn): ActorJob({0,2}),fn_(std::move(fn)){}
    Step run(jt::ActorJobQueue& q,jt::TimingHost& host) override {return fn_(q,host);}
private:
    Fn fn_;
};

Job sequence(F flow,std::vector<Job> jobs) {
    return std::make_shared<Child>([flow,jobs=std::move(jobs),i=std::size_t{}]
          (auto& queue,auto&) mutable {
        // The last child may restore the target; don't check live again
        // after that child on sequence retirement.
        if(flow->failed || !flow->accepted() || i==jobs.size()) return Step::complete;
        queue.push(std::move(jobs[i++]));
        return Step::running;
    });
}
Job movement(F flow,MoveKind kind) {
    return std::make_shared<Child>([flow,kind,job=Job{},request=std::optional<BehaviorMove>{}]
        (auto& queue,auto& host) mutable {
        const auto live=flow->live(host);
        if(!live) {flow->failed=true;return Step::complete;}
        if(!request) {
            const auto goal=kind==MoveKind::objectX ? config::Point{live->contact.x,live->actorPoint.y} : live->contact;
            request=BehaviorMove{kind,flow->actor(),flow->pre.variant,flow->spec.variant,flow->pre.targetRoom,goal};
            job=flow->runtime.makeBehaviorMove(*request);
            if(!job) {flow->failed=true;return Step::complete;}
        }
        const auto result=job->run(queue,host);
        if(result==Step::complete) {
            const auto after=flow->live(host);
            if(!after || !equal(after->actorPoint,request->destination) || !flow->runtime.arrived(*request))
                flow->failed=true;
        }
        return result;
    });
}
std::shared_ptr<jt::UseTimingJob> newUse(F flow,const TimedAction& action,Identity object) {
    auto use=flow->runtime.makeUse({flow->actor(),object,action});
    return use && !use->resuming() ? std::move(use) : std::shared_ptr<jt::UseTimingJob>{};
}
Job actualUse(F flow,const TimedAction& action,Identity object,bool requireContact,
              std::shared_ptr<jt::UseTimingJob> use={}) {
    return std::make_shared<Child>([flow,&action,object,requireContact,use=std::move(use)]
        (auto& queue,auto& host) mutable {
        const auto live=flow->live(host);
        if(!live || (requireContact && !equal(live->actorPoint,live->contact))) {
            flow->failed=true;return Step::complete;
        }
        if(!use) use=newUse(flow,action,object);
        if(!use) {flow->failed=true;return Step::complete;}
        const auto result=use->run(queue,host);
        if(result==Step::complete) {
            if(!flow->live(host)) flow->failed=true;
            else flow->emit(Notice::useCompleted,action.definition.name);
        }
        return result;
    });
}
Job award(F flow,const TimedAction* action=nullptr) {
    return std::make_shared<Child>([flow,action,started=false](auto& queue,auto& host) mutable {
        if(started) return Step::complete;
        if(!flow->live(host)) {flow->failed=true;return Step::complete;}
        const auto combo=flow->runtime.combo();
        if(!combo) return Step::running; // leave genuine reaction pending
        const nfh::b84::rebuild::VerifiedReaction input{flow->spec.variant,combo->active};
        const auto quote=flow->scorer.quoteReaction(input);
        if(!quote || quote->angryTime < -1 ||
           (quote->award.base!=0 && quote->award.base!=flow->spec.firstAward)) {
            flow->failed=true;return Step::complete;
        }
        std::vector<Job> nested;
        if(action){
            auto use=newUse(flow,*action,flow->pre.actor);
            if(!use) {flow->failed=true;return Step::complete;}
            nested.push_back(actualUse(flow,*action,flow->pre.actor,false,std::move(use)));
        }
        if(quote->award.base!=0) {
            // Soap raw selector 2 is normalized to alternate (1) by 47baf0.
            const auto* shout=flow->profile.action(neighbor,combo->active ? "shout2_extra" :
                action ? "shout2" : "shout0_medium",neighbor);
            if(!shout) {flow->failed=true;return Step::complete;}
            auto use=newUse(flow,*shout,flow->pre.actor);
            if(!use) {flow->failed=true;return Step::complete;}
            nested.push_back(std::make_shared<Child>([flow](auto&,auto& h) {
                if(flow->live(h)) flow->emit(Notice::topic,"shout");else flow->failed=true;
                return Step::complete;
            }));
            nested.push_back(actualUse(flow,*shout,flow->pre.actor,false,std::move(use)));
            nested.push_back(std::make_shared<Child>([flow](auto&,auto& h) {
                if(flow->live(h)) {flow->scorer.markResultDirty();flow->emit(Notice::resultDirty);}
                else flow->failed=true;
                return Step::complete;
            }));
        }
        const auto result=flow->scorer.recordReaction(input);
        if(!result) {flow->failed=true;return Step::complete;}
        if(result->base!=0) {
            flow->emit(Notice::award,flow->spec.variant,*result);
            const auto duration=quote->angryTime==-1 ? combo->defaultDuration : static_cast<std::uint32_t>(quote->angryTime);
            flow->emit(Notice::extendCombo,{}, {},duration,combo->active);
            flow->emit(Notice::eventSfx,{}, {},combo->active ? 4u : 2u);
            flow->emit(Notice::musicCue,"music/jingle_joke.mp3");
        }
        if(!nested.empty())queue.push(sequence(flow,std::move(nested)));
        started=true;
        return Step::running;
    });
}

Job build(F flow,const TimedAction& first,const TimedAction* clean) {
    std::vector<Job> jobs;
    jobs.push_back(std::make_shared<Child>([flow](auto&,auto& host){
        if(!flow->live(host)) {flow->failed=true;return Step::complete;}
        flow->emit(Notice::preludeVisitor68);
        const auto legacy=flow->runtime.legacyPreludeFollowsActor(flow->actor());
        if(legacy && *legacy) flow->emit(Notice::actorMessageB0,neighbor);
        if(!legacy) flow->emit(Notice::unresolvedPreludeCondition);
        return Step::complete;
    }));
    if(isSoap(flow->kind)){
        jobs.push_back(award(flow,&first));
        jobs.push_back(std::make_shared<Child>([flow](auto&,auto& h) {
            // 47df40/7b -> 47b610 -> RemoveObject (479560 -> 438c80).
            if(!flow->live(h) || !flow->runtime.removeSoap(flow->actor(),flow->kind,flow->pre.variant))
                flow->failed=true;
            return Step::complete;
        }));
        return sequence(flow,std::move(jobs));
    }
    const bool atContact=equal(flow->pre.actorPoint,flow->pre.contact);
    if(flow->kind!=SharedTrick::toilet || !atContact){
        jobs.push_back(movement(flow,MoveKind::objectX));
        jobs.push_back(actualUse(flow,first,flow->pre.actor,false));
    }
    jobs.push_back(award(flow));
    if(!atContact)jobs.push_back(movement(flow,MoveKind::fullContact));
    jobs.push_back(actualUse(flow,*clean,flow->pre.variant,true));
    jobs.push_back(std::make_shared<Child>([flow](auto&,auto& host) {
        const auto at=flow->live(host);
        const auto& s=flow->spec;
        if(!at || !equal(at->actorPoint,at->contact) ||
           !flow->runtime.restore({flow->actor(),s.variant,s.normal,flow->pre.variant,flow->ordinary,s.restoreLayer})) {
            flow->failed=true;return Step::complete;
        }
        const auto old=flow->runtime.observe(s.variant), restored=flow->runtime.observe(s.normal);
        if(!old || old->active || old->identity!=flow->pre.variant || !restored || !restored->active ||
           restored->identity.id!=flow->ordinary.id || restored->identity.incarnation==flow->ordinary.incarnation)
            flow->failed=true;
        else flow->emit(Notice::restored,s.normal);
        return Step::complete;
    }));
    return sequence(flow,std::move(jobs));
}
}

const SharedDescriptor& descriptor(SharedTrick kind) noexcept {
    switch(kind){
    case SharedTrick::mum:return mum;
    case SharedTrick::microwave:return microwave;
    case SharedTrick::toiletSoap:return toiletSoap;
    case SharedTrick::kitchenSoap:return kitchenSoap;
    case SharedTrick::toilet:return toilet;
    }
    return mum;
}
bool isSoap(SharedTrick kind) noexcept {
    return kind==SharedTrick::toiletSoap || kind==SharedTrick::kitchenSoap;
}
struct OnceNear::State {
    const Profile& profile;
    SharedTrick kind;
    TriggerStatus status=TriggerStatus::armed;
    Identity actor{}, target{};
};
struct OnceNear::Permit {bool accepted=false;};
OnceNear::OnceNear(const Profile& profile,SharedTrick kind):state_(std::make_shared<State>(State{profile,kind})) {}
OnceNear::~OnceNear()=default;
TriggerStatus OnceNear::status() const noexcept {return state_->status;}
OnceNear::Prepared::Prepared(std::shared_ptr<State> owner,std::shared_ptr<Permit> permit,Job job)
    : owner_(std::move(owner)),permit_(std::move(permit)),job_(std::move(job)) {}

bool OnceNear::poll(jt::EntityId actor,const BehaviorRuntime& rt) {
    auto& s=*state_;
    if(s.status!=TriggerStatus::armed || !actor) return false;
    const auto spec=rt.sharedDescriptor(s.kind);
    const auto guy=rt.observe(neighbor), target=rt.observe(spec.variant);
    if(!guy || !guy->active || guy->identity.id!=actor ||
       !target || !target->active || !target->identity.id || target->identity.id==actor) return false;
    const auto now=rt.motionFor(actor,s.kind,target->identity);
    if(!now || now->actor!=guy->identity || !matches(*now,actor,target->identity)) return false;
    const auto dx=static_cast<std::int64_t>(now->actorPoint.x)-now->contact.x;
    if(dx<=-15 || dx>=15) return false;
    s.actor=guy->identity;
    s.target=target->identity;
    s.status=TriggerStatus::pending;
    return true;
}
bool OnceNear::bindQueuedName(jt::EntityId actor,const BehaviorRuntime& rt) {
    auto& s=*state_;
    if(s.status==TriggerStatus::spent || !actor ||
       (s.kind!=SharedTrick::mum && s.kind!=SharedTrick::microwave))return false;
    const auto spec=rt.sharedDescriptor(s.kind);
    const auto guy=rt.observe(neighbor), target=rt.observe(spec.variant);
    if(!guy || !guy->active || guy->identity.id!=actor ||
       !target || !target->active || !target->identity.id || target->identity.id==actor)return false;
    const auto motion=rt.motionFor(actor,s.kind,target->identity);
    if(!motion || motion->actor!=guy->identity || !matches(*motion,actor,target->identity))return false;
    s.actor=guy->identity;
    s.target=target->identity;
    s.status=TriggerStatus::pending;
    return true;
}
std::optional<OnceNear::Prepared> OnceNear::prepare(jt::EntityId actor,BehaviorRuntime& rt,ReactionScorer& scorer) const {
    const auto& s=*state_;
    if(s.status!=TriggerStatus::pending || s.actor.id!=actor) return {};
    const auto guy=rt.observe(neighbor);
    if(!guy || !guy->active || guy->identity!=s.actor)return {};
    auto permit=std::make_shared<Permit>();
    F firstFlow;
    const auto plan=[&](SharedTrick kind,const Record& variant,bool first)->Job {
        const auto spec=rt.sharedDescriptor(kind);
        if(!variant.active || !variant.identity.id || variant.identity.id==actor)return {};
        const auto now=rt.motionFor(actor,kind,variant.identity);
        if(!now || now->actor!=s.actor || !matches(*now,actor,variant.identity))return {};
        const auto direction=motionClass(*now);
        if(!direction)return {};
        const bool soap=isSoap(kind);
        const auto* opening=s.profile.action(neighbor,soap?(*direction==1?"slip1":"slip3"):
                                               (*direction==1?"doubletake1":"doubletake3"),neighbor);
        if(!opening || opening->logicDelay!=(soap?30:14))return {};
        std::optional<Record> normal;
        const TimedAction* clean=nullptr;
        if(!soap){
            normal=rt.observe(spec.normal);
            if(!normal || normal->active || !normal->identity.id || normal->identity.id==actor ||
               normal->identity.id==variant.identity.id)return {};
            clean=s.profile.action(spec.variant,"clean",neighbor);
            if(!clean || clean->logicDelay!=(kind==SharedTrick::toilet?47:23))return {};
        }
        auto flow=std::make_shared<Flow>(Flow{s.profile,kind,spec,rt,scorer,*now,
            normal?normal->identity:Identity{},[permit]{return permit->accepted;}});
        if(first)firstFlow=flow;
        return build(std::move(flow),*opening,clean);
    };
    const auto initiating=rt.observe(rt.sharedDescriptor(s.kind).variant);
    if(!initiating || !initiating->active || initiating->identity!=s.target)return {};
    if (isSoap(s.kind) || s.kind==SharedTrick::toilet) {
        const auto clogged=rt.observe(rt.sharedDescriptor(SharedTrick::toilet).variant);
        const auto nearbyRoom=[&](SharedTrick kind, const Record& target) -> std::string {
            const auto motion=rt.motionFor(actor,kind,target.identity);
            return motion && matches(*motion,actor,target.identity) ? motion->targetRoom : std::string{};
        };
        const auto toiletRoom=clogged && clogged->active ? nearbyRoom(SharedTrick::toilet,*clogged) : std::string{};
        for (const auto kind : {SharedTrick::toiletSoap,SharedTrick::kitchenSoap}) {
            if (toiletRoom.empty() || (isSoap(s.kind) && kind!=s.kind)) continue;
            const auto soap=rt.observe(rt.sharedDescriptor(kind).variant);
            if (!soap || !soap->active || nearbyRoom(kind,*soap)!=toiletRoom) continue;
            // 47e000 builds both children before either runs, always in
            // this order. A soap in another room is an independent watch.
            auto takeSoap=plan(kind,*soap,true);
            auto repairToilet=plan(SharedTrick::toilet,*clogged,false);
            if(!takeSoap || !repairToilet)return {};
            return Prepared(state_,std::move(permit),
                            sequence(std::move(firstFlow),{std::move(takeSoap),std::move(repairToilet)}));
        }
    }
    auto job=plan(s.kind,*initiating,false);
    if(!job)return {};
    return Prepared(state_,std::move(permit),std::move(job));
}
Job OnceNear::accept(Prepared&& handoff) {
    if(handoff.owner_!=state_ || state_->status!=TriggerStatus::pending || !handoff.permit_ ||
       handoff.permit_->accepted || !handoff.job_) return {};
    handoff.permit_->accepted=true;
    state_->status=TriggerStatus::spent;
    return std::move(handoff.job_);
}
void OnceNear::consumeUnhandled() noexcept {
    state_->status=TriggerStatus::spent;
}
} // namespace nfh84::mail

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

bool matches(const Motion& m,jt::EntityId actor,Identity variant,const SharedDescriptor& spec) noexcept {
    return m.actor.id==actor && m.variant==variant && !m.targetFlag4 &&
           m.actorRoom==spec.room && m.targetRoom==spec.room;
}
struct Flow {
    const Profile& profile;
    SharedTrick kind;
    const SharedDescriptor& spec;
    BehaviorRuntime& runtime;
    ReactionScorer& scorer;
    Motion pre;
    Identity ordinary;
    std::function<bool()> accepted;
    bool failed=false;
    jt::EntityId actor() const noexcept {return pre.actor.id;}

    std::optional<Motion> live(const jt::TimingHost& host) const {
        if(failed || !accepted() || host.name(actor())!=jt::Name{u"neighbor"}) return {};
        const auto guy=runtime.observe(neighbor), replace=runtime.observe(spec.variant), base=runtime.observe(spec.normal);
        const auto now=runtime.motionFor(actor(),kind,pre.variant);
        if(!guy || !guy->active || guy->identity!=pre.actor ||
           !replace || !replace->active || replace->identity!=pre.variant ||
           !base || base->active || base->identity!=ordinary ||
           !now || now->actor!=pre.actor || !matches(*now,actor(),pre.variant,spec) ||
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
            request=BehaviorMove{kind,flow->actor(),flow->pre.variant,flow->spec.variant,flow->spec.room,goal};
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
Job award(F flow) {
    return std::make_shared<Child>([flow,started=false](auto& queue,auto& host) mutable {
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
        if(quote->award.base!=0) {
            const auto* shout=flow->profile.action(neighbor,combo->active ? "shout2_extra" : "shout0_medium",neighbor);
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
            queue.push(sequence(flow,std::move(nested)));
        }
        started=true;
        return Step::running;
    });
}

Job build(F flow,const TimedAction& doubletake,const TimedAction& clean) {
    std::vector<Job> jobs;
    jobs.push_back(std::make_shared<Child>([flow](auto&,auto& host){
        if(!flow->live(host)) {flow->failed=true;return Step::complete;}
        flow->emit(Notice::preludeVisitor68);
        const auto legacy=flow->runtime.legacyPreludeFollowsActor(flow->actor());
        if(legacy && *legacy) flow->emit(Notice::actorMessageB0,neighbor);
        if(!legacy) flow->emit(Notice::unresolvedPreludeCondition);
        return Step::complete;
    }));
    jobs.push_back(movement(flow,MoveKind::objectX));
    jobs.push_back(actualUse(flow,doubletake,flow->pre.actor,false));
    jobs.push_back(award(flow));
    if(!equal(flow->pre.actorPoint,flow->pre.contact))
        jobs.push_back(movement(flow,MoveKind::fullContact));
    jobs.push_back(actualUse(flow,clean,flow->pre.variant,true));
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
    return kind==SharedTrick::mum ? mum : microwave;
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
    const auto& spec=descriptor(s.kind);
    const auto guy=rt.observe(neighbor), target=rt.observe(spec.variant);
    if(!guy || !guy->active || guy->identity.id!=actor ||
       !target || !target->active || !target->identity.id || target->identity.id==actor) return false;
    const auto now=rt.motionFor(actor,s.kind,target->identity);
    if(!now || now->actor!=guy->identity || !matches(*now,actor,target->identity,spec)) return false;
    const auto dx=static_cast<std::int64_t>(now->actorPoint.x)-now->contact.x;
    if(dx<=-15 || dx>=15) return false;
    s.actor=guy->identity;
    s.target=target->identity;
    s.status=TriggerStatus::pending;
    return true;
}
std::optional<OnceNear::Prepared> OnceNear::prepare(jt::EntityId actor,BehaviorRuntime& rt,ReactionScorer& scorer) const {
    const auto& s=*state_;
    if(s.status!=TriggerStatus::pending || s.actor.id!=actor) return {};
    const auto& spec=descriptor(s.kind);
    const auto guy=rt.observe(neighbor), target=rt.observe(spec.variant), normal=rt.observe(spec.normal);
    if(!guy || !guy->active || guy->identity!=s.actor || !target || !target->active || target->identity!=s.target ||
       !normal || normal->active || !normal->identity.id || normal->identity.id==actor ||
       normal->identity.id==target->identity.id) return {};
    const auto now=rt.motionFor(actor,s.kind,s.target);
    if(!now || now->actor!=s.actor || !matches(*now,actor,s.target,spec)) return {};
    const auto direction=motionClass(*now);
    if(!direction) return {};
    const auto* doubletake=s.profile.action(neighbor,*direction==1 ? "doubletake1" : "doubletake3",neighbor);
    const auto* clean=s.profile.action(spec.variant,"clean",neighbor);
    if(!doubletake || doubletake->logicDelay!=14 || !clean || clean->logicDelay!=23) return {};
    auto permit=std::make_shared<Permit>();
    auto flow=std::make_shared<Flow>(Flow{s.profile,s.kind,spec,rt,scorer,*now,normal->identity,[permit]{
        return permit->accepted;
    }});
    return Prepared(state_,std::move(permit),build(std::move(flow),*doubletake,*clean));
}
Job OnceNear::accept(Prepared&& handoff) {
    if(handoff.owner_!=state_ || state_->status!=TriggerStatus::pending || !handoff.permit_ ||
       handoff.permit_->accepted || !handoff.job_) return {};
    handoff.permit_->accepted=true;
    state_->status=TriggerStatus::spent;
    return std::move(handoff.job_);
}
void OnceNear::consumeUnhandled() noexcept {
    if(state_->status==TriggerStatus::pending) state_->status=TriggerStatus::spent;
}
} // namespace nfh84::mail

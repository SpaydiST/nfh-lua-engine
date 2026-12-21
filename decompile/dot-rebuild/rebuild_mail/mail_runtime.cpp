#include "mail_runtime.hpp"

#include <functional>
#include <utility>

namespace nfh84::mail {
namespace {
using sv=std::string_view;
using Job=jt::ActorJobQueue::Job;
using Step=jt::Step;
using Kind=NoticeKind;
constexpr sv neighbor="neighbor", candle="kit/candlebox", boom="kit/candlebox_boom";
constexpr sv mailbox="anc/mailbox", trapped="anc/mailbox_trap";
}

struct StockScript::Context {
    const Profile& profile;
    jt::EntityId actor;
    Runtime& runtime;
    ReactionScorer& scorer;
    episodes::Mail state{};
    Fault fault=Fault::none;
    std::optional<Identity> actorGeneration{}, carriedBoom{};

    void fail(Fault reason) noexcept {
        if(fault==Fault::none) fault=reason;
    }
    bool actorMatches(const jt::TimingHost& host) {
        const auto live=runtime.observe(neighbor);
        if(!actor || host.name(actor)!=jt::Name{u"neighbor"} || !live ||
           !live->active || live->identity.id!=actor ||
           (actorGeneration && live->identity!=*actorGeneration)) {
            fail(Fault::actorLost);
            return false;
        }
        actorGeneration=live->identity;
        return true;
    }
    bool same(sv name, Identity expected, std::optional<bool> active={}) const {
        const auto now=runtime.observe(name);
        return now && now->identity==expected && (!active || now->active==*active);
    }
    void notify(Kind kind,sv name={},std::optional<ReactionAward> award={},std::uint32_t numeric=0,bool combo=false) {
        runtime.emit({kind,actor,name,award,numeric,combo});
    }
};

namespace {
using Ctx=std::shared_ptr<StockScript::Context>;
using Guard=std::function<bool()>;
using End=std::function<bool()>;
using Factory=std::function<Job()>;
struct Bound {
    StockStep step;
    std::optional<Record> object{};
    std::optional<Record> incoming{};
    const TimedAction* action=nullptr;
};

std::optional<Variant> variant(Runtime& rt,sv normal,sv changed) {
    const auto a=rt.observe(normal), b=rt.observe(changed);
    if(!a || !b || !a->identity.id || !b->identity.id || a->identity.id==b->identity.id ||
       a->active==b->active) return {};
    return b->active ? Variant::replacement : Variant::normal;
}

class Lift final : public jt::ActorJob {
public:
    using Fn=std::function<Step(jt::ActorJobQueue&,jt::TimingHost&)>;
    explicit Lift(Fn f,std::uint8_t flags=0) : ActorJob({flags,2}), fn_(std::move(f)) {}
    Step run(jt::ActorJobQueue& q,jt::TimingHost& host) override {return fn_(q,host);}
private:
    Fn fn_;
};

Job sequence(Ctx c,std::vector<Job> jobs) {
    return std::make_shared<Lift>([c,jobs=std::move(jobs),i=std::size_t{}]
        (auto& queue,auto& host) mutable {
        if(c->fault!=Fault::none || !c->actorMatches(host) || i==jobs.size()) return Step::complete;
        queue.push(std::move(jobs[i++]));
        return Step::running;
    });
}

// Keep the real child on queue through its wait and resume. If its identity
// goes stale while waiting, suppress its next device/animation effects and
// let the parent retire without falsely scoring or restoring a newer record.
Job guarded(Ctx c,Guard alive,Factory make,End done,Fault missing,Fault unfinished,std::uint8_t flags=0) {
    return std::make_shared<Lift>([c,alive=std::move(alive),make=std::move(make),
                                  done=std::move(done),missing,unfinished,child=Job{}]
        (auto& queue,auto& host) mutable {
        if(c->fault!=Fault::none || !c->actorMatches(host)) return Step::complete;
        if(!alive()) {c->fail(Fault::staleReference); return Step::complete;}
        if(!child) child=make();
        if(!child) {c->fail(missing);return Step::complete;}
        const auto result=child->run(queue,host);
        if(result==Step::complete) {
            if(!alive()) c->fail(Fault::staleReference);
            else if(!done()) c->fail(unfinished);
        }
        return result;
    },flags);
}

std::shared_ptr<jt::UseTimingJob> newUse(Ctx c,const UseRequest& r) {
    auto action=c->runtime.makeUse(r);
    if(!action || action->resuming()) return {};
    return action;
}

Job realUse(Ctx c,Bound b) {
    const UseRequest req{c->actor,b.object->identity,*b.action};
    const bool isEnter=b.step.kind==StepKind::enter;
    return guarded(c,[c,req]{return c->same(req.action.target,req.target,true);},
        [c,req,isEnter]()->Job {
            if(isEnter) return c->runtime.makeEnter(req);
            return newUse(c,req);
        },
        [c,req,isEnter] {
            if(isEnter && !c->runtime.entered(req)) return false;
            c->notify(Kind::useCompleted,req.action.definition.name);
            return true;
        },Fault::unresolvedUse,isEnter ? Fault::failedContact : Fault::unresolvedUse);
}

Job reaction(Ctx c,Bound b) {
    const auto expected=b.object->identity;
    const bool isCake=b.step.target==boom;
    const auto current=[c,b,expected,isCake] {
        return c->same(b.step.target,expected,!isCake) &&
               (!isCake || c->carriedBoom==std::optional<Identity>(expected));
    };
    return std::make_shared<Lift>([c,b,expected,isCake,current,started=false]
        (auto& queue,auto& host) mutable {
        if(c->fault!=Fault::none || !c->actorMatches(host)) return Step::complete;
        if(started) {
            if(isCake) {
                if(current()) c->carriedBoom.reset();else c->fail(Fault::staleReference);
            }
            return Step::complete;
        }
        if(!current()) {c->fail(Fault::staleReference);return Step::complete;}
        // Raw selector 2 becomes stored class 1; flags 0 means no feedback
        // suppression. The class-1 noncombo table is shout2 at every band.
        if(b.step.selectorOrLayer!=2 || b.step.flags!=0 || (!isCake && b.step.target!=trapped)) {
            c->fail(Fault::missingReference);return Step::complete;
        }
        const auto combo=c->runtime.combo();
        if(!combo) return Step::running; // Never guess or consume the quote.
        const nfh::b84::rebuild::VerifiedReaction input{b.step.target,combo->active};
        const auto quote=c->scorer.quoteReaction(input);
        if(!quote || quote->angryTime < -1) {c->fail(Fault::missingReference);return Step::complete;}

        std::vector<Job> children;
        if (!isCake) {
            if(!b.action || b.step.action!="take_trap") {c->fail(Fault::missingReference);return Step::complete;}
            const UseRequest take{c->actor,expected,*b.action};
            auto actual=newUse(c,take);
            if(!actual) {c->fail(Fault::unresolvedUse);return Step::complete;}
            children.push_back(guarded(c,current,[actual]{return actual;},[c]{
                c->notify(Kind::useCompleted,"take_trap");return true;
            },Fault::unresolvedUse,Fault::unresolvedUse));
        }
        if(quote->award.base!=0) {
            const auto* shout=c->profile.action(neighbor,combo->active ? "shout2_extra" : "shout2",neighbor);
            if(!shout) {c->fail(Fault::missingReference);return Step::complete;}
            auto actual=newUse(c,UseRequest{c->actor,*c->actorGeneration,*shout});
            if(!actual) {c->fail(Fault::unresolvedUse);return Step::complete;}
            children.push_back(std::make_shared<Lift>([c,current](auto&,auto&){
                if(current()) c->notify(Kind::topic,"shout");else c->fail(Fault::staleReference);
                return Step::complete;
            }));
            children.push_back(guarded(c,current,[actual]{return actual;},[c,shout]{
                c->notify(Kind::useCompleted,shout->definition.name);return true;
            },Fault::unresolvedUse,Fault::unresolvedUse));
            children.push_back(std::make_shared<Lift>([c,current](auto&,auto&){
                if(current()) {c->scorer.markResultDirty();c->notify(Kind::resultDirty);}
                else c->fail(Fault::staleReference);
                return Step::complete;
            }));
        }
        const auto award=c->scorer.recordReaction(input);
        if(!award) {c->fail(Fault::missingReference);return Step::complete;}
        if(award->base!=0) {
            c->notify(Kind::award,b.step.target,*award);
            const auto duration=quote->angryTime==-1 ? combo->defaultDuration : static_cast<std::uint32_t>(quote->angryTime);
            c->notify(Kind::extendCombo,{}, {},duration,combo->active);
            c->notify(Kind::eventSfx,{}, {},combo->active ? 4u : (award->base>10 ? 3u : 2u));
            c->notify(Kind::musicCue,"music/jingle_joke.mp3");
        }
        if(!children.empty()) {
            if(award->base==0 && children.size()==1) queue.push(std::move(children.front()));
            else queue.push(sequence(c,std::move(children)));
        }
        // The carried token retires when this reaction resumes after its
        // nested callbacks, without adding a synthetic queue update.
        started=true;
        return Step::running;
    });
}

Job make(Ctx c,const Bound& b) {
    const auto& s=b.step;
    switch(s.kind) {
    case StepKind::approach: {
        const ContactRequest req{c->actor,s.target,b.object->identity,s.flags};
        return guarded(c,[c,req]{return c->same(req.retainedTarget,req.marker);},
            [c,req]{return c->runtime.makeApproach(req);},[c,req]{return c->runtime.atContact(req);},
            Fault::missingReference,Fault::failedContact,s.flags);
    }
    case StepKind::use:
    case StepKind::enter:
        return realUse(c,b);
    case StepKind::prelude:
        return std::make_shared<Lift>([c](auto&,auto& h) {
            if(!c->actorMatches(h)) return Step::complete;
            c->notify(Kind::preludeVisitor68);
            const auto follow=c->runtime.legacyPreludeFollowsActor(c->actor);
            if(follow && *follow) c->notify(Kind::actorMessageB0,neighbor);
            if(!follow) c->notify(Kind::unresolvedPreludeCondition);
            return Step::complete;
        });
    case StepKind::reaction:
        return reaction(c,b);
    case StepKind::restore: {
        const RestoreRequest req{c->actor,s.target,s.action,b.object->identity,b.incoming->identity,*s.selectorOrLayer};
        return std::make_shared<Lift>([c,req](auto&,auto& host){
            if(c->fault!=Fault::none || !c->actorMatches(host)) return Step::complete;
            if(!c->same(req.outgoing,req.replaced,true) || !c->same(req.incoming,req.ordinary,false)) {
                c->fail(Fault::staleReference);return Step::complete;
            }
            if(!c->runtime.restore(req)) {c->fail(Fault::failedRestore);return Step::complete;}
            const auto restored=c->runtime.observe(req.incoming);
            if(!c->same(req.outgoing,req.replaced,false) || !restored || !restored->active ||
               restored->identity.id!=req.ordinary.id ||
               restored->identity.incarnation==req.ordinary.incarnation) {
                c->fail(Fault::failedRestore);return Step::complete;
            }
            if(req.outgoing==boom) c->carriedBoom=req.replaced;
            c->notify(Kind::restored,req.incoming);
            return Step::complete;
        });
    }
    }
    return {};
}

std::optional<Bound> bind(Ctx c,const StockStep& step) {
    Bound b{step};
    if(step.kind==StepKind::prelude) return b;
    b.object=c->runtime.observe(step.target);
    if(!b.object || !b.object->identity.id || b.object->identity.id==c->actor) return {};
    if(step.kind==StepKind::approach) return b; // ordinary retained marker may be inactive
    if(step.kind==StepKind::reaction && step.target==boom) {
        if(b.object->active || c->carriedBoom!=std::optional<Identity>(b.object->identity)) return {};
    } else if(!b.object->active) return {};
    if(step.kind==StepKind::restore) {
        b.incoming=c->runtime.observe(step.action);
        if(!step.selectorOrLayer || *step.selectorOrLayer!=1 || !b.incoming || b.incoming->active ||
           !b.incoming->identity.id || b.incoming->identity.id==b.object->identity.id ||
           b.incoming->identity.id==c->actor) return {};
    } else if(!step.action.empty()) {
        b.action=c->profile.action(step.target,step.action,neighbor);
        if(!b.action || b.action->logicDelay!=step.logicDelay) return {};
    }
    return b;
}
} // namespace

StockScript::StockScript(const Profile& profile,jt::EntityId actor,Runtime& runtime,ReactionScorer& scorer)
    : jt::ActorJob({0,1}), context_(std::make_shared<Context>(Context{profile,actor,runtime,scorer})) {}
StockScript::~StockScript() = default;
episodes::Mail StockScript::state() const noexcept {return context_->state;}
Fault StockScript::fault() const noexcept {return context_->fault;}
void StockScript::resumeForSharedBehavior() noexcept {episodes::restoreForSharedBehavior(context_->state);}

jt::Step StockScript::run(jt::ActorJobQueue& queue,jt::TimingHost& host) {
    const auto c=context_;
    if(c->fault!=Fault::none || !c->actorMatches(host)) return Step::running;
    const auto next=plan(c->profile,c->state,{variant(c->runtime,candle,boom),variant(c->runtime,mailbox,trapped)});
    if(!next) return Step::running; // retry an unresolved observation
    std::vector<Job> children;
    for(const auto& step:next->children) {
        const auto bound=bind(c,step);
        if(!bound) {c->fail(Fault::missingReference);return Step::running;}
        auto job=make(c,*bound);
        if(!job) {c->fail(Fault::missingReference);return Step::running;}
        children.push_back(std::move(job));
    }
    if(!next->topic.empty()) c->notify(Kind::topic,next->topic);
    if(next->motionModeBeforeQueue && !c->runtime.setMotionMode(c->actor,*next->motionModeBeforeQueue)) {
        c->fail(Fault::missingReference);return Step::running;
    }
    if(next->writesContext80ToOne && !c->runtime.setContext80ToOne(c->actor)) {
        c->fail(Fault::missingReference);return Step::running;
    }
    if(!children.empty()) {
        if(next->children.front().kind==StepKind::approach) queue.push(std::move(children.front()));
        else queue.push(sequence(c,std::move(children)));
    }
    c->state=next->next;
    return Step::running;
}
} // namespace nfh84::mail

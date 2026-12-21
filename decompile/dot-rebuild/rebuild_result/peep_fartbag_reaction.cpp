#include "peep_fartbag_reaction.hpp"

#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace nfh::b84::rebuild::peep_neighbor {
namespace {
using Job = jobs::ActorJobQueue::Job;
using Step = jobs::Step;
using Kind = FartbagEventKind;

class Child final : public jobs::ActorJob {
public:
    using Run = std::function<Step(jobs::ActorJobQueue&, jobs::TimingHost&)>;
    explicit Child(Run run) : jobs::ActorJob({0,2}), run_(std::move(run)) {}
    Step run(jobs::ActorJobQueue& q,jobs::TimingHost& host) override { return run_(q,host); }
private:
    Run run_;
};

enum class Phase { prelude, use, awaitUse, reaction, awaitThen, switchBack, done, canceled };

bool same(const SofaMarker& a,const SofaMarker& b) {
    return a.object==b.object && a.incarnation==b.incarnation &&
           a.contact==b.contact && a.neighborOut==b.neighborOut;
}

bool activePair(const FartbagSofaPair& p) {
    const auto& room=p.ordinary.contact.room;
    return p.ordinary.object!=p.replacement.object && !(p.ordinary.flags & 0x20u) &&
           (p.replacement.flags & 0x20u) && !room.empty() &&
           p.ordinary.neighborOut.room==room && p.replacement.contact.room==room &&
           p.replacement.neighborOut.room==room;
}

struct Flow {
    jobs::EntityId actor;
    FartbagSofaPair identities;
    FartbagReactionRuntime& runtime;
    SofaUsage& sofa;
    ReactionScorer& scorer;
    Phase phase = Phase::prelude;

    GlueIdentity replacement() const { return {identities.replacement.object,identities.replacement.incarnation}; }

    bool ready(Phase expected,const jobs::TimingHost& host,bool needsSeat=false) {
        if (phase!=expected) return false;
        const auto live=runtime.sofaPair();
        if (host.name(actor)!=jobs::Name{u"neighbor"} || !live || !activePair(*live) ||
            !same(live->ordinary,identities.ordinary) || !same(live->replacement,identities.replacement) ||
            (needsSeat && !sofa.readyForFartbag(replacement()))) {
            phase=Phase::canceled;
            return false;
        }
        return true;
    }

    void signal(Kind kind,std::string_view name={},std::optional<ReactionAward> award={},
                std::uint32_t numeric=0,bool comboActive=false) {
        runtime.emit({kind,actor,replacement(),name,award,numeric,comboActive});
    }
};

std::string_view shout(std::int32_t base,bool comboActive) {
    if (comboActive) return "shout2_extra";
    if (base<6) return "shout0_light";
    if (base<11) return "shout0_medium";
    return "shout0"; // Selector 0, base 25 in Peep.
}

// An outer sequence or nested reaction advances only after the actual child
// retires. No external "finished" notification changes this state.
Job dispatch(std::vector<Job> children) {
    return std::make_shared<Child>([children=std::move(children),i=std::size_t{}]
                                    (auto& q,auto&) mutable {
        if (i==children.size()) return Step::complete;
        q.push(std::move(children[i++]));
        return Step::running;
    });
}
} // namespace

std::optional<FartbagJobBatch> buildFartbagReactionBatch(jobs::EntityId actor,FartbagReactionRuntime& runtime,
                                                        SofaUsage& sofa,ReactionScorer& scorer) {
    const auto pair=runtime.sofaPair();
    if (!pair || !activePair(*pair)) return {};
    auto flow=std::make_shared<Flow>(Flow{actor,*pair,runtime,sofa,scorer});
    if (!sofa.readyForFartbag(flow->replacement())) return {};
    auto surprise=runtime.makeUse({actor,flow->replacement().object,fartbagSofaName,"surprise"});
    if (!surprise) return {};
    return FartbagJobBatch{
        std::make_shared<Child>([flow](auto&,auto& host) {
            if (!flow->ready(Phase::prelude,host,true)) return Step::complete;
            flow->signal(Kind::preludeVisitor68);
            const auto follow=flow->runtime.legacyPreludeFollowsActor(flow->actor);
            if (follow && *follow) flow->signal(Kind::actorMessageB0,"neighbor");
            if (!follow) flow->signal(Kind::unresolvedPreludeCondition);
            flow->phase=Phase::use;
            return Step::complete;
        }),
        std::make_shared<Child>([flow,use=std::move(surprise)](auto& q,auto& host) mutable {
            if (flow->phase==Phase::use && flow->ready(Phase::use,host,true)) {
                flow->phase=Phase::awaitUse;
                q.push(std::make_shared<Child>([flow,actual=std::move(use)](auto& queue,auto& childHost) {
                    if (!flow->ready(Phase::awaitUse,childHost,true)) return Step::complete;
                    return actual->run(queue,childHost);
                }));
                return Step::running;
            }
            if (!flow->ready(Phase::awaitUse,host,true)) return Step::complete;
            flow->signal(Kind::useCompleted,"surprise");
            flow->phase=Phase::reaction;
            return Step::complete;
        }),
        std::make_shared<Child>([flow](auto& q,auto& host) {
            if (flow->phase==Phase::awaitThen) {
                if (flow->ready(Phase::awaitThen,host)) {
                    if (flow->sofa.usedObject() || flow->sofa.phase()!=SofaPhase::free) {
                        flow->phase=Phase::canceled;
                    } else flow->phase=Phase::switchBack;
                }
                return Step::complete;
            }
            if (!flow->ready(Phase::reaction,host,true)) return Step::complete;
            const auto combo=flow->runtime.combo();
            if (!combo) return Step::running;
            const bool comboActive=combo->remaining!=0;
            const VerifiedReaction input{fartbagSofaName,comboActive};
            const auto quote=flow->scorer.quoteReaction(input);
            if (!quote) return Step::running;
            const auto award=quote->award;
            auto actualLeave=flow->sofa.prepareFartbagLeave(flow->replacement());
            if (!actualLeave) return Step::running;
            Job shoutUse;
            if (award.base!=0) {
                shoutUse=flow->runtime.makeUse({flow->actor,flow->actor,"neighbor",shout(award.base,comboActive)});
                if (!shoutUse) return Step::running;
            }
            std::vector<Job> nested;
            nested.push_back(std::make_shared<Child>([flow,leave=std::move(actualLeave)](auto& queue,auto& childHost) {
                if (!flow->ready(Phase::awaitThen,childHost)) return Step::complete;
                const auto step=leave->run(queue,childHost);
                if (step==Step::complete) flow->signal(Kind::leaveCompleted,"leave");
                return step;
            }));
            if (award.base!=0) {
                nested.push_back(std::make_shared<Child>([flow](auto&,auto& childHost) {
                    if (flow->ready(Phase::awaitThen,childHost)) flow->signal(Kind::shoutTopic,"shout");
                    return Step::complete;
                }));
                nested.push_back(std::make_shared<Child>([flow,use=std::move(shoutUse)](auto& queue,auto& childHost) {
                    if (!flow->ready(Phase::awaitThen,childHost)) return Step::complete;
                    return use->run(queue,childHost);
                }));
                nested.push_back(std::make_shared<Child>([flow](auto&,auto& childHost) {
                    if (flow->ready(Phase::awaitThen,childHost)) {
                        flow->scorer.markResultDirty();
                        flow->signal(Kind::resultDirty);
                    }
                    return Step::complete;
                }));
            }
            auto queueChildren=award.base==0 ? std::move(nested.front()) : dispatch(std::move(nested));
            if (!flow->scorer.recordReaction(input)) return Step::running;
            if (award.base!=0) {
                flow->signal(Kind::award,fartbagSofaName,award);
                const auto duration=quote->angryTime==-1 ? combo->defaultDuration :
                    static_cast<std::uint32_t>(quote->angryTime);
                flow->signal(Kind::extendCombo,{}, {},duration,comboActive);
                flow->signal(Kind::eventSfx,{}, {},comboActive ? 4u : (award.base>10 ? 3u : 2u));
                flow->signal(Kind::musicCue,"music/jingle_joke.mp3");
            }
            flow->phase=Phase::awaitThen;
            // Native zero-reward branch queues only the carried LeaveJob.
            q.push(std::move(queueChildren));
            return Step::running;
        }),
        std::make_shared<Child>([flow](auto&,auto& host) {
            if (!flow->ready(Phase::switchBack,host)) return Step::complete;
            if (!flow->runtime.restoreOrdinarySofa(flow->identities)) return Step::running;
            flow->signal(Kind::restoredOrdinary,ordinarySofaName);
            flow->phase=Phase::done;
            return Step::complete;
        })
    };
}
} // namespace nfh::b84::rebuild::peep_neighbor

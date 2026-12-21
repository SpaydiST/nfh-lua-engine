#include "peep_glue_reaction.hpp"

#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace nfh::b84::rebuild::peep_neighbor {
namespace {
using Job = jobs::ActorJobQueue::Job;
using Step = jobs::Step;
using Kind = GlueEventKind;

class ChildDispatch final : public jobs::ActorJob {
public:
    explicit ChildDispatch(std::vector<Job> jobs)
        : jobs::ActorJob({0, 2}), jobs_(std::move(jobs)) {}
    Step run(jobs::ActorJobQueue& q, jobs::TimingHost&) override {
        if (next_ == jobs_.size()) return Step::complete;
        q.push(std::move(jobs_[next_++]));
        return Step::running;
    }
private:
    std::vector<Job> jobs_;
    std::size_t next_{};
};

class FunctionalJob final : public jobs::ActorJob {
public:
    using Run = std::function<Step(jobs::ActorJobQueue&, jobs::TimingHost&)>;
    explicit FunctionalJob(Run run) : jobs::ActorJob({0, 2}), run_(std::move(run)) {}
    Step run(jobs::ActorJobQueue& q, jobs::TimingHost& host) override { return run_(q,host); }
private:
    Run run_;
};

enum class Phase { prelude, use, awaitUse, reaction, awaitThen, retire, done, canceled };

struct GlueFlow {
    jobs::EntityId actor;
    GlueIdentity identity;
    GlueReactionRuntime& runtime;
    ReactionScorer& scorer;
    Phase phase = Phase::prelude;

    bool ready(Phase expected, const jobs::TimingHost& host) {
        if (phase != expected) return false;
        if (host.name(actor) != jobs::Name{u"neighbor"} || runtime.activeGlue() != std::optional<GlueIdentity>{identity}) {
            phase = Phase::canceled;
            return false;
        }
        return true;
    }

    void signal(Kind kind, std::string_view name = {}, std::optional<ReactionAward> award = {},
                std::uint32_t numeric = 0, bool comboPreviouslyActive = false) {
        runtime.emit({kind, actor, identity, name, award, numeric, comboPreviouslyActive});
    }
};

// Native 0x47ba80 normalizes the Peep argument 2 to selector 1. In all
// three award ranges the selector-1 entry aliases the same shout2 literal.
std::string_view shout(bool comboActive) noexcept { return comboActive ? "shout2_extra" : "shout2"; }
}

std::optional<GlueJobBatch> buildGlueReactionBatch(jobs::EntityId actor, GlueReactionRuntime& runtime,
                                                  ReactionScorer& scorer) {
    const auto identity = runtime.activeGlue();
    if (!identity) return {};
    auto use = runtime.makeUse({actor, identity->object, gluedBinoculars, "peep_glue"});
    if (!use) return {};
    auto flow = std::make_shared<GlueFlow>(GlueFlow{actor, *identity, runtime, scorer});
    return GlueJobBatch{
        std::make_shared<FunctionalJob>([flow](auto&, auto& host) {
            if (!flow->ready(Phase::prelude,host)) return Step::complete;
            flow->signal(Kind::preludeVisitor68); // message type 0x4e5798
            const auto follow = flow->runtime.legacyPreludeFollowsActor(flow->actor);
            if (follow && *follow) flow->signal(Kind::actorMessageB0, "neighbor");
            if (!follow) flow->signal(Kind::unresolvedPreludeCondition);
            flow->phase = Phase::use;
            return Step::complete;
        }),
        std::make_shared<FunctionalJob>([flow, use = std::move(use)](auto& q, auto& host) mutable {
            if (flow->phase == Phase::use && flow->ready(Phase::use,host)) {
                flow->phase = Phase::awaitUse;
                q.push(std::make_shared<FunctionalJob>([flow, child = std::move(use)](auto& jobs, auto& childHost) {
                    if (!flow->ready(Phase::awaitUse,childHost)) return Step::complete;
                    return child->run(jobs,childHost);
                }));
                // Parent code resumes only when the actual child retires.
                return Step::running;
            }
            if (!flow->ready(Phase::awaitUse,host)) return Step::complete;
            flow->signal(Kind::useCompleted, "peep_glue");
            flow->phase = Phase::reaction;
            return Step::complete;
        }),
        std::make_shared<FunctionalJob>([flow](auto& q, auto& host) {
            if (flow->phase == Phase::awaitThen) {
                if (flow->ready(Phase::awaitThen,host)) flow->phase = Phase::retire;
                return Step::complete;
            }
            if (!flow->ready(Phase::reaction,host)) return Step::complete;

            const auto combo = flow->runtime.combo();
            if (!combo) return Step::running;
            const auto comboActive = combo->remaining != 0;
            const VerifiedReaction input{gluedBinoculars, comboActive};
            const auto quote = flow->scorer.quoteReaction(input);
            if (!quote) return Step::running; // authored table missing; never award or retire blindly
            const auto award = quote->award;
            if (award.base == 0) {
                (void)flow->scorer.recordReaction(input); // use index still advances in native job
                flow->phase = Phase::awaitThen;
                return Step::running;
            }

            // Prepare the actual named UseJob and the internal dirty callback
            // before consuming the reward. A missing child leaves no side effects.
            auto shoutUse = flow->runtime.makeUse({flow->actor, flow->actor, "neighbor", shout(comboActive)});
            if (!shoutUse) return Step::running;
            std::vector<Job> nested;
            nested.push_back(std::make_shared<FunctionalJob>([flow](auto&, auto&) {
                flow->signal(Kind::shoutTopic, "shout");
                return Step::complete;
            }));
            nested.push_back(std::make_shared<FunctionalJob>([flow, child = std::move(shoutUse)](auto& jobs, auto& childHost) {
                if (!flow->ready(Phase::awaitThen,childHost)) return Step::complete;
                return child->run(jobs,childHost);
            }));
            nested.push_back(std::make_shared<FunctionalJob>([flow](auto&, auto& host) {
                if (!flow->ready(Phase::awaitThen,host)) return Step::complete;
                flow->scorer.markResultDirty();
                flow->signal(Kind::resultDirty);
                return Step::complete;
            }));
            auto sequence = std::make_shared<ChildDispatch>(std::move(nested));

            (void)flow->scorer.recordReaction(input);
            flow->signal(Kind::award, gluedBinoculars, award);
            const auto duration = quote->angryTime == -1 ? combo->defaultDuration
                                                       : static_cast<std::uint32_t>(quote->angryTime);
            flow->signal(Kind::extendCombo, {}, {}, duration, comboActive);
            flow->signal(Kind::eventSfx, {}, {}, comboActive ? 4u : (award.base > 10 ? 3u : 2u));
            flow->signal(Kind::musicCue, "music/jingle_joke.mp3");
            flow->phase = Phase::awaitThen;
            q.push(std::move(sequence));
            return Step::running;
        }),
        std::make_shared<FunctionalJob>([flow](auto&, auto& host) {
            if (!flow->ready(Phase::retire,host)) return Step::complete;
            if (!flow->runtime.deactivateGlue(flow->identity)) return Step::running;
            flow->signal(Kind::retired, gluedBinoculars);
            flow->phase = Phase::done;
            return Step::complete;
        }),
    };
}
} // namespace nfh::b84::rebuild::peep_neighbor

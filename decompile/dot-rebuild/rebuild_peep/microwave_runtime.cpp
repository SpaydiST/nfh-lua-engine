#include "microwave_runtime.hpp"

#include <utility>

namespace nfh84::peep::microwave {
namespace {
using Job = jobs::ActorJobQueue::Job;
using Status = jobs::Step;
using nfh::b84::rebuild::VerifiedReaction;
using K = NoticeKind;

int classify(std::u16string_view a, unsigned m) noexcept {
    // Order matches 0x47c830/88e/8e7/940, including repeated aliases.
    constexpr std::array<std::array<std::u16string_view, 7>, 4> names{{
        {u"mg0", u"sn0", u"mr0", u"mrwc0", u"mgbowling1", u"skate1", u"piewalk0"},
        {u"mg1", u"sn1", u"mr1", u"mrwc1", u"mgbowling1", u"skate1", u"piewalk1"},
        {u"mg2", u"sn2", u"mr2", u"mrwc2", u"mgbowling1", u"skate1", u"piewalk2"},
        {u"mg3", u"sn3", u"mr3", u"mrwc3", u"mgbowling1", u"skate1", u"piewalk3"},
    }};
    constexpr std::array<std::u16string_view, 4> idle{u"ms0", u"ms1", u"ms2", u"ms3"};
    for (unsigned i = 0; i < idle.size(); ++i)
        if (a == names[i][m] || a == idle[i]) return static_cast<int>(i);
    return 1;
}

bool valid(const jobs::TimingHost& h, jobs::EntityId actorId, Runtime& rt, Identity dirty) {
    return h.name(actorId) == jobs::Name{u"neighbor"} && rt.activeDirty() == std::optional{dirty};
}

std::string_view shout(bool combo, int base) noexcept {
    if (combo) return "shout2_extra";
    if (base < 6) return "shout0_light";
    if (base < 11) return "shout0_medium";
    return "shout0";
}

class NestedChild final : public jobs::ActorJob {
public:
    using Run = std::function<Status(jobs::ActorJobQueue&, jobs::TimingHost&)>;
    explicit NestedChild(Run run) : ActorJob({0, 2}), run_(std::move(run)) {}
    Status run(jobs::ActorJobQueue& q, jobs::TimingHost& h) override { return run_(q,h); }
private:
    Run run_;
};
class ShoutAndDirty final : public jobs::ActorJob {
public:
    ShoutAndDirty(jobs::EntityId actorId, Identity dirty, Runtime& rt, ReactionScorer& scorer,
                  std::shared_ptr<jobs::UseTimingJob> action)
        : ActorJob({0, 2}), actor_(actorId), dirty_(dirty), rt_(rt) {
        children_[0] = std::make_shared<NestedChild>([&rt, actorId, dirty](auto&, auto& h) {
            if (valid(h,actorId,rt,dirty)) rt.emit({K::shoutTopic,actorId,dirty,"shout",{}});
            return Status::complete;
        });
        children_[1] = std::make_shared<NestedChild>(
            [&rt, actorId, dirty, action = std::move(action)](auto& q, auto& h) {
                return valid(h,actorId,rt,dirty) ? action->run(q,h) : Status::complete;
            });
        children_[2] = std::make_shared<NestedChild>([&rt, &scorer, actorId, dirty](auto&, auto& h) {
            if (valid(h,actorId,rt,dirty)) {
                scorer.markResultDirty();
                rt.emit({K::resultDirty,actorId,dirty,{},{}});
            }
            return Status::complete;
        });
    }
    Status run(jobs::ActorJobQueue& q, jobs::TimingHost& h) override {
        if (phase_ == children_.size() || !valid(h,actor_,rt_,dirty_)) return Status::complete;
        q.push(std::move(children_[phase_++]));
        return Status::running;
    }
private:
    jobs::EntityId actor_;
    Identity dirty_;
    Runtime& rt_;
    std::array<Job, 3> children_;
    std::size_t phase_{};
};

class LiveReaction final : public jobs::ActorJob {
public:
    LiveReaction(jobs::EntityId actorId, Identity dirty, Runtime& rt, ReactionScorer& scorer)
        : ActorJob({0, 2}), actor_(actorId), dirty_(dirty), rt_(rt), scorer_(scorer) {}
    Status run(jobs::ActorJobQueue& q, jobs::TimingHost& h) override {
        if (started_ || !valid(h,actor_,rt_,dirty_)) return Status::complete;
        const auto combo = rt_.combo();
        if (!combo) return Status::running; // Never guess a first/noncombo state.
        const bool inCombo = combo->remaining != 0;
        const VerifiedReaction request{dirtyObject, inCombo};
        const auto quote = scorer_.quoteReaction(request);
        if (!quote || quote->angryTime < -1) return Status::running;
        const auto award = quote->award;
        if (award.base == 0) {
            (void)scorer_.recordReaction(request); // Native still increments the reward index.
            started_ = true;
            return Status::running;
        }
        auto action = rt_.makeUse({actor_,actor_,actor,shout(inCombo,award.base)});
        if (!action || action->resuming()) return Status::running;
        auto nested = std::make_shared<ShoutAndDirty>(actor_,dirty_,rt_,scorer_,std::move(action));
        if (!scorer_.recordReaction(request)) return Status::running;
        rt_.emit({K::award,actor_,dirty_,dirtyObject,award});
        const auto duration = quote->angryTime == -1 ? combo->defaultDuration
                              : static_cast<std::uint32_t>(quote->angryTime);
        rt_.emit({K::extendCombo,actor_,dirty_,{},{},duration,inCombo});
        rt_.emit({K::eventSfx,actor_,dirty_,{},{},inCombo ? 4u : (award.base > 10 ? 3u : 2u)});
        rt_.emit({K::musicCue,actor_,dirty_,"music/jingle_joke.mp3",{}});
        started_ = true;
        q.push(std::move(nested)); // Native reaction sequence is non-immediate.
        return Status::running;
    }
private:
    jobs::EntityId actor_;
    Identity dirty_;
    Runtime& rt_;
    ReactionScorer& scorer_;
    bool started_{};
};

class Prelude final : public jobs::ActorJob {
public:
    Prelude(jobs::EntityId actorId, Identity dirty, Runtime& rt)
        : ActorJob({0, 2}), actor_(actorId), dirty_(dirty), rt_(rt) {}
    Status run(jobs::ActorJobQueue&, jobs::TimingHost&) override {
        rt_.emit({K::preludeVisitor68,actor_,dirty_,{},{}});
        const auto actorMessage = rt_.legacyPreludeFollowsActor(actor_);
        if (actorMessage && *actorMessage) rt_.emit({K::actorMessageB0,actor_,dirty_,actor,{}});
        if (!actorMessage) rt_.emit({K::unresolvedPreludeCondition,actor_,dirty_,{},{}});
        return Status::complete;
    }
private:
    jobs::EntityId actor_;
    Identity dirty_;
    Runtime& rt_;
};
} // namespace

std::optional<int> motionClass(std::u16string_view animation, std::optional<unsigned> moveMode) noexcept {
    if (animation.empty()) return std::nullopt;
    if (moveMode) return *moveMode < 7 ? std::optional{classify(animation,*moveMode)} : std::nullopt;
    const int first = classify(animation,0);
    for (unsigned i = 1; i < 7; ++i)
        if (classify(animation,i) != first) return std::nullopt;
    return first;
}

Job buildLiveReaction(const Plan& plan, jobs::EntityId stockNeighbor, Runtime& rt, ReactionScorer& scorer) {
    const auto dirty = rt.activeDirty();
    if (!dirty || !dirty->object || !stockNeighbor || dirty->object == stockNeighbor) return {};
    const auto initialMotion = rt.motion(stockNeighbor,*dirty);
    if (!initialMotion) return {};
    const auto xOnly = movementDestination(Kind::moveToObjectX,*initialMotion);
    const auto contact = movementDestination(Kind::approach,*initialMotion);
    if (!xOnly || !contact || (plan.count != 6 && plan.count != 7)) return {};
    const auto initiallyAligned = initialMotion->actorPoint->x == contact->x &&
                                  initialMotion->actorPoint->y == contact->y;
    if ((plan.count == 6) != initiallyAligned) return {};

    QueueBindings b;
    b.matchesLiveTarget = [&rt, dirty] { return rt.activeDirty() == dirty; };
    b.matchesActor = [stockNeighbor](const jobs::TimingHost& h) {
        return h.name(stockNeighbor) == jobs::Name{u"neighbor"};
    };
    b.makeMovement = [&rt, dirty, stockNeighbor, xOnly, contact](const Child& c) {
        return rt.makeMovement({stockNeighbor,*dirty,c.kind,c.kind == Kind::moveToObjectX ? *xOnly : *contact});
    };
    b.makeUse = [&rt, dirty, stockNeighbor](const Child& c) {
        const auto target = c.target == actor ? stockNeighbor : dirty->object;
        auto use = rt.makeUse({stockNeighbor,target,c.target,c.action});
        return use && !use->resuming() ? std::move(use) : std::shared_ptr<jobs::UseTimingJob>{};
    };
    b.makePrelude = [&rt, dirty, stockNeighbor] {
        return std::make_shared<Prelude>(stockNeighbor,*dirty,rt);
    };
    b.makeReaction = [&rt, &scorer, dirty, stockNeighbor](std::string_view name, int selector, int mode) -> Job {
        if (name != dirtyObject || selector != 0 || mode != 0) return {};
        return std::make_shared<LiveReaction>(stockNeighbor,*dirty,rt,scorer);
    };
    b.restore = [&rt, dirty, stockNeighbor](std::string_view, std::string_view normal) {
        if (!rt.restoreMicrowave(*dirty)) return false;
        rt.emit({K::restored,stockNeighbor,*dirty,normal,{}});
        return true;
    };
    return buildReactionSequence(plan,b);
}
} // namespace nfh84::peep::microwave

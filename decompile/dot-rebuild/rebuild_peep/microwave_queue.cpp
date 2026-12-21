#include "microwave_queue.hpp"

#include <utility>

namespace nfh84::peep::microwave {
namespace {
using Job = jobs::ActorJobQueue::Job;
class GuardedChild final : public jobs::ActorJob {
public:
    GuardedChild(Job child, std::function<bool()> target,
                 std::function<bool(const jobs::TimingHost&)> actor)
        : ActorJob(child->traits()), child_(std::move(child)), target_(std::move(target)),
          actor_(std::move(actor)) {}
    jobs::Step run(jobs::ActorJobQueue& q, jobs::TimingHost& host) override {
        if (!target_() || (actor_ && !actor_(host))) return jobs::Step::complete;
        return child_->run(q, host);
    }
private:
    Job child_;
    std::function<bool()> target_;
    std::function<bool(const jobs::TimingHost&)> actor_;
};
class RestoreChild final : public jobs::ActorJob {
public:
    explicit RestoreChild(std::function<bool(std::string_view, std::string_view)> restore)
        : ActorJob({0, 2}), restore_(std::move(restore)) {}
    jobs::Step run(jobs::ActorJobQueue&, jobs::TimingHost&) override {
        // A failed host swap is required to be atomic and can retry.
        return restore_(dirtyObject, cleanObject) ? jobs::Step::complete : jobs::Step::running;
    }
private:
    std::function<bool(std::string_view, std::string_view)> restore_;
};

class Sequence final : public jobs::ActorJob {
public:
    Sequence(std::array<Job, 7> steps, std::size_t count, std::function<bool()> stillLive)
        : ActorJob({0, 2}), steps_(std::move(steps)), count_(count), stillLive_(std::move(stillLive)) {}
    jobs::Step run(jobs::ActorJobQueue& queue, jobs::TimingHost&) override {
        if (next_ == count_ || !stillLive_()) return jobs::Step::complete;
        // 0x476530 queues each child non-immediate; it runs in a later update
        // and must retire before the outer sequence sees the next child.
        queue.push(std::move(steps_[next_++]));
        return jobs::Step::running;
    }
private:
    std::array<Job, 7> steps_;
    std::size_t count_{}, next_{};
    std::function<bool()> stillLive_;
};

bool valid(const Plan& p) noexcept {
    if (p.count != 6 && p.count != 7) return false;
    const auto& c = p.children;
    if (c[0].kind != Kind::prelude || c[0].target != actor || c[0].action != "0x47b350" ||
        c[1].kind != Kind::moveToObjectX || c[1].target != dirtyObject ||
        c[2].kind != Kind::use || c[2].target != actor ||
        (c[2].action != "doubletake1" && c[2].action != "doubletake3") ||
        c[3].kind != Kind::trickReaction || c[3].target != dirtyObject)
        return false;
    if (p.count == 7 && (c[4].kind != Kind::approach || c[4].target != dirtyObject)) return false;
    const auto& clean = c[p.count - 2];
    const auto& restore = c[p.count - 1];
    return clean.kind == Kind::use && clean.target == dirtyObject && clean.action == "clean" &&
        clean.delay == cleanDuration && restore.kind == Kind::restoreObject &&
        restore.target == dirtyObject && restore.action == cleanObject;
}
} // namespace

std::optional<Point> movementDestination(Kind kind, const MotionFacts& live) noexcept {
    if ((kind != Kind::moveToObjectX && kind != Kind::approach) || live.target != dirtyObject ||
        !live.targetActive || live.actorRoom.empty() || live.actorRoom != live.targetRoom ||
        !live.actorPoint || !live.liveContact)
        return {};
    // 0x47a62c retains actor Y for X-only movement; the later repair approach
    // uses the pair. Route validation, doors and current pose belong to host.
    return Point{live.liveContact->x, kind == Kind::moveToObjectX ? live.actorPoint->y : live.liveContact->y};
}

Job buildReactionSequence(const Plan& plan, const QueueBindings& bindings) {
    if (!valid(plan) || !bindings.matchesLiveTarget || !bindings.makeMovement || !bindings.makeUse ||
        !bindings.makePrelude || !bindings.makeReaction || !bindings.restore ||
        !bindings.matchesLiveTarget())
        return {};
    std::array<Job, 7> children;
    for (std::size_t i = 0; i < plan.count; ++i) {
        const auto& step = plan.children[i];
        switch (step.kind) {
        case Kind::prelude: children[i] = bindings.makePrelude(); break;
        case Kind::moveToObjectX:
        case Kind::approach: children[i] = bindings.makeMovement(step); break;
        case Kind::use: children[i] = bindings.makeUse(step); break;
        case Kind::trickReaction:
            children[i] = bindings.makeReaction(step.target, Plan::shoutSelector, Plan::reactionMode);
            break;
        case Kind::restoreObject: children[i] = std::make_shared<RestoreChild>(bindings.restore); break;
        }
        if (!children[i]) return {};
        children[i] = std::make_shared<GuardedChild>(std::move(children[i]), bindings.matchesLiveTarget,
                                                    bindings.matchesActor);
    }
    return std::make_shared<Sequence>(std::move(children), plan.count, bindings.matchesLiveTarget);
}
} // namespace nfh84::peep::microwave

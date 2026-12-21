#include "peep_stock_neighbor.hpp"

#include <utility>

namespace nfh::b84::rebuild::peep_neighbor {
namespace {
constexpr std::string_view sofa = "lir/sofa", fartbag = "lir/sofa_fartbag";
constexpr std::string_view bins = "kit/binoculars", glued = "kit/binoculars_glue";
constexpr std::string_view window = "kit/window";
using K = JobKind;

class ProjectedSequence final : public jobs::ActorJob {
public:
    ProjectedSequence(std::array<jobs::ActorJobQueue::Job,4> children, std::size_t count)
        : jobs::ActorJob({0, 2}), children_(std::move(children)), count_(count) {}
    jobs::Step run(jobs::ActorJobQueue& queue, jobs::TimingHost&) override {
        // 0x476530 dispatches only the first unrun child, without executing
        // it in this call. Resume the sequence only after that child is done.
        if (next_ == count_) return jobs::Step::complete;
        queue.push(std::move(children_[next_++]));
        return jobs::Step::running;
    }
private:
    std::array<jobs::ActorJobQueue::Job,4> children_;
    std::size_t count_{};
    std::size_t next_{};
};

template<class... Requests>
Plan ready(nfh84::episodes::Peep state, std::string_view cue, Requests... requests) noexcept {
    return {Status::dispatched, state, cue, {requests...}, sizeof...(requests)};
}
}

Plan project(nfh84::episodes::Peep current, const nfh84::episodes::PeepFacts& facts,
             std::optional<bool> normalSofaActive) noexcept {
    auto next = current;
    auto observed = facts;
    if (current.state == 2 && normalSofaActive) {
        if (*normalSofaActive) observed.fartbagSofa = false;
        else if (facts.fartbagSofa != std::optional{true})
            return {Status::blockedByObservation,current,{},{},0};
    }
    const auto selection = nfh84::episodes::runOnce(next, observed);
    if (selection.status == nfh84::episodes::Status::missingObservation)
        return {Status::blockedByObservation, current, {}, {}, 0};
    const auto branch = selection.branch;
    if (branch == "sofa_entry") {
        return ready(next, "sofa", Request{K::enterAfterApproach, sofa, fartbag});
    }
    if (branch == "fartbag") {
        // Reaction's named leave is nested, not a fifth sibling.
        return ready(next, {}, Request{K::reactionPrelude47b350, fartbag, {}},
            Request{K::use, fartbag, "surprise"}, Request{K::trickReaction, fartbag, "leave"},
            Request{K::restoreOrdinarySofa, fartbag, sofa});
    }
    if (branch == "sofa_sit") {
        return ready(next, {}, Request{K::use, sofa, selection.selectedActions[0]});
    }
    if (branch == "approach_binoculars_route") {
        if (!facts.normalBinoculars || (!*facts.normalBinoculars && !facts.gluedBinoculars))
            return {Status::blockedByObservation, current, {}, {}, 0};
        // 0x470cb3 retains the original bins ID even when only glued is
        // active. 0x438c80 keeps its inactive room and position in the table.
        const bool orVariant = *facts.normalBinoculars || facts.gluedBinoculars.value_or(false);
        return ready(next, "binoculars", Request{K::approach, orVariant ? bins : window, {}});
    }
    if (branch == "glued_binoculars") {
        // Append order in 0x470860: callback, UseJob, ReactionJob, deferred remove.
        return ready(next, {}, Request{K::reactionPrelude47b350, {}, {}},
              Request{K::use, glued, "peep_glue"}, Request{K::trickReaction, glued, {}},
              Request{K::removeAfterReaction, glued, {}});
    }
    if (branch == "normal_binoculars") {
        return ready(next, {}, Request{K::use, bins, "peep"});
    }
    if (branch == "window") {
        return ready(next, {}, Request{K::use, window, "peep_no_binoculars"});
    }
    if (branch == "return_toward_sofa") {
        return ready(next, "sofa", Request{K::walkToRoom, "lir", {}});
    }
    if (branch == "antenna_normal") return ready(next, {});
    return {Status::unsupportedBranch, current, {}, {}, 0};
}

StockPeepJob::StockPeepJob(jobs::EntityId actor, Observe observe, Resolve resolve, PublishTopic topic,
                           ResolveGlue resolveGlue, ResolveFartbag resolveFartbag,
                           ObserveNormalSofa observeNormalSofa, ResolveAntenna resolveAntenna)
    : jobs::ActorJob({0, 1}), actor_(actor), observe_(std::move(observe)), resolve_(std::move(resolve)),
      topic_(std::move(topic)), resolveGlue_(std::move(resolveGlue)),
      resolveFartbag_(std::move(resolveFartbag)), observeNormalSofa_(std::move(observeNormalSofa)),
      resolveAntenna_(std::move(resolveAntenna)) {}

jobs::Step StockPeepJob::run(jobs::ActorJobQueue& queue, jobs::TimingHost& host) {
    if (host.name(actor_) != jobs::Name{u"neighbor"}) {
        status_ = Status::wrongActor;
        return jobs::Step::running;
    }
    if (!observe_ || !resolve_) {
        status_ = Status::unresolvedChild;
        return jobs::Step::running;
    }
    if(resolveAntenna_ && state_.state>=6 && state_.state<=8){
        auto branch=resolveAntenna_(state_.state);
        if(!branch || (!branch->child && !(state_.state==6 && branch->next==1))){
            status_=Status::unresolvedChild;
            return jobs::Step::running;
        }
        if(!branch->topic.empty() && topic_)topic_(branch->topic);
        if(branch->child)queue.push(std::move(branch->child));
        state_.state=branch->next;
        state_.resume=branch->resume;
        status_=Status::dispatched;
        return jobs::Step::running;
    }
    const auto normal = observeNormalSofa_ ? observeNormalSofa_() : std::nullopt;
    if (state_.state == 2 && observeNormalSofa_ && !normal) {
        status_ = Status::blockedByObservation;
        return jobs::Step::running;
    }
    const auto plan = project(state_, observe_(), normal);
    status_ = plan.status;
    if (plan.status != Status::dispatched) return jobs::Step::running;

    ChildBatch children{};
    if (plan.count == 4 && plan.children[3].kind == JobKind::restoreOrdinarySofa) {
        // Never allow a per-request shortcut for the verified state-2 lifecycle.
        if (resolveFartbag_) {
            auto concrete = resolveFartbag_();
            if (concrete) children = std::move(*concrete);
        }
    } else if (resolveGlue_ && plan.count == 4 && plan.children[0].kind == JobKind::reactionPrelude47b350) {
        auto concrete = resolveGlue_();
        if (concrete) children = std::move(*concrete);
    } else {
        for (std::size_t i = 0; i < plan.count; ++i) children[i] = resolve_(plan.children[i]);
    }
    for (std::size_t i = 0; i < plan.count; ++i) {
        if (children[i]) continue;
        status_ = Status::unresolvedChild;
        return jobs::Step::running;
    }
    if (!plan.cameraTopic.empty() && topic_) topic_(plan.cameraTopic);
    if (plan.count > 1) queue.push(std::make_shared<ProjectedSequence>(std::move(children), plan.count));
    else if (plan.count == 1) queue.push(std::move(children[0]));
    state_ = plan.next;
    return jobs::Step::running; // original AL = 0, do not pop the script
}
} // namespace nfh::b84::rebuild::peep_neighbor

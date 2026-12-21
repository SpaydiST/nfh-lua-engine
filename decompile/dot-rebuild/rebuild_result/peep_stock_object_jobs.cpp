#include "peep_stock_object_jobs.hpp"

#include <functional>
#include <utility>

namespace nfh::b84::rebuild::peep_neighbor {
namespace {
constexpr auto sofa = ordinarySofaName;
constexpr auto fartbag = fartbagSofaName;
using Job = jobs::ActorJobQueue::Job;
using Step = jobs::Step;
using Phase = SofaPhase;
using Block = SofaBlock;

class FunJob final : public jobs::ActorJob {
public:
    using Run = std::function<Step(jobs::ActorJobQueue&, jobs::TimingHost&)>;
    explicit FunJob(Run run,std::uint8_t flags=0) : jobs::ActorJob({flags, 2}), run_(std::move(run)) {}
    Step run(jobs::ActorJobQueue& q, jobs::TimingHost& host) override { return run_(q,host); }
private:
    Run run_;
};

bool same(const SofaMarker& a, const SofaMarker& b) {
    return a.object == b.object && a.incarnation == b.incarnation &&
           a.contact == b.contact && a.neighborOut == b.neighborOut;
}

bool valid(const SofaMarker& marker) {
    return !marker.contact.room.empty() && marker.neighborOut.room == marker.contact.room;
}
}

struct SofaUsage::State {
    jobs::EntityId actor;
    StockSofaRuntime& runtime;
    Phase phase = Phase::free;
    Block blocked = Block::none;
    std::optional<SofaMarker> used;
    std::string_view usedName;
    std::uint64_t finishedLeaves = 0;

    std::optional<SofaMarker> currentMarker(std::string_view name) const {
        return name == sofa ? runtime.ordinarySofa() : name == fartbag ? runtime.fartbagSofa() : std::nullopt;
    }

    bool fartbagReady(GlueIdentity replacement) const {
        if (phase != Phase::seated || !used) return false;
        const auto seated = currentMarker(usedName);
        const auto changed = runtime.fartbagSofa();
        const auto pos = runtime.observeActor(actor);
        return seated && same(*used,*seated) && changed && valid(*changed) &&
               (changed->flags & 0x20u) && changed->object == replacement.object &&
               changed->incarnation == replacement.incarnation && pos &&
               pos->room == seated->contact.room && pos->room == changed->contact.room;
    }

    bool correctActor(const jobs::TimingHost& host) {
        if (host.name(actor) == jobs::Name{u"neighbor"}) return true;
        blocked = Block::wrongActor;
        return false;
    }

    bool checkUsed(const jobs::TimingHost& host, bool requireActive) {
        if (!correctActor(host)) return false;
        const auto marker = currentMarker(usedName);
        if (!used || !marker || !same(*used,*marker) || (requireActive && !(marker->flags & 0x20u))) {
            blocked = Block::missingObject;
            return false;
        }
        const auto pos = runtime.observeActor(actor);
        if (!pos || pos->room != marker->contact.room) {
            blocked = Block::moved;
            return false;
        }
        return true;
    }
};

SofaUsage::SofaUsage(jobs::EntityId actor, StockSofaRuntime& runtime)
    : state_(std::make_shared<State>(State{actor,runtime,Phase::free,Block::none,{},{},0})) {}

SofaPhase SofaUsage::phase() const noexcept { return state_->phase; }
SofaBlock SofaUsage::blocker() const noexcept { return state_->blocked; }
std::optional<jobs::EntityId> SofaUsage::usedObject() const noexcept {
    return state_->used ? std::optional{state_->used->object} : std::nullopt;
}
std::string_view SofaUsage::usedObjectName() const noexcept { return state_->used ? state_->usedName : std::string_view{}; }

Job SofaUsage::enterAfterApproach() {
    auto state = state_;
    const auto normal = state->runtime.ordinarySofa();
    if (!normal || !valid(*normal)) return {};
    auto approach = state->runtime.makeApproach(state->actor,*normal);
    if (!approach) return {};
    return std::make_shared<FunJob>([state, normal=*normal, approach=std::move(approach),
                                     step=0u](auto& q, auto& host) mutable {
        if (!state->correctActor(host)) return Step::running;
        const auto live = state->runtime.ordinarySofa();
        if (!live || !same(*live,normal)) {
            state->blocked = Block::missingObject;
            return Step::running;
        }
        if (step == 0) {
            if (state->phase != Phase::free || state->used) {
                state->blocked = Block::wrongPhase;
                return Step::running;
            }
            state->blocked = Block::none;
            state->phase = Phase::approaching;
            ++step;
            q.push(std::move(approach)); // retained NORMAL contact, even if inactive
            return Step::running;
        }
        const auto at = state->runtime.observeActor(state->actor);
        if (!at || !(*at == live->contact)) {
            state->blocked = Block::moved;
            return Step::running;
        }
        if (step == 1) {
            if (state->phase != Phase::approaching) {
                state->blocked = Block::wrongPhase;
                return Step::running;
            }
            const auto preferNormal = (live->flags & 0x20u) != 0;
            const auto selected = preferNormal ? live : state->runtime.fartbagSofa();
            if (!selected || !valid(*selected) || !(selected->flags & 0x20u) ||
                selected->contact.room != live->contact.room) {
                state->blocked = Block::missingObject;
                return Step::running;
            }
            const auto chosenName = preferNormal ? sofa : fartbag;
            auto enter = state->runtime.makeUse({state->actor, selected->object, chosenName, "enter"});
            if (!enter) {
                state->blocked = Block::unresolvedChild;
                return Step::running;
            }
            // Native EnterJob 0x473830 selects a live fallback at start,
            // 0x473956 checks mask 0x140, 0x473975 establishes the chosen used name.
            if (selected->flags & 0x140u) state->runtime.setActorBit4(state->actor,true);
            state->used = *selected;
            state->usedName = chosenName;
            state->blocked = Block::none;
            state->phase = Phase::entering;
            ++step;
            (void)q.queue_and_run_immediately(std::move(enter),host);
            return Step::running;
        }
        state->blocked = Block::none;
        state->phase = Phase::seated;
        return Step::complete;
    });
}

Job SofaUsage::sit(std::string_view choice) {
    // Capture static string lifetime, not a caller-owned view.
    std::string_view action;
    if (choice == "sit") action = "sit";
    else if (choice == "sit_remo") action = "sit_remo";
    else return {};
    auto state = state_;
    return std::make_shared<FunJob>([state,action,started=false](auto& q, auto& host) mutable {
        if (!state->checkUsed(host,true)) return Step::running;
        if (state->usedName != sofa) {
            state->blocked = Block::wrongPhase;
            return Step::running;
        }
        if (!started) {
            if (state->phase != Phase::seated) {
                state->blocked = Block::wrongPhase;
                return Step::running;
            }
            auto child = state->runtime.makeUse({state->actor,state->used->object,sofa,action});
            if (!child) {
                state->blocked = Block::unresolvedChild;
                return Step::running;
            }
            state->blocked = Block::none;
            state->phase = Phase::usingSeat;
            started = true;
            q.push(std::move(child));
            return Step::running;
        }
        state->blocked = Block::none;
        state->phase = Phase::seated;
        return Step::complete;
    });
}

bool SofaUsage::readyForFartbag(GlueIdentity replacement) const {
    return state_->fartbagReady(replacement);
}

Job SofaUsage::prepareFartbagLeave(GlueIdentity replacement) {
    if (!state_->fartbagReady(replacement)) return {};
    auto child = state_->runtime.makeUse({state_->actor,replacement.object,fartbag,"leave"});
    if (!child) return {};
    return createLeave(replacement,std::move(child));
}

Job SofaUsage::leave() { return createLeave({},{}); }

Job SofaUsage::createLeave(std::optional<GlueIdentity> replacement, Job preparedUse) {
    auto state = state_;
    return std::make_shared<FunJob>([state,replacement,child=std::move(preparedUse),started=false]
                                     (auto& q, auto& host) mutable {
        if (!state->correctActor(host)) return Step::running;
        if (!started) {
            // Generic Leave uses its used marker, even if inactive. Explicit
            // stock case-2 Leave uses the replacement target; 0x473b11 only
            // requires some used-object reference before 0x473b8e clears it.
            if (!state->checkUsed(host,false)) return Step::running;
            if (state->phase != Phase::seated) {
                state->blocked = Block::wrongPhase;
                return Step::running;
            }
            if (replacement && !state->fartbagReady(*replacement)) {
                state->blocked = Block::missingObject;
                return Step::running;
            }
            const auto used = *state->used;
            const auto named = state->usedName;
            const auto exit = replacement ? state->runtime.fartbagSofa() : state->used;
            const auto targetName = replacement ? fartbag : named;
            if (!exit || !valid(*exit) || (replacement && (exit->object != replacement->object ||
                exit->incarnation != replacement->incarnation))) {
                state->blocked = Block::missingObject;
                return Step::running;
            }
            if (!child) child = state->runtime.makeUse({state->actor,exit->object,targetName,"leave"});
            if (!child) {
                state->blocked = Block::unresolvedChild;
                return Step::running;
            }
            const auto at = state->runtime.observeActor(state->actor);
            if (!at || at->room != exit->neighborOut.room) {
                state->blocked = Block::moved;
                return Step::running;
            }
            state->used.reset();
            state->usedName = {};
            if (!state->runtime.setActorPosition(state->actor,*at,exit->neighborOut)) {
                state->used = used; // no world position was changed on false
                state->usedName = named;
                state->blocked = Block::relocateFailed;
                return Step::running;
            }
            state->blocked = Block::none;
            state->phase = Phase::leaving;
            started = true;
            (void)q.queue_and_run_immediately(std::move(child),host);
            return Step::running;
        }
        if (state->phase != Phase::leaving || state->used) {
            state->blocked = Block::wrongPhase;
            return Step::running;
        }
        state->runtime.setActorBit4(state->actor,false);
        state->blocked = Block::none;
        state->phase = Phase::free;
        ++state->finishedLeaves;
        return Step::complete;
    });
}

Job SofaUsage::leaveBefore(Job move) {
    if (!move) return {};
    return leaveBefore([move=std::move(move)]() mutable {return std::move(move);});
}

Job SofaUsage::leaveBefore(MoveFactory makeMove,bool ordinaryStockApproach) {
    if (!makeMove) return {};
    auto state = state_;
    return std::make_shared<FunJob>([state, leave=leave(), makeMove=std::move(makeMove), step=0u,
                                     generation=std::uint64_t{}](auto& q, auto& host) mutable {
        if (!state->correctActor(host)) return Step::running;
        if (step == 0 && state->used) {
            generation = state->finishedLeaves;
            step = 1;
            // Native MoveJob schedules its Leave job with immediate=1.
            (void)q.queue_and_run_immediately(std::move(leave),host);
            return Step::running;
        }
        if (step < 2) {
            if (state->phase != Phase::free || (step == 1 && state->finishedLeaves == generation)) {
                state->blocked = Block::wrongPhase;
                return Step::running;
            }
            auto move = makeMove();
            if (!move) {
                state->blocked = Block::unresolvedChild;
                return Step::running;
            }
            state->blocked = Block::none;
            step = 2;
            q.push(std::move(move));
            return Step::running;
        }
        return Step::complete;
    },ordinaryStockApproach?1:0);
}
} // namespace nfh::b84::rebuild::peep_neighbor

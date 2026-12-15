#include "peep_adapter.hpp"

namespace nfh84::peep {
namespace {
constexpr std::string_view sofa = "lir/sofa", fartbag = "lir/sofa_fartbag";
constexpr std::string_view tv = "lir/tv", twisted = "lir/twistedantenna";
constexpr std::string_view bins = "kit/binoculars", glued = "kit/binoculars_glue";
constexpr std::string_view bin = "bin", glueItem = "superglue", fartbagItem = "fartbag";
constexpr std::string_view microwave = "kit/microwave", dirty = "kit/microwavedirty", egg = "egg";
using K = Kind;
using S = Status;

template<typename... Events>
Result make(S status, episodes::Peep state, Events... events) noexcept {
    static_assert(sizeof...(Events) <= std::tuple_size<decltype(Result::events)>::value);
    return {status, state, {events...}, sizeof...(Events)};
}

constexpr OutputEvent out(K kind, std::string_view target, std::string_view action = {},
                          std::string_view value = {}) noexcept {
    return {kind, target, action, value};
}
} // namespace

Result Adapter::handle(InputEvent e) noexcept {
    if (e.target == "script" && e.value.empty()) {
        if (e.operation == "step") return step();
        if (e.operation == "restore-shared") {
            episodes::restoreForSharedBehavior(state_);
            return make(S::restored, state_);
        }
    }

    if (e.target == bins && (e.value == bin || e.value == glueItem)) return combine(e, Pending::binoculars);
    if (e.target == sofa && e.value == fartbagItem) return combine(e, Pending::sofa);
    if (e.target == microwave && e.value == egg) return combine(e, Pending::microwave);

    // An observation records a resolved variant, not a player-use command.
    if (e.target == sofa || e.target == tv) {
        auto& fact = e.target == sofa ? facts_.fartbagSofa : facts_.twistedAntenna;
        const auto special = e.target == sofa ? fartbag : twisted;
        if (e.operation == "unknown" && e.value.empty()) fact.reset();
        else if (e.operation == "variant" && (e.value == e.target || e.value == special))
            fact = (e.value == special);
        else return make(S::invalidInput, state_);
        return make(S::observed, state_);
    }

    if ((e.target == bins || e.target == glued || e.target == bin || e.target == glueItem ||
         e.target == fartbagItem || e.target == microwave || e.target == dirty || e.target == egg) && e.value.empty()) {
        auto& fact = e.target == bins ? facts_.normalBinoculars
                    : e.target == glued ? facts_.gluedBinoculars
                    : e.target == bin ? binInventory_
                    : e.target == glueItem ? superglueInventory_
                    : e.target == microwave ? normalMicrowave_
                    : e.target == dirty ? dirtyMicrowave_
                    : e.target == egg ? eggInventory_ : fartbagInventory_;
        if (e.operation == "unknown") fact.reset();
        else if (e.operation == "present") fact = true;
        else if (e.operation == "absent") fact = false;
        else return make(S::invalidInput, state_);
        return make(S::observed, state_);
    }

    return make(S::invalidInput, state_);
}

Result Adapter::combine(InputEvent e, Pending target) noexcept {
    const bool binoculars = target == Pending::binoculars, cooking = target == Pending::microwave;
    const bool guide = recipes_ == RecipeSet::guideProjection;
    const auto item = binoculars ? (guide ? bin : glueItem) : cooking ? egg : fartbagItem;
    if (recipes_ == RecipeSet::none || (!binoculars && guide) || e.value != item)
        return make(S::rejected, state_);
    const auto object = binoculars ? bins : cooking ? microwave : sofa;
    const auto product = binoculars ? glued : cooking ? dirty : fartbag;
    auto& inventory = cooking ? eggInventory_ : !binoculars ? fartbagInventory_
                    : guide ? binInventory_ : superglueInventory_;
    auto& normal = cooking ? normalMicrowave_ : facts_.normalBinoculars;
    auto& modified = cooking ? dirtyMicrowave_ : facts_.gluedBinoculars;
    const auto operation = e.operation;
    const auto clear = [this]() noexcept { phase_ = CombinePhase::idle; pending_ = Pending::none; };
    if (operation == "cancel") {
        if (phase_ == CombinePhase::idle || pending_ != target) return make(S::rejected, state_);
        clear();
        return make(S::interaction, state_);
    }

    // Explicit host handshake for the 0x44ae60 job phases. The adapter does
    // not pick a geometry, animate Woody, or estimate when the child job ends.
    CombinePhase required = CombinePhase::idle;
    if (operation == "approach-ready") required = CombinePhase::approaching;
    else if (operation == "action-finished") required = CombinePhase::usingItem;
    else if (operation != "combine") return make(S::invalidInput, state_);
    if (phase_ != required || (required != CombinePhase::idle && pending_ != target))
        return make(S::rejected, state_);

    if ((binoculars || cooking) && !normal)
        return make(S::waiting, state_, out(K::needObservation, object, "presence"));
    if (!binoculars && !cooking && !facts_.fartbagSofa)
        return make(S::waiting, state_, out(K::needObservation, sofa, "variant"));
    if (!inventory) return make(S::waiting, state_, out(K::needObservation, item, "inventory_presence"));
    if ((binoculars || cooking) && !modified)
        return make(S::waiting, state_, out(K::needObservation, product, "presence"));
    if (((binoculars || cooking) ? (!*normal || *modified) : *facts_.fartbagSofa)
         || !*inventory) {
        clear();
        return make(S::rejected, state_);
    }

    if (required == CombinePhase::idle) {
        phase_ = CombinePhase::approaching;
        pending_ = target;
        return make(S::interaction, state_, out(K::approach, object, "resolve_at_host", "woody"));
    }
    if (required == CombinePhase::approaching) {
        phase_ = CombinePhase::usingItem;
        return make(S::interaction, state_, out(K::use, object, item, "woody"));
    }

    // Project the known successful path through Combination::apply (0x449f80).
    // The checked formulas list the world object before the inventory ingredient.
    clear();
    if (binoculars || cooking) {
        normal = false;
        modified = true;
    } else facts_.fartbagSofa = true;
    inventory.reset(); // A debit does not tell us how many units remain.
    const auto remove = out(K::removeObject, object, "remove");
    const auto debit = out(K::inventoryDelta, item, "woody", "-1");
    const auto place = out(K::placeObject, product, "ingredient_room", guide ? "3" : "");
    const auto sound = out(K::soundRequest, "world", "install", "0");
    if (guide) return make(S::interaction, state_, remove, debit, place, out(K::animation, product, "ms2"), sound);
    // The raw formulas supply neither animation nor layer override.
    return make(S::interaction, state_, remove, debit, place, sound);
}

Result Adapter::step() noexcept {
    // Commit the portable state only once this adapter has accounted for the branch.
    auto next = state_;
    const auto tick = episodes::runOnce(next, facts_);
    if (tick.status == episodes::Status::missingObservation) {
        std::string_view target, op;
        if (tick.branch == "fartbagSofa") { target = sofa; op = "variant"; }
        else if (tick.branch == "twistedAntenna") { target = tv; op = "variant"; }
        else if (tick.branch == "gluedBinoculars") { target = glued; op = "presence"; }
        else if (tick.branch == "normalBinoculars") { target = bins; op = "presence"; }
        else return make(S::unsupportedState, state_);
        return make(S::waiting, state_, out(K::needObservation, target, op));
    }
    if (tick.status == episodes::Status::outsideModel) return make(S::unsupportedState, state_);

    const auto b = out(K::branch, "script", tick.branch);
    const auto named = tick.selectedActions[0];
    const auto commit = [this, next, b](auto... events) noexcept {
        state_ = next;
        return make(S::stepped, state_, b, events...);
    };

    if (tick.branch == "sofa_entry") {
        return commit(out(K::opaque, "0x437f70", "request", "sofa"),
                      out(K::opaque, "0x479f10", "request"));
    }
    if (tick.branch == "sofa_sit") return commit(out(K::use, sofa, named));
    if (tick.branch == "fartbag") {
        const auto& nested = tick.nestedReaction;
        if (!nested || nested->followupUse) return make(S::unsupportedState, state_);
        return commit(out(K::opaque, "0x47b350", "callback"),
                      out(K::use, fartbag, named),
                      out(K::reactionBegin, nested->trick),
                      out(K::reactionLeave, nested->leaveTarget, "leave"),
                      out(K::reactionEnd, nested->trick),
                      out(K::deferredReplace, fartbag, "replace", sofa));
    }
    if (tick.branch == "approach_binoculars_route") {
        // The helper request is confirmed; hidden operands are not exported.
        return commit(out(K::opaque, "0x437f70", "request", "binoculars"),
                      out(K::opaque, "0x44ac80", "queue_job"));
    }
    if (tick.branch == "glued_binoculars") {
        return commit(out(K::opaque, "0x47b350", "callback"),
                      out(K::use, glued, named),
                      out(K::reaction, glued),
                      out(K::deferredRemove, glued, "remove"));
    }
    if (tick.branch == "normal_binoculars") return commit(out(K::use, bins, named));
    if (tick.branch == "window") return commit(out(K::use, "kit/window", named));
    if (tick.branch == "return_toward_sofa") {
        return commit(out(K::opaque, "0x437f70", "request", "sofa"),
                      out(K::opaque, "0x4764b0", "queue_job"));
    }
    if (tick.branch == "twisted_antenna") return commit(out(K::use, "neighbor", named));
    if (tick.branch == "antenna_normal") return commit();
    if (tick.branch == "shout_route") {
        return commit(out(K::opaque, "0x437f70", "request", "shout"),
                      out(K::opaque, "0x470860:state7", "queue_sequence"));
    }
    if (tick.branch == "after_shout_47dc70") return commit(out(K::opaque, "0x47dc70", "request"));
    if (tick.writesContext80ToOne) return commit(out(K::write, "context+0x80", "set", "1"));
    return make(S::unsupportedState, state_);
}

std::string_view name(Status s) noexcept {
    switch (s) {
    case S::stepped: return "stepped";
    case S::observed: return "observed";
    case S::restored: return "restored";
    case S::waiting: return "waiting";
    case S::unsupportedState: return "unsupported_state";
    case S::invalidInput: return "invalid_input";
    case S::interaction: return "interaction";
    case S::rejected: return "rejected";
    }
    return "invalid_status";
}

std::string_view name(Kind k) noexcept {
    switch (k) {
    case K::branch: return "branch";
    case K::opaque: return "opaque";
    case K::use: return "use";
    case K::reaction: return "reaction";
    case K::reactionBegin: return "reaction_begin";
    case K::reactionLeave: return "reaction_leave";
    case K::reactionUse: return "reaction_use";
    case K::reactionEnd: return "reaction_end";
    case K::deferredReplace: return "deferred_replace";
    case K::deferredRemove: return "deferred_remove";
    case K::write: return "write";
    case K::needObservation: return "need_observation";
    case K::approach: return "approach";
    case K::removeObject: return "remove_object";
    case K::inventoryDelta: return "inventory_delta";
    case K::placeObject: return "place_object";
    case K::animation: return "animation";
    case K::soundRequest: return "sound_request";
    }
    return "invalid_kind";
}

} // namespace nfh84::peep

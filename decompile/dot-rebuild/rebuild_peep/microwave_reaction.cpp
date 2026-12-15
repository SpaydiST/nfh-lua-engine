#include "microwave_reaction.hpp"

namespace nfh84::peep::microwave {
bool OnceNear::poll(const Near& live) noexcept {
    if (state_ != State::registered || !live.actorRegistered || !live.productRegistered ||
        !live.productActive || live.productFlag4 || live.productRoom.empty() ||
        live.actorRoom != live.productRoom)
        return false;
    // 0x471df1..0x471e1a checks |contact.x - actor.x| < 15; no Y check.
    // Widen portable arithmetic rather than overflow on unphysical coordinates.
    const auto distance = std::int64_t(live.contactX) - live.actorX;
    if (distance <= -15 || distance >= 15) return false;
    state_ = State::pending;
    return true;
}

std::optional<Plan> OnceNear::preview(const Dispatch& live) const noexcept {
    if (state_ != State::pending || live.gate != Gate::dispatch) return {};
    // Do not assume the runtime's current motion class or exact at-point fact.
    if (!live.motionClass || !live.exactlyAtDirtyAtConstruction) return {};
    Plan plan;
    const auto add = [&plan](Child c) noexcept { plan.children[plan.count++] = c; };
    add({Kind::prelude, actor, "0x47b350"});
    add({Kind::moveToObjectX, dirtyObject, {}});
    add({Kind::use, actor, *live.motionClass == 1 ? "doubletake1" : "doubletake3"});
    add({Kind::trickReaction, dirtyObject, {}});
    if (!*live.exactlyAtDirtyAtConstruction) add({Kind::approach, dirtyObject, {}});
    add({Kind::use, dirtyObject, "clean", cleanDuration});
    add({Kind::restoreObject, dirtyObject, cleanObject});
    return plan;
}

std::optional<Plan> OnceNear::resolve(const Dispatch& live) noexcept {
    if (state_ != State::pending) return {};
    auto plan = preview(live);
    if (plan || live.gate == Gate::consume) state_ = State::spent;
    return plan;
}
} // namespace nfh84::peep::microwave

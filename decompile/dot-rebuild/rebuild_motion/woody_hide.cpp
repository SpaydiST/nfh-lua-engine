#include "woody_hide.hpp"
#include "../rebuild_start/live_action_duration.hpp"

namespace nfh::b84::motion {
namespace asset = nfh84::assets;
namespace cfg = nfh84::config;
namespace {

std::optional<ht::ResolvedAction> action(const asset::ActionDef& a, const asset::Object& object,
    const asset::AnimationIndex& generic, const asset::AnimationIndex& episode) {
    if (!object.gfxKey || a.noise != 0 || a.behavior.has_value() != a.behaviorActor.has_value() ||
        a.actorBegin != "inv" || !a.objectBegin || !a.objectAfter) return std::nullopt;
    const auto ticks = rebuild::startup::resolve_live_action_duration(a, "woody", *object.gfxKey, generic, episode);
    if (!ticks) return std::nullopt;
    ht::ResolvedAction out{};
    out.duration = *ticks;
    auto string = [](const std::optional<std::string>& s, ht::Name& dest) {
        if (!s) return true;
        std::u16string result;
        for(unsigned char c : *s) {
            if(!c || c >= 128) return false;
            result.push_back(static_cast<char16_t>(c));
        }
        dest = std::move(result);
        return true;
    };
    if (!string(a.actorBegin,out.actor_begin) || !string(a.actorAfter,out.actor_after) ||
        !string(a.behavior,out.behavior) || !string(a.behaviorActor,out.behavior_recipient) ||
        !string(a.objectBegin,out.object_begin) || !string(a.objectAfter,out.object_after)) return std::nullopt;
    return out;
}
}

BoundWoodyHideout::BindResult BoundWoodyHideout::bind(const cfg::Layout& layout, const asset::ObjectIndex& generic,
    const asset::ObjectIndex& episode, const asset::AnimationIndex& genericAnims,
    const asset::AnimationIndex& episodeAnims, std::string_view target) {
    const auto* general = generic.object(target);
    const auto* local = episode.object(target);
    if (!general && !local) return {HideBindStatus::missing_definition, {}};
    if (general && local) return {HideBindStatus::unsupported_binding, {}};
    const auto& definitions = local ? episode : generic;
    const auto start = resolveAuthoredApproach(layout,definitions,target,"woody");
    if (start.status == ReachStatus::missing_placement) return {HideBindStatus::no_placement, {}};
    const auto end = resolveAuthoredApproach(layout,definitions,target,"woody_out");
    const auto& object = *(local ? local : general);
    if (!start.approach || !start.approach->named_offset || !end.approach || !end.approach->named_offset ||
        object.kind != asset::DefKind::object || object.flags != std::vector<std::string>{"hideout"} ||
        object.defaultActions != std::vector<std::string>{"hide"}) return {HideBindStatus::unsupported_binding, {}};
    const auto* enterAction = object.uniqueAction("enter","woody");
    const auto* leaveAction = object.uniqueAction("leave","woody");
    const auto enter = enterAction ? action(*enterAction,object,genericAnims,episodeAnims) : std::nullopt;
    const auto leave = leaveAction ? action(*leaveAction,object,genericAnims,episodeAnims) : std::nullopt;
    if (!enter || !leave || !leave->actor_after) return {HideBindStatus::unsupported_binding, {}};
    BoundWoodyHideout b;
    b.approach_ = *start.approach;
    b.exit_ = end.approach->contact;
    b.enter_ = *enter;
    b.leave_ = *leave;
    return {HideBindStatus::ready, std::move(b)};
}

ht::ActorJobQueue::Job BoundWoodyHideout::makeUse(bool entering, ht::EntityId actor, ht::EntityId object) const {
    if (!actor || !object || actor == object) return {};
    auto a = entering ? enter_ : leave_;
    a.object = object;
    auto phase = ht::ResolvedUsePhase{{std::move(a)}, {}};
    return std::make_shared<ht::UseTimingJob>(actor, 0, false, ht::JobTraits{1,2},
        [phase=std::move(phase)](bool) { return phase; });
}

ht::ActorJobQueue::Job WoodyHideState::beginEnter(const BoundWoodyHideout& b, HideActorLive& a,
                                                 const HideObjectLive& o) {
    const auto& dest = b.approach();
    constexpr auto mask = object_hideout_bit | 0x20u;
    if (phase_ != HidePhase::free || a.name != "woody" || a.used || (a.flags & actor_hide_bit) || a.room != dest.room ||
        a.position != dest.contact || o.name != dest.object || o.room != dest.room || o.anchor != dest.anchor ||
        (o.flags & mask) != mask) return {};
    auto use = b.makeUse(true,a.id,o.id);
    if (!use) return {};
    occupied_ = o; actor_ = a.id; exit_ = b.exit();
    // EnterJob: bit4 and engagement precede the immediate timed Use.
    a.flags |= actor_hide_bit; a.used = o.id; phase_ = HidePhase::entering;
    return use;
}

bool WoodyHideState::same(const HideActorLive& a, const HideObjectLive& o) const noexcept {
    constexpr auto mask = object_hideout_bit | 0x20u;
    return occupied_ && a.name == "woody" && a.id == actor_ && o.id == occupied_->id && o.incarnation == occupied_->incarnation &&
           a.room == occupied_->room && o.room == occupied_->room && o.name == occupied_->name &&
           o.anchor == occupied_->anchor && (o.flags & mask) == mask && (a.flags & actor_hide_bit) != 0;
}

bool WoodyHideState::enterUseFinished(const HideActorLive& a, const HideObjectLive& o) noexcept {
    if(phase_ != HidePhase::entering || !same(a,o) || a.used != o.id) return false;
    phase_ = HidePhase::inside;
    return true;
}

ht::ActorJobQueue::Job WoodyHideState::beginLeave(const BoundWoodyHideout& b, HideActorLive& a,
                                                 const HideObjectLive& o) {
    if (phase_ != HidePhase::inside || !same(a,o) || a.used != o.id || !exit_ || b.exit() != *exit_ ||
        b.approach().object != o.name || b.approach().room != o.room || b.approach().anchor != o.anchor) return {};
    auto use = b.makeUse(false,a.id,o.id);
    if (!use) return {};
    a.used.reset(); a.position = *exit_; phase_ = HidePhase::leaving;
    return use;
}

bool WoodyHideState::leaveUseFinished(HideActorLive& a) noexcept {
    if (phase_ != HidePhase::leaving || a.name != "woody" || a.id != actor_ || a.used) return false;
    // LeaveJob resumes with no used object; only then does it clear its bit.
    // On this edge the object no longer participates, even if it disappeared.
    a.flags &= ~actor_hide_bit; occupied_.reset(); exit_.reset(); actor_ = 0; phase_ = HidePhase::free;
    return true;
}
} // namespace nfh::b84::motion

#ifndef NFH_B84_WOODY_HIDE_HPP
#define NFH_B84_WOODY_HIDE_HPP

#include "interaction_reach.hpp"
#include "../rebuild_timing/animation_timing.hpp"

namespace nfh::b84::motion {
namespace ht = rebuild::timing;
constexpr std::uint32_t actor_hide_bit = 0x04u;
constexpr std::uint32_t object_hideout_bit = 0x40u;

template<class Room> struct CatchActor {
    std::optional<Room> currentRoom;
    std::uint32_t flags = 0;
    bool paused = false;
};

// Supply the exact canonical named actors looked up by World (not neighbor2).
// 0x436c74..436d2c: position/gaze are not inputs; only neighbor's pause is checked.
template<class Room> bool nativeCaught(const std::optional<CatchActor<Room>>& woody,
                                     const std::optional<CatchActor<Room>>& neighbor) {
    return woody && neighbor && !neighbor->paused && woody->currentRoom && neighbor->currentRoom &&
           *woody->currentRoom == *neighbor->currentRoom && ((woody->flags | neighbor->flags) & actor_hide_bit) == 0;
}

enum class HideBindStatus { ready, missing_definition, no_placement, unsupported_binding };
class BoundWoodyHideout {
public:
    struct BindResult;
    static BindResult bind(const nfh84::config::Layout&, const nfh84::assets::ObjectIndex& generic,
                           const nfh84::assets::ObjectIndex& episode, const nfh84::assets::AnimationIndex& genericAnims,
                           const nfh84::assets::AnimationIndex& episodeAnims, std::string_view target);
    const AuthoredApproach& approach() const noexcept { return approach_; }
    routing::Point exit() const noexcept { return exit_; }
    // Both Uses are timed. The engagement bit and exit do not follow the timer clock.
    ht::ActorJobQueue::Job makeUse(bool entering, ht::EntityId actor, ht::EntityId object) const;
private:
    BoundWoodyHideout() = default; // Cannot fabricate a profile from live observations.
    AuthoredApproach approach_;
    routing::Point exit_;
    ht::ResolvedAction enter_, leave_;
};
struct BoundWoodyHideout::BindResult { HideBindStatus status; std::optional<BoundWoodyHideout> hideout; };

struct HideActorLive {
    ht::EntityId id;
    std::string room;
    routing::Point position;
    std::uint32_t flags;
    std::optional<ht::EntityId> used;
    std::string name;
};
struct HideObjectLive {
    ht::EntityId id;
    std::uint64_t incarnation;
    std::string name, room;
    routing::Point anchor;
    std::uint32_t flags;
};
enum class HidePhase { free, entering, inside, leaving };

// Narrow state port: caller runs a real ApproachJob first, then queues the
// provided Use immediately and consumes completion at the next parent edge.
// The bound profile is never inferred from names, proximity, or a stale marker.
class WoodyHideState {
public:
    HidePhase phase() const noexcept { return phase_; }
    ht::ActorJobQueue::Job beginEnter(const BoundWoodyHideout&, HideActorLive&, const HideObjectLive&);
    bool enterUseFinished(const HideActorLive&, const HideObjectLive&) noexcept;
    ht::ActorJobQueue::Job beginLeave(const BoundWoodyHideout&, HideActorLive&, const HideObjectLive&);
    bool leaveUseFinished(HideActorLive&) noexcept;
private:
    bool same(const HideActorLive&, const HideObjectLive&) const noexcept;
    std::optional<HideObjectLive> occupied_;
    ht::EntityId actor_ = 0;
    std::optional<routing::Point> exit_;
    HidePhase phase_ = HidePhase::free;
};
} // namespace nfh::b84::motion
#endif

#pragma once
#include "../rebuild_motion/speed_assets.hpp"
#include "../rebuild_motion/interaction_reach.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_loader/level_config.hpp"

namespace nfh::rebuild {
enum class FloorPace { walk, sneak };
enum class ActorBindStatus { ready, no_placement, ambiguous_placement, no_pose, no_definition, ambiguous_definition, unknown_speeds };
struct ObservedActorPose {
    std::string room;
    b84::routing::Point position;
    std::string animation;
};
// Missing initial XML animation must not be filled by a developer guess.
// A native startup/action adapter may supply an explicit runtime observation.
class ActorLab {
public:
    ActorLab(const bnd::Archive&, const std::string& stageId,
             const nfh84::config::Layout&, std::string_view actorId,
             const std::optional<ObservedActorPose>& observed = std::nullopt);
    ActorBindStatus availability() const noexcept { return status_; }
    const b84::motion::Actor* actor() const noexcept { return live_?&live_->actor:nullptr; }
    std::string_view room() const noexcept { return live_?live_->room:std::string_view{}; }
    std::optional<b84::routing::Point> target() const noexcept {
        if(!live_||!live_->pending) return std::nullopt;
        return live_->pending->target;
    }
    bool click(std::string_view roomId, b84::routing::Point roomLocal,FloorPace pace=FloorPace::walk);
    bool canSneak() const;
    void cancelFloorSneak() noexcept;
    // Resolved interaction destinations are not screen clicks: retain X/Y.
    bool walkToContact(const b84::motion::AuthoredApproach&);
    bool setScheduledPose(std::string_view pose);
    bool walkToEdge(std::string_view roomId,bool right);
    std::optional<b84::motion::MotionTick> step();
private:
    friend class RunSession;
    // The outer UseObject/Combine job owns the mode until its last child
    // returns. Arrival at the contact ends only the inner WalkStep.
    void interactionSneak(bool on) noexcept {
        if(live_)live_->actor.mode=on?b84::motion::MoveMode::sneak:b84::motion::MoveMode::normal;
    }
    struct Live {
        b84::motion::Actor actor;
        std::string room;
        b84::motion::RoomWalkPath path;
        b84::motion::SpeedTable speeds;
        std::optional<b84::motion::WalkStep> pending{};
        FloorPace pace=FloorPace::walk;
    };
    ActorBindStatus status_=ActorBindStatus::no_placement;
    std::optional<Live> live_;
};
}

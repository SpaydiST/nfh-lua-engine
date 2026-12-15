#pragma once

#include "mail_runtime.hpp"

#include <memory>

namespace nfh84::mail {

enum class SharedTrick { mum, microwave, toiletSoap, kitchenSoap, toilet };
struct SharedDescriptor {
    std::string_view behavior, variant, normal, room;
    std::int32_t firstAward, restoreLayer;
};
[[nodiscard]] const SharedDescriptor& descriptor(SharedTrick) noexcept;
[[nodiscard]] bool isSoap(SharedTrick) noexcept;
enum class MoveKind { objectX, fullContact };
struct Motion {
    Identity actor, variant;
    std::string actorRoom, targetRoom;
    config::Point actorPoint, contact;
    // Must be authoritative on the live target, not guessed from its name.
    bool targetFlag4;
    std::uint32_t actorMotionMode;
    std::u16string actorAnimation;
};
struct BehaviorMove {
    MoveKind kind;
    jt::EntityId actor;
    Identity target;
    std::string_view targetName, room;
    config::Point destination;
};
class BehaviorRuntime : public Runtime {
public:
    // The episode adapter can bind target names from trigger.xml. The
    // descriptor defaults only describe the verified stock assets.
    virtual SharedDescriptor sharedDescriptor(SharedTrick kind) const noexcept {return descriptor(kind);}
    virtual std::optional<Motion> motionFor(jt::EntityId actor,SharedTrick,Identity variant) const = 0;
    virtual jt::ActorJobQueue::Job makeBehaviorMove(const BehaviorMove&) = 0;
    virtual bool arrived(const BehaviorMove&) const = 0;
    virtual bool removeSoap(jt::EntityId, SharedTrick, Identity) {return false;}
};

enum class TriggerStatus { armed, pending, spent };
class OnceNear {
    struct State;
    struct Permit;
public:
    // Profile and the scene services must outlive emitted jobs.
    OnceNear(const Profile&, SharedTrick);
    OnceNear(const OnceNear&) = delete;
    OnceNear& operator=(const OnceNear&) = delete;
    ~OnceNear();
    TriggerStatus status() const noexcept;
    // Call before the actor update. Native once rule is removed on spatial
    // match (pending), not when the stock job first accepts the message.
    bool poll(jt::EntityId actor,const BehaviorRuntime&);
    // Only the authenticated queue delivery boundary may bypass nearobj.
    // The native portrait/microwave receiver resolves the current name.
    bool bindQueuedName(jt::EntityId actor,const BehaviorRuntime&);

    class Prepared {
    public:
        Prepared(Prepared&&) noexcept = default;
        Prepared& operator=(Prepared&&) noexcept = default;
    private:
        friend class OnceNear;
        Prepared(std::shared_ptr<State>,std::shared_ptr<Permit>,jt::ActorJobQueue::Job);
        std::shared_ptr<State> owner_;
        std::shared_ptr<Permit> permit_;
        jt::ActorJobQueue::Job job_;
    };
    // A blocked interrupt leaves the ticket pending; do not recheck minimum
    // proximity on prepare. The projected runtime still requires same-room
    // geometry for both admitted native movement jobs.
    [[nodiscard]] std::optional<Prepared> prepare(jt::EntityId actor,BehaviorRuntime&,ReactionScorer&) const;
    // Call only at an authenticated stock behavior-dispatch boundary, after
    // proving and removing a safely interruptible prefix (or empty prefix).
    // Restore stock's state from resume and push this non-immediate job.
    [[nodiscard]] jt::ActorJobQueue::Job accept(Prepared&&);
    // Call only after the ScriptQueue once watch has been removed.
    void consumeUnhandled() noexcept;

private:
    std::shared_ptr<State> state_;
};

} // namespace nfh84::mail

#pragma once

#include "mail_profile.hpp"
#include "../rebuild_result/reaction_scorer.hpp"
#include "../rebuild_timing/animation_timing.hpp"

#include <memory>

namespace nfh84::mail {
namespace jt=nfh::b84::rebuild::timing;
using nfh::b84::rebuild::ReactionAward;
using nfh::b84::rebuild::ReactionScorer;

struct Identity {
    jt::EntityId id{};
    std::uint64_t incarnation{};
    friend bool operator==(const Identity& a,const Identity& b) noexcept {
        return a.id==b.id && a.incarnation==b.incarnation;
    }
    friend bool operator!=(const Identity& a,const Identity& b) noexcept {return !(a==b);}
};
struct Record {Identity identity; bool active;};
struct ContactRequest {jt::EntityId actor; std::string_view retainedTarget; Identity marker; std::uint8_t flags;};
struct UseRequest {jt::EntityId actor; Identity target; const TimedAction& action;};
struct RestoreRequest {
    jt::EntityId actor;
    std::string_view outgoing, incoming;
    Identity replaced, ordinary;
    int layer;
};
struct Combo {bool active; std::uint32_t defaultDuration;};
enum class NoticeKind {
    topic, preludeVisitor68, actorMessageB0, unresolvedPreludeCondition,
    useCompleted, award, extendCombo, eventSfx, musicCue, resultDirty, restored
};
struct Notice {
    NoticeKind kind;
    jt::EntityId actor;
    std::string_view name{};
    std::optional<ReactionAward> award{};
    std::uint32_t numeric{};
    bool comboWasActive{};
};
class Runtime {
public:
    virtual ~Runtime() = default;
    // Must include registered inactive records, and change incarnation when
    // an existing registered object is activated as a replacement again.
    virtual std::optional<Record> observe(std::string_view name) const = 0;
    // Close/leave any retained used mailbox first, including its inactive
    // outgoing form after the swap, then run ordinary room/point motion.
    virtual jt::ActorJobQueue::Job makeApproach(const ContactRequest&) = 0;
    virtual bool atContact(const ContactRequest&) const = 0;
    // Actual resolved timed action. Parent guards the identity before start
    // and resume; the host builder must not activate it until it runs.
    virtual std::shared_ptr<jt::UseTimingJob> makeUse(const UseRequest&) = 0;
    // Real EnterJob with target approach/entry, not an ordinary use alias.
    virtual jt::ActorJobQueue::Job makeEnter(const UseRequest&) = 0;
    virtual bool entered(const UseRequest&) const = 0;
    // Activate ordinary retained placement, in the replaced object's room,
    // using the requested native layer and idle ms; return false on conflict.
    // For Mail's trap, do not erase the actor's used-object name here:
    // the following Approach does the real Leave against the retained record.
    virtual bool restore(const RestoreRequest&) = 0;
    virtual bool setMotionMode(jt::EntityId,std::uint32_t) = 0;
    virtual bool setContext80ToOne(jt::EntityId) {return false;}
    virtual std::optional<Combo> combo() const = 0;
    virtual std::optional<bool> legacyPreludeFollowsActor(jt::EntityId) const {return {};}
    virtual void emit(const Notice&) = 0;
};

enum class Fault { none, actorLost, missingReference, staleReference, failedContact, unresolvedUse, failedRestore };
class StockScript final : public jt::ActorJob {
public:
    // Profile/runtime/scorer outlive this job and its submitted children.
    StockScript(const Profile&,jt::EntityId stockActor,Runtime&,ReactionScorer&);
    ~StockScript() override;
    jt::Step run(jt::ActorJobQueue&,jt::TimingHost&) override;
    episodes::Mail state() const noexcept;
    Fault fault() const noexcept;
    // Only the native wrapper's state restoration write. An external
    // shared-behavior dispatcher must own interruption and cleanup decisions.
    void resumeForSharedBehavior() noexcept;
    struct Context; // opaque shared child state
private:
    std::shared_ptr<Context> context_;
};

} // namespace nfh84::mail

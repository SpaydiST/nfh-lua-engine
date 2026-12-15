#pragma once

#include "../rebuild_timing/animation_timing.hpp"
#include "sofa_neighbor_plan.hpp"

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

namespace nfh::b84::rebuild::sofa {
namespace jt=timing;
using Id=jt::EntityId;
using QueueJob=jt::ActorJobQueue::Job;

struct Position { std::string room; routing::Point point; };
struct LiveObject {
    Id id{};
    std::uint64_t incarnation{};
    Position anchor;
    bool active=false;
    friend bool operator==(const LiveObject& x,const LiveObject& y){
        return x.id==y.id && x.incarnation==y.incarnation &&
               x.anchor.room==y.anchor.room && x.anchor.point==y.anchor.point && x.active==y.active;
    }
    friend bool operator!=(const LiveObject& x,const LiveObject& y){return !(x==y);}
};
struct Engagement {
    // nullopt engagement target means definitely not using anything; an
    // absent Engagement observation is different and cannot prove success.
    std::optional<Id> target;
};
enum class MoveKind { approach, walkToRoom, goToObjectX };
struct MoveRequest {
    Id actor{};
    MoveKind kind{};
    std::string_view target{};
    std::optional<LiveObject> marker{}; // Base approach may use inactive marker.
    std::string room;
    std::optional<routing::Point> contact; // Empty only for native room-only walk.
    std::uint8_t interruptionByte = 0;
};
struct InteractionRequest {
    Id actor{};
    std::string_view name{};
    LiveObject target;
    routing::Point contact;
    BoundAction bound; // Copy for deferred job ownership.
};
struct ReactionRequest {
    Id actor{};
    std::string_view trick{};
    std::string_view targetName{};
    std::optional<LiveObject> target;
    ReactionFactory factory{};
    std::uint32_t selector{}, flags{};
};
struct Retirable {
    QueueJob job;
    // Called after the real child retires, never merely once submitted.
    // For movement, true additionally requires actual point/room observed.
    std::function<bool()> succeeded;
    explicit operator bool() const noexcept {return bool(job) && bool(succeeded);}
};

class NeighborRuntime {
public:
    virtual ~NeighborRuntime()=default;
    virtual std::optional<LiveObject> object(std::string_view name) const=0;
    virtual std::optional<Position> position(Id actor) const=0;
    virtual std::optional<Engagement> engagement(Id actor) const=0;
    virtual std::optional<std::int32_t> paperBracketCount() const=0;
    virtual std::optional<std::uint32_t> motionClass(Id actor) const=0;
    // These construct a real queue child; they must not teleport, score,
    // modify state, or enqueue anything immediately. An empty child blocks.
    virtual Retirable movement(const MoveRequest&)=0;
    virtual Retirable enter(const InteractionRequest&)=0;
    virtual Retirable leave(const InteractionRequest&)=0;
    virtual Retirable reaction(const ReactionRequest&,QueueJob retainedNativeChild)=0;
    // Only called from actual queued execution, not from preparation.
    virtual bool setMotion(Id actor,std::uint32_t mode)=0;
    virtual bool preReaction(Id actor)=0;
    virtual bool resultDirty(Id actor)=0;
    virtual bool restore(std::string_view variant,const LiveObject& exactVariant,
                         std::string_view base,const LiveObject& exactBase,std::uint32_t layer)=0;
};

enum class RuntimeStatus { queued, running, completed, blocked };
struct RuntimeOutcome {
    RuntimeStatus status=RuntimeStatus::queued;
    std::string_view cause{};
};
struct PreparedNeighbor {
    NeighborPlan plan;
    QueueJob job;
    std::shared_ptr<const RuntimeOutcome> outcome;
};
using ProfileRef=std::shared_ptr<const Profile>;
// Host accepts immediate topic/writes only for a valid prepared dispatch;
// stores plan.next before pushing job non-immediately. Do not process next
// episode switch on a blocked outcome. Runtime must outlive queued jobs.
PreparedNeighbor prepareStock(ProfileRef,const episodes::Sofa&,Id,NeighborRuntime&);
PreparedNeighbor prepareAcceptedMicrowave(ProfileRef,const episodes::Sofa&,Id,NeighborRuntime&);

} // namespace nfh::b84::rebuild::sofa

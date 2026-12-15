#pragma once

#include "classic_scene_registry.hpp"
#include "host_session.hpp"
#include "live_doors.hpp"
#include "../rebuild_motion/classic_stock_mover.hpp"
#include "../rebuild_result/reaction_scorer.hpp"
#include "../rebuild_sofa/sofa_neighbor_runtime.hpp"
#include "../rebuild_tick/world_tick.hpp"

namespace nfh::rebuild {
namespace shs=b84::rebuild::sofa;
namespace shtick=b84::rebuild::tick;

class SofaStockHost final:public shs::NeighborRuntime {
public:
    using Id=door_timing::EntityId;
    using Job=door_timing::ActorJobQueue::Job;
    using Audio=std::function<void(std::optional<std::uint32_t>,std::string_view)>;
    using Animation=std::function<void(const door_timing::AnimationActivation&)>;
    using PaperCount=std::function<std::optional<std::int32_t>()>;
    struct Observation {
        b84::motion::StockNeighborSnapshot actor;
        shs::episodes::Sofa state;
        shs::RuntimeStatus status;
        std::string_view fault, topic;
        std::int32_t points, count;
        bool dirty;
        std::uint32_t presentationPreludes;
    };
    static std::unique_ptr<SofaStockHost> bind(const HostSession&,LiveDoors&,shtick::WorldTick&,Audio={},Animation={},
                                               b84::rebuild::ReactionScorer* campaignScorer=nullptr);
    shtick::WorldTick::ActorRef schedule();
    void pollBehaviors();
    door_timing::Name name(Id) const;
    door_timing::Name animation(Id) const;
    void setAnimation(Id,const door_timing::Name&);
    Observation observation() const;
    std::vector<PeepSceneRecords::Record> drawRecords() const;
    std::uint64_t generation(std::string_view name) const noexcept;
    const shs::Profile& profile()const noexcept{return *profile_;}
    b84::rebuild::ReactionScorer& scorer()noexcept{return campaignScorer_?*campaignScorer_:scorer_;}
    const b84::rebuild::ReactionScorer& scorer()const noexcept{return campaignScorer_?*campaignScorer_:scorer_;}
    void setPaperCountReader(PaperCount count){paperReader_=std::move(count);}

    // Exact catalog recipe only, after independently verified Woody use and
    // inventory policy. These calls affect registry records, never scoring.
    std::optional<door_timing::ResolvedAction> bindInstall(const shs::Recipe&,Id objectId)const;
    std::optional<b84::rebuild::GateObject> noiseObject(const door_timing::Name&)const;
    bool canInstall(const shs::Recipe&,std::string_view room)const noexcept;
    bool install(const shs::Recipe&,std::string_view room);
    // Only for a native nearobj trigger already accepted by the owning host.
    // Narrow safe boundary: no non-stock job is interrupted here.
    bool dispatchAcceptedMicrowave();

    std::optional<shs::LiveObject> object(std::string_view name)const override;
    std::optional<shs::Position> position(Id actor)const override;
    std::optional<shs::Engagement> engagement(Id actor)const override;
    std::optional<std::int32_t> paperBracketCount()const override;
    std::optional<std::uint32_t> motionClass(Id actor)const override;
    shs::Retirable movement(const shs::MoveRequest&)override;
    shs::Retirable enter(const shs::InteractionRequest&)override;
    shs::Retirable leave(const shs::InteractionRequest&)override;
    shs::Retirable reaction(const shs::ReactionRequest&,Job retainedNativeChild)override;
    bool setMotion(Id actor,std::uint32_t mode)override;
    bool preReaction(Id actor)override;
    bool resultDirty(Id actor)override;
    bool restore(std::string_view variant,const shs::LiveObject& exactVariant,
                 std::string_view base,const shs::LiveObject& exactBase,std::uint32_t layer)override;

private:
    class Script;
    using Record=PeepSceneRecords::Record;
    SofaStockHost(shs::ProfileRef,b84::motion::ClassicStockMover,ClassicSceneRegistry,
                  LiveDoors&,shtick::WorldTick&,Audio,Animation,b84::rebuild::ReactionScorer*);
    Id actorId()const noexcept{return records_.find("neighbor")->id;}
    static std::optional<b84::motion::ClassicStockTarget> target(const Record&);
    const Record* live(const shs::LiveObject&,bool active)const noexcept;
    Job approach(b84::motion::StockNeighborGoal);
    std::shared_ptr<door_timing::UseTimingJob> timedUse(std::string_view,Id,const shs::BoundAction&);
    bool exactRoute(const shs::MoveRequest&)const;
    shs::ProfileRef profile_;
    b84::motion::ClassicStockMover actor_;
    ClassicSceneRegistry records_;
    LiveDoors& doors_;
    shtick::WorldTick& world_;
    b84::rebuild::ReactionScorer scorer_;
    b84::rebuild::ReactionScorer* campaignScorer_; // owned by the longer-lived ShowcaseCampaign
    Audio audio_;
    Animation visuals_;
    PaperCount paperReader_{};
    std::weak_ptr<Script> script_;
    std::weak_ptr<door_timing::ActorJob> beerApproach_,beerWalk_;
    enum class Once { armed, pending, spent };
    Once microwave_=Once::armed;
    std::optional<shs::LiveObject> latchedMicrowave_;
    bool acceptMicrowave(bool interruptBeer);
    std::weak_ptr<shtick::TickActor> scheduled_;
    std::optional<shs::LiveObject> used_{};
    shs::episodes::Sofa state_{};
    std::shared_ptr<const shs::RuntimeOutcome> pending_{};
    std::string_view fault_{},topic_{};
    bool context80_=false;
    std::uint32_t preludeCount_=0;
};
} // namespace nfh::rebuild

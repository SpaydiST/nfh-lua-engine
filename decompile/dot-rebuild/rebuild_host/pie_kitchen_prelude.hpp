#pragma once
#include "classic_scene_registry.hpp"
#include "live_doors.hpp"
#include "../rebuild_motion/classic_stock_mover.hpp"
#include "../rebuild_pie/pie_neighbor_script.hpp"
#include "../rebuild_result/reaction_scorer.hpp"
#include "../rebuild_tick/world_tick.hpp"

namespace nfh::rebuild {
// Diagnostic subset of 0x461940: ordinary loop, cream and both basin pranks.
// Reaction awards stay local. No campaign outcome is inferred.
class PieKitchenPrelude final : public door_timing::ActorJob {
public:
    enum class Phase { before, pie_approach, take, carrying_to_oven, put, cook, remove,
        carrying_to_cream, cream, eat, bathroom_approach, take_aftershave, take_grease,
        basin_approach, shave, grease_hair, return_to_shelf, give_aftershave, give_grease,
        returning_to_pie, shave_glue, shout, eat_foam, grow_hair, blocked };
    using Audio=std::function<void(std::optional<std::uint32_t>,std::string_view)>;
    struct Observation {
        Phase phase;
        b84::motion::StockNeighborSnapshot actor;
        std::int32_t state; // last dispatched branch, not the next program counter
        std::uint64_t completedCycles; // arrival at the pie following branch 12
        std::int32_t points, count;
        bool dirty;
        std::uint32_t presentationPreludes;
        b84::rebuild::tick::TimerState timers;
    };
    using Queue=door_timing::ActorJobQueue;
    using Id=door_timing::EntityId;
    static std::shared_ptr<PieKitchenPrelude> bind(const nfh::bnd::Archive&,const ClassicSceneRegistry&);
    bool canAttach(const ClassicSceneRegistry&,const LiveDoors&) const;
    // Only attach after the live registry and door table are in their final
    // RunSession storage. The preflight registry can be moved before then.
    bool attach(ClassicSceneRegistry&,LiveDoors&,b84::rebuild::tick::WorldTick&,Audio);
    bool canInstallGlue() const;
    bool canInstallGrease() const;
    bool canInstallFoam() const;
    Observation observation() const {
        return {phase_,mover_.snapshot(),state_.resume,cycles_,tricks_.scorer.score().progress,
                tricks_.scorer.distinctCount(),tricks_.scorer.score().dirty,preludes_,
                world_?world_->timers():b84::rebuild::tick::TimerState{}};
    }
    Id actorId() const noexcept {return actor_;}
    void setPose(const door_timing::Name& pose){(void)mover_.setScheduledPose(pose);}
    door_timing::Step run(Queue&,door_timing::TimingHost&) override;
private:
    using ScriptJob=b84::rebuild::pie::ScriptJob;
    using Timings=b84::rebuild::pie::ScriptTimings;
    using Record=ClassicSceneRegistry::Record;
    using Job=Queue::Job;
    struct TrickBinding {
        b84::rebuild::ReactionScorer scorer;
        door_timing::ResolvedAction shout, extra;
        std::uint32_t angryTime;
    };
    struct SwapTicket {
        Id id;
        std::uint64_t incarnation, baseIncarnation;
    };
    PieKitchenPrelude(b84::motion::ClassicStockMover mover,Id actor,Timings timings,TrickBinding tricks)
        :door_timing::ActorJob({0,1}),mover_(std::move(mover)),actor_(actor),timings_(std::move(timings)),
         tricks_(std::move(tricks)){}
    bool actorMatches(const door_timing::TimingHost&) const;
    bool at(const Record&) const;
    door_timing::Step blocked();
    Job approach(const ScriptJob&);
    Job leaf(const ScriptJob&);
    Job sequence(const std::vector<ScriptJob>&);
    Job dispatch(std::vector<Job>);
    std::optional<b84::rebuild::pie::Selection> choice(std::string_view product) const;
    bool validSwap(std::string_view product,const SwapTicket&,const door_timing::TimingHost&) const;
    bool held(std::string_view product,const door_timing::TimingHost&) const;
    Job reaction(const ScriptJob&);
    b84::motion::ClassicStockMover mover_;
    Id actor_;
    Timings timings_;
    TrickBinding tricks_;
    std::optional<SwapTicket> heldGlue_,heldGrease_;
    Audio audio_;
    b84::rebuild::tick::WorldTick* world_=nullptr;
    std::uint32_t preludes_=0;
    ClassicSceneRegistry* records_=nullptr;
    LiveDoors* doors_=nullptr;
    b84::rebuild::pie::ScriptState state_;
    Phase phase_=Phase::before;
    std::uint64_t cycles_=0;
};
}

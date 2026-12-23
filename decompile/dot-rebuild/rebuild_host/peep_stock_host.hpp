#pragma once
#include <set>
#include "../rebuild_modpath/mod_path_actors.hpp"
#include "host_session.hpp"
#include "live_doors.hpp"
#include "peep_scene_records.hpp"
#include "../rebuild_motion/stock_peep_neighbor.hpp"
#include "../rebuild_result/peep_glue_reaction.hpp"
#include "../rebuild_result/peep_stock_neighbor.hpp"
#include "../rebuild_result/peep_stock_object_jobs.hpp"
#include "../rebuild_result/peep_fartbag_reaction.hpp"
#include "../rebuild_result/peep_terminal.hpp"
#include "../rebuild_peep_antenna/peep_antenna.hpp"
#include "../rebuild_peep/microwave_runtime.hpp"
#include "../rebuild_tick/world_tick.hpp"

namespace nfh::rebuild {
namespace psn=b84::rebuild::peep_neighbor;
namespace ptick=b84::rebuild::tick;
namespace pat=b84::rebuild::peep_antenna;
namespace pmw=nfh84::peep::microwave;

class PeepStockHost final : public psn::GlueReactionRuntime, public psn::StockSofaRuntime,
                            public psn::FartbagReactionRuntime {
public:
    using Id=door_timing::EntityId;
    using Job=door_timing::ActorJobQueue::Job;
    using AudioSink=std::function<void(std::optional<std::uint32_t>,std::string_view)>;
    using AnimationSink=std::function<void(const door_timing::AnimationActivation&)>;
    struct Observation {
        b84::motion::StockNeighborSnapshot actor;
        std::int32_t points, count;
        bool liveGlue, dirty;
        std::optional<psn::Status> scriptStatus;
        bool microwavePending;
        std::uint32_t microwaveSafeChecks, microwavePlanChecks, microwaveDispatches, scriptState;
    };
    struct Row {
        psn::GlueEventKind kind;
        std::uint32_t frame;
        std::optional<std::string> room;
        b84::routing::Point position;
    };

    static std::unique_ptr<PeepStockHost> bind(const HostSession& session,LiveDoors& doors,
        ptick::WorldTick& world,const b84::rebuild::startup::PeepLiveActionTimings& timing,
        std::optional<b84::rebuild::UserData> checkedProfile={},
        AudioSink audio={},const std::optional<std::filesystem::path>& rebuiltProfileDirectory={},AnimationSink animation={},
        bool timeLimitEnabled=true);

    ptick::WorldTick::ActorRef schedule();
    // Actors with a route from modloader.bnd, and why a route was refused.
    const modpath::Cast& modCast() const noexcept {return mod_;}
    door_timing::Name name(Id) const;
    door_timing::Name animation(Id) const;
    void setAnimation(Id,const door_timing::Name&);
    bool canInstall(PeepSceneRecords::Trap trap,std::string_view room) const noexcept {
        return recipes_.find(PeepSceneRecords::variantName(trap))!=recipes_.end() && records_.canInstall(trap,room);
    }
    bool install(PeepSceneRecords::Trap trap,std::string room,b84::routing::Point point) {
        if(!canInstall(trap,room) || !records_.placeVariant(trap,std::move(room),point))return false;
        if(animation_){
            const auto name=PeepSceneRecords::variantName(trap);
            const auto key=PeepSceneRecords::toName(name);
            animation_({key,u"ms",0});
            const auto& pose=records_.find(name)->animation;
            if(pose && pose!=u"ms")animation_({key,pose,0});
        }
        return true;
    }
    Observation observation() const;
    std::string_view neighborTopic() const noexcept {return topic_;}
    std::vector<PeepSceneRecords::Record> drawRecords() const;
    std::optional<bool> activeObject(std::string_view name) const noexcept {
        const auto* record=records_.find(name);
        if(!record)for(const auto& extra:mod_.actors)if(extra->name()==name)return extra->visible();
        return record?std::optional{record->active}:std::nullopt;
    }
    std::uint64_t generation(std::string_view name) const noexcept {
        const auto* record=records_.find(name);return record?record->incarnation:0;
    }
    const std::vector<Row>& log() const noexcept {return log_;}
    void pollBehaviors();
    std::int32_t evaluateTerminal(std::int32_t previous,
        const std::optional<b84::rebuild::PeepTerminalActor>& woody);
    void finishTerminal(std::int32_t mode);
    const b84::rebuild::PeepTerminalReport* terminalReport() const noexcept {
        return terminal_ && terminal_->report()?&*terminal_->report():nullptr;
    }

    std::optional<psn::GlueIdentity> activeGlue() const override;
    std::optional<psn::ComboObservation> combo() const override;
    Job makeUse(const psn::GlueUse&) override;
    std::optional<psn::SofaPosition> observeActor(Id) const override;
    std::optional<psn::SofaMarker> ordinarySofa() const override;
    std::optional<psn::SofaMarker> fartbagSofa() const override;
    std::optional<psn::FartbagSofaPair> sofaPair() const override;
    Job makeApproach(Id,const psn::SofaMarker&) override;
    bool setActorPosition(Id,const psn::SofaPosition&,const psn::SofaPosition&) override;
    void setActorBit4(Id,bool) override;
    bool deactivateGlue(psn::GlueIdentity identity) override {
        return records_.retireGlue(identity.object,identity.incarnation);
    }
    void emit(const psn::GlueEvent&) override;
    std::uint32_t reactionPreludes() const noexcept {return preludes_;}
    void emit(const psn::FartbagEvent&) override;
    bool restoreOrdinarySofa(const psn::FartbagSofaPair&) override;

private:
    using Index=nfh84::assets::ObjectIndex;
    using Timings=b84::rebuild::startup::PeepLiveActionTimings;
    class Antenna final : public pat::Runtime {
    public:
        explicit Antenna(PeepStockHost& host):host_(host){}
        std::optional<bool> baseActive() const override;
        std::optional<pat::Target> activeTwisted() const override;
        std::optional<pat::ActorPosition> actorPosition(Id) const override;
        std::optional<pat::Combo> combo() const override;
        bool setMoveMode(Id,std::uint8_t) override;
        Job approach(Id,const pat::Target&,pat::Point) override;
        bool restoreBase(const pat::Target&,std::int32_t) override;
        void emit(const pat::Event&) override;
    private:
        PeepStockHost& host_;
    };
    class Microwave final : public pmw::Runtime {
    public:
        explicit Microwave(PeepStockHost& host):host_(host){}
        std::optional<pmw::Identity> activeDirty() const override;
        std::optional<pmw::MotionFacts> motion(Id,pmw::Identity) const override;
        std::optional<pmw::Combo> combo() const override;
        Job makeMovement(const pmw::Move&) override;
        std::shared_ptr<door_timing::UseTimingJob> makeUse(const pmw::Use&) override;
        bool restoreMicrowave(pmw::Identity) override;
        void emit(const pmw::Notice&) override;
    private:
        PeepStockHost& host_;
    };
    PeepStockHost(PeepSceneRecords records,b84::motion::StockPeepNeighbor actor,Index local,Index generic,
                  const LevelResources& stage,LiveDoors& doors,ptick::WorldTick& world,const Timings& timing,
                  std::optional<pat::Profile> profile,bool microwaveTrigger)
        : records_(std::move(records)), actor_(std::move(actor)), local_(std::move(local)),
          generic_(std::move(generic)), doors_(doors), world_(world), timing_(timing),
          scorer_(stage.tricks), defaultCombo_(stage.layout.angryTime), sofa_(actorId(),*this),
          antenna_(*this), antennaProfile_(std::move(profile)), microwave_(*this),
          nearMicrowave_(microwaveTrigger) {}
    Id actorId() const noexcept {return records_.find("neighbor")->id;}
    psn::StockPeepJob::Observe observations();
    Job resolve(const psn::Request&);
    Job approach(b84::motion::StockNeighborGoal);
    Job useNamed(std::string_view target,std::string_view action);
    void extendCombo(std::uint32_t,bool);
    void postAudio(std::optional<std::uint32_t> event,std::string_view file={}) const {if(audio_)audio_(event,file);}
    void postRestoredAnimation(std::string_view name) const {
        if(animation_)animation_({PeepSceneRecords::toName(name),u"ms",0});
    }

    static constexpr Id firstModId=900;
    modpath::Actor* modActor(Id id) const noexcept {
        return id>=firstModId && id-firstModId<mod_.actors.size()?mod_.actors[id-firstModId].get():nullptr;
    }
    modpath::Cast mod_;
    std::set<std::string,std::less<>> recipes_;
    PeepSceneRecords records_;
    b84::motion::StockPeepNeighbor actor_;
    Index local_,generic_;
    LiveDoors& doors_;
    ptick::WorldTick& world_;
    Timings timing_;
    b84::rebuild::ReactionScorer scorer_;
    std::uint32_t defaultCombo_;
    psn::SofaUsage sofa_;
    Antenna antenna_;
    std::optional<pat::Profile> antennaProfile_;
    Microwave microwave_;
    pmw::OnceNear nearMicrowave_;
    std::uint32_t microwaveSafeChecks_=0,microwavePlanChecks_=0,microwaveDispatches_=0;
    bool actorBit4_=false;
    std::uint32_t preludes_=0;
    std::string topic_;
    std::weak_ptr<psn::StockPeepJob> script_;
    std::vector<Row> log_;
    std::optional<b84::rebuild::PeepTerminal> terminal_;
    std::optional<b84::rebuild::UserData> profile_;
    std::optional<std::filesystem::path> rebuiltProfileDirectory_;
    AudioSink audio_;
    AnimationSink animation_;
};
}

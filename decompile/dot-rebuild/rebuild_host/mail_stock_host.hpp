#pragma once
#include "classic_scene_registry.hpp"
#include "host_session.hpp"
#include "live_doors.hpp"
#include "../rebuild_mail/mail_behaviors.hpp"
#include "../rebuild_motion/classic_stock_mover.hpp"
#include "../rebuild_tick/world_tick.hpp"

namespace nfh::rebuild {
namespace mail=nfh84::mail;
namespace mtick=b84::rebuild::tick;

class MailStockHost final : public mail::BehaviorRuntime {
public:
    using Id=door_timing::EntityId;
    using Job=door_timing::ActorJobQueue::Job;
    using Audio=std::function<void(std::optional<std::uint32_t>,std::string_view)>;
    using Animation=std::function<void(const door_timing::AnimationActivation&)>;
    struct Observation {
        b84::motion::StockNeighborSnapshot actor;
        nfh84::episodes::Mail state;
        mail::Fault fault;
        std::int32_t points, count;
    };
    static std::unique_ptr<MailStockHost> bind(const HostSession&,LiveDoors&,mtick::WorldTick&,Audio={},Animation={},
                                               b84::rebuild::ReactionScorer* campaignScorer=nullptr);
    mtick::WorldTick::ActorRef schedule();
    std::optional<b84::rebuild::GateObject> scriptObject(const door_timing::Name&) const;
    bool routeBehavior(Id recipient,const door_timing::Name& message,
                       const door_timing::Name& target,std::uint32_t flags);
    door_timing::Name name(Id) const;
    door_timing::Name animation(Id) const;
    void setAnimation(Id,const door_timing::Name&);
    Observation observation() const;
    std::string_view neighborTopic() const noexcept {return topic_;}
    std::vector<PeepSceneRecords::Record> drawRecords() const;
    std::uint64_t generation(std::string_view name) const noexcept;
    const mail::Profile& profile() const noexcept {return profile_;}

    mail::SharedDescriptor sharedDescriptor(mail::SharedTrick) const noexcept override;
    std::optional<mail::Record> observe(std::string_view) const override;
    std::optional<mail::Motion> motionFor(Id,mail::SharedTrick,mail::Identity) const override;
    Job makeBehaviorMove(const mail::BehaviorMove&) override;
    bool arrived(const mail::BehaviorMove&) const override;
    bool removeSoap(Id,mail::SharedTrick,mail::Identity) override;
    Job makeApproach(const mail::ContactRequest&) override;
    bool atContact(const mail::ContactRequest&) const override;
    std::shared_ptr<door_timing::UseTimingJob> makeUse(const mail::UseRequest&) override;
    Job makeEnter(const mail::UseRequest&) override;
    bool entered(const mail::UseRequest&) const override;
    bool restore(const mail::RestoreRequest&) override;
    bool setMotionMode(Id,std::uint32_t) override;
    bool setContext80ToOne(Id) override;
    std::optional<mail::Combo> combo() const override;
    void emit(const mail::Notice&) override;
    std::uint32_t reactionPreludes() const noexcept {return preludes_;}
    bool canInstall(const mail::Recipe&,std::string_view) const noexcept;
    bool install(const mail::Recipe&,std::string_view);
    bool canPlaceFloorSoap(std::string_view,b84::routing::Point) const noexcept;
    bool placeFloorSoap(std::string_view,b84::routing::Point);

private:
    using Record=PeepSceneRecords::Record;
    MailStockHost(mail::Profile profile,b84::motion::ClassicStockMover mover,ClassicSceneRegistry records,
                  LiveDoors& doors,mtick::WorldTick& world,Audio audio,Animation visuals,b84::rebuild::ReactionScorer* campaignScorer)
        :profile_(std::move(profile)),actor_(std::move(mover)),records_(std::move(records)),
         doors_(doors),world_(world),scorer_(profile_.allAuthoredTricks()),campaignScorer_(campaignScorer),
         audio_(std::move(audio)),visuals_(std::move(visuals)){}
    Id actorId() const noexcept {return records_.find("neighbor")->id;}
    const Record* live(mail::Identity,bool active) const noexcept;
    static std::optional<b84::motion::ClassicStockTarget> target(const Record&);
    std::optional<b84::motion::StockNeighborGoal> behaviorGoal(const mail::BehaviorMove&) const;
    Job approach(b84::motion::StockNeighborGoal);
    std::shared_ptr<door_timing::UseTimingJob> timedUse(mail::Identity,const mail::TimedAction&,bool active);
    b84::rebuild::ReactionScorer& scorer() noexcept {return campaignScorer_?*campaignScorer_:scorer_;}
    const b84::rebuild::ReactionScorer& scorer() const noexcept {return campaignScorer_?*campaignScorer_:scorer_;}
    mail::Profile profile_;
    b84::motion::ClassicStockMover actor_;
    ClassicSceneRegistry records_;
    LiveDoors& doors_;
    mtick::WorldTick& world_;
    b84::rebuild::ReactionScorer scorer_;
    b84::rebuild::ReactionScorer* campaignScorer_;
    Audio audio_;
    Animation visuals_;
    std::array<std::optional<nfh84::config::NearObjectOnce>,5> watches_;
    std::string topic_;
    std::weak_ptr<mail::StockScript> script_;
    mail::OnceNear mum_{profile_,mail::SharedTrick::mum};
    mail::OnceNear microwave_{profile_,mail::SharedTrick::microwave};
    mail::OnceNear toiletSoap_{profile_,mail::SharedTrick::toiletSoap};
    mail::OnceNear kitchenSoap_{profile_,mail::SharedTrick::kitchenSoap};
    mail::OnceNear clogged_{profile_,mail::SharedTrick::toilet};
    std::weak_ptr<door_timing::ActorJob> approachOwner_,walkLeaf_;
    std::optional<mail::Identity> used_;
    bool context80_=false;
    std::uint32_t preludes_=0;
};
}

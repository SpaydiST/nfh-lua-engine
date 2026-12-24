#pragma once
#include "actor_lab.hpp"
#include "caught_presentation.hpp"
#include "host_session.hpp"
#include "scene_bindings.hpp"
#include "door_pair.hpp"
#include "ark_ledger.hpp"
#include "live_doors.hpp"
#include "peep_stock_host.hpp"
#include "mail_stock_host.hpp"
#include "sofa_stock_host.hpp"
#include "route_stock_host.hpp"
#include "pie_kitchen_prelude.hpp"
#include "../rebuild_start/live_action_duration.hpp"
#include "../rebuild_start/peep_startup.hpp"
#include "../rebuild_start/classic_woody_intro.hpp"
#include "../rebuild_loader/classic_container.hpp"
#include "../rebuild_result/showcase_campaign.hpp"
#include "../rebuild_motion/woody_hide.hpp"
#include "../rebuild_tick/world_tick.hpp"
#include "../rebuild_peep/peep_adapter.hpp"
#include "../rebuild_peep/container_flow.hpp"
#include "../rebuild_motion/interaction_reach.hpp"
#include <cstdint>
#include <functional>

namespace nfh::rebuild {
enum class TraceKind { stage_open, path_request, walk_update, door_pair_started, door_committed,
                       ark_open_started, ark_take_started, ark_surprise_started, ark_transfer, ark_finished,
                       combine_started, combine_committed, look_started, look_finished };
struct TraceRow {
    TraceKind kind;
    std::uint64_t update;
    std::optional<b84::routing::Point> position;
    std::uint32_t frame=0;
};
struct SceneActivation {
    std::uint32_t logicFrame;
    door_timing::AnimationActivation packet;
    std::uint64_t incarnation;
    bool reverseDoorEnter=false; // Presentation-only treatment of an exhausted short clip.
};
struct SceneSoundRequest {
    std::uint32_t logicFrame;
    std::optional<std::uint32_t> event;
    std::string exactMusic;
    // World::random draw taken when the event was posted (438550 asks for
    // range(family size) at that moment, also for one-member families).
    std::uint32_t roll=0;
};
// One owner for developer UI and deterministic CLI. Ownership and commands are
// shared; this deliberately does not pretend to run the full World update.
class RunSession {
public:
    explicit RunSession(const std::filesystem::path& data,bool enforceTerminal=false,
                        std::optional<std::filesystem::path> rebuiltProfileDirectory={})
        : host_(data),enforceTerminal_(enforceTerminal),
          rebuiltProfileDirectory_(std::move(rebuiltProfileDirectory)) {}
    RunSession(const RunSession&) = delete;
    RunSession& operator=(const RunSession&) = delete;

    const HostSession& data() const noexcept { return host_; }
    const ActorLab* actor() const noexcept {
        if(caught_ && caught_->delivered())return &caught_->player();
        return actor_&&!inDoorPair()?&*actor_:nullptr;
    }
    const SceneBindings* bindings() const noexcept { return bindings_?&*bindings_:nullptr; }
    const std::vector<TraceRow>& trace() const noexcept { return trace_; }
    const std::vector<SceneActivation>& activations() const noexcept {return activations_;}
    // Older entries already gone from the front of activations().
    std::size_t activationsDropped() const noexcept {return activationsDropped_;}
    const std::vector<SceneSoundRequest>& soundRequests() const noexcept {return audioRequests_;}
    // Unique to the native nocombine input context, not a generic action failure.
    void recordPointerRejection() { captureAudio(std::nullopt,"sfx/illegal.wav"); }
    // Frozen logical data; neither composes pixels nor advances a frame clock.
    std::vector<PeepSceneRecords::Record> drawRecords() const;
    std::pair<door_timing::Name,door_timing::Name> hostedActor(door_timing::EntityId id) const; // name and pose
    // Only the visual host waits for a GUI acknowledgment. Offline callers
    // and isolated probes have no GUI and continue to start already ready.
    enum class IntroGate { immediate, waitForPresentation };
    OpenStage openStage(const std::string& id,bool timeLimitEnabled=true,
                        IntroGate gate=IntroGate::immediate);
    bool episodeIntroPending() const noexcept {return pendingIntro_;}
    bool pollEpisodeIntro(std::uint64_t serial,std::uint32_t now);
    bool acknowledgeEpisodeIntro(std::uint64_t serial);
    // Explicit isolated build slice. Never adds a campaign row or writes a score.
    OpenStage openDiagnosticPie();
    bool isPieDiagnostic() const noexcept {return pieRecords_.has_value();}
    std::optional<PieKitchenPrelude::Observation> pieNeighbor() const {
        return pieStock_?std::optional{pieStock_->observation()}:std::nullopt;
    }
    // Anything Woody was ordered to do, including the walk to it.
    bool orderPending() const noexcept { return commandPending(); }
    bool inspectRoom(const std::string& name) { return !commandPending() && host_.inspectRoom(name); }
    bool clickWalk(b84::routing::Point,FloorPace pace=FloorPace::walk);
    bool edgeWalk(bool right);
    bool walkToInteraction(std::string_view object);
    // Developer named command for the single-actor, verified Peep profile.
    // This is not a GUI hit test or a path search through invisible doors.
    bool useNamedDoor(std::string_view departure);
    // Adjacent room-only route, not invoking the object's default click.
    // For Peep, this can traverse the authored anc/fro link even though the
    // same object's ordinary default command is `end`, not `goto`.
    bool routeToAdjacentRoom(std::string_view room,FloorPace pace=FloorPace::walk);
    // Door animations may temporarily hide the player's sprite. That does
    // not end the enclosing interaction or switch off the World's slow bed.
    bool playerSneaking() const noexcept {
        return actor_ && actor_->actor() && actor_->actor()->mode==b84::motion::MoveMode::sneak;
    }
    bool inDoorPair() const noexcept { return door_ && (door_->started || door_->reversing); }
    // Normal world input can pick a target during a door job even though
    // actor() deliberately hides Woody between the paired animations.
    std::string_view worldPointerRoom() const noexcept {
        if(inDoorPair())return {};
        const auto* live=actor();
        return live && live->actor()?std::string_view{live->room()}:std::string_view{};
    }
    bool doorCommandPending() const noexcept { return door_.has_value(); }
    bool doorStands(std::string_view name,std::string_view room) const noexcept { return liveDoors_ && liveDoors_->active(name,room); }
    bool doorBusy(std::string_view name) const noexcept { return liveDoors_ && liveDoors_->busy(name); }
    bool useNamedArk();
    bool useClassicContainer(std::string_view target);
    bool useNamedHideout();
    // A singleuse item: clicking it in the inventory uses it where Woody stands.
    bool directItem(std::string_view item) const noexcept {return routeStock_ && routeStock_->directRecipe(item);}
    bool useItem(std::string_view item);
    b84::motion::HidePhase hidePhase() const noexcept {return hideState_.phase();}
    bool lookCommandPending() const noexcept {return look_.has_value();}
    std::string_view activeWrongThought() const noexcept {
        return look_ && look_->visible && look_->kind==LookState::Kind::wrongText && !terminalReport()?
               std::string_view{look_->wrongKey}:std::string_view{};
    }
    std::string_view activeLookDescription() const noexcept {
        return look_ && look_->visible && look_->kind==LookState::Kind::description && !terminalReport()?
               std::string_view{look_->contact.object}:std::string_view{};
    }
    bool hideCommandPending() const noexcept {return hideJob_.has_value();}
    bool arkCommandPending() const noexcept { return arkJob_ || classicBox_ || routeBox_; }
    int heldItem(std::string_view key) const noexcept;
    // Stages whose neighbor follows neighbor_path.json.
    const RouteStockHost* routeStage() const noexcept {return routeStock_.get();}
    bool useRouteContainer(std::string_view target);
    bool isHideout(std::string_view name) const noexcept;
    const door_timing::Name& arkPose() const noexcept { return arkPose_; }
    bool combineNamed(std::string_view target,std::string_view item);
    bool useNamedAntenna();
    bool combineCommandPending() const noexcept { return combineJob_.has_value()||classicInstall_.has_value(); }
    struct InstalledBinoculars { std::string room; b84::routing::Point point; };
    const std::optional<InstalledBinoculars>& installedBinoculars() const noexcept { return installed_; }
    std::optional<PeepStockHost::Observation> stockNeighbor() const {
        return stock_?std::optional{stock_->observation()}:std::nullopt;
    }
    // Level actors that follow data/modloader.bnd; null outside Peep.
    const modpath::Cast* modCast() const noexcept {return stock_?&stock_->modCast():nullptr;}
    std::optional<MailStockHost::Observation> mailNeighbor() const {
        return mailStock_?std::optional{mailStock_->observation()}:std::nullopt;
    }
    std::optional<SofaStockHost::Observation> sofaNeighbor() const {
        return sofaStock_?std::optional{sofaStock_->observation()}:std::nullopt;
    }
    std::string neighborTopic() const {
        if(stock_)return std::string(stock_->neighborTopic());
        if(routeStock_)return std::string(routeStock_->neighborTopic());
        if(mailStock_)return std::string(mailStock_->neighborTopic());
        if(sofaStock_)return std::string(sofaStock_->observation().topic);
        return {}; // The diagnostic Pie script does not use this HUD.
    }
    std::optional<bool> activeSofaObject(std::string_view name) const {
        const auto record=sofaStock_?sofaStock_->object(name):std::nullopt;
        return record?std::optional{record->active}:std::nullopt;
    }
    std::optional<bool> activeMailObject(std::string_view name) const {
        const auto record=mailStock_?mailStock_->observe(name):std::nullopt;
        return record?std::optional{record->active}:std::nullopt;
    }
    const std::vector<PeepStockHost::Row>* reactionTrace() const noexcept {return stock_?&stock_->log():nullptr;}
    std::optional<bool> activePeepObject(std::string_view object) const noexcept {
        return stock_?stock_->activeObject(object):std::nullopt;
    }
    const b84::rebuild::PeepTerminalReport* terminalReport() const noexcept {
        return stock_?stock_->terminalReport():classicCampaign_?classicCampaign_->report():nullptr;
    }
    // The logical report blocks input immediately. Only the second terminal
    // boundary permits stopping the world and presenting the result dialog.
    bool resultReady() const noexcept {return terminalReport() && (!caught_ || caught_->finished());}
    bool caughtPresentationActive() const noexcept {
        return caught_ && caught_->delivered() && !caught_->finished();
    }
    void seedPresentation(std::uint32_t seed) noexcept {if(!caught_)worldRandom_.seed(seed);}
    std::optional<b84::motion::MotionTick> advanceWalkOnce();
    // Advance a ready world, even while the player has no queued jobs.
    // A logic tick need not emit a player movement receipt.
    std::optional<b84::motion::MotionTick> advanceScene();
    void enableWalkPacer(std::uint32_t now) { pacer_.emplace(now); }
    void disableWalkPacer() noexcept { pacer_.reset(); }
    bool walkPacerEnabled() const noexcept { return pacer_.has_value(); }
    std::uint32_t pendingWalkMs(std::uint32_t now) const noexcept {
        return pacer_?pacer_->pending_ms(now):1u;
    }
    const b84::rebuild::tick::TimerState& sceneTimers() const noexcept { return walkWorld_.timers(); }
    std::uint32_t sceneFrame() const noexcept { return walkWorld_.frame(); }
    const b84::rebuild::ScriptQueue& scriptQueue() const noexcept { return walkWorld_.scripts(); }
    std::uint64_t sceneSerial() const noexcept {return sceneSerial_;}
    bool startupPending() const noexcept { return startup_pending_; }
    // One 0x4e7990 non-snap packet at its actual enabled intro tick.
    // The archive catalog plus this player's best results, for the menus.
    // Only levels this host can open take a saved rank. Throws UserDataError.
    b84::rebuild::Catalog progressCatalog() const;
    std::optional<std::uint32_t> introFocusFrame() const noexcept { return introFocusFrame_; }
    // How many neighbour reactions have begun in this scene (0x47b350).
    std::uint32_t reactionPreludes() const noexcept {
        return routeStock_?routeStock_->reactionPreludes():stock_?stock_->reactionPreludes():mailStock_?mailStock_->reactionPreludes():
               sofaStock_?sofaStock_->reactionPreludes():0u;
    }
    std::optional<b84::rebuild::startup::ClassicIntroSnapshot> classicWoody() const {
        return classicIntro_?std::optional{classicIntro_->snapshot()}:std::nullopt;
    }

    std::optional<b84::motion::MotionTick> pollWalk(std::uint32_t now);
    // Live and test callers must resolve the observed facts and acknowledge
    // real completion of approach/actions. Requests returned by this seam
    // aren't automatically applied to the world, inventory, sound, or score.
    std::optional<nfh84::peep::Result> submitPeep(nfh84::peep::InputEvent);
    // Requests only: the host must observe/apply inventory events and
    // animation completions before they may affect the rest of the world.
    std::optional<nfh84::peep::ark::Result> openPeepArk(const nfh84::peep::ark::Access&);
    std::optional<nfh84::peep::ark::Result> advancePeepArk(
        nfh84::peep::ark::Signal, const std::optional<nfh84::peep::ark::Contents>& = std::nullopt);

    nfh84::peep::RecipeSet peepRecipeSet() const noexcept {
        return peep_?peep_->recipeSet():nfh84::peep::RecipeSet::none;
    }
    // Static authored contact is not proof doors are passable or an actor is
    // currently close enough. A scope conflict returns no geometry.
    std::optional<b84::motion::StaticReach> authoredReach(std::string_view target,
                                                         std::string_view actor) const;



private:
    friend struct DiagnosticActionQuery;
    friend struct WorldPointer;
    // Keep only values across room changes: no media, DOM, or stale action pointers.
    struct PointerRoute {
        std::vector<std::string> rooms;
        std::size_t next=1;
        std::optional<b84::routing::Point> floor;
        std::optional<b84::routing::Point> combineHotspot;
        std::string object,item;
        std::uint64_t incarnation=0;
        FloorPace pace=FloorPace::walk;
        bool audible=false; // owner +15 of the order behind this route
    };
    std::optional<PointerRoute> pointerRoute_;
    struct DoorPointer {
        enum class Kind { floor, room, object, item };
        Kind kind;
        std::string room,object,item;
        b84::routing::Point local;
        std::uint64_t incarnation;
        FloorPace pace;
        bool reverse=false;
        b84::routing::Point hotspot{};
        bool running=false; // already the queued order, waiting for its LeaveJob
        std::shared_ptr<DoorPointer> replaces{}; // the running order this one interrupts
    };
    std::optional<DoorPointer> doorPointer_,protectedPointer_;
    // One protected Woody UseJob: 47351a (lookat), 4404ba (declinetext) or
    // 4404e4 (decline, no text). Only the first is dismissible.
    struct LookState {
        enum class Kind { description, wrongText, decline };
        b84::motion::AuthoredApproach contact;
        door_timing::ResolvedAction definition;
        std::uint64_t incarnation;
        bool childQueued=false,visible=false;
        Kind kind=Kind::description;
        std::string wrongKey{}; // Name of the authored wrong="true" combination.
        std::weak_ptr<door_timing::ActorJob> approach{},thought{};
        std::optional<std::string> beforeThought{};
    };
    std::optional<LookState> look_;
    std::optional<LookState> prepareLook(std::string_view room,std::string_view target,
                                        std::uint64_t incarnation) const;
    bool queueLook(std::string_view target,std::uint64_t incarnation,FloorPace pace);
    void pushThoughtUse(door_timing::ActorJobQueue&);
    bool dismissibleLook() const noexcept;
    // combine.xml as LevelScript::onCombine sees it. An authored pair the
    // host cannot install is neither accepted nor refused.
    struct AuthoredCombination {
        std::string name;
        bool wrong;
        std::vector<std::string> ingredients;
    };
    std::vector<AuthoredCombination> combinations_;
    std::optional<door_timing::ResolvedAction> declineUse_,declineTextUse_;
    void loadRefusals();
    // nullopt: not refused. Empty: no such pair, a silent decline.
    std::optional<std::string_view> refusal(std::string_view target,std::string_view item) const;
    std::optional<LookState> prepareRefusal(std::string_view room,std::string_view target,
                                            std::uint64_t incarnation,std::string_view item) const;
    bool queueObjectThought(std::optional<LookState>(*)(const RunSession&,const LookState&,std::string_view),
                            LookState,std::string_view item,FloorPace);
    bool queueRefusal(std::string_view target,std::uint64_t incarnation,std::string_view item,FloorPace);
    bool queueFloorRefusal(std::string_view item,FloorPace pace,bool arrived);
    bool canFloorSoap(std::string_view room,std::string_view item,b84::routing::Point) const noexcept;
    bool queueFloorSoap(std::string_view item,b84::routing::Point,FloorPace);
    // The recipe that fits now, else one whose moment has passed.
    const RouteStockHost::Recipe* routeRecipe(std::string_view target,std::string_view item,bool floor) const;
    bool combineRoute(std::string_view target,std::string_view item);
    bool startItem(std::string_view item);
    RouteStockHost::Woody woodyPlace() const;
    bool stageOwned() const noexcept {return stock_ || mailStock_ || sofaStock_ || routeStock_;}
    void continuePointerRoute();
    bool replacePointerWalk(const std::function<bool()>& submit);
    struct OpenProbe {};
    // Copy only the loaded archive/catalog/inspection snapshot and settings,
    // never actor queues, leases, mutable ledgers or callbacks from the live run.
    RunSession(const RunSession& live,OpenProbe)
        : host_(live.host_),enforceTerminal_(live.enforceTerminal_),
          rebuiltProfileDirectory_(live.rebuiltProfileDirectory_) {}
    std::set<std::string> verifiedStages_;
    bool editedPeep(const std::string& id) const;
    OpenStage openStageImpl(const std::string& id,std::optional<ClassicSceneRegistry> pieRecords,
                            std::shared_ptr<PieKitchenPrelude> pieStock={},
                            std::optional<b84::rebuild::UserData> peepProfile={},bool timeLimitEnabled=true,
                            IntroGate gate=IntroGate::immediate);
    bool pendingIntro_=false;
    std::optional<b84::rebuild::tick::LogicPacer> introPacer_;
    HostSession host_;
    std::optional<ClassicSceneRegistry> pieRecords_;
    std::shared_ptr<PieKitchenPrelude> pieStock_;
    using PieCanInstall=bool (PieKitchenPrelude::*)() const;
    struct PieInstallBinding {
        b84::motion::AuthoredApproach contact;
        door_timing::ResolvedAction definition;
        nfh84::classic_container::Item ingredient;
        std::string_view product; // static PieStock recipe literal
        PieCanInstall permitted;
    };
    struct PieInstallTicket {
        std::size_t binding;
        std::uint64_t scene;
        nfh84::classic_container::Identity base,product;
    };
    std::vector<PieInstallBinding> pieInstalls_;
    std::optional<PieInstallTicket> pieInstallTicket(std::size_t,std::string_view room) const;
    bool queuePieInstall(const PieInstallTicket&);
    bool enforceTerminal_;
    std::optional<std::filesystem::path> rebuiltProfileDirectory_;
    std::optional<ActorLab> actor_;
    std::optional<SceneBindings> bindings_;
    std::vector<TraceRow> trace_;
    std::vector<SceneActivation> activations_;
    std::size_t activationsDropped_=0;
    std::vector<SceneSoundRequest> audioRequests_;
    std::uint64_t updates_=0;
    std::uint64_t sceneSerial_=0;
    std::optional<b84::rebuild::tick::LogicPacer> pacer_;
    std::optional<nfh84::peep::Adapter> peep_;
    std::optional<nfh84::peep::ark::Flow> ark_;
    struct DoorState {
        b84::motion::AuthoredDoorLeg leg;
        DoorPair bound;
        ActorLab post;
        std::array<door_timing::Name,3> poses;
        bool started=false,committed=false,reversing=false;
        std::uint32_t effectiveStart=0;
        std::int32_t startOffset=0;
        std::array<door_timing::Name,3> saved{};
        std::shared_ptr<door_timing::ActorJob> owner;
        std::shared_ptr<door_timing::UseTimingJob> paired;
    };
    std::optional<DoorState> door_;
    bool reverseDoor();
    std::optional<LiveDoors> liveDoors_;
    struct ArkJobState {
        nfh84::peep::ark::Flow flow;
        enum class Phase { approach, opening, transferReady, taking, surprise, finalizing } phase=Phase::approach;
        std::array<door_timing::ResolvedAction,3> actions;
        std::array<door_timing::Name,3> poses;
        b84::motion::AuthoredApproach contact;
    };
    std::optional<ArkJobState> arkJob_;
    struct ClassicContainerEntry { nfh84::classic_container::Binding binding; std::uint32_t flags; door_timing::Name pose; };
    struct ClassicBoxState {
        ClassicContainerEntry entry;
        std::array<door_timing::Name,3> poses;
        std::shared_ptr<nfh84::classic_container::UseJob> child;
    };
    std::map<std::string,ClassicContainerEntry,std::less<>> classicBoxes_;
    std::optional<ClassicBoxState> classicBox_;
    std::shared_ptr<nfh84::classic_container::Ledger> classicLedger_;
    struct RouteBoxState {
        b84::motion::AuthoredApproach contact;
        std::array<door_timing::Name,3> poses;
        int stage=0; // 0 walking, 1 opened, 2 taking or surprised
    };
    std::optional<RouteBoxState> routeBox_;
    std::optional<ArkLedger> ledger_;
    std::optional<b84::rebuild::startup::PeepLiveActionTimings> liveTimings_;
    door_timing::Name arkPose_;
    struct CombineJobState {
        std::optional<nfh84::peep::Adapter> action;
        bool started=false;
        door_timing::ResolvedAction definition;
        std::array<door_timing::Name,3> poses;
        b84::motion::AuthoredApproach contact;
    };
    std::optional<CombineJobState> combineJob_;
    struct ClassicInstallState {
        b84::motion::AuthoredApproach contact;
        door_timing::ResolvedAction definition;
        std::array<door_timing::Name,3> poses;
        bool withItem=false,started=false;
    };
    std::optional<ClassicInstallState> classicInstall_;
    // Owner +15 (last argument of 472dc0) is 1 for an accepted use-with (440395),
    // a container (43f73b) and an unoccupied hideout (43f8bf). Interrupting such
    // an owner posts sfx/illegal.wav (473082); any other order goes silently.
    bool audibleOrder() const noexcept {
        return arkJob_ || classicBox_ || routeBox_ || (hideJob_ && hideJob_->entering) || (combineJob_ && combineJob_->action) ||
            (classicInstall_ && classicInstall_->withItem) || (pointerRoute_ && pointerRoute_->audible);
    }
    struct HideJobState {bool entering, started=false; std::array<door_timing::Name,3> poses;};
    struct Hideout {b84::motion::BoundWoodyHideout binding; b84::motion::HideObjectLive object;};
    std::vector<Hideout> hideouts_;
    bool selectHideout(std::string_view name);
    std::optional<b84::motion::BoundWoodyHideout> hideBinding_; // the one Woody uses or used last
    b84::motion::WoodyHideState hideState_;
    std::optional<b84::motion::HideObjectLive> hideObject_;
    std::optional<b84::motion::HideActorLive> hideActor_;
    std::optional<HideJobState> hideJob_;
    std::optional<InstalledBinoculars> installed_;
    bool commandPending() const noexcept { return look_ || door_ || arkJob_ || classicBox_ || routeBox_ || combineJob_ || classicInstall_ ||
        hideJob_ || hidePhase()!=b84::motion::HidePhase::free || terminalReport(); }
    // World queue must be destroyed before its callbacks, ledger and leases.
    std::optional<b84::rebuild::ShowcaseCampaign> classicCampaign_;
    std::unique_ptr<PeepStockHost> stock_;
    std::unique_ptr<MailStockHost> mailStock_;
    std::unique_ptr<SofaStockHost> sofaStock_;
    std::unique_ptr<RouteStockHost> routeStock_;
    std::optional<b84::rebuild::startup::ClassicWoodyIntro> classicIntro_;
    std::array<door_timing::Name,3> classicPoses_;
    // World+8c. 435810 has three callers in game.exe: event sounds, the
    // capture clip and Woody's idle gesture. All three draw from here.
    b84::rebuild::tick::WorldRandom worldRandom_;
    // The fallback job 444db0 appends to Woody's empty queue. It lives in its
    // own queue: an empty walker_ queue still means "ready for a command".
    b84::rebuild::timing::ActorJobQueue idleJobs_;
    mutable std::optional<std::pair<std::uint64_t,nfh84::assets::ObjectIndex>> doorDefs_; // of this scene
    bool startleWoody(const b84::rebuild::timing::Name& pose);
    std::optional<b84::rebuild::startup::WoodyDurations> idleTimes_;
    void bindIdle();
    void updateIdle();
    std::unique_ptr<CaughtPresentation> caught_;
    b84::rebuild::tick::WorldTick walkWorld_;
    b84::rebuild::tick::WorldTick::ActorRef walker_;
    std::optional<b84::motion::MotionTick> lastWalk_;
    b84::rebuild::timing::Name intro_pose_;
    std::optional<std::uint32_t> introFocusFrame_;
    bool startup_pending_=false;
    bool startup_context_normal_=false;
    bool armVerifiedIntro();
    bool armClassicIntro();
    void loadClassicContainers();
    void loadClassicHideout();
    void finishVerifiedIntro();
    // A single table for both the named commands and the developer menu.
    struct PeepRecipe { PeepSceneRecords::Trap trap; std::string_view target, item; };
    static constexpr std::array<PeepRecipe,6> peepRecipes{{
        {PeepSceneRecords::Trap::binoculars,"kit/binoculars","superglue"},
        {PeepSceneRecords::Trap::sofa,"lir/sofa","fartbag"},
        {PeepSceneRecords::Trap::microwave,"kit/microwave","egg"},
        {PeepSceneRecords::Trap::antenna,"lir/tv",{}},
        {PeepSceneRecords::Trap::ancySwitch,"demon",{}},
        {PeepSceneRecords::Trap::room2Overlay,PeepSceneRecords::overlaySource,{}}
    }};
    bool installNamed(PeepSceneRecords::Trap);
    bool combineClassic(std::string_view,std::string_view);
    template<class Stock,class Recipe> bool queueClassicInstall(Stock&,const Recipe&,
        const b84::motion::AuthoredApproach&,const door_timing::ResolvedAction&);
    template<class Ready,class Commit> bool queueBoundInstall(const b84::motion::AuthoredApproach&,
        const door_timing::ResolvedAction&,b84::routing::Point,bool withItem,Ready,Commit,bool walk=true);
    std::optional<DoorState> validatedDoor(std::string_view departure,bool roomRoute) const;
    std::optional<DoorState> prepareDoor(const nfh84::config::Room&,std::string_view departure,bool roomRoute) const;
    bool scheduleDoor(std::string_view departure,bool roomRoute,FloorPace pace=FloorPace::walk);
    bool interactionSneak_=false;

    void queueWalkJob();

    void append(TraceKind, std::optional<b84::routing::Point>);
    void captureAnimation(const door_timing::AnimationActivation&);
    void captureAudio(std::optional<std::uint32_t>,std::string_view={});
};
}

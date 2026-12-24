#pragma once
#include "classic_scene_registry.hpp"
#include "host_session.hpp"
#include "live_doors.hpp"
#include "../rebuild_modpath/route_program.hpp"
#include "../rebuild_motion/classic_stock_mover.hpp"
#include "../rebuild_result/reaction_scorer.hpp"
#include "../rebuild_tick/world_tick.hpp"
#include <set>

namespace nfh::rebuild {
// One stage owner for every house whose neighbor follows neighbor_path.json.
// Objects, actions, traps, contents and triggers come from the level's own
// files; the route comes from the player's data/modloader.bnd or, when that
// has none for the level, from the copy in rebuild_modpath/authored_routes.
// Peep, Sofa and Mail keep their own exact hosts.
class RouteStockHost final {
public:
    using Id=door_timing::EntityId;
    using Name=door_timing::Name;
    using Job=door_timing::ActorJobQueue::Job;
    using Audio=std::function<void(std::optional<std::uint32_t>,std::string_view)>;
    using Animation=std::function<void(const door_timing::AnimationActivation&)>;
    using Record=PeepSceneRecords::Record;
    using Items=std::map<std::string,std::int32_t,std::less<>>;
    struct Observation {
        b84::motion::StockNeighborSnapshot actor;
        std::string path;       // authored path being run
        int state=0;
        std::uint32_t loops=0;  // times the route came back to a path it had already run
        std::int32_t points=0,count=0;
    };
    // combine.xml: what Woody does to make `product` appear.
    struct Recipe {
        std::string target;     // placed object to click, or the room for a floor item
        std::string item;       // empty for a bare "use"
        std::string product;
        std::vector<std::string> consumed; // objects removed with the target
        std::vector<std::string> spent;    // items taken from Woody, one each
        std::string call;       // Hunter's dog whistle: an action of this actor, on any floor
        bool floor=false,trick=false;
        std::int32_t layer=1;
        std::string pose="ms";
    };
    // What the director of a lesson asks the screen for.
    struct Lesson {
        // 0x4388e0 keeps the camera on an actor (none lets go of it) and
        // takes the clicks meanwhile; 0x47b250 only turns it there once.
        struct Look { enum Who {none,woody,neighbor} who=none; bool keep=true; };
        std::string text;                      // name in the level's strings.xml, category "tutorial"
        std::optional<b84::routing::Point> mark; // the arrow, in house coordinates
        std::vector<Look> looks;
    };
    struct Woody { std::optional<std::string> room; b84::routing::Point point{}; bool hidden=false; };

    static std::unique_ptr<RouteStockHost> bind(const HostSession&,LiveDoors&,b84::rebuild::tick::WorldTick&,
        Audio,Animation,b84::rebuild::ReactionScorer* campaign,std::string& why);
    std::vector<b84::rebuild::tick::WorldTick::ActorRef> schedule();
    // World boundary, called by the session's TickHost.
    Name name(Id) const;
    Name animation(Id) const;
    void setAnimation(Id,const Name&);
    std::optional<b84::rebuild::GateObject> scriptObject(const Name&) const;
    std::int32_t hotspotX(const b84::rebuild::GateObject&,const Name& actor) const;
    bool hasNeighbor() const {return records_.find("neighbor")->active;}
    bool routeBehavior(Id recipient,const Name& message,const Name& target,std::uint32_t flags);
    void setWoodyReader(std::function<Woody()> reader) {woody_=std::move(reader);}
    // 0x447b70: a pet that notices him frightens Woody. False while he is busy.
    void setStartle(std::function<bool(const char16_t*)> act) {startle_=std::move(act);}
    // Presentation.
    Observation observation() const;
    // 4 while he uses a neighbor_hideout (Pig's bed): he sees nobody there.
    std::uint32_t actorFlags() const;
    std::string_view neighborTopic() const noexcept {return topic_;}
    const Lesson& lesson() const noexcept {return lesson_;}
    std::vector<Record> drawRecords() const;
    std::uint64_t generation(std::string_view name) const noexcept;
    const Record* record(std::string_view name) const noexcept {return records_.find(name);}
    std::uint32_t reactionPreludes() const noexcept {return preludes_;}
    const std::set<std::string>& tricksPlayed() const noexcept {return played_;}
    const std::vector<std::string>& notes() const noexcept {return notes_;}
    // Woody's side.
    const std::vector<Recipe>& recipes() const noexcept {return recipes_;}
    // <flag name="singleuse"/>: used from the inventory, on nothing. The first combination with it.
    const Recipe* directRecipe(std::string_view item) const noexcept;
    // Where `actor` stands to use the object, from its live placement.
    std::optional<b84::motion::StaticReach> reach(std::string_view object,std::string_view actor) const;
    bool canInstall(const Recipe&,std::string_view room) const;
    bool install(const Recipe&,std::string_view room,std::optional<b84::routing::Point> floor=std::nullopt);
    bool isContainer(std::string_view name) const;
    Items contents(std::string_view owner) const;
    std::int32_t held(std::string_view item) const;
    void takeAll(std::string_view container);
    void setPose(std::string_view object,const Name& pose);
    std::optional<door_timing::ResolvedAction> action(std::string_view object,std::string_view action,
                                                      std::string_view actor) const;
    // Every item any container of this level can hold.
    const std::vector<std::string>& itemNames() const noexcept {return items_;}

private:
    using Queue=door_timing::ActorJobQueue;
    using Host=door_timing::TimingHost;
    using Instruction=b84::route::Instruction;
    class Script;
    class Pet;
    class Aux;
    class Director;
    RouteStockHost(b84::motion::ClassicStockMover mover,ClassicSceneRegistry records,LiveDoors& doors,
                   b84::rebuild::tick::WorldTick& world,b84::rebuild::ReactionScorer own)
        :actor_(std::move(mover)),records_(std::move(records)),doors_(doors),world_(world),own_(std::move(own)){}
    void loadRules(std::string_view combine,std::string_view trigger);

    // Route interpreter: source/mod/second-neighbor/NeighborPathProgram.h.
    door_timing::Step step(Queue&,Host&);
    bool perform(const Instruction&,Queue&);
    bool flush(Queue&,int resume=0);
    void collect(Job job);
    bool runNow(Queue&,Job,int phase);
    void next() {phase_=0;++cursor_;}
    void enterLabel(std::size_t at);
    std::string value(std::string_view text) const;
    int number(std::string_view variable) const;
    void test(const Instruction&);
    static bool needsCompletedJobs(const Instruction&);
    bool variantEnter(const Instruction&) const;
    std::string approachObject(const Instruction&) const;
    Job make(const Instruction&,Id executor);

    // Jobs.
    Job sequence(std::vector<Job>,bool interruptible=false);
    Job effect(std::function<void(Host&)>);
    Job approach(std::string object,bool interruptible=true,std::vector<Job> then={},std::string room={});
    Job walk(std::string room);
    Job align(std::string object);
    Job use(Id executor,std::string object,std::string action,bool interruptible=false);
    Job enter(std::string object,std::string alternative);
    Job leave(std::string object);
    Job react(std::string trick,int anger,int mode,std::vector<Job> first={});
    Job prelude();
    Job replaceJob(std::string from,std::string to,int layer);
    void repair(std::vector<Job>& to,const std::string& object,const std::string& base);
    Job moveTo(b84::motion::StockNeighborGoal);

    // World changes.
    bool replace(std::string_view from,std::string_view to,int layer);
    bool remove(std::string_view);
    void syncDoor(std::string_view);
    bool place(std::string_view,std::string_view room,int layer);
    bool active(std::string_view) const;
    bool atObject(std::string_view) const;
    std::optional<b84::motion::ClassicStockTarget> target(std::string_view) const;
    int motionClass() const;
    std::string findPet(std::string_view room) const;
    void note(std::string text);

    // Neighbor events.
    bool neighborEvent(const std::string& message,const std::string& target,std::uint32_t flags);
    bool interrupt();
    void jump(int state,int checkpoint,std::string resume);
    std::optional<int> pathState(std::string_view path) const;
    std::string roomOf(const std::string& target,std::uint32_t flags) const;

    Id actorId() const noexcept {return records_.find("neighbor")->id;}
    b84::rebuild::ReactionScorer& scorer() noexcept {return campaign_?*campaign_:own_;}
    const b84::rebuild::ReactionScorer& scorer() const noexcept {return campaign_?*campaign_:own_;}
    const nfh84::assets::ActionDef* definition(std::string_view object,std::string_view action,std::string_view actor) const;
    std::string gfx(std::string_view object) const;

    b84::motion::ClassicStockMover actor_;
    ClassicSceneRegistry records_;
    LiveDoors& doors_;
    b84::rebuild::tick::WorldTick& world_;
    b84::rebuild::ReactionScorer own_;
    b84::rebuild::ReactionScorer* campaign_=nullptr;
    Audio audio_;
    Animation visuals_;
    std::function<Woody()> woody_;
    nfh84::assets::ObjectIndex objects_; // generic and level definitions as one table
    nfh84::assets::AnimationIndex anims_;
    nfh84::config::Layout layout_;
    std::vector<Recipe> recipes_;
    std::vector<std::string> singleUse_;
    std::map<std::string,std::string,std::less<>> bases_; // trap -> what it replaced
    std::map<std::string,Items,std::less<>> contents_;
    std::vector<std::string> items_;
    b84::route::Program program_;
    std::string levelId_;

    std::map<std::string,std::string,std::less<>> variables_;
    std::map<std::string,std::string,std::less<>> chosen_; // object -> variant its last `select` took
    std::size_t cursor_=0;
    int phase_=0,resume_=0,expected_=0;
    std::uint32_t waitUntil_=0;
    bool fresh_=true,finished_=false;
    std::vector<Job> batch_;
    std::string path_,entering_;
    std::map<std::string,std::uint32_t,std::less<>> visits_;
    std::uint32_t loops_=0;

    std::weak_ptr<door_timing::ActorJob> script_,walkLeaf_;
    std::optional<std::string> used_;
    std::string topic_;
    std::uint32_t preludes_=0;
    std::function<bool(const char16_t*)> startle_;
    std::set<std::string> played_;
    std::map<Id,std::weak_ptr<door_timing::ActorJob>> pets_;
    std::weak_ptr<door_timing::ActorJob> aux_,director_;
    Job unused_; // the script of a house without a neighbor
    Lesson lesson_;
    mutable std::vector<std::string> notes_;
};
}

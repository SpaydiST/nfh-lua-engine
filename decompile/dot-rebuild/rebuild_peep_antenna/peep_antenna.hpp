#ifndef NFH_B84_PEEP_ANTENNA_HPP
#define NFH_B84_PEEP_ANTENNA_HPP

#include "../rebuild_peep/recipe_fingerprint.hpp"
#include "../rebuild_result/reaction_scorer.hpp"
#include "../rebuild_start/live_action_duration.hpp"
#include "../rebuild_timing/animation_timing.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace nfh::b84::rebuild::peep_antenna {
namespace jt = timing;
using Job = jt::ActorJobQueue::Job;
using Id = jt::EntityId;

inline constexpr std::string_view neighbor = "neighbor", base = "lir/tv", twisted = "lir/twistedantenna";
inline constexpr std::string_view living_room = "lir";
struct Point {
    std::int32_t x, y;
    friend bool operator==(Point a, Point b) noexcept {return a.x == b.x && a.y == b.y;}
    friend bool operator!=(Point a, Point b) noexcept {return !(a == b);}
};
inline constexpr Point object_anchor{522,-65}, neighbor_contact{708,417}, woody_contact{708,419};

class Profile {
public:
    std::int32_t discover() const noexcept {return discover_;}
    std::int32_t ordinaryShout() const noexcept {return ordinaryShout_;}
    std::int32_t comboShout() const noexcept {return comboShout_;}
    std::int32_t repair() const noexcept {return repair_;}
    std::int32_t install() const noexcept {return install_;}
    std::uint32_t defaultCombo() const noexcept {return defaultCombo_;}
    std::int32_t restoredLayer() const noexcept {return restoredLayer_;}
    std::int32_t installedLayer() const noexcept {return installedLayer_;}
private:
    friend std::optional<Profile> bindProvidedProfile(
        std::string_view, std::string_view, std::string_view, std::string_view,
        std::string_view, std::string_view, std::string_view);
    friend std::optional<Profile> bindRuntimeProfile(
        std::string_view, std::string_view, std::string_view, std::string_view,
        std::string_view);
    Profile() = default;
    std::int32_t discover_{}, ordinaryShout_{}, comboShout_{}, repair_{}, install_{};
    std::uint32_t defaultCombo_{};
    std::int32_t restoredLayer_{}, installedLayer_{};
};

// Exact raw bytes for the supplied archive, not stock retail levels. The
// treatment of equipment placement/flags is separately evidenced by Loader.
std::optional<Profile> bindProvidedProfile(
    std::string_view genericObjects, std::string_view genericAnims,
    std::string_view peepObjects, std::string_view peepAnims, std::string_view peepCombine,
    std::string_view peepTricks, std::string_view peepLevel);

std::optional<Profile> bindRuntimeProfile(
    std::string_view genericObjects, std::string_view genericAnims,
    std::string_view peepObjects, std::string_view peepAnims,
    std::string_view peepLevel);

struct Target {
    Id id{};
    std::uint64_t incarnation{};
    std::string room;
    Point point;
    friend bool operator==(const Target& a, const Target& b) noexcept {
        return a.id == b.id && a.incarnation == b.incarnation &&
               a.room == b.room && a.point == b.point;
    }
    friend bool operator!=(const Target& a, const Target& b) noexcept {return !(a == b);}
};
struct ActorPosition { std::string room; Point point; };
struct Combo { std::uint32_t remaining{}, defaultDuration{}; };
struct TimerUpdate { std::uint32_t remaining{}, baseline{}, pausedFor{}; bool wasActive{}; };
constexpr TimerUpdate extendCombo(Combo old, std::uint32_t requestedDuration) noexcept {
    return {old.remaining > requestedDuration ? old.remaining : requestedDuration,
            old.defaultDuration, 60, old.remaining != 0};
}

enum class EventKind {
    preludeVisitor68, actorMessageB0, unresolvedPreludeCondition,
    award, comboTimer, eventSfx, musicCue, shoutTopic, resultDirty, restored
};
struct Event {
    EventKind kind;
    Id actor;
    Target target;
    std::string_view name{};
    std::optional<ReactionAward> award{};
    std::optional<TimerUpdate> timer{};
    std::uint32_t number{};
};

class Runtime {
public:
    virtual ~Runtime() = default;
    // Each binding reads/writes the same host state the input and renderer
    // use; a diagnostic/developer observation must not itself grant score.
    virtual std::optional<bool> baseActive() const = 0;
    virtual std::optional<Target> activeTwisted() const = 0;
    virtual std::optional<ActorPosition> actorPosition(Id) const = 0;
    virtual std::optional<Combo> combo() const = 0;
    virtual std::optional<bool> legacyPreludeFollowsActor(Id) const {return {};}
    virtual bool setMoveMode(Id, std::uint8_t) = 0; // 2 = mr; 0 = ordinary
    // Must run encounter's normal leave-if-using/approach logic, and must not
    // move the actor yet. Receives the exact destination plus live identity.
    virtual Job approach(Id, const Target&, Point) = 0;
    // Restore the inactive *existing* base record's position, its original
    // room, layer 1 and pose ms while retiring the same twisted incarnation.
    // Caller has already verified the actual repair Use job retired.
    virtual bool restoreBase(const Target&, std::int32_t layer) = 0;
    virtual void emit(const Event&) = 0;
};

enum class Status { blocked, returnToSofa, planned };
struct Plan {
    Status status = Status::blocked;
    unsigned next = 0, resume = 0;
    std::string_view scriptTopic{};
    Job job;
};

// Stock Level_Peep subswitch only. Caller emits scriptTopic at dispatch before
// enqueueing job non-immediately. These are preparation APIs, not a simulator
// shortcut or public control surfaces. Runtime/scorer outlive all queued jobs.
Plan prepare(unsigned caseNumber, Id actor, const Profile&, Runtime&, ReactionScorer&);
} // namespace nfh::b84::rebuild::peep_antenna
#endif

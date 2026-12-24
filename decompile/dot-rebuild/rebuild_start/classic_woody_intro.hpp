#ifndef NFH_B84_CLASSIC_WOODY_INTRO_HPP
#define NFH_B84_CLASSIC_WOODY_INTRO_HPP

#include "peep_startup.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_motion/interaction_reach.hpp"

namespace nfh::b84::rebuild { class ScriptQueue; }
namespace nfh::b84::rebuild::startup {

enum class ClassicIntroPhase { placed, route_queued, approaching, waiting_for_door, roomless,
                               arrived, start_queued, start_playing, complete, failed };
struct ClassicIntroSnapshot {
    std::optional<std::string> room;
    routing::Point position;
    std::int32_t layer;
    timed::Name animation;
    ClassicIntroPhase phase;
};

struct ClassicDoorLease {
    timed::EntityId departure, arrival;
    std::shared_ptr<void> reservation;
};
struct ClassicIntroHooks {
    std::function<std::optional<std::uint32_t>(std::string_view door,std::string_view room)> flags;
    std::function<std::optional<ClassicDoorLease>(const motion::AuthoredDoorLeg&,timed::EntityId)> reserve;
    std::function<void(Signal,timed::EntityId)> emit;
    // Resolved World+0x8b: true is the original live-world default. Unknown
    // or false does not grant audio. Event emission is not playback proof.
    std::optional<bool> eventSfxEnabled;
    // Optional raw receipt for diagnostics; the stock host also attaches its queue.
    std::function<void(timed::EntityId,routing::Point,std::int32_t)> froWalkNoise;
    ScriptQueue* scripts=nullptr;
};

class ClassicIntroJob;
class ClassicIntroTravel;
class ClassicIntroUse;

// Woody's uninterrupted entrance: from wherever level.xml puts him, through the
// doors on the way to 'anc', then his 'start' action. Everything is taken from
// the level's files; `why` names what is missing.
// Exact literal 'anc', not a room-name/prefix alias and not a clicked door.
class ClassicWoodyIntro {
public:
    static std::optional<ClassicWoodyIntro> bind(const nfh::bnd::Archive&,std::string_view stage,std::string* why=nullptr);
    ClassicWoodyIntro(ClassicWoodyIntro&&) noexcept = default;
    ClassicWoodyIntro& operator=(ClassicWoodyIntro&&) noexcept = default;
    ClassicWoodyIntro(const ClassicWoodyIntro&) = delete;
    ClassicWoodyIntro& operator=(const ClassicWoodyIntro&) = delete;

    // The doors of the current leg; null when he starts in 'anc' or cannot get there.
    const motion::AuthoredDoorLeg* transition() const noexcept;
    ClassicIntroSnapshot snapshot() const;
    // One install for a freshly placed idle actor. The host's TimingHost
    // owns animation signals; it ends in the pose of 'start'.
    bool install(timed::ActorJobQueue&,timed::EntityId actor,bool actorHasNoUsedObject,ClassicIntroHooks);
private:
    struct State;
    friend class ClassicIntroJob;
    friend class ClassicIntroTravel;
    friend class ClassicIntroUse;
    explicit ClassicWoodyIntro(std::shared_ptr<State> state):state_(std::move(state)) {}
    std::shared_ptr<State> state_;
};

} // namespace nfh::b84::rebuild::startup
#endif

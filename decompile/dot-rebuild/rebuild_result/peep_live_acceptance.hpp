#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nfh::b84::rebuild::acceptance {

// Test-side port for the genuine gameplay route. A future adapter must bind
// every command to the same entry point as live input and observations to the
// authoritative runtime. It must not synthesize world data or completion.
struct Point {
    std::int32_t x{}, y{};
    friend bool operator==(Point a, Point b) noexcept { return a.x == b.x && a.y == b.y; }
    friend bool operator!=(Point a, Point b) noexcept { return !(a == b); }
};

struct Placement {
    std::string room;
    Point point;
};

enum class RunState { starting, running, caught, timed_out, won };
struct Snapshot {
    std::uint64_t update{};
    RunState state{RunState::starting};
    std::optional<Placement> woody; // actual actor, never the active viewer room
    bool woodyBusy{};               // blocked by an ongoing player job/transition
    std::int32_t egg{}, fartbag{}, superglue{};
    std::optional<Placement> binoculars, glued;
    std::int32_t quota{}, distinctTricks{};
};

enum class EventKind {
    door_enter_started, door_enter_finished, door_transferred, door_leave_finished,
    ark_open_started, ark_open_finished, ark_take_finished, ark_contents_committed,
    prank_action_started, prank_installed, neighbor_reaction_started, reaction_points_awarded,
};
struct Event {
    std::uint64_t update{};
    EventKind kind{};
    std::string actor, object, room;
    std::optional<Point> point;
    std::int32_t value{}; // actual awarded base quota on reaction_points_awarded
};

class PeepInputPort {
public:
    virtual ~PeepInputPort() = default;
    virtual bool startPeep() = 0;
    // One directed adjacency edge from Woody's actual room. UI equivalent:
    // select its local door. Refuse an unavailable edge/interrupt.
    virtual bool travelDoor(std::string_view adjacentRoom) = 0;
    virtual bool use(std::string_view roomObject) = 0;
    virtual bool combine(std::string_view roomObject, std::string_view inventoryItem) = 0;
    virtual void advanceOneLogicUpdate() = 0;
    virtual Snapshot observe() const = 0;
    // Append-only snapshot of observed transitions for this run. Element
    // order is causal, including when several transitions share an update.
    virtual const std::vector<Event>& journal() const = 0;
};

struct PeepSliceResult {
    std::uint64_t lastUpdate{};
    std::size_t recordedEvents{};
    std::int32_t quota{}, distinctTricks{};
};

// Throws on the first invalid checkpoint and imposes a finite tick budget.
// It can only pass when supplied with a real, fully wired port.
[[nodiscard]] PeepSliceResult verifyShowcaseGlueSlice(PeepInputPort& port);
} // namespace nfh::b84::rebuild::acceptance

#ifndef NFH_B84_ROOM_ROUTING_HPP
#define NFH_B84_ROOM_ROUTING_HPP

#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nfh::b84::routing {

// Owning RoomGraph assigns IDs. Room and door names are exact keys, not labels.
struct RoomId {
    std::size_t value = std::numeric_limits<std::size_t>::max();
    friend constexpr bool operator==(RoomId a, RoomId b) { return a.value == b.value; }
    friend constexpr bool operator!=(RoomId a, RoomId b) { return !(a == b); }
};

struct DoorId {
    std::size_t value = std::numeric_limits<std::size_t>::max();
    friend constexpr bool operator==(DoorId a, DoorId b) { return a.value == b.value; }
    friend constexpr bool operator!=(DoorId a, DoorId b) { return !(a == b); }
};

struct Point {
    std::int32_t x = 0;
    std::int32_t y = 0;
    friend constexpr bool operator==(Point a, Point b) { return a.x == b.x && a.y == b.y; }
    friend constexpr bool operator!=(Point a, Point b) { return !(a == b); }
};

inline constexpr std::uint32_t routing_door_mask = 0x20;

struct Door {
    std::string name;
    Point position;
    std::uint32_t flags = 0;
    // Values are offsets from position, not world coordinates.
    std::map<std::string, Point, std::less<>> hotspots;
    [[nodiscard]] Point hotspotFor(std::string_view actor_name) const;
};

// Directed. The XML fields are neighbor, doorin, doorout, costs respectively.
struct Link {
    RoomId destination;
    DoorId departure_door;
    DoorId arrival_door;
    std::int32_t cost = 0;
};

struct Room {
    std::string name;
    std::vector<Link> outgoing;
};

class RoomGraph {
public:
    RoomId addRoom(std::string name);
    DoorId addDoor(std::string name, Point position, std::uint32_t flags);
    void addLink(RoomId origin, Link link);
    void setDoorPosition(DoorId door, Point position);
    void setDoorFlags(DoorId door, std::uint32_t flags);
    void setHotspot(DoorId door, std::string actor_name, Point offset);

    [[nodiscard]] std::optional<RoomId> findRoom(std::string_view name) const;
    [[nodiscard]] std::optional<DoorId> findDoor(std::string_view name) const;
    [[nodiscard]] const Room& room(RoomId id) const;
    [[nodiscard]] const Door& door(DoorId id) const;
    [[nodiscard]] std::size_t roomCount() const { return rooms_.size(); }

private:
    std::vector<Room> rooms_;
    std::vector<Door> doors_;
};

struct ActorLocation {
    std::string name; // Used by both doors to select an actor-specific hotspot.
    RoomId room;
    Point position;
};

// A missing position means room-only, e.g. Build 84 entry at 0x475a40.
// Position mode adds the destination-room exit-door-to-point cost when entering
// that room. It does not simulate the remaining in-room walking animation.
struct Goal {
    RoomId room;
    std::optional<Point> position;
};

enum class RouteStatus {
    found,
    unreachable,
    invalid_room,
    cyclic_parent_chain,
    expansion_limit,
};

struct RouteStep {
    RoomId room;
    Point entry; // Start position for the first step; arrival hotspot afterward.
    std::optional<DoorId> departure_door; // door in previous room (absent at origin)
    std::optional<DoorId> arrival_door;   // door in this room (absent at origin)
};

struct RouteResult {
    RouteStatus status = RouteStatus::unreachable;
    std::vector<RouteStep> steps; // Found only, ordered origin to destination.
    std::optional<std::uint32_t> cost;
};

// Guard for pathological user-supplied graphs; stock routine has no limit.
inline constexpr std::size_t default_expansion_limit = 100000;

[[nodiscard]] RouteResult findRoute(const RoomGraph& graph,
                                    const ActorLocation& actor,
                                    const Goal& goal,
                                    std::size_t expansion_limit = default_expansion_limit);

} // namespace nfh::b84::routing

#endif

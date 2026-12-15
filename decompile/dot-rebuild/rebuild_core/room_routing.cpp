#include "room_routing.hpp"

#include <algorithm>
#include <list>
#include <stdexcept>
#include <utility>

namespace nfh::b84::routing {
namespace {

using Word = std::uint32_t;
constexpr Word signed_bit = Word{1} << 31;

constexpr std::int32_t signedWord(Word value) {
    // No implementation-defined unsigned-to-signed narrowing or signed overflow.
    if (value < signed_bit) return static_cast<std::int32_t>(value);
    return static_cast<std::int32_t>(static_cast<std::int64_t>(value) - (std::int64_t{1} << 32));
}

constexpr std::int32_t addCoord(std::int32_t a, std::int32_t b) {
    return signedWord(static_cast<Word>(a) + static_cast<Word>(b));
}

constexpr Word distanceAxis(std::int32_t a, std::int32_t b) {
    // 0x4471a0 uses signed abs on the 32-bit delta and compares total as unsigned.
    // Negating the minimum signed word returns its unsigned magnitude.
    const Word delta = static_cast<Word>(a) - static_cast<Word>(b);
    return delta < signed_bit ? delta : Word{0} - delta;
}

constexpr Word distance(Point a, Point b) {
    return distanceAxis(a.x, b.x) + distanceAxis(a.y, b.y);
}

using Frontier = std::list<RoomId>;

struct Node {
    RouteStep step;
    std::optional<RoomId> parent;
    Word cost;
    Frontier::iterator queued_at;
};

} // namespace

Point Door::hotspotFor(std::string_view actor_name) const {
    // 0x445aa0: position plus named offset, or unmodified position if absent.
    const auto offset = hotspots.find(actor_name);
    if (offset == hotspots.end()) return position;
    return {addCoord(position.x, offset->second.x), addCoord(position.y, offset->second.y)};
}

RoomId RoomGraph::addRoom(std::string name) {
    if (name.empty() || findRoom(name)) throw std::invalid_argument("duplicate or empty room name");
    const RoomId id{rooms_.size()};
    rooms_.push_back({std::move(name), {}});
    return id;
}

DoorId RoomGraph::addDoor(std::string name, Point position, std::uint32_t flags) {
    if (name.empty() || findDoor(name)) throw std::invalid_argument("duplicate or empty door name");
    const DoorId id{doors_.size()};
    doors_.push_back({std::move(name), position, flags, {}});
    return id;
}

void RoomGraph::addLink(RoomId origin, Link link) {
    // Validate resolved IDs before modifying the graph. Original behavior on
    // malformed references isn't implemented, so this is a builder guarantee.
    (void)room(link.destination);
    (void)door(link.departure_door);
    (void)door(link.arrival_door);
    rooms_.at(origin.value).outgoing.push_back(link);
}

void RoomGraph::setDoorPosition(DoorId id, Point position) {
    doors_.at(id.value).position = position;
}

void RoomGraph::setDoorFlags(DoorId id, std::uint32_t flags) {
    doors_.at(id.value).flags = flags;
}

void RoomGraph::setHotspot(DoorId id, std::string actor_name, Point offset) {
    doors_.at(id.value).hotspots.insert_or_assign(std::move(actor_name), offset);
}

std::optional<RoomId> RoomGraph::findRoom(std::string_view name) const {
    for (std::size_t i = 0; i < rooms_.size(); ++i)
        if (name == rooms_[i].name) return RoomId{i};
    return std::nullopt;
}

std::optional<DoorId> RoomGraph::findDoor(std::string_view name) const {
    for (std::size_t i = 0; i < doors_.size(); ++i)
        if (name == doors_[i].name) return DoorId{i};
    return std::nullopt;
}

const Room& RoomGraph::room(RoomId id) const { return rooms_.at(id.value); }
const Door& RoomGraph::door(DoorId id) const { return doors_.at(id.value); }

RouteResult findRoute(const RoomGraph& graph, const ActorLocation& actor, const Goal& goal,
                      std::size_t expansion_limit) {
    if (actor.room.value >= graph.roomCount() || goal.room.value >= graph.roomCount())
        return {RouteStatus::invalid_room, {}, std::nullopt};

    std::vector<std::optional<Node>> nodes(graph.roomCount());
    Frontier frontier;
    const auto queue = [&](RoomId room) {
        auto& node = *nodes[room.value];
        if (node.queued_at != frontier.end()) frontier.erase(node.queued_at);
        // 0x4470c3/0x4470c6: insert before the first unsigned cost >= this cost.
        const auto place = std::find_if(frontier.begin(), frontier.end(), [&](RoomId queued) {
            return node.cost <= nodes[queued.value]->cost;
        });
        node.queued_at = frontier.insert(place, room);
    };

    nodes[actor.room.value] = Node{{actor.room, actor.position, std::nullopt, std::nullopt},
                                  std::nullopt, 0, frontier.end()};
    queue(actor.room);

    // 0x448060: pop in unsigned-cost order; check the target before expansion.
    while (!frontier.empty()) {
        const RoomId origin = frontier.front();
        frontier.pop_front();
        Node& current = *nodes[origin.value];
        current.queued_at = frontier.end();
        if (origin == goal.room) {
            RouteResult result{RouteStatus::found, {}, current.cost};
            // 0x447100: include both endpoints in the traceback. Detect a
            // cycle instead of following parent pointers without termination.
            for (std::optional<RoomId> room = origin; room; room = nodes[room->value]->parent) {
                if (result.steps.size() >= nodes.size())
                    return {RouteStatus::cyclic_parent_chain, {}, std::nullopt};
                result.steps.push_back(nodes[room->value]->step);
            }
            std::reverse(result.steps.begin(), result.steps.end());
            return result;
        }
        if (expansion_limit == 0) return {RouteStatus::expansion_limit, {}, std::nullopt};
        --expansion_limit;

        // 0x44bf30 and 0x44c060: append and copy links in definition order.
        for (const Link& link : graph.room(origin).outgoing) {
            const Door& departure = graph.door(link.departure_door);
            const Door& arrival = graph.door(link.arrival_door);
            if (!(departure.flags & routing_door_mask) || !(arrival.flags & routing_door_mask))
                continue;
            const Point door_in = departure.hotspotFor(actor.name);
            const Point door_out = arrival.hotspotFor(actor.name);
            Word edge = distance(current.step.entry, door_in) + static_cast<Word>(link.cost);
            if (link.destination == goal.room && goal.position)
                edge += distance(door_out, *goal.position);
            const Word candidate_cost = current.cost + edge;
            auto& previous = nodes[link.destination.value];
            const RouteStep step{link.destination, door_out, link.departure_door, link.arrival_door};
            if (previous) {
                // 0x44747a/0x44747c compares previous.cost to unsigned
                // parent.cost+edge. 0x44748e (89 7d 04) stores edge alone.
                if (candidate_cost >= previous->cost) continue;
                previous->cost = edge;
                previous->parent = origin;
                previous->step = step;
            } else {
                // Unlike requeue, 0x445470–0x445481 writes the sum.
                previous = Node{step, origin, candidate_cost, frontier.end()};
            }
            // 0x4474a0 tests the frontier sentinel; 0x4474cc requeues both
            // previously popped and still-queued nodes.
            queue(link.destination);
        }
    }
    return {};
}

} // namespace nfh::b84::routing

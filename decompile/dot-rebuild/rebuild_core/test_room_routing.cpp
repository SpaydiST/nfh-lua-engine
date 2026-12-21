#include "room_routing.hpp"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

using namespace nfh::b84::routing;

namespace {

#define CHECK(expression) do { \
    if (!(expression)) { \
        std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expression << '\n'; \
        std::exit(EXIT_FAILURE); \
    } \
} while (false)

struct Fixture {
    RoomGraph graph;
    RoomId a = graph.addRoom("a");
    RoomId b = graph.addRoom("b");
    RoomId c = graph.addRoom("c");
    RoomId d = graph.addRoom("d");
    DoorId zero = graph.addDoor("zero", {}, routing_door_mask);

    void link(RoomId from, RoomId to, std::int32_t cost) {
        graph.addLink(from, {to, zero, zero, cost});
    }

    RouteResult route(RoomId from, RoomId to) const {
        return findRoute(graph, {"neighbor", from, {}}, {to, std::nullopt});
    }
};

std::vector<RoomId> rooms(const RouteResult& result) {
    std::vector<RoomId> path;
    for (const RouteStep& step : result.steps) path.push_back(step.room);
    return path;
}

void sameRoomHasZeroSearchCost() {
    Fixture m;
    const auto r = findRoute(m.graph, {"neighbor", m.a, {-5, 37}}, {m.a, Point{111, -413}});
    CHECK(r.status == RouteStatus::found);
    CHECK(rooms(r) == std::vector<RoomId>{m.a});
    CHECK(r.cost == 0);
    CHECK(r.steps.front().entry == (Point{-5, 37}));
    CHECK(!r.steps.front().departure_door && !r.steps.front().arrival_door);
}

void invalidRoomAndUnreachableAreDistinct() {
    Fixture m;
    CHECK(m.route({}, m.b).status == RouteStatus::invalid_room);
    CHECK(m.route(m.a, {}).status == RouteStatus::invalid_room);
    const auto r = m.route(m.a, m.b);
    CHECK(r.status == RouteStatus::unreachable);
    CHECK(r.steps.empty() && !r.cost);
}

void needsBothDoorFlagsAndDoesNotInventReverseArc() {
    Fixture m;
    const auto out = m.graph.addDoor("exit", {}, 0x42);
    m.graph.setDoorFlags(m.zero, routing_door_mask | 1);
    m.graph.addLink(m.a, {m.b, m.zero, out, 3});
    CHECK(m.route(m.a, m.b).status == RouteStatus::unreachable);
    m.graph.setDoorFlags(out, routing_door_mask | 0x42);
    CHECK(m.route(m.a, m.b).status == RouteStatus::found);
    CHECK(m.route(m.b, m.a).status == RouteStatus::unreachable);
    m.graph.setDoorFlags(m.zero, 0x1);
    CHECK(m.route(m.a, m.b).status == RouteStatus::unreachable);
}

void consumesActorOffsetsAndFinalPointOnlyInPointMode() {
    Fixture m;
    const auto in = m.graph.addDoor("in", {10, 2}, routing_door_mask);
    const auto out = m.graph.addDoor("out", {100, 10}, routing_door_mask);
    m.graph.setHotspot(in, "neighbor2", {-10, 1});
    m.graph.setHotspot(in, "neighbor", {17, -17});
    m.graph.setHotspot(in, "neighbor", {3, -2}); // Update the same map key.
    m.graph.setHotspot(out, "neighbor", {-3, 4});
    m.graph.addLink(m.a, {m.b, in, out, 7});

    const ActorLocation actor{"neighbor", m.a, {2, 1}};
    const auto room = findRoute(m.graph, actor, {m.b, std::nullopt});
    CHECK(room.status == RouteStatus::found && room.cost == 19);
    CHECK(rooms(room) == (std::vector<RoomId>{m.a, m.b}));
    CHECK(room.steps.back().entry == (Point{97, 14}));
    CHECK(room.steps.back().departure_door == in);
    CHECK(room.steps.back().arrival_door == out);

    const auto point = findRoute(m.graph, actor, {m.b, Point{94, 8}});
    CHECK(point.status == RouteStatus::found && point.cost == 28);
    CHECK(point.steps.back().entry == room.steps.back().entry);

    const auto unknown = findRoute(m.graph, {"woodY", m.a, {2, 1}},
                                   {m.b, Point{94, 8}});
    CHECK(unknown.status == RouteStatus::found && unknown.cost == 24);
    CHECK(unknown.steps.back().entry == (Point{100, 10}));
}

void arrivalPointFeedsNextRoomAndCanChangeBetweenQueries() {
    Fixture m;
    const auto firstDoor = m.graph.addDoor("a/exit", {2, 3}, routing_door_mask);
    const auto arrival = m.graph.addDoor("b/arrival", {20, 13}, routing_door_mask);
    const auto departure = m.graph.addDoor("b/departure", {23, 17}, routing_door_mask);
    m.graph.addLink(m.a, {m.b, firstDoor, arrival, 1});
    m.graph.addLink(m.b, {m.c, departure, m.zero, 2});
    const auto before = m.route(m.a, m.c);
    CHECK(before.status == RouteStatus::found && before.cost == 15);
    CHECK(rooms(before) == (std::vector<RoomId>{m.a, m.b, m.c}));
    CHECK(before.steps[1].entry == (Point{20, 13}));
    m.graph.setDoorPosition(arrival, {23, 17});
    const auto after = m.route(m.a, m.c);
    CHECK(after.status == RouteStatus::found && after.cost == 8);
}

void newCandidatePrecedesCostTieAndEqualRediscoveryDoesNotReplaceIt() {
    for (bool reverse : {false, true}) {
        Fixture m;
        const RoomId first = reverse ? m.c : m.b;
        const RoomId last = reverse ? m.b : m.c;
        m.link(m.a, first, 5);
        m.link(m.a, last, 5);
        m.link(first, m.d, 1);
        m.link(last, m.d, 1);
        const auto r = m.route(m.a, m.d);
        CHECK(r.status == RouteStatus::found && r.cost == 6);
        CHECK(rooms(r) == (std::vector<RoomId>{m.a, last, m.d}));
    }
}

void unequalPriorityBeatsDefinitionOrderAndWorseRediscoveryLoses() {
    Fixture m;
    m.link(m.a, m.b, 5);
    m.link(m.a, m.c, 4);
    m.link(m.c, m.d, 3);
    m.link(m.b, m.d, 12);
    const auto r = m.route(m.a, m.d);
    CHECK(r.status == RouteStatus::found && r.cost == 7);
    CHECK(rooms(r) == (std::vector<RoomId>{m.a, m.c, m.d}));
}

void cheaperRediscoveryStoresEdgeAndReplacesParentAndEntry() {
    Fixture m;
    const auto newArrival = m.graph.addDoor("b/arrival_new", {20, 3}, routing_door_mask);
    m.link(m.a, m.b, 12);
    m.link(m.a, m.c, 7);
    m.graph.addLink(m.c, {m.b, m.zero, newArrival, 4});
    m.graph.addLink(m.b, {m.d, newArrival, m.zero, 1});
    const auto r = m.route(m.a, m.d);
    // Compare 7+4 against 12, but store 4 rather than 11. The last edge
    // starts from the updated {20,3} hotspot and costs 1 (not 24).
    CHECK(r.status == RouteStatus::found && r.cost == 5);
    CHECK(rooms(r) == (std::vector<RoomId>{m.a, m.c, m.b, m.d}));
    CHECK(r.steps[2].entry == (Point{20, 3}));
    CHECK(r.steps[2].arrival_door == newArrival);
}

void requeueOfPendingNodeEntersBeforeCostTie() {
    Fixture m;
    const auto dest = m.graph.addRoom("dest");
    m.link(m.a, m.b, 20);
    m.link(m.a, m.c, 7);
    m.link(m.a, m.d, 10);
    m.link(m.c, m.b, 10); // Store 10, ahead of the pending d with cost 10.
    m.link(m.b, dest, 0);
    m.link(m.d, dest, 0);
    const auto r = m.route(m.a, dest);
    CHECK(r.status == RouteStatus::found && r.cost == 10);
    CHECK(rooms(r) == (std::vector<RoomId>{m.a, m.c, m.b, dest}));
}

void requeuesAlreadyPoppedNodeAndPropagatesChange() {
    Fixture m;
    const auto dest = m.graph.addRoom("dest");
    m.link(m.a, m.b, 10);
    m.link(m.a, m.c, 12);
    m.link(m.a, m.d, 100);
    m.link(m.b, dest, 20); // First creates dest with 30.
    m.link(m.c, m.d, 1);   // D: compare 13 < 100 and save 1.
    m.link(m.d, m.b, 1);   // B: compare 2 < 10 and save 1, though B was popped.
    // Reopened B: compare 1+20 < 30 and save 20.
    const auto r = m.route(m.a, dest);
    CHECK(r.status == RouteStatus::found && r.cost == 20);
    CHECK(rooms(r) == (std::vector<RoomId>{m.a, m.c, m.d, m.b, dest}));
}

void cyclicParentChainReportsInsteadOfLoopingOnTraceback() {
    Fixture m;
    m.link(m.a, m.b, 10);
    m.link(m.a, m.c, 100);
    m.link(m.b, m.c, 4);   // c.parent=b, c.cost=4
    m.link(m.c, m.b, 1);   // b.parent=c, b.cost=1
    m.link(m.c, m.d, 10);  // There is a candidate goal, but its parents loop.
    const auto r = m.route(m.a, m.d);
    CHECK(r.status == RouteStatus::cyclic_parent_chain);
    CHECK(r.steps.empty() && !r.cost);
}

void wraparoundRequeueCanBeStoppedByExpansionLimit() {
    Fixture m;
    m.link(m.a, m.b, -1879048192); // 0x90000000
    m.link(m.a, m.c, -1610612736); // 0xa0000000
    m.link(m.b, m.c, std::numeric_limits<std::int32_t>::min());
    m.link(m.c, m.b, std::numeric_limits<std::int32_t>::min());
    // After both updates store 0x80000000, 0x80000000+0x80000000
    // wraps to 0; each branch continues queuing the other room.
    const auto r = findRoute(m.graph, {"neighbor", m.a, {}}, {m.d, std::nullopt}, 6);
    CHECK(r.status == RouteStatus::expansion_limit);
    CHECK(r.steps.empty() && !r.cost);
}

void targetCheckPrecedesExpansion() {
    Fixture m;
    m.link(m.a, m.b, 8);
    m.link(m.a, m.c, 5);
    m.link(m.c, m.b, 1); // Other work is unnecessary once c is popped.
    const auto r = m.route(m.a, m.c);
    CHECK(r.status == RouteStatus::found && r.cost == 5);
    CHECK(rooms(r) == (std::vector<RoomId>{m.a, m.c}));
}

void equalOrWorseCyclesTerminate() {
    Fixture m;
    m.link(m.a, m.b, 0);
    m.link(m.b, m.a, 0);
    m.link(m.b, m.b, 1);
    CHECK(m.route(m.a, m.d).status == RouteStatus::unreachable);
}

void costComparisonIsUnsigned() {
    Fixture m;
    m.link(m.a, m.b, -1); // Word 0xffffffff, processed after cost 3.
    m.link(m.a, m.c, 2);
    m.link(m.c, m.d, 1);
    const auto r = m.route(m.a, m.d);
    CHECK(r.status == RouteStatus::found && r.cost == 3);
    CHECK(rooms(r) == (std::vector<RoomId>{m.a, m.c, m.d}));
}

void signedCoordinateAndCostMathUses32BitWords() {
    Fixture m;
    const auto max = std::numeric_limits<std::int32_t>::max();
    const auto min = std::numeric_limits<std::int32_t>::min();
    const auto high = m.graph.addDoor("max", {max, 0}, routing_door_mask);
    m.graph.setHotspot(high, "woody", {1, 0});
    CHECK(m.graph.door(high).hotspotFor("woody") == (Point{min, 0}));
    m.graph.addLink(m.a, {m.b, high, m.zero, 0});
    auto r = findRoute(m.graph, {"neighbor", m.a, {min, 0}}, {m.b, std::nullopt});
    CHECK(r.status == RouteStatus::found && r.cost == 1); // Wrapped delta.
    r = findRoute(m.graph, {"woody", m.a, {0, 0}}, {m.b, std::nullopt});
    CHECK(r.status == RouteStatus::found && r.cost == std::uint32_t{0x80000000});
}

void malformedLinksRejectedAndNamesRemainExact() {
    Fixture m;
    CHECK(m.graph.findRoom("a") == m.a && !m.graph.findRoom("A"));
    CHECK(m.graph.findDoor("zero") == m.zero && !m.graph.findDoor("z"));
    bool rejected = false;
    try {
        m.graph.addLink(m.a, {m.b, m.zero, {}, 0});
    } catch (const std::out_of_range&) {
        rejected = true;
    }
    CHECK(rejected && m.graph.room(m.a).outgoing.empty());

    rejected = false;
    try {
        (void)m.graph.addRoom("a");
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    CHECK(rejected && m.graph.roomCount() == 4);
}

} // namespace

int main() {
    const auto cases = {
        &sameRoomHasZeroSearchCost,
        &invalidRoomAndUnreachableAreDistinct,
        &needsBothDoorFlagsAndDoesNotInventReverseArc,
        &consumesActorOffsetsAndFinalPointOnlyInPointMode,
        &arrivalPointFeedsNextRoomAndCanChangeBetweenQueries,
        &newCandidatePrecedesCostTieAndEqualRediscoveryDoesNotReplaceIt,
        &unequalPriorityBeatsDefinitionOrderAndWorseRediscoveryLoses,
        &cheaperRediscoveryStoresEdgeAndReplacesParentAndEntry,
        &requeueOfPendingNodeEntersBeforeCostTie,
        &requeuesAlreadyPoppedNodeAndPropagatesChange,
        &cyclicParentChainReportsInsteadOfLoopingOnTraceback,
        &wraparoundRequeueCanBeStoppedByExpansionLimit,
        &targetCheckPrecedesExpansion,
        &equalOrWorseCyclesTerminate,
        &costComparisonIsUnsigned,
        &signedCoordinateAndCostMathUses32BitWords,
        &malformedLinksRejectedAndNamesRemainExact,
    };
    for (auto test : cases) test();
    std::cout << cases.size() << " room-routing behavior tests passed\n";
}

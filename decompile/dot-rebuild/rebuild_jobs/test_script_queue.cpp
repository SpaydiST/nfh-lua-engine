#include "script_queue.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace nfh::b84::rebuild;

#define CHECK(expr) do { \
    if (!(expr)) { \
        std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
        std::exit(EXIT_FAILURE); \
    } \
} while (false)

static Name text(const char16_t* name) { return std::u16string(name); }

static void sorted_insert_and_remove() {
    const std::array<SortedEntry, 5> rows{{
        {text(u"room"), 4, 0}, {text(u"other"), 4, 1}, {text(u"room"), 4, 2},
        {text(u"room"), std::numeric_limits<std::int32_t>::min(), 3},
        {text(u"room"), std::numeric_limits<std::int32_t>::max(), 4},
    }};
    std::array<std::size_t, 5> indices{{0, 1, 2, 3, 4}};
    do {
        ScriptQueue q;
        for (auto i : indices) q.insert_sorted(rows[i]);
        std::vector<std::uint32_t> expected{3};
        for (auto it = indices.rbegin(); it != indices.rend(); ++it) {
            if (*it < 3) expected.push_back(rows[*it].flags);
        }
        expected.push_back(4);
        std::vector<std::uint32_t> actual;
        for (const auto& entry : q.sorted()) actual.push_back(entry.flags);
        CHECK(actual == expected);
        CHECK(!q.remove_first_by_name(text(u"ROOM")));
        CHECK(q.remove_first_by_name(text(u"room")));
        CHECK(q.sorted().size() == 4);
        CHECK(q.sorted().front().flags == expected[1]);
        CHECK(q.remove_first_by_name(text(u"room")));
        const auto first_room = std::find_if(expected.begin() + 1, expected.end(),
                                             [](auto id) { return id != 1; });
        expected.erase(first_room);
        actual.clear();
        for (const auto& entry : q.sorted()) actual.push_back(entry.flags);
        CHECK((actual == std::vector<std::uint32_t>(expected.begin() + 1, expected.end())));
    } while (std::next_permutation(indices.begin(), indices.end()));

    ScriptQueue names;
    names.insert_sorted({std::nullopt, 0, 1});
    names.insert_sorted({text(u""), 0, 2});
    names.insert_sorted({std::u16string{u'a', 0, u'b'}, 0, 3});
    CHECK(!names.remove_first_by_name(text(u"a")));
    CHECK(names.remove_first_by_name(std::nullopt));
    CHECK(names.sorted().size() == 2);
    CHECK(names.sorted().back().name == text(u""));
    CHECK(names.remove_first_by_name(text(u"")));
    CHECK(names.remove_first_by_name(std::u16string{u'a', 0, u'b'}));
    CHECK(!names.remove_first_by_name(std::nullopt));
}

static void behavior_identity_and_tail_replacement() {
    ScriptQueue q;
    const BehaviorRecord base{text(u"открыть"), text(u"actor"), text(u"probe"), text(u"room"), -1, 1};
    q.enqueue_unique(base);
    // Each of the four text fields can make a separate identity.
    auto variant = base;
    variant.message = text(u"Открыть");
    q.enqueue_unique(variant);
    variant = base;
    variant.route_actor = text(u"actor2");
    q.enqueue_unique(variant);
    variant = base;
    variant.probe_actor = std::nullopt;
    q.enqueue_unique(variant);
    variant.probe_actor = text(u"");
    q.enqueue_unique(variant);
    variant = base;
    variant.probe_target = text(u"room2");
    q.enqueue_unique(variant);
    CHECK(q.pending().size() == 6);

    variant = base;
    variant.key = 64;
    variant.flags = 128;
    CHECK(q.contains_pending(variant)); // ignores key and flags
    q.enqueue_unique(variant);
    CHECK(q.pending().size() == 6);
    CHECK(q.pending().front().message == text(u"Открыть"));
    CHECK(q.pending().back().key == 64 && q.pending().back().flags == 128);
    CHECK(ScriptQueue::same_behavior(q.pending().back(), base));

    // Passing a currently queued record is well-defined (copy before removing).
    q.enqueue_unique(q.pending().front());
    CHECK(q.pending().size() == 6);
    CHECK(q.pending().back().message == text(u"Открыть"));

    q.send_behavior(text(u"direct"), text(u"same"), std::nullopt);
    const auto& direct = q.pending().back();
    CHECK(direct.route_actor == text(u"same") && direct.probe_actor == text(u"same"));
    CHECK(!direct.probe_target && direct.flags == 0 && direct.key == 0);
}

static void sorted_gate_and_flag_propagation() {
    ScriptQueue q;
    q.insert_sorted({text(u"front-blocker"), -3, 0x10});
    q.insert_sorted({text(u"old"), -2, 0x20});
    q.insert_sorted({text(u"new"), -2, 0x40});
    q.insert_sorted({text(u"never-tested"), 0, 0x80});
    q.watch_sorted(text(u"msg"), text(u"route"), text(u"probe"), -2, 0x1004u);
    std::vector<Name> called;
    std::vector<BehaviorRecord> routed;
    const auto gate = [&](const Name& probe, const Name& target, std::uint32_t flags) {
        CHECK(probe == text(u"probe"));
        called.push_back(target);
        if (target == text(u"new")) {
            CHECK(flags == 0x1044);
            return false;
        }
        CHECK(flags == 0x1024);
        return true;
    };
    const auto route = [&](const BehaviorRecord& behavior) {
        routed.push_back(behavior);
        return Delivery::accepted;
    };
    q.tick(gate, route);
    CHECK(called.empty() && routed.empty());
    CHECK(q.watches().size() == 1); // unsuccessful 0x1000 watch stays
    CHECK(q.remove_first_by_name(text(u"front-blocker")));
    q.tick(gate, route);
    CHECK((called == std::vector<Name>{text(u"new"), text(u"old")}));
    CHECK(routed.size() == 1);
    CHECK(routed.front().probe_target == text(u"old"));
    CHECK(routed.front().flags == 0x1024); // watched latch set after copying
    CHECK(q.watches().empty() && q.pending().empty());
}

static void watch_duplicates_and_explicit_target() {
    ScriptQueue q;
    std::size_t gates = 0;
    std::size_t routes = 0;
    q.insert_sorted({text(u"unused"), 2, 0x4000});
    for (unsigned i = 0; i != 2; ++i) {
        q.watch_target(text(u"message"), text(u"route"), text(u"probe"), text(u""), 0x1004u);
    }
    CHECK(q.watches().size() == 2);
    CHECK(q.watches().front().key == -1);
    q.tick([&](const Name& actor, const Name& target, std::uint32_t flags) {
        CHECK(actor == text(u"probe"));
        CHECK(target == text(u"")); // an allocated empty target bypasses sorted list
        CHECK(flags == 0x1004);
        ++gates;
        return true;
    }, [&](const BehaviorRecord& entry) {
        CHECK(entry.probe_target == text(u""));
        CHECK(entry.flags == 0x1004);
        ++routes;
        return Delivery::accepted;
    });
    CHECK(gates == 2 && routes == 1 && q.watches().empty());
}

static void lifecycle_and_retry() {
    ScriptQueue q;
    for (const auto* key : {u"later", u"gone", u"works"}) {
        q.send_behavior(text(key), text(u"actor"), text(u"target"));
    }
    std::vector<Name> attempts;
    auto no_gate = [](const Name&, const Name&, std::uint32_t) -> bool {
        CHECK(false);
        return false;
    };
    q.tick(no_gate, [&](const BehaviorRecord& entry) {
        attempts.push_back(entry.message);
        if (entry.message == text(u"later")) return Delivery::deferred;
        if (entry.message == text(u"gone")) return Delivery::no_actor;
        return Delivery::accepted;
    });
    CHECK((attempts == std::vector<Name>{text(u"later"), text(u"gone"), text(u"works")}));
    CHECK(q.pending().size() == 1);
    CHECK(q.pending().front().message == text(u"later"));
    q.tick(no_gate, [&](const auto& entry) {
        CHECK(entry.message == text(u"later"));
        attempts.push_back(entry.message);
        return Delivery::accepted;
    });
    CHECK(attempts.size() == 4 && q.pending().empty());
}

static void edge_latch_and_rearm() {
    ScriptQueue q;
    q.watch_target(text(u"message"), text(u"route"), text(u"probe"), text(u"target"), 0x2u);
    bool matches = true;
    auto outcome = Delivery::deferred;
    std::vector<std::uint32_t> payloads;
    const auto gate = [&](const Name&, const Name&, std::uint32_t) { return matches; };
    const auto route = [&](const BehaviorRecord& entry) {
        payloads.push_back(entry.flags);
        return outcome;
    };

    q.tick(gate, route); // success queues and latches
    CHECK(payloads.size() == 1 && payloads.back() == 0x2 && q.pending().size() == 1);
    CHECK(q.watches().front().flags == 0x202);
    q.tick(gate, route); // recurring match does not replace the deferred payload
    CHECK(payloads.size() == 2 && payloads.back() == 0x2 && q.pending().size() == 1);
    matches = false;
    outcome = Delivery::accepted;
    q.tick(gate, route); // pending still exists during the watch phase
    CHECK(payloads.size() == 3 && q.pending().empty());
    CHECK(q.watches().front().flags == 0x202);
    q.tick(gate, route); // clear latch only on a failed check with no equal pending record
    CHECK(payloads.size() == 3 && q.watches().front().flags == 0x2);
    matches = true;
    q.tick(gate, route);
    CHECK(payloads.size() == 4 && payloads.back() == 0x2);
}

static void failed_sorted_scan_uses_last_candidate_for_pending_check() {
    ScriptQueue q;
    q.insert_sorted({text(u"first"), 0, 0x10});
    q.insert_sorted({text(u"last"), 1, 0x20});
    q.watch_sorted(text(u"message"), text(u"route"), text(u"probe"), 0, 0x202u);
    q.enqueue_unique({text(u"message"), text(u"route"), text(u"probe"), text(u"last"), 9, 0});
    auto reject = [](const Name&, const Name&, std::uint32_t) { return false; };
    q.tick(reject, [](const auto&) { return Delivery::accepted; });
    CHECK(q.watches().front().flags == 0x202); // failed first candidate doesn't clear the latch
    q.tick(reject, [](const auto&) { return Delivery::accepted; });
    CHECK(q.watches().front().flags == 0x2);
}

static void unlatched_mode_replaces_on_every_match() {
    ScriptQueue q;
    q.watch_target(text(u"message"), text(u"route"), text(u"probe"), text(u"target"), 0x4u);
    const auto gate = [](const Name&, const Name&, std::uint32_t) { return true; };
    std::vector<std::uint32_t> payloads;
    const auto route = [&](const BehaviorRecord& entry) {
        payloads.push_back(entry.flags);
        return Delivery::deferred;
    };
    q.tick(gate, route);
    q.tick(gate, route);
    CHECK((payloads == std::vector<std::uint32_t>{0x4u, 0x204u}));
    CHECK(q.pending().size() == 1);
}

static void sequence_fifo() {
    SequenceJob seq;
    std::vector<JobRef> calls;
    const auto dispatch = [&](JobRef id) {
        CHECK(seq.pending_count() == 2 - calls.size());
        calls.push_back(id);
    };
    CHECK(seq.run(dispatch) == SequenceStep::already_empty && calls.empty());
    seq.append(4u);
    seq.append(std::nullopt);
    seq.append(8u);
    CHECK(seq.run(dispatch) == SequenceStep::dispatched);
    CHECK((calls == std::vector<JobRef>{4u}));
    CHECK(seq.run(dispatch) == SequenceStep::dispatched);
    CHECK(seq.run(dispatch) == SequenceStep::dispatched); // not complete on final dispatch
    CHECK((calls == std::vector<JobRef>{4u, std::nullopt, 8u}));
    CHECK(seq.run(dispatch) == SequenceStep::already_empty);
}

struct GateFixture {
    std::optional<GateObject> actor = GateObject{1, 21u, 0, 100};
    std::optional<GateObject> object = GateObject{2, 21u, 0x20, 107};
    std::optional<RoomId> room = 21u;
    std::int32_t hotspot = 114;
    mutable std::vector<std::string> calls;

    std::optional<GateObject> find_object(const Name& name) const {
        if (name == text(u"probe")) {
            calls.push_back("actor");
            return actor;
        }
        CHECK(name == text(u"target"));
        calls.push_back("target");
        return object;
    }

    std::optional<RoomId> find_room(const Name& name) const {
        CHECK(name == text(u"target"));
        calls.push_back("room");
        return room;
    }

    std::int32_t hotspot_x(const GateObject& found, const Name& actor_name) const {
        CHECK(found.id == 2 && actor_name == text(u"probe"));
        calls.push_back("hotspot");
        return hotspot;
    }
};

static void native_gate_routing_and_precedence() {
    GateFixture world;
    const auto run = [&](std::uint32_t flags, bool expected, std::vector<std::string> calls) {
        world.calls.clear();
        CHECK(evaluate_behavior_gate(world, text(u"probe"), text(u"target"), flags) == expected);
        CHECK(world.calls == calls);
    };

    run(0u, false, {"actor", "target"});
    run(0x2u, true, {"actor", "target", "hotspot"});
    run(0x1u, true, {"actor", "target"});
    world.hotspot = 115;
    run(0x2u, false, {"actor", "target", "hotspot"});
    world.hotspot = 86;
    run(0x2u, true, {"actor", "target", "hotspot"});
    world.hotspot = 85;
    run(0x2u, false, {"actor", "target", "hotspot"});
    run(0x6u, true, {"actor", "target"}); // 0x4 dominates proximity
    world.object->room = 22;
    run(0x7u, false, {"actor", "target"}); // 0x1 dominates 0x4 (and requires same identity)
    run(0x2u, false, {"actor", "target"});
    run(0x4u, true, {"actor", "target"});
    world.object->flags = 0x24;
    run(0x4u, false, {"actor", "target"});
    world.object->flags = 0;
    run(0x4u, false, {"actor", "target"});
    world.object->flags = 0x20;
    world.object->room.reset();
    run(0x4u, false, {"actor", "target"});

    run(0x101u, true, {"actor", "room"});
    run(0x102u, false, {"actor", "room"}); // no object to use for hotspot lookup
    run(0x104u, true, {"actor", "room"});
    world.actor->room.reset();
    run(0x101u, false, {"actor", "room"});
    run(0x104u, true, {"actor", "room"});  // only the target room must exist for 0x4
    world.actor.reset();
    run(0x104u, false, {"actor", "room"});
    run(0x4u, false, {"actor", "target"}); // target still looked up even if actor absent
    world.actor = GateObject{1, 21u, 0, 100};
    world.room.reset();
    run(0x104u, false, {"actor", "room"});
}

static void native_gate_distance_arithmetic() {
    const auto min = std::numeric_limits<std::int32_t>::min();
    const auto max = std::numeric_limits<std::int32_t>::max();
    CHECK(within_gate_distance(20, 20));
    CHECK(within_gate_distance(20, 34));
    CHECK(!within_gate_distance(20, 35));
    CHECK(within_gate_distance(20, 6));
    CHECK(!within_gate_distance(20, 5));
    CHECK(within_gate_distance(min, max)); // unsigned representation subtracts to -1
    CHECK(within_gate_distance(0, min));  // CDQ sequence leaves bit pattern 0x80000000
    CHECK(!within_gate_distance(0, max));
}

static void native_gate_queue_integration() {
    GateFixture world;
    ScriptQueue q;
    // 0x1000 supplied by sorted candidate is retained in the delivery but does not
    // remove the recurring watch. 0x100 changes target lookups from object to room.
    q.insert_sorted({text(u"target"), 5, 0x1104u});
    q.watch_sorted(text(u"message"), text(u"route"), text(u"probe"), 5, 0);
    std::vector<std::uint32_t> payloads;
    const auto route = [&](const BehaviorRecord& entry) {
        CHECK(entry.probe_target == text(u"target"));
        payloads.push_back(entry.flags);
        return Delivery::accepted;
    };
    q.tick_world(world, route);
    CHECK((world.calls == std::vector<std::string>{"actor", "room"}));
    CHECK((payloads == std::vector<std::uint32_t>{0x1104u}));
    CHECK(q.watches().size() == 1 && q.watches().front().flags == 0x200);
    q.tick_world(world, route);
    CHECK((payloads == std::vector<std::uint32_t>{0x1104u, 0x1304u}));
    CHECK(q.watches().size() == 1 && q.pending().empty());
}

int main() {
    sorted_insert_and_remove();
    behavior_identity_and_tail_replacement();
    sorted_gate_and_flag_propagation();
    watch_duplicates_and_explicit_target();
    lifecycle_and_retry();
    edge_latch_and_rearm();
    failed_sorted_scan_uses_last_candidate_for_pending_check();
    unlatched_mode_replaces_on_every_match();
    sequence_fifo();
    native_gate_routing_and_precedence();
    native_gate_distance_arithmetic();
    native_gate_queue_integration();
    std::cout << "Build 84 script queue: 12 cases passed (including 120 insertion permutations)\n";
}

#include "peep_live_acceptance.hpp"

#include <algorithm>
#include <stdexcept>

namespace nfh::b84::rebuild::acceptance {
namespace {
constexpr std::string_view ark = "anc/ark";
constexpr std::string_view original = "kit/binoculars";
constexpr std::string_view glued = "kit/binoculars_glue";
constexpr std::string_view ingredient = "superglue";

class Driver {
public:
    explicit Driver(PeepInputPort& port) : port_(port) {}

    PeepSliceResult run() {
        check(port_.startPeep(), "the public input could not start a fresh Showcase Peep");
        await("startup", [&] { return state().state == RunState::running && !state().woodyBusy; });
        check(state().woody && state().woody->room == "room3" && state().woody->point == Point{364, 375},
              "Woody did not start at the actual room3 placement");
        check(state().binoculars && state().binoculars->room == "room1"
              && state().binoculars->point == Point{837, -50} && !state().glued,
              "native unmodified binoculars are missing or incorrectly placed");
        unchangedEmpty("starting inventory and score must not be seeded");
        check(!port_.travelDoor("ancy"), "non-adjacent door accepted from room3");
        check(!port_.use(ark), "remote ark use accepted from room3");
        check(state().woody && state().woody->room == "room3" && !state().woodyBusy,
              "rejected command altered the actor");

        door("room2", "room3/room2", "room2/room3", {282, 413}, {518, 420}, 18, 23);
        door("room1", "room2/room1", "room1/room2", {290, 419}, {1570, 415}, 18, 23);
        check(!port_.combine(original, ingredient), "combine accepted without an acquired superglue item");
        unchangedEmpty("rejected combine changed inventory or score");
        check(state().binoculars && !state().glued && !state().woodyBusy,
              "rejected combine installed or queued a prank");

        // The apparent kit/ancy shortcut has no placed door endpoints in
        // this archive. fro/anc is actually placed in room4.
        door("room4", "room1/room4", "room4/room1", {944, 363}, {1237, 370}, 9, 25);
        door("ancy", "fro/anc", "anc/fro", {290, 413}, {825, 424}, 18, 23);
        const auto arkFirst = port_.journal().size();
        const auto arkStart = state().update;
        check(port_.use(ark), "local ark input was rejected");
        unchangedEmpty("ark issued instant inventory");
        await("ark open/take", [&] {
            auto now = state();
            return !now.woodyBusy && now.superglue == 1;
        });
        const auto openBegin = event(arkFirst, EventKind::ark_open_started, "woody", ark, "ancy");
        const auto open = event(openBegin+1, EventKind::ark_open_finished, "woody", ark, "ancy");
        const auto take = event(open+1, EventKind::ark_take_finished, "woody", ark, "ancy");
        const auto inventory = event(take+1, EventKind::ark_contents_committed, "woody", ark, "ancy");
        check(at(openBegin).update > arkStart && at(open).update > at(openBegin).update
              && at(take).update > at(open).update && at(inventory).update >= at(take).update,
              "ark inventory commit was not caused by completed jobs");
        check(at(openBegin).point == std::optional<Point>{{122, 382}},
              "ark was not opened at its actual hotspot");
        check(state().woody && state().woody->room == "ancy", "ark input teleported Woody");
        check(state().egg == 1 && state().fartbag == 1 && state().superglue == 1,
              "native unnamed transfer must take one of each positive item");
        check(state().quota == 0 && state().distinctTricks == 0 && !state().glued,
              "taking inventory was treated as a prank or a scored reaction");

        door("room4", "anc/fro", "fro/anc", {825, 424}, {300, 413}, 18, 24);
        door("room1", "room4/room1", "room1/room4", {1237, 370}, {944, 363}, 9, 25);
        const auto prankStart = port_.journal().size();
        const auto combineUpdate = state().update;
        check(port_.combine(original, ingredient), "earned superglue could not be used on native binoculars");
        check(state().superglue == 1 && state().binoculars && !state().glued
              && state().quota == 0 && state().distinctTricks == 0,
              "combine input immediately changed world, inventory, or score before ticking");
        await("binoculars combine", [&] { return state().glued && !state().woodyBusy; });
        const auto useStart = event(prankStart, EventKind::prank_action_started,
                                    "woody", original, "room1");
        const auto install = event(useStart+1, EventKind::prank_installed, "woody", glued, "room1");
        check(at(useStart).update > combineUpdate && at(install).update >= at(useStart).update + 23,
              "prank bypassed the authored timed use action");
        check(at(useStart).point == std::optional<Point>{{1573, 416}},
              "prank use began before Woody reached the authored approach");
        check(at(install).point == std::optional<Point>{{0, 0}} && state().glued->room == "room1"
              && state().glued->point == Point{0, 0},
              "native direct-combine result did not use the message placement point");
        check(state().woody && state().woody->room == "room1" && !state().binoculars
              && state().superglue == 0 && state().egg == 1 && state().fartbag == 1,
              "combination failed to remove only its two inputs in the live world");
        check(!port_.combine(original, ingredient), "consumed item/target accepted a duplicate combine");
        // Retreat through an actual door only if the reaction has not happened
        // yet; no neighbor-room edits and no ignore-catch switch.
        if (state().distinctTricks == 0)
            door("room2", "room1/room2", "room2/room1", {1570, 415}, {300, 419}, 15, 24);
        await("naturally dispatched Peep reaction", [&] { return state().distinctTricks != 0; });
        const auto reaction = event(install+1, EventKind::neighbor_reaction_started,
                                    "neighbor", glued, "room1");
        const auto award = event(reaction+1, EventKind::reaction_points_awarded,
                                 "neighbor", glued, "room1");
        const auto& journal = port_.journal();
        const auto scored = std::count_if(journal.begin(), journal.end(), [](const Event& e) {
            return e.kind == EventKind::reaction_points_awarded;
        });
        check(scored == 1 && at(award).value == 30, "the only award must be the first native glue reward");
        check(state().quota == 30 && state().distinctTricks == 1 && state().state == RunState::running,
              "live quota/count did not reach 30/1 or was falsely marked as a completed episode");
        return {state().update, journal.size(), state().quota, state().distinctTricks};
    }

private:
    static constexpr std::size_t perPhaseLimit = 900;
    static constexpr std::uint64_t sliceLimit = 3600;
    PeepInputPort& port_;

    Snapshot state() const { return port_.observe(); }

    void check(bool passed, const char* message) const {
        if (passed) return;
        const auto info = state();
        throw std::runtime_error(std::string(message) + " (update " + std::to_string(info.update)
            + ", Woody room " + (info.woody ? info.woody->room : "<unavailable>") + ")");
    }

    void unchangedEmpty(const char* message) const {
        const auto view = state();
        check(view.superglue == 0 && view.fartbag == 0 && view.egg == 0
              && view.quota == 0 && view.distinctTricks == 0, message);
    }

    void tick(const char* phase) {
        const auto before = state();
        check(before.update < sliceLimit, "Showcase glue slice exceeded its total test budget");
        port_.advanceOneLogicUpdate();
        const auto after = state();
        check(after.update == before.update + 1, "tick did not advance exactly one logic update");
        check(after.state == RunState::starting || after.state == RunState::running, phase);
    }

    template<class Predicate>
    void await(const char* phase, Predicate expected) {
        for (std::size_t i = 0; i < perPhaseLimit; ++i) {
            if (expected()) return;
            tick(phase);
        }
        check(expected(),phase);
    }

    const Event& at(std::size_t i) const { return port_.journal().at(i); }

    std::size_t event(std::size_t begin, EventKind kind, std::string_view actor,
                      std::string_view object, std::string_view room) const {
        const auto& journal = port_.journal();
        for (auto i = begin; i < journal.size(); ++i) {
            const auto& e = journal[i];
            if (i != 0) check(e.update >= journal[i-1].update, "runtime journal is not chronological");
            check(e.update <= state().update, "runtime journal contains an event from its future");
            if (e.kind == kind && e.actor == actor && e.object == object && e.room == room) return i;
        }
        check(false, "expected runtime journal event is missing or out of order");
        return journal.size(); // unreachable after the check
    }

    void door(std::string_view to, std::string_view departure, std::string_view arrival,
              Point approach, Point exit, std::uint64_t minEnter, std::uint64_t minLeave) {
        const auto before = state();
        check(before.woody && before.woody->room != to && !before.woodyBusy,
              "door command must start in another live, idle Woody room");
        const auto from = before.woody->room;
        const auto first = port_.journal().size();
        check(port_.travelDoor(to), "native adjacent door input was rejected");
        check(state().woody && state().woody->room == from, "door command teleported before ticking");
        bool sawTransfer = false;
        std::optional<Placement> transferred;
        await("next native door did not transfer to its destination", [&] {
            const auto now = state();
            check(now.woody && (now.woody->room == from || now.woody->room == to),
                  "door put Woody in a third room or lost his live actor");
            if (now.woody->room == to && !sawTransfer) {
                sawTransfer = true;
                transferred = now.woody;
            } else if (sawTransfer) {
                check(now.woody->room == to, "actor left the destination during the same door job");
            }
            return sawTransfer && !now.woodyBusy;
        });
        const auto enter = event(first, EventKind::door_enter_started, "woody", departure, from);
        const auto done = event(enter+1, EventKind::door_enter_finished, "woody", departure, from);
        const auto moved = event(done+1, EventKind::door_transferred, "woody", arrival, to);
        const auto leave = event(moved+1, EventKind::door_leave_finished, "woody", arrival, to);
        check(at(enter).update > before.update && at(done).update >= at(enter).update + minEnter
              && at(moved).update >= at(done).update && at(leave).update >= at(moved).update + minLeave,
              "door enter/leave phases were missing, out of order, or too short");
        check(at(moved).point && transferred && transferred->point == *at(moved).point,
              "door transfer journal disagrees with live actor placement");
        check(at(enter).point == std::optional<Point>{approach},
              "door enter began before reaching the authored approach");
        check(at(moved).point == std::optional<Point>{exit},
              "door transfer did not use the authored destination exit");
    }
};
} // namespace

PeepSliceResult verifyShowcaseGlueSlice(PeepInputPort& port) {
    return Driver(port).run();
}
} // namespace nfh::b84::rebuild::acceptance

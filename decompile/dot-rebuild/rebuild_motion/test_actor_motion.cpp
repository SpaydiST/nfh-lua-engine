#include "actor_motion.hpp"

#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

using namespace nfh::b84::motion;
namespace routing = nfh::b84::routing;

namespace {

#define CHECK(expression) do { \
    if (!(expression)) { \
        std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expression << '\n'; \
        std::exit(EXIT_FAILURE); \
    } \
} while (false)

Actor actorAt(Point p, std::string animation = "ms1", MoveMode mode = MoveMode::normal) {
    return {{"woody", RoomId{0}, p}, mode, std::move(animation), false};
}

const RoomWalkPath horizontal{{-100, 4}, {100, 30}};

SpeedTable speedTable() {
    SpeedTable speeds;
    speeds.set("mg0", {2, 0, 0});
    speeds.set("mg1", {3, 0, 0});
    speeds.set("mg2", {2, 0, 0});
    speeds.set("mg3", {3, 0, 0});
    return speeds;
}

void nonDoorClickClampsXAndProjectsY() {
    const RoomWalkPath path{{10, -5}, {40, 100}};
    CHECK(projectRoomClick(path, {-20, 33}) == (Point{10, -5}));
    CHECK(projectRoomClick(path, {27, 33}) == (Point{27, -5}));
    CHECK(projectRoomClick(path, {500, -30}) == (Point{40, -5}));
    CHECK(projectRoomClick({{40, 8}, {10, 0}}, {27, -33}) == (Point{10, 8}));
}

void goesViaPathBeforeXThenMovesToGoalY() {
    const auto speeds = speedTable();
    auto actor = actorAt({0, 1});
    WalkStep job{{5, 6}};
    const std::array<Point, 5> positions{{{0, 3}, {0, 4}, {3, 4}, {5, 4}, {5, 6}}};
    const std::array<Direction, 5> directions{
        Direction::plus_y, Direction::plus_y, Direction::plus_x, Direction::plus_x, Direction::plus_y};
    for (std::size_t i = 0; i < positions.size(); ++i) {
        const auto r = tickWalkStep(actor, job, horizontal, speeds);
        CHECK(actor.location.position == positions[i]);
        CHECK(r.direction == directions[i]);
        CHECK(r.status == (i == 4 ? StepStatus::arrived : StepStatus::moving));
        CHECK(r.wrote_position);
    }
    CHECK(actor.animation == "ms2");
}

void canAlignToPathInNegativeY() {
    const auto speeds = speedTable();
    auto actor = actorAt({8, 7});
    WalkStep job{{-4, 7}};
    const auto r = tickWalkStep(actor, job, horizontal, speeds);
    CHECK(r.status == StepStatus::moving && r.direction == Direction::minus_y);
    CHECK(actor.location.position == (Point{8, 5}));
    CHECK(actor.animation == "mg0");
}

void equalXBypassesPathDetour() {
    const auto speeds = speedTable();
    auto actor = actorAt({3, 12});
    WalkStep job{{3, 14}};
    const auto r = tickWalkStep(actor, job, horizontal, speeds);
    CHECK(r.status == StepStatus::arrived && r.direction == Direction::plus_y);
    CHECK(actor.location.position == (Point{3, 14}));
    CHECK(r.move_animation && r.move_animation->frame == -1 && r.move_animation->name == "mg2");
    CHECK(r.idle_animation && r.idle_animation->frame == 0 && r.idle_animation->name == "ms2");
}

void usesSameFacingFirstXStartOffsetAndClampsOvershoot() {
    auto speeds = speedTable();
    speeds.set("mg1", {3, 2, 0});
    speeds.set("mg3", {3, 2, 0});
    auto actor = actorAt({10, 4});
    WalkStep right{{18, 4}};
    CHECK(tickWalkStep(actor, right, horizontal, speeds).status == StepStatus::moving);
    CHECK(actor.location.position == (Point{15, 4}));
    CHECK(tickWalkStep(actor, right, horizontal, speeds).status == StepStatus::arrived);
    CHECK(actor.location.position == (Point{18, 4}));
    CHECK(tickWalkStep(actor, right, horizontal, speeds).status == StepStatus::arrived);

    WalkStep left{{10, 4}};
    CHECK(tickWalkStep(actor, left, horizontal, speeds).status == StepStatus::moving);
    CHECK(actor.location.position == (Point{15, 4})); // Was facing right.
    actor.animation = "ms3";
    CHECK(tickWalkStep(actor, left, horizontal, speeds).status == StepStatus::moving);
    CHECK(actor.location.position == (Point{12, 4})); // No start offset after first update.
    WalkStep new_job{{10, 4}};
    actor.animation = "ms3";
    CHECK(tickWalkStep(actor, new_job, horizontal, speeds).status == StepStatus::arrived);
    CHECK(actor.location.position == (Point{10, 4}));
}

void initialVerticalUpdateConsumesFirstUpdateFlag() {
    auto speeds = speedTable();
    speeds.set("mg1", {3, 6, 0});
    auto actor = actorAt({1, 2});
    WalkStep job{{20, 4}};
    CHECK(tickWalkStep(actor, job, horizontal, speeds).direction == Direction::plus_y);
    CHECK(actor.location.position == (Point{1, 4}));
    actor.animation = "ms1";
    CHECK(tickWalkStep(actor, job, horizontal, speeds).direction == Direction::plus_x);
    CHECK(actor.location.position == (Point{4, 4}));
}

void noiseNotifiedOnceAndUnchangedAnimationNotRepeated() {
    auto speeds = speedTable();
    speeds.set("mg1", {3, 0, 5});
    speeds.set("mg2", {2, 0, 7});
    auto actor = actorAt({0, 4});
    WalkStep job{{6, 8}};
    const auto first = tickWalkStep(actor, job, horizontal, speeds);
    CHECK(first.noise == 5 && first.move_animation && first.move_animation->name == "mg1");
    const auto second = tickWalkStep(actor, job, horizontal, speeds);
    CHECK(!second.noise && !second.move_animation);
    const auto third = tickWalkStep(actor, job, horizontal, speeds);
    CHECK(!third.noise && third.move_animation && third.move_animation->name == "mg2");
    CHECK(tickWalkStep(actor, job, horizontal, speeds).status == StepStatus::arrived);
}

void firstPositiveNoiseCanOccurAfterASilentUpdate() {
    auto speeds = speedTable();
    speeds.set("mg1", {3, 0, 6});
    auto actor = actorAt({0, 2});
    WalkStep job{{3, 4}};
    CHECK(!tickWalkStep(actor, job, horizontal, speeds).noise);
    const auto last = tickWalkStep(actor, job, horizontal, speeds);
    CHECK(last.noise == 6 && last.idle_animation && last.idle_animation->name == "ms1");
    CHECK(last.status == StepStatus::arrived);
}

void mapsAllSevenModeFamiliesAndResolvesSharedIdleTie() {
    struct Case { MoveMode mode; std::string name; std::string idle; };
    for (const auto& c : std::array<Case, 7>{{
        {MoveMode::normal, "mg1", "ms1"},
        {MoveMode::sneak, "sn1", "ms1"},
        {MoveMode::mr, "mr1", "ms1"},
        {MoveMode::mrwc, "mrwc1", "ms1"},
        {MoveMode::bowling, "mgbowling1", "ms0"},
        {MoveMode::skate, "skate1", "ms0"},
        {MoveMode::piewalk, "piewalk1", "ms1"},
    }}) {
        auto actor = actorAt({0, 4}, "placeholder", c.mode);
        SpeedTable speeds;
        speeds.set(c.name, {5, 0, 0});
        WalkStep step{{5, 4}};
        const auto r = tickWalkStep(actor, step, horizontal, speeds);
        CHECK(r.status == StepStatus::arrived);
        CHECK(r.move_animation && r.move_animation->name == c.name);
        CHECK(r.idle_animation && r.idle_animation->name == c.idle);
        CHECK(actor.animation == c.idle);
    }
}

void alreadyAtTargetWritesPositionAndUsesDefaultIdleWithoutSpeed() {
    auto actor = actorAt({1, 1}, "other");
    WalkStep job{{1, 1}};
    const auto r = tickWalkStep(actor, job, horizontal, {});
    CHECK(r.status == StepStatus::arrived && r.wrote_position);
    CHECK(!r.move_animation && !r.direction && !r.noise);
    CHECK(r.idle_animation && r.idle_animation->name == "ms1");
}

void pauseAndMissingSpeedDoNotConsumeState() {
    auto actor = actorAt({0, 4});
    WalkStep step{{6, 4}};
    actor.paused = true;
    const auto pause = tickWalkStep(actor, step, horizontal, {});
    CHECK(pause.status == StepStatus::paused && !pause.wrote_position && step.first_update);
    actor.paused = false;
    const auto miss = tickWalkStep(actor, step, horizontal, {});
    CHECK(miss.status == StepStatus::missing_speed && !miss.wrote_position && step.first_update);
    CHECK(actor.location.position == (Point{0, 4}) && !step.emitted_noise);
    actor.mode = static_cast<MoveMode>(255);
    CHECK(tickWalkStep(actor, step, horizontal, {}).status == StepStatus::invalid_mode);
}

void signedX86ArithmeticAtLimitsIsDefined() {
    constexpr auto max = std::numeric_limits<std::int32_t>::max();
    constexpr auto min = std::numeric_limits<std::int32_t>::min();
    SpeedTable speeds;
    speeds.set("mg1", {5, 0, 0});
    auto actor = actorAt({max - 2, 4});
    WalkStep job{{max, 4}};
    CHECK(tickWalkStep(actor, job, horizontal, speeds).status == StepStatus::moving);
    CHECK(actor.location.position.x == min + 2);
}

void roomPlanUsesCheaperRouteButDoorExecutionResolvesFirstName() {
    routing::RoomGraph graph;
    const auto a = graph.addRoom("a");
    const auto b = graph.addRoom("b");
    const auto slowerExit = graph.addDoor("a/first", {10, 4}, routing::routing_door_mask);
    const auto fasterExit = graph.addDoor("a/second", {5, 4}, routing::routing_door_mask);
    const auto entrance = graph.addDoor("b/entry", {100, 4}, routing::routing_door_mask);
    graph.addLink(a, {b, slowerExit, entrance, 30});
    graph.addLink(a, {b, fasterExit, entrance, 0});
    graph.setHotspot(slowerExit, "woody", {-1, 0});
    graph.setHotspot(entrance, "woody", {1, 0});
    graph.setHotspot(entrance, "woody_out", {11, 3});
    auto actor = actorAt({0, 4});
    actor.location.room = a;
    const auto route = routing::findRoute(graph, actor.location, {b, std::nullopt});
    CHECK(route.status == routing::RouteStatus::found);
    CHECK(route.steps.back().departure_door == fasterExit);
    CHECK(route.steps.back().entry == (Point{101, 4})); // Plain key used in search.
    const auto plan = planWalk(graph, actor, {b, std::nullopt});
    CHECK(plan.status == routing::RouteStatus::found);
    CHECK(plan.rooms == (std::vector<RoomId>{a, b}) && !plan.final_point);
    const auto leg = resolveDoorLeg(graph, a, b);
    CHECK(leg && leg->departure == slowerExit);
    CHECK(doorApproach(graph, *leg, "woody") == (Point{9, 4}));
    CHECK(doorExit(graph, *leg, "woody") == (Point{111, 7}));
    CHECK(doorExit(graph, *leg, "neighbor") == (Point{100, 4}));
    CHECK(!resolveDoorLeg(graph, b, a));
}

void executesTwoRoomsWithHostTransitionAndNoManualSpeedFallback() {
    routing::RoomGraph graph;
    const auto a = graph.addRoom("a");
    const auto b = graph.addRoom("b");
    const auto exit = graph.addDoor("a/exit", {9, 4}, routing::routing_door_mask);
    const auto enter = graph.addDoor("b/enter", {20, 4}, routing::routing_door_mask);
    graph.setHotspot(enter, "woody_out", {1, 0});
    graph.addLink(a, {b, exit, enter, 0});
    auto actor = actorAt({0, 4});
    actor.location.room = a;
    const auto plan = planWalk(graph, actor, {b, projectRoomClick(horizontal, {24, -45})});
    CHECK(plan.status == routing::RouteStatus::found && plan.rooms.size() == 2);
    const auto leg = resolveDoorLeg(graph, plan.rooms.front(), plan.rooms.back());
    CHECK(leg);
    const auto speeds = speedTable();
    WalkStep to_door{doorApproach(graph, *leg, actor.location.name)};
    for (int i = 0; i < 2; ++i)
        CHECK(tickWalkStep(actor, to_door, horizontal, speeds).status == StepStatus::moving);
    CHECK(tickWalkStep(actor, to_door, horizontal, speeds).status == StepStatus::arrived);
    CHECK(actor.location.position == (Point{9, 4}));

    // The animation/transition scheduler is outside this module.
    actor.location.room = leg->destination;
    actor.location.position = doorExit(graph, *leg, actor.location.name);
    CHECK(actor.location.position == (Point{21, 4}));
    CHECK(plan.final_point && *plan.final_point == (Point{24, 4}));
    WalkStep final{*plan.final_point};
    CHECK(tickWalkStep(actor, final, horizontal, speeds).status == StepStatus::arrived);
    CHECK(actor.location.position == (Point{24, 4}) && actor.location.room == b);
}

} // namespace

int main() {
    const auto cases = {
        &nonDoorClickClampsXAndProjectsY,
        &goesViaPathBeforeXThenMovesToGoalY,
        &canAlignToPathInNegativeY,
        &equalXBypassesPathDetour,
        &usesSameFacingFirstXStartOffsetAndClampsOvershoot,
        &initialVerticalUpdateConsumesFirstUpdateFlag,
        &noiseNotifiedOnceAndUnchangedAnimationNotRepeated,
        &firstPositiveNoiseCanOccurAfterASilentUpdate,
        &mapsAllSevenModeFamiliesAndResolvesSharedIdleTie,
        &alreadyAtTargetWritesPositionAndUsesDefaultIdleWithoutSpeed,
        &pauseAndMissingSpeedDoNotConsumeState,
        &signedX86ArithmeticAtLimitsIsDefined,
        &roomPlanUsesCheaperRouteButDoorExecutionResolvesFirstName,
        &executesTwoRoomsWithHostTransitionAndNoManualSpeedFallback,
    };
    for (auto test : cases) test();
    std::cout << cases.size() << " actor-motion behavior tests passed\n";
}

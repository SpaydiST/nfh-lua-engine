#include "world_result.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace nfh::b84::rebuild;
using namespace nfh84::rules;

void require(bool ok, const char* text, int line) {
    if (!ok) throw std::runtime_error(std::string("Line ") + std::to_string(line) + ": " + text);
}
#define CHECK(...) require((__VA_ARGS__), #__VA_ARGS__, __LINE__)

Catalog catalog() {
    Catalog c;
    c.sets = {
        {"tutorial", "", SetState::playable},
        {"main", "skippedDestination", SetState::playable},
        {"following", "", SetState::locked},
        {"skippedDestination", "", SetState::locked},
    };
    c.levels = {
        {"training", "tutorial", LevelState::playable},
        {"level_peep", "main", LevelState::playable, 4, 0, 0, 50, 3600},
        {"level_sofa", "main", LevelState::playable, 4, 0, 0, 50, 3600},
        {"level_mail", "main", LevelState::playable, 4, 0, 0, 50, 3600},
        {"dummy", "main", LevelState::illegal},
        {"nextRoom", "following", LevelState::locked, 4, 0, 0, 50, 3600},
        {"badPair", "skippedDestination", LevelState::playable, 0, 0, 0, 25},
    };
    return c;
}

void rejectedResultsDoNotMutate() {
    UserData p(catalog());
    const auto before = p.writeXml();
    const auto run = [&](std::string_view id, Mode m, i32 progress) {
        return commitWorldResult(p, id, {m, {progress, 0, false}, 123});
    };
    for (Mode m : {Mode::running, Mode::mode1, Mode::mode2, Mode::caught, Mode::timeout})
        CHECK(run("level_peep", m, 100) == ApplyWorldResult::not_win);
    CHECK(run("level_peep", static_cast<Mode>(9), 100) == ApplyWorldResult::invalid_result);
    CHECK(run("level_peep", Mode::won, -1) == ApplyWorldResult::invalid_result);
    CHECK(run("level_peep", Mode::won, 101) == ApplyWorldResult::invalid_result);
    CHECK(run("noStage", Mode::won, 100) == ApplyWorldResult::unknown_level);
    CHECK(run("dummy", Mode::won, 100) == ApplyWorldResult::inaccessible_level);
    CHECK(run("nextRoom", Mode::won, 100) == ApplyWorldResult::inaccessible_level);
    CHECK(run("badPair", Mode::won, 100) == ApplyWorldResult::inaccessible_level);
    CHECK(p.writeXml() == before);

    auto invalid = catalog();
    invalid.levels.at(1).minquota = 101;
    UserData badMinimum(invalid);
    CHECK(commitWorldResult(badMinimum, "level_peep", {Mode::won, {90}, 12})
          == ApplyWorldResult::invalid_level);
    invalid = catalog();
    invalid.levels.at(1).quota = -1;
    UserData badQuota(invalid);
    CHECK(commitWorldResult(badQuota, "level_peep", {Mode::won, {90}, 12})
          == ApplyWorldResult::invalid_level);
}

void resolvedModesAndAdvancement() {
    UserData p(catalog());
    // Resolve through the modeled world branch; a collision wins priority
    // over a full score, and the bridge does not re-adjudicate it.
    Score s{100, 8, true};
    auto m = computeMode(Mode::running, s, 50, false, {}, {1, 1, 0, 0, false});
    CHECK(m == Mode::caught && !s.dirty);
    CHECK(commitWorldResult(p, "level_peep", {m, s, 15}) == ApplyWorldResult::not_win);
    CHECK(p.findLevel("level_peep")->quota == 0);

    // Time expiry may be a win when the minimum is met.
    s = {80, 0, false};
    m = computeMode(Mode::running, s, 50, false, {361, 360}, {});
    CHECK(m == Mode::won);
    CHECK(commitWorldResult(p, "level_peep", {m, s, 222}) == ApplyWorldResult::applied);
    CHECK(p.findLevel("level_peep")->state == LevelState::finished);
    CHECK(p.findLevel("level_peep")->quota == 80);
    CHECK(p.findLevel("level_peep")->score == 222);
    CHECK(p.findLevel("level_peep")->minquota == 50);
    CHECK(p.findLevel("level_peep")->reachable == 4);
    CHECK(p.findLevel("level_peep")->time == 3600);
    CHECK(p.findSet("main")->state == SetState::playable);
    CHECK(p.findSet("following")->state == SetState::locked);

    auto snapshot = p.writeXml();
    CHECK(commitWorldResult(p, "level_peep", {Mode::won, {79}, 999}) == ApplyWorldResult::below_best);
    CHECK(p.writeXml() == snapshot);
    CHECK(commitWorldResult(p, "level_peep", {Mode::won, {80}, -7}) == ApplyWorldResult::applied);
    CHECK(p.findLevel("level_peep")->quota == 80 && p.findLevel("level_peep")->score == -7);

    // An alternate goal may resolve a real win below minimum, which updates
    // the record but does not increment the set's completed/ranked count.
    s = {49, 0, true};
    m = computeMode(Mode::running, s, 50, true, {}, {});
    CHECK(m == Mode::won);
    CHECK(commitWorldResult(p, "level_sofa", {m, s, 9}) == ApplyWorldResult::applied);
    CHECK(p.findLevel("level_sofa")->state == LevelState::playable);
    CHECK(p.findLevel("level_sofa")->quota == 49);
    CHECK(p.findSet("following")->state == SetState::locked);

    CHECK(commitWorldResult(p, "level_sofa", {Mode::won, {90}, 262}) == ApplyWorldResult::applied);
    CHECK(p.findLevel("level_sofa")->state == LevelState::perfect);
    CHECK(p.findSet("following")->state == SetState::playable);
    CHECK(p.findLevel("nextRoom")->state == LevelState::playable);
    CHECK(p.findSet("skippedDestination")->state == SetState::locked);
    CHECK(p.findSet("main")->state == SetState::playable);

    CHECK(commitWorldResult(p, "level_mail", {Mode::won, {50}, 21}) == ApplyWorldResult::applied);
    CHECK(p.findSet("main")->state == SetState::bronze);
    CHECK(commitWorldResult(p, "level_mail", {Mode::won, {91}, 22}) == ApplyWorldResult::applied);
    CHECK(p.findSet("main")->state == SetState::silver);
    CHECK(commitWorldResult(p, "level_peep", {Mode::won, {100}, 23}) == ApplyWorldResult::applied);
    CHECK(p.findSet("main")->state == SetState::gold);
    CHECK(p.findSet("tutorial")->state == SetState::playable);

    // New rebuilt XML persists the exact split fields without touching .ngh.
    UserData q(catalog());
    q.readXml(p.writeXml());
    CHECK(q.writeXml() == p.writeXml());
    CHECK(q.findLevel("level_peep")->quota == 100 && q.findLevel("level_peep")->score == 23);
    CHECK(q.findLevel("level_peep")->state == LevelState::perfect);
}
} // namespace

int main() {
    try {
        rejectedResultsDoNotMutate();
        resolvedModesAndAdvancement();
        std::cout << "World result -> UserData: validated gates, tie updates, rank, set eligibility and round-trip passed\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

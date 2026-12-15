#include "world_rules.hpp"
#include <cassert>
#include <limits>
#include <initializer_list>
using namespace nfh84::rules;

int main() {
    Score score{90, 0, false};
    addScore(score, 9, 3);
    assert(score.progress == 100 && score.bonusCount == 1 && !score.dirty);
    assert(computeMode(Mode::running, score, 60, true, {}, {}) == Mode::running);
    score.dirty = true;
    assert(computeMode(Mode::running, score, 60, false, {}, {}) == Mode::won && !score.dirty);
    addScore(score, -101, 0);
    assert(score.progress == 0 && score.bonusCount == 1);
    addScore(score, 1, std::numeric_limits<i32>::max());
    assert(score.progress == 0 && score.bonusCount == 2);
    score = {60, 0, true};
    assert(computeMode(Mode::running, score, 60, false, {}, {}) == Mode::running);
    assert(computeMode(Mode::mode1, score, 60, false, {}, {}) == Mode::won);
    assert(computeMode(Mode::mode1, score, 61, false, {}, {}) == Mode::mode2);
    score.dirty = true;
    assert(computeMode(Mode::running, score, 61, true, {13, 12}, {}) == Mode::won);
    assert(computeMode(Mode::running, score, 61, false, {12, 12}, {}) == Mode::running);
    assert(computeMode(Mode::running, score, 61, false, {13, 12}, {}) == Mode::timeout);
    assert(computeMode(Mode::running, score, 60, false, {13, 12}, {}) == Mode::won);
    assert(computeMode(Mode::running, score, 61, false, {13, 0}, {}) == Mode::running);
    // Catch wins over simultaneous goal and timeout; zero is never a room.
    for (u32 a : {0u, 1u, 2u}) for (u32 b : {0u, 1u, 2u})
    for (u32 f : {0u, 4u, 8u}) for (u32 g : {0u, 4u, 8u})
    for (bool frozen : {false, true}) {
        score = {100, 0, true};
        const auto m = computeMode(Mode::running, score, 60, false, {13, 12}, {a,b,f,g,frozen});
        bool caught = a != 0 && a == b && f != 4 && g != 4 && !frozen;
        assert(m == (caught ? Mode::caught : Mode::won));
        assert(!score.dirty);
    }
    Record r{80, 5, 2};
    assert(!updateRecord(Mode::caught, {100}, 60, 7, r));
    assert(!updateRecord(Mode::won, {79}, 60, 7, r));
    assert(r.best == 80 && r.tag14 == 5 && r.rank == 2);
    assert(updateRecord(Mode::won, {80}, 81, 7, r) && r.rank == 2 && r.tag14 == 7);
    assert(updateRecord(Mode::won, {89}, 89, 8, r) && r.rank == 3);
    assert(updateRecord(Mode::won, {90}, 95, 9, r) && r.rank == 4);

    Clock clock{0, 12};
    Combo combo{};
    u32 countdown = 2;
    extendCombo(combo, 2, 1, 120);
    extendCombo(combo, 1, 2, 90);
    assert(combo.scale == 90 && combo.remaining == 2 && combo.delay == 60);
    for (unsigned i = 0; i < 60; ++i) {
        auto signals = tickTimers(countdown, combo, clock);
        assert(signals.clear6c == (i == 1));
        assert(signals.reportClock == (i == 0 || i == 12));
        assert(signals.comboChanged && combo.remaining == 2);
        if (i >= 12) assert(clock.elapsed == 13);
    }
    assert(combo.delay == 0 && combo.flag == 2);
    assert(tickTimers(countdown, combo, clock).comboChanged && combo.remaining == 1);
    assert(tickTimers(countdown, combo, clock).comboChanged && combo.flag == 0);
    clock = {9, 0};
    auto quiet = tickTimers(countdown, combo, clock);
    assert(!quiet.comboChanged && !quiet.reportClock && !quiet.clear6c && clock.elapsed == 9);
}

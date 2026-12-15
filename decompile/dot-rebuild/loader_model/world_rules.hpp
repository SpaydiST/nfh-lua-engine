#pragma once
// Build 84: a portable model of *selected* game rules, not an ABI struct.
// Input facts are obtained by the caller; no pointer reads, XML, UI or game DLLs.
#include <cstdint>

namespace nfh84::rules {
using u32 = std::uint32_t;
using i32 = std::int32_t;

// Values 1 and 2 have distinct control flow but no proven user-facing names.
enum class Mode : u32 { running = 0, mode1 = 1, mode2 = 2, caught = 3, timeout = 4, won = 5 };

struct Score {
    i32 progress = 0;      // World +0x60 (valid range 0..100)
    u32 bonusCount = 0;    // +0x64
    bool dirty = false;    // +0x8a
};

// 0x438070. Does not itself mark the score dirty. The position argument
// and HUD output do not participate in this arithmetic. Model the signed
// comparison following a 32-bit addition without signed overflow in C++.
inline void addScore(Score& s, i32 points, i32 bonus) {
    const auto bits = u32(s.progress) + u32(points) + u32(bonus);
    s.progress = (bits & 0x80000000u) ? 0 : (bits > 100 ? 100 : i32(bits));
    if (bonus != 0) ++s.bonusCount;
}

struct Clock { u32 elapsed = 0, limit = 0; }; // +0x58, +0x5c
struct Presence {
    // Equal nonzero IDs mean the two actors resolved to the same room.
    // Use zero for a missing actor or missing room.
    u32 woodyRoom = 0, neighborRoom = 0;
    u32 woodyFlags = 0, neighborFlags = 0;
    bool neighborFrozen = false;
};

// 0x436bb0: for use in running or mode1, as in 0x439cd0.
// match10 is cfg[+0x10] == readField4(world[+0x14]); the broader meaning
// of this field is not assumed. Caller supplies an existing level record.
inline Mode computeMode(Mode mode, Score& s, i32 target, bool match10,
                        const Clock& clock, const Presence& actors) {
    const bool check = s.dirty || mode == Mode::mode1;
    const bool goal = check && (s.progress >= (mode == Mode::mode1 ? target : 100) || match10);
    if (check) s.dirty = false;
    if (actors.woodyRoom && actors.woodyRoom == actors.neighborRoom &&
        !actors.neighborFrozen && ((actors.woodyFlags | actors.neighborFlags) & 4u) == 0)
        return Mode::caught;
    if (goal) return Mode::won;
    if (clock.limit && clock.elapsed > clock.limit)
        return s.progress < target ? Mode::timeout : Mode::won;
    return mode == Mode::mode1 ? Mode::mode2 : Mode::running;
}

// Projection of 0x437de0 onto the level record, excluding events and saving.
struct Record { u32 best = 0; i32 tag14 = 0; i32 rank = 0; };
inline bool updateRecord(Mode result, const Score& s, i32 target, i32 tag, Record& r) {
    if (result != Mode::won || r.best > u32(s.progress)) return false;
    r.best = u32(s.progress);
    r.tag14 = tag;
    if (s.progress >= 90) r.rank = 4;
    else if (s.progress >= target) r.rank = 3;
    return true;
}

struct Combo {
    u32 remaining = 0, scale = 0, delay = 0;  // +0x70/74/78
    std::uint8_t flag = 0;                    // +0x7c
};

// 0x438b90: scale comes from World +0x84 (default 120 in 0x43b9b0).
inline void extendCombo(Combo& combo, u32 requested, std::uint8_t flag, u32 scale) {
    combo.scale = scale;
    if (requested > combo.remaining) combo.remaining = requested;
    combo.delay = 60;
    combo.flag = flag;
}

struct TimerSignals { bool clear6c, comboChanged, reportClock; };

// 0x438a80 runs *after* the world update in 0x43af30 when +0x88 is set.
// reportClock refers to the elapsed value on entry, before the increment.
inline TimerSignals tickTimers(u32& countdown6c, Combo& combo, Clock& clock) {
    TimerSignals out{};
    if (countdown6c && --countdown6c == 0) out.clear6c = true;
    if (combo.remaining || combo.delay) {
        if (combo.delay) --combo.delay;
        else if (--combo.remaining == 0) combo.flag = 0;
        out.comboChanged = true;
    }
    if (clock.limit) {
        if (clock.elapsed > clock.limit) clock.elapsed = clock.limit;
        else if (clock.elapsed % 12 == 0) out.reportClock = true;
        ++clock.elapsed;
    }
    return out;
}
} // namespace nfh84::rules

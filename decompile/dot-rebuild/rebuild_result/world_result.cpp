#include "world_result.hpp"

#include <type_traits>

namespace nfh::b84::rebuild {
namespace {
constexpr int perfectRank = 4;
constexpr int finishedRank = 3;
static_assert(static_cast<int>(LevelState::perfect) == perfectRank);
static_assert(static_cast<int>(LevelState::finished) == finishedRank);

constexpr bool isPercent(std::int32_t value) noexcept { return value >= 0 && value <= 100; }
}

ApplyWorldResult commitWorldResult(UserData& p, std::string_view id,
                                  const ResolvedWorldResult& resolved) {
    using namespace nfh84::rules;
    switch (resolved.mode) {
    case Mode::won: break;
    case Mode::running:
    case Mode::mode1:
    case Mode::mode2:
    case Mode::caught:
    case Mode::timeout: return ApplyWorldResult::not_win;
    default: return ApplyWorldResult::invalid_result;
    }

    if (!isPercent(resolved.score.progress)) return ApplyWorldResult::invalid_result;
    const auto* level = p.findLevel(id);
    if (!level) return ApplyWorldResult::unknown_level;
    const auto* group = p.findSet(level->set);
    if (!group || group->state < SetState::playable || level->state < LevelState::playable)
        return ApplyWorldResult::inaccessible_level;
    if (!isPercent(level->quota) || !isPercent(level->minquota)) return ApplyWorldResult::invalid_level;

    // 0x437e9b/0x437ea9 use +0x18 (serialized "quota") for best.
    // 0x437eb8 writes the opaque scalar into +0x14 (serialized "score").
    // updateRecord accepts ties, leaves rank unchanged for sub-threshold wins,
    // produces 3/4 at the observed finish/perfect thresholds.
    Record r{static_cast<u32>(level->quota), level->score, static_cast<int>(level->state)};
    if (!updateRecord(resolved.mode, resolved.score, level->minquota, resolved.scoreTag, r))
        return ApplyWorldResult::below_best;
    return p.applyResolvedWorldRecord(id, static_cast<i32>(r.best), r.tag14,
                                      static_cast<LevelState>(r.rank))
        ? ApplyWorldResult::applied : ApplyWorldResult::invalid_level;
}
} // namespace nfh::b84::rebuild

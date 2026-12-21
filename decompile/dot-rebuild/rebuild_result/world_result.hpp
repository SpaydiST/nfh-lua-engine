#pragma once

#include "../loader_model/world_rules.hpp"
#include "../rebuild_app/UserData.hpp"

#include <cstdint>
#include <string_view>

namespace nfh::b84::rebuild {

struct ResolvedWorldResult {
    nfh84::rules::Mode mode{};
    nfh84::rules::Score score{};
    // World trick table +0x04, the number of distinct trick records
    // executed in this run. The PE persists this in "score", not "quota".
    // This field remains generic for the earlier standalone result bridge;
    // a live run should obtain it from ReactionScorer.
    std::int32_t scoreTag{};
};

enum class ApplyWorldResult {
    applied,
    not_win,
    invalid_result,
    unknown_level,
    inaccessible_level,
    invalid_level,
    below_best
};

// Accept facts from the owner of the actual active run, not from UI or a
// serialized save. No file I/O, no automatic save, no mode recomputation.
[[nodiscard]] ApplyWorldResult commitWorldResult(
    UserData& profile, std::string_view activeLevelId, const ResolvedWorldResult& result);

} // namespace nfh::b84::rebuild

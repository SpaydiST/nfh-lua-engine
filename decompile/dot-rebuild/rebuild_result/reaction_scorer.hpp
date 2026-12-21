#pragma once

#include "../rebuild_loader/level_config.hpp"
#include "world_result.hpp"

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nfh::b84::rebuild {

// This is a trusted simulation event, emitted by the run owner on entry to a
// verified Reaction job, never by recipe installation or a caller's UI.
struct VerifiedReaction {
    std::string_view trickId;
    bool comboActive{}; // actual World +0x70 != 0; this scorer does not own timers
};

struct ReactionAward {
    std::uint32_t rewardIndex{}; // index used for this invocation, before increment
    std::int32_t base{};
    std::int32_t bonus{};
    bool first{};
};

struct ReactionQuote {
    ReactionAward award;
    std::int32_t angryTime; // -1 selects current World fallback +0x84
};

// Portable projection of the awards portion of 0x47bd00. Animation, AI,
// asynchronous callbacks, event sound, combo timing and end modes live outside.
class ReactionScorer {
public:
    explicit ReactionScorer(const std::vector<nfh84::config::Trick>& authored);

    // Unknown trick: no record changes and no award. A known zero reward can
    // change the distinct count/index but does not touch progress or bonuses.
    [[nodiscard]] std::optional<ReactionAward> recordReaction(VerifiedReaction event);
    // Inspect the next reward without consuming it, so a runtime can validate
    // required successor jobs before actually awarding a reaction.
    [[nodiscard]] std::optional<ReactionQuote> quoteReaction(VerifiedReaction event) const;
    void markResultDirty() noexcept { score_.dirty = true; }
    void acknowledgeResultCheck() noexcept { score_.dirty = false; }

    const nfh84::rules::Score& score() const noexcept { return score_; }
    std::int32_t distinctCount() const noexcept { return distinct_; }

    // Exact equality per 0x436c67, not a threshold. The host still owns the
    // dirty/catch/mode/timeout branches and calls this with the active level.
    bool matchesReachable(std::int32_t reachable) const noexcept {
        return distinct_ == reachable;
    }
    ResolvedWorldResult snapshotForMode(nfh84::rules::Mode mode) const noexcept {
        return {mode, score_, distinct_};
    }

private:
    std::map<std::string,nfh84::config::TrickValues,std::less<>> tricks_;
    nfh84::rules::Score score_{};
    std::int32_t distinct_{};
};
} // namespace nfh::b84::rebuild

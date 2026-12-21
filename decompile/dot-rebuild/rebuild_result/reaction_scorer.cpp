#include "reaction_scorer.hpp"

#include <limits>
#include <stdexcept>

namespace nfh::b84::rebuild {

ReactionScorer::ReactionScorer(const std::vector<nfh84::config::Trick>& authored) {
    if (authored.size() > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()))
        throw std::invalid_argument("Too many authored tricks");
    for (const auto& trick : authored) {
        if (trick.name.empty()
            || !tricks_.emplace(trick.name, nfh84::config::initializeTrickValues(trick)).second)
            throw std::invalid_argument("Invalid or duplicate authored trick ID");
    }
}

std::optional<ReactionQuote> ReactionScorer::quoteReaction(VerifiedReaction event) const {
    const auto found = tricks_.find(event.trickId);
    if (found == tricks_.end()) return {};

    const auto& trick = found->second;
    const auto index = trick.rewardIndex;
    const auto base = trick.quota[index];
    const auto bonus = base != 0 && event.comboActive ? 3 : 0;
    return ReactionQuote{{index, base, bonus, index == 0}, trick.angryTime};
}

std::optional<ReactionAward> ReactionScorer::recordReaction(VerifiedReaction event) {
    // Single owner/simulation thread, with no callbacks between quote and
    // application. The same lookup owns the private index on both paths.
    const auto quote = quoteReaction(event);
    if (!quote) return {};
    auto& trick = tricks_.find(event.trickId)->second;
    const auto& award = quote->award;
    if (award.first) ++distinct_;
    if (award.rewardIndex < 3) ++trick.rewardIndex;
    if (award.base != 0) nfh84::rules::addScore(score_, award.base, award.bonus);
    return award;
}
} // namespace nfh::b84::rebuild

#include "reaction_scorer.hpp"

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

void checkAwardSemantics() {
    ReactionScorer test({{"world/trick", {16, 8, 0, 3}, {}},
                         {"empty", {}, {}},
                         {"negative", {-100, {}, {}, {}}, {}}});
    CHECK(!test.recordReaction({"WORLD/trick", true}));
    CHECK(test.distinctCount() == 0 && test.score().progress == 0);
    CHECK(test.matchesReachable(0) && !test.matchesReachable(1));

    auto award = test.recordReaction({"world/trick", false});
    CHECK(award && award->rewardIndex == 0 && award->first && award->base == 16 && award->bonus == 0);
    CHECK(test.distinctCount() == 1 && test.score().progress == 16 && !test.score().dirty);
    CHECK(test.matchesReachable(1) && !test.matchesReachable(0));

    award = test.recordReaction({"world/trick", true});
    CHECK(award && award->rewardIndex == 1 && !award->first && award->base == 8 && award->bonus == 3);
    CHECK(test.distinctCount() == 1 && test.score().progress == 27 && test.score().bonusCount == 1);

    award = test.recordReaction({"world/trick", true});
    CHECK(award && award->rewardIndex == 2 && !award->first && award->base == 0 && award->bonus == 0);
    CHECK(test.score().progress == 27 && test.score().bonusCount == 1 && !test.score().dirty);

    for (unsigned j = 0; j < 20; ++j) {
        award = test.recordReaction({"world/trick", true});
        CHECK(award && award->rewardIndex == 3 && !award->first && award->base == 3 && award->bonus == 3);
    }
    CHECK(test.distinctCount() == 1 && test.score().progress == 100 && test.score().bonusCount == 21);

    award = test.recordReaction({"empty", true});
    CHECK(award && award->first && award->base == 0 && award->bonus == 0);
    CHECK(test.distinctCount() == 2 && test.score().progress == 100 && test.score().bonusCount == 21);

    award = test.recordReaction({"negative", false});
    CHECK(award && award->first && award->base == -100 && award->bonus == 0);
    CHECK(test.distinctCount() == 3 && test.score().progress == 0 && !test.score().dirty);
    test.markResultDirty();
    CHECK(test.snapshotForMode(Mode::running).score.dirty);
    CHECK(test.snapshotForMode(Mode::won).scoreTag == 3);
    test.acknowledgeResultCheck();
    CHECK(!test.score().dirty);
}

void checkDuplicateRejection() {
    bool rejected = false;
    try {
        ReactionScorer invalid({{"same", {1}, {}}, {"same", {2}, {}}});
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    CHECK(rejected);
}
} // namespace

int main() {
    try {
        checkAwardSemantics();
        checkDuplicateRejection();
        std::cout << "REACTION_SCORE_OK distinct count, authored quotas, index saturation, combo and callback\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

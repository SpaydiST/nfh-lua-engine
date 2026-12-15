#include "reaction_scorer.hpp"

#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_integration/campaign_catalog.hpp"

#include <array>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
namespace fs = std::filesystem;
using namespace nfh::b84::rebuild;
using namespace nfh84::rules;

void require(bool ok, const char* text, int line) {
    if (!ok) throw std::runtime_error(std::string("Line ") + std::to_string(line) + ": " + text);
}
#define CHECK(...) require((__VA_ARGS__), #__VA_ARGS__, __LINE__)

class TestProfileDirectory {
public:
    TestProfileDirectory() {
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
        const auto root = fs::temp_directory_path();
        for (unsigned attempt = 0; attempt < 64; ++attempt) {
            auto path = root / ("nfh84-showcase-result-" + std::to_string(stamp)
                                + "-" + std::to_string(attempt));
            std::error_code error;
            if (fs::create_directory(path, error)) {
                path_ = std::move(path);
                return;
            }
            if (error && error != std::errc::file_exists)
                throw std::runtime_error("Cannot create isolated test profile: " + error.message());
        }
        throw std::runtime_error("Cannot reserve isolated test profile");
    }

    ~TestProfileDirectory() {
        if (path_.empty()) return;
        std::error_code error;
        fs::remove(path_ / UserData::filename, error);
        fs::remove(path_, error);
    }

    TestProfileDirectory(const TestProfileDirectory&) = delete;
    TestProfileDirectory& operator=(const TestProfileDirectory&) = delete;
    const fs::path& path() const noexcept { return path_; }

private:
    fs::path path_;
};

void checkCampaign(const fs::path& input) {
    const auto archive = nfh::bnd::Archive::open(input);
    const auto raw = archive.read("leveldata.xml");
    CHECK(raw.size() >= 2 && raw[0] == 0xff && raw[1] == 0xfe);
    const std::string native(raw.begin(), raw.end());
    const auto catalog = nfh::rebuild::readCampaignCatalog(native);
    const TestProfileDirectory temporary;
    UserData profile(catalog);
    CHECK(!profile.load(temporary.path()));

    CHECK(archive.count() == 235);
    CHECK(!archive.read("tutorial_1/level.xml").empty());
    CHECK(!archive.read("level_barbecue/level.xml").empty());
    CHECK(catalog.sets.size() == 4 && catalog.levels.size() == 3);
    CHECK(catalog.sets[0].name == "tutorial" && catalog.sets[1].name == "set01");
    CHECK(catalog.sets[2].name == "set02" && catalog.sets[3].name == "set03");
    CHECK(catalog.levels[0].name == "level_peep" && catalog.levels[1].name == "level_sofa"
          && catalog.levels[2].name == "level_mail");
    for (const auto& level : catalog.levels) {
        CHECK(level.state == LevelState::playable && level.set == "set01");
        CHECK(level.minquota == 50 && level.time == 3600 && level.reachable == 4);
        CHECK(level.quota == 0 && level.score == 0);
    }

    // Catalog and trick quotas are from the native archive. Scripted inputs
    // are successful Reaction job observations for a component test only,
    // not a claim that the rebuilt host performed these actions or callbacks.
    using TrickExpectation = std::pair<std::string_view, i32>;
    auto complete = [&](UserData& current, const std::string& id,
                        const std::array<TrickExpectation, 4>& events,
                        i32 expectedQuota, LevelState expectedRank) {
        const auto* level = current.findLevel(id);
        CHECK(level != nullptr && level->reachable == static_cast<i32>(events.size()));
        const auto rawTricks = archive.read(id + "/tricks.xml");
        const std::string trickText(rawTricks.begin(), rawTricks.end());
        ReactionScorer scorer(nfh84::config::parseTricks(trickText));
        const auto before = current.writeXml();

        for (std::size_t n = 0; n < events.size(); ++n) {
            const auto& [trick, quota] = events[n];
            const auto award = scorer.recordReaction({trick, false});
            CHECK(award && award->first && award->base == quota && award->rewardIndex == 0);
            CHECK(award->bonus == 0 && scorer.distinctCount() == static_cast<i32>(n+1));
            if (n == 0) {
                // A new Reaction job for an already-used real record (not
                // repeated polling of the same job) advances its own index.
                for (u32 uses = 1; uses <= 5; ++uses) {
                    const auto duplicate = scorer.recordReaction({trick, true});
                    CHECK(duplicate && !duplicate->first && duplicate->base == 0 && duplicate->bonus == 0);
                    CHECK(duplicate->rewardIndex == (uses < 3 ? uses : 3));
                    CHECK(scorer.distinctCount() == 1 && scorer.score().progress == quota);
                }
            }

            CHECK(!scorer.score().dirty);
            scorer.markResultDirty();
            auto scoreForMode = scorer.score();
            const auto result = computeMode(Mode::running, scoreForMode, level->minquota,
                                            scorer.matchesReachable(level->reachable), {}, {});
            CHECK(!scoreForMode.dirty);
            scorer.acknowledgeResultCheck();
            const auto applied = commitWorldResult(current, id, scorer.snapshotForMode(result));
            if (n+1 < events.size()) {
                CHECK(result == Mode::running && applied == ApplyWorldResult::not_win);
                CHECK(current.writeXml() == before);
            } else {
                CHECK(result == Mode::won && applied == ApplyWorldResult::applied);
            }
        }
        CHECK(current.findLevel(id)->state == expectedRank);
        CHECK(current.findLevel(id)->quota == expectedQuota);
        CHECK(current.findLevel(id)->score == 4);
    };

    CHECK(commitWorldResult(profile, "tutorial_1", {Mode::won, {100}, 9})
          == ApplyWorldResult::unknown_level);
    CHECK(!fs::exists(temporary.path() / UserData::filename));
    complete(profile, "level_peep", {{{"kit/binoculars_glue", 30}, {"lir/sofa_fartbag", 25},
                                       {"lir/twistedantenna", 20}, {"kit/microwavedirty", 16}}},
             91, LevelState::perfect);
    CHECK(profile.findSet("set02")->state == SetState::locked); // only one out of three
    profile.save(temporary.path());
    UserData reloaded(catalog);
    CHECK(reloaded.load(temporary.path()));
    CHECK(reloaded.findLevel("level_peep")->quota == 91 && reloaded.findLevel("level_peep")->score == 4);
    CHECK(reloaded.writeXml() == profile.writeXml());

    complete(reloaded, "level_sofa", {{{"kit/microwavedirty", 10}, {"toi/toiletstuffed", 10},
                                         {"kit/laxativebeer", 18}, {"lir/sofa_broken", 25}}},
             63, LevelState::finished);
    CHECK(reloaded.findSet("set01")->state == SetState::playable);
    CHECK(reloaded.findSet("set02")->state == SetState::playable); // now two out of three
    CHECK(reloaded.findSet("set03")->state == SetState::locked); // no same-pass cascade

    complete(reloaded, "level_mail", {{{"anc/mum_smeared", 10}, {"kit/microwavedirty", 10},
                                         {"anc/mailbox_trap", 20}, {"kit/candlebox_boom", 25}}},
             65, LevelState::finished);
    CHECK(reloaded.findSet("set01")->state == SetState::bronze);
    CHECK(reloaded.findSet("set02")->state == SetState::gold); // empty later set on this new pass
    CHECK(reloaded.findSet("set03")->state == SetState::playable);
    reloaded.save(temporary.path()); // exercise replacing the first rebuilt save

    UserData final(catalog);
    CHECK(final.load(temporary.path()));
    CHECK(final.writeXml() == reloaded.writeXml());
    CHECK(final.findLevel("level_mail")->quota == 65 && final.findLevel("level_mail")->score == 4);
    CHECK(final.findSet("tutorial")->state == SetState::playable);
    CHECK(!final.findLevel("level_barbecue"));
    CHECK(!fs::exists(temporary.path() / "userdata.ngh"));
    std::cout << "SHOWCASE_RESULT_OK archive_entries=235 sets=4 playable_levels=3 "
                 "scripted_reaction_runs=3 save_reload=2; not gameplay or native save parity\n";
}
} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: nfh84_real_campaign_result_test /path/to/Showcase/gamedata.bnd\n";
        return 2;
    }
    try {
        checkCampaign(argv[1]);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

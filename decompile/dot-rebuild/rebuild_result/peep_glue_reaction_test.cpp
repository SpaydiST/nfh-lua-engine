#include "peep_glue_reaction.hpp"
#include "peep_stock_neighbor.hpp"

#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_bnd/bnd.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
namespace pn = nfh::b84::rebuild::peep_neighbor;
namespace jobs = nfh::b84::rebuild::timing;
using nfh::b84::rebuild::ReactionScorer;
using Kind = pn::GlueEventKind;

void require(bool ok, const char* text, int line) {
    if (!ok) throw std::runtime_error(std::string("Line ") + std::to_string(line) + ": " + text);
}
#define CHECK(...) require((__VA_ARGS__), #__VA_ARGS__, __LINE__)

class TestWorld final : public pn::GlueReactionRuntime, public jobs::TimingHost {
public:
    jobs::Name actor = u"neighbor";
    pn::GlueIdentity glue{9, 1};
    pn::ComboObservation comboValue{0,120};
    std::vector<pn::GlueEvent> notices;
    std::vector<std::string_view> requestedShouts;
    std::map<jobs::EntityId, jobs::Name> poses;
    bool installed = true, canBindShout = true, canBindGlue = true, publishedCombo = true;
    unsigned glueBegins = 0, glueEnds = 0, shoutBegins = 0, shoutEnds = 0;

    std::optional<pn::GlueIdentity> activeGlue() const override {
        return installed ? std::optional{glue} : std::nullopt;
    }
    std::optional<pn::ComboObservation> combo() const override {
        return publishedCombo ? std::optional{comboValue} : std::nullopt;
    }
    jobs::ActorJobQueue::Job makeUse(const pn::GlueUse& req) override {
        const bool glueAction = req.objectName == "kit/binoculars_glue";
        CHECK(req.actor == 1);
        jobs::ResolvedAction action;
        if (glueAction) {
            CHECK(req.target == glue.object && req.actionName == "peep_glue");
            if (!canBindGlue) return {};
            action = {req.target, u"burn", u"ms1", u"inv", {}, {}, {}, 3, 0};
        } else {
            CHECK(req.target == req.actor && req.objectName == "neighbor");
            if (!canBindShout) return {};
            requestedShouts.push_back(req.actionName);
            if (req.actionName == "shout2") action.actor_begin = u"shout2";
            else if (req.actionName == "shout2_extra") action.actor_begin = u"shout2_extra";
            else CHECK(false);
            action.actor_after = u"ms2";
            action.duration = 4;
        }
        // Real portable UseTimingJob with prescribed test durations, not a
        // signal asserting that an action completed. Never used by real host.
        return std::make_shared<jobs::UseTimingJob>(req.actor, 0, false, jobs::JobTraits{0,2},
            [action](bool){ return jobs::ResolvedUsePhase{{action},{}}; });
    }
    bool deactivateGlue(pn::GlueIdentity identity) override {
        CHECK(installed && identity == glue);
        installed = false;
        return true;
    }
    void emit(const pn::GlueEvent& event) override {
        CHECK(event.actor == 1 && event.identity == glue);
        if (event.kind == Kind::useCompleted || event.kind == Kind::award) CHECK(glueEnds == 1);
        if (event.kind == Kind::resultDirty) CHECK(shoutEnds == 1);
        if (event.kind == Kind::retired) CHECK(!installed);
        notices.push_back(event);
    }
    jobs::Name name(jobs::EntityId id) const override { return id == 1 ? actor : jobs::Name{u"kit/binoculars_glue"}; }
    jobs::Name animation(jobs::EntityId id) const override {
        const auto found = poses.find(id);
        return found == poses.end() ? jobs::Name{} : found->second;
    }
    void set_animation(jobs::EntityId id, const jobs::Name& next) override { poses[id] = next; }
    void emit_animation(const jobs::AnimationActivation&) override {}
    std::optional<jobs::EntityId> find_object(const jobs::Name&) const override { return {}; }
    jobs::Point progress_anchor(jobs::EntityId) const override { return {}; }
    void emit_progress(const jobs::ProgressUpdate&) override {}
    void insert_sorted(const jobs::Name&, std::int32_t, std::uint32_t) override {}
    void remove_first_by_name(const jobs::Name&) override {}
    void send_behavior(const jobs::Name&, const jobs::Name&, const jobs::Name&) override {}
    void on_use_begin_phase(jobs::EntityId id) override {
        if (animation(id) == jobs::Name{u"burn"}) ++glueBegins;
        else ++shoutBegins;
    }
    void on_use_end_phase(jobs::EntityId id) override {
        if (animation(id) == jobs::Name{u"ms1"}) ++glueEnds;
        else ++shoutEnds;
    }
};

struct TestCatalog {
    std::vector<nfh84::config::Trick> tricks;
    std::uint32_t angerDefault;
};
TestCatalog getTricks(int argc, char** argv) {
    if (argc == 1) return {{{"kit/binoculars_glue", {30,0,0,0},{}}},120};
    CHECK(argc == 2);
    const auto bnd = nfh::bnd::Archive::open(std::filesystem::path(argv[1]));
    const auto text = [&](const char* path) {
        const auto bytes = bnd.read(path);
        return std::string(bytes.begin(),bytes.end());
    };
    const auto objects = nfh84::assets::parseObjectsXml(text("level_peep/objects.xml"));
    CHECK(objects.object("kit/binoculars_glue")->uniqueAction("peep_glue","neighbor"));
    CHECK(objects.object("neighbor")->uniqueAction("shout2","neighbor"));
    CHECK(objects.object("neighbor")->uniqueAction("shout2_extra","neighbor"));
    const auto layout = nfh84::config::parseLayout(text("level_peep/level.xml"));
    CHECK(layout.angryTime == 280);
    return {nfh84::config::parseTricks(text("level_peep/tricks.xml")), layout.angryTime};
}

void verifyBatch(const TestCatalog& args, bool comboActive) {
    TestWorld world;
    ReactionScorer scorer(args.tricks);
    world.comboValue.defaultDuration = args.angerDefault;
    const auto quote = scorer.quoteReaction({pn::gluedBinoculars,comboActive});
    CHECK(quote && quote->award.rewardIndex == 0 && scorer.distinctCount() == 0);
    world.comboValue.remaining = comboActive ? 50 : 0;
    world.canBindShout = false;
    auto batch = pn::buildGlueReactionBatch(1, world, scorer);
    CHECK(batch.has_value() && scorer.distinctCount() == 0 && world.notices.empty());
    jobs::ActorJobQueue q;
    for (auto i=batch->size(); i!=0; --i) q.push((*batch)[i-1]);
    for (unsigned i=0; i!=24; ++i) q.update(world);
    CHECK(world.installed && world.glueBegins == 1 && world.glueEnds == 1 && world.shoutBegins == 0);
    CHECK(scorer.score().progress == 0 && scorer.distinctCount() == 0 && !scorer.score().dirty);
    CHECK(world.notices.size() == 3 && world.notices[0].kind == Kind::preludeVisitor68
          && world.notices[1].kind == Kind::unresolvedPreludeCondition && world.notices[2].kind == Kind::useCompleted);
    world.canBindShout = true;
    q.update(world);
    CHECK(world.shoutEnds == 0 && !scorer.score().dirty && world.installed);
    CHECK(scorer.score().progress == (comboActive ? 33 : 30) && scorer.distinctCount() == 1);
    CHECK(world.requestedShouts == std::vector<std::string_view>{comboActive ? "shout2_extra" : "shout2"});
    CHECK(world.notices.size() == 7 && world.notices[3].kind == Kind::award && world.notices[3].award);
    CHECK(world.notices[3].award->base == 30 && world.notices[3].award->bonus == (comboActive ? 3 : 0));
    CHECK(world.notices[4].kind == Kind::extendCombo && world.notices[4].numeric == args.angerDefault);
    CHECK(world.notices[4].comboPreviouslyActive == comboActive);
    CHECK(world.notices[5].kind == Kind::eventSfx && world.notices[5].numeric == (comboActive ? 4u : 3u));
    CHECK(world.notices[6].kind == Kind::musicCue && world.notices[6].name == "music/jingle_joke.mp3");
    for (unsigned i=0; i!=24; ++i) q.update(world);
    CHECK(q.size() == 0 && !world.installed && scorer.score().dirty);
    CHECK(world.notices.size() == 10 && world.notices[7].kind == Kind::shoutTopic
          && world.notices[8].kind == Kind::resultDirty && world.notices[9].kind == Kind::retired);
    CHECK(!pn::buildGlueReactionBatch(1, world, scorer));

    // A repeat with a legitimately different installed incarnation uses the
    // authored next quota, zero. No bonus or second dirty callback/message.
    world.glue.incarnation++;
    world.installed = true;
    world.glueEnds = 0;
    scorer.acknowledgeResultCheck();
    batch = pn::buildGlueReactionBatch(1, world, scorer);
    CHECK(batch.has_value());
    for (auto i=batch->size(); i!=0; --i) q.push((*batch)[i-1]);
    for (unsigned i=0; i!=24; ++i) q.update(world);
    CHECK(!world.installed && !scorer.score().dirty && scorer.distinctCount() == 1);
    CHECK(world.notices.size() == 14 && world.notices.back().kind == Kind::retired);
}

void verifyStaleGuard(const std::vector<nfh84::config::Trick>& args) {
    TestWorld world;
    ReactionScorer scorer(args);
    world.canBindGlue = false;
    CHECK(!pn::buildGlueReactionBatch(1, world, scorer));
    world.canBindGlue = true;
    auto prepared = pn::buildGlueReactionBatch(1, world, scorer);
    CHECK(prepared.has_value());
    jobs::ActorJobQueue q;
    for (auto i=prepared->size(); i!=0; --i) q.push((*prepared)[i-1]);
    q.update(world); // callback ran, UseJob still pending
    world.glue.incarnation++;
    for (unsigned i=0; i!=24; ++i) q.update(world);
    CHECK(q.size() == 0 && world.installed && scorer.distinctCount() == 0);
    CHECK(world.notices.size() == 2 && !scorer.score().dirty);
    CHECK(world.glueBegins == 0 && world.glueEnds == 0);
}
// Actor-factory-like queue seed. Earlier placeholder legs are harmless
// component instrumentation; no score is inserted by the test or UI layer.
class Predecessor final : public jobs::ActorJob {
public:
    jobs::Step run(jobs::ActorJobQueue&, jobs::TimingHost&) override { return jobs::Step::complete; }
};

void verifyStockFactoryBridge(const std::vector<nfh84::config::Trick>& args) {
    TestWorld world;
    ReactionScorer scorer(args);
    world.canBindGlue = false;
    bool stoppedFallback = false;
    auto stock = std::make_shared<pn::StockPeepJob>(1, [&] {
        return nfh84::episodes::PeepFacts{false, false, world.installed, false};
    }, [&](const pn::Request& r) -> jobs::ActorJobQueue::Job {
        if (r.kind == pn::JobKind::reactionPrelude47b350 || r.kind == pn::JobKind::trickReaction)
            stoppedFallback = true;
        return std::make_shared<Predecessor>();
    }, [&](std::string_view) {}, [&] { return pn::buildGlueReactionBatch(1,world,scorer); });
    jobs::ActorJobQueue q;
    q.push(stock);
    for (unsigned i=0; i!=24; ++i) q.update(world);
    CHECK(!stoppedFallback && world.notices.empty() && scorer.distinctCount() == 0);
    CHECK(stock->lastStatus() == pn::Status::unresolvedChild && stock->state().state == 4);
    world.canBindGlue = true;
    for (unsigned i=0; i!=100 && world.installed; ++i) q.update(world);
    CHECK(!stoppedFallback && !world.installed && scorer.distinctCount() == 1 && scorer.score().progress == 30);
    CHECK(world.notices.back().kind == Kind::retired);
}
} // namespace

int main(int argc, char** argv) {
    try {
        const auto trickTable = getTricks(argc,argv);
        verifyBatch(trickTable, false);
        verifyBatch(trickTable, true);
        verifyStaleGuard(trickTable.tricks);
        verifyStockFactoryBridge(trickTable.tricks);
        std::cout << "PEEP_GLUE_JOB_OK exact Use/score/shout/dirty/retire order and stale guards"
                  << (argc == 2 ? ", actual archive bindings" : "")
                  << "; test durations, not gameplay\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

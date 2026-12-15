#include "container_flow.hpp"
#include "microwave_reaction.hpp"
#include "microwave_queue.hpp"
#include "microwave_runtime.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_result/reaction_scorer.hpp"

#include <cassert>

namespace {
using namespace nfh84::peep;
namespace m = nfh84::peep::microwave;
namespace j = m::jobs;

std::string_view view(const nfh::bnd::Bytes& bytes) {
    if (bytes.empty()) return {};
    return {reinterpret_cast<const char*>(bytes.data()), bytes.size()};
}

void testEarnedEgg(RecipeSet recipes) {
    constexpr InputEvent combine{"kit/microwave", "combine", "egg"};
    Adapter episode({}, recipes);
    episode.handle({"kit/microwave", "present"});
    episode.handle({"kit/microwavedirty", "absent"});
    episode.handle({"egg", "absent"});
    assert(episode.handle(combine).status == Status::rejected);
    assert(episode.handle({combine.target, "action-finished", combine.value}).status == Status::rejected);
    Adapter guide({}, RecipeSet::guideProjection);
    assert(guide.handle(combine).status == Status::rejected);

    ark::Flow box(recipes);
    ark::Contents contents{{1, 1, 1}};
    std::int32_t heldEgg = 0;
    assert(box.requestUse({true, true, true, true}).count == 1);
    assert(box.advance(ark::Signal::approachFinished).events[0].actionOrItem == "open");
    assert(box.advance(ark::Signal::openFinished, contents).events[0].actionOrItem == "take");
    const auto transfer = box.advance(ark::Signal::takeFinished, contents);
    assert(heldEgg == 0 && episode.handle(combine).status == Status::rejected);
    for (const auto& event : transfer) {
        assert(event.kind == ark::Kind::inventoryDelta);
        if (event.actionOrItem == "egg") {
            if (event.target == "woody") heldEgg += event.amount;
            else if (event.target == "anc/ark") contents.amounts[0] += event.amount;
        }
    }
    assert(heldEgg == 1 && contents.amounts[0] == 0);
    episode.handle({"egg", heldEgg > 0 ? "present" : "absent"});
    assert(episode.handle(combine).events[0].kind == Kind::approach);
    assert(episode.handle({combine.target, "approach-ready", "egg"}).events[0].action == "egg");
    const auto install = episode.handle({combine.target, "action-finished", "egg"});
    assert(install.status == Status::interaction && install.count == 4);
    assert(install.events[0].kind == Kind::removeObject && install.events[0].target == m::cleanObject);
    assert(install.events[1].kind == Kind::inventoryDelta && install.events[1].target == "egg" &&
           install.events[1].action == "woody" && install.events[1].value == "-1");
    --heldEgg;
    assert(install.events[2].kind == Kind::placeObject && install.events[2].target == m::dirtyObject);
    assert(install.events[2].action == "ingredient_room" && install.events[2].value.empty());
    assert(install.events[3].kind == Kind::soundRequest && install.events[3].value == "0");
    episode.handle({"egg", heldEgg > 0 ? "present" : "absent"});
    assert(episode.handle(combine).status == Status::rejected);
}

void testTrigger(RecipeSet recipes, std::string_view trigger) {
    assert(m::matchesTriggerSource(recipes, trigger));
    const m::Near yes{true, true, true, false, "kit", "kit", 986, 1000}; // 14 pixels
    m::OnceNear disabled(recipes, {});
    assert(!disabled.poll(yes));
    m::OnceNear rule(recipes, trigger);
    assert(!rule.resolve({m::Gate::dispatch, 1, false}));
    auto outside = yes;
    outside.actorX = 985; // exactly 15 pixels does not match
    assert(!rule.poll(outside));
    outside.actorX = 1015;
    assert(!rule.poll(outside));
    outside = yes;
    outside.actorRoom = "lir";
    assert(!rule.poll(outside));
    outside = yes;
    outside.productActive = false;
    assert(!rule.poll(outside));
    outside = yes;
    outside.productFlag4 = true;
    assert(!rule.poll(outside));
    assert(rule.poll(yes) && rule.pending());
    assert(!rule.poll(yes));
    assert(!rule.resolve({m::Gate::retry, 1, false}) && rule.pending());
    assert(!rule.resolve({m::Gate::dispatch, 1, {}}) && rule.pending());
    const auto plan = rule.resolve({m::Gate::dispatch, 1, false});
    assert(plan && plan->count == 7 && !rule.pending());
    assert(plan->children[0].kind == m::Kind::prelude);
    assert(plan->children[1].kind == m::Kind::moveToObjectX && plan->children[1].target == m::dirtyObject);
    assert(plan->children[2].kind == m::Kind::use && plan->children[2].target == m::actor &&
           plan->children[2].action == "doubletake1");
    assert(plan->children[3].kind == m::Kind::trickReaction && plan->children[3].target == m::dirtyObject &&
           plan->reactionMode == 0 && plan->shoutSelector == 0);
    assert(plan->children[4].kind == m::Kind::approach);
    assert(plan->children[5].action == "clean" && plan->children[5].delay == 23);
    assert(plan->children[6].kind == m::Kind::restoreObject && plan->children[6].target == m::dirtyObject &&
           plan->children[6].action == m::cleanObject);
    assert(!rule.poll(yes)); // Later installs do not re-register this once trigger.

    m::OnceNear aligned(recipes, trigger);
    assert(aligned.poll(yes));
    const auto shortPlan = aligned.resolve({m::Gate::dispatch, 2, true});
    assert(shortPlan && shortPlan->count == 6 && shortPlan->children[2].action == "doubletake3");
    assert(shortPlan->children[4].action == "clean");

    m::OnceNear paused(recipes, trigger);
    assert(paused.poll(yes));
    assert(!paused.resolve({m::Gate::consume, {}, {}}) && !paused.pending());
    assert(!paused.poll(yes));
}

class ProofHost : public j::TimingHost {
public:
    unsigned begins{}, ends{};
    j::Name pose;
    j::Name name(j::EntityId) const override { return j::Name{u"neighbor"}; }
    j::Name animation(j::EntityId) const override { return pose; }
    void set_animation(j::EntityId, const j::Name& a) override { pose = a; }
    void emit_animation(const j::AnimationActivation&) override {}
    std::optional<j::EntityId> find_object(const j::Name&) const override { return std::nullopt; }
    j::Point progress_anchor(j::EntityId) const override { return {}; }
    void emit_progress(const j::ProgressUpdate&) override {}
    void insert_sorted(const j::Name&, std::int32_t, std::uint32_t) override {}
    void remove_first_by_name(const j::Name&) override {}
    void send_behavior(const j::Name&, const j::Name&, const j::Name&) override {}
    void on_use_begin_phase(j::EntityId) override { ++begins; }
    void on_use_end_phase(j::EntityId) override { ++ends; }
};

class Call final : public j::ActorJob {
public:
    explicit Call(std::function<void()> fn) : fn_(std::move(fn)) {}
    j::Step run(j::ActorJobQueue&, j::TimingHost&) override { fn_(); return j::Step::complete; }
private:
    std::function<void()> fn_;
};

void testRealUseQueue(RecipeSet recipes, std::string_view trigger, std::string_view tricks) {
    using namespace nfh::b84::rebuild;
    m::OnceNear latch(recipes, trigger);
    assert(latch.poll({true, true, true, false, "kit", "kit", 100, 103}));
    const m::Dispatch atStock{m::Gate::dispatch, 1, false};
    const auto plan = latch.preview(atStock);
    assert(plan && latch.pending());
    bool active = true;
    unsigned prelude{}, movements{}, restored{};
    ProofHost host;
    ReactionScorer scorer(nfh84::config::parseTricks(tricks));
    m::QueueBindings b;
    b.matchesLiveTarget = [&] { return active; };
    b.makePrelude = [&] {
        return std::make_shared<Call>([&] { ++prelude; });
    };
    b.makeMovement = [&](const m::Child& c) {
        const auto dest = m::movementDestination(c.kind,
            {m::dirtyObject, "kit", "kit", active, m::Point{100, 12}, m::Point{103, 20}});
        assert(dest && dest->x == 103 && dest->y == (c.kind == m::Kind::moveToObjectX ? 12 : 20));
        return std::make_shared<Call>([&] { ++movements; });
    };
    assert(!m::movementDestination(m::Kind::moveToObjectX,
           {m::cleanObject, "kit", "kit", true, m::Point{100, 12}, m::Point{103, 20}}));
    assert(!m::movementDestination(m::Kind::approach,
           {m::dirtyObject, "lir", "kit", true, m::Point{100, 12}, m::Point{103, 20}}));
    b.makeUse = [&](const m::Child& c) {
        const bool clean = c.action == "clean";
        assert(clean || c.action == "doubletake1");
        const j::ResolvedAction a{std::nullopt, clean ? u"use_mid" : u"doubletake1",
            clean ? j::Name{u"ms0"} : j::Name{}, {}, {}, {}, {}, clean ? 23 : 14, 0};
        return std::make_shared<j::UseTimingJob>(1, 0, false, j::JobTraits{0,2},
            [a](bool) { return j::ResolvedUsePhase{{a}, {}}; });
    };
    b.makeReaction = [&](std::string_view object, int selector, int mode) {
        assert(object == m::dirtyObject && selector == 0 && mode == 0);
        return std::make_shared<Call>([&] {
            assert(host.ends == 1 && prelude == 1 && movements == 1);
            const auto award = scorer.recordReaction({m::dirtyObject, false});
            assert(award && award->base == 16 && award->bonus == 0 && award->first);
        });
    };
    b.restore = [&](std::string_view dirty, std::string_view normal) {
        assert(dirty == m::dirtyObject && normal == m::cleanObject);
        assert(host.ends == 2 && movements == 2 && scorer.distinctCount() == 1);
        ++restored;
        active = false;
        return true;
    };

    auto invalid = b;
    invalid.makeUse = [](const m::Child&) -> std::shared_ptr<j::UseTimingJob> { return {}; };
    assert(!m::buildReactionSequence(*plan, invalid));
    assert(latch.pending() && prelude == 0 && movements == 0 && scorer.distinctCount() == 0);
    auto action = m::buildReactionSequence(*plan, b);
    assert(action && latch.resolve(atStock));
    assert(prelude == 0 && movements == 0 && scorer.distinctCount() == 0 && restored == 0);

    j::ActorJobQueue gate;
    const auto stock = std::make_shared<Call>([] {});
    gate.push(stock);
    assert(m::safeAtStockHead(gate, stock, false));
    assert(!m::safeAtStockHead(gate, stock, true));
    gate.push(action);
    assert(!m::safeAtStockHead(gate, stock, false));

    j::ActorJobQueue queue;
    queue.push(std::move(action));
    unsigned doubletakeRunning{}, cleanRunning{};
    for (unsigned tick = 0; tick < 100 && queue.size() != 0; ++tick) {
        queue.update(host);
        if (host.begins == 1 && host.ends == 0) ++doubletakeRunning;
        if (host.begins == 2 && host.ends == 1) ++cleanRunning;
        if (host.ends == 0) assert(scorer.distinctCount() == 0);
        if (host.ends < 2) assert(restored == 0 && active);
    }
    assert(queue.size() == 0 && host.begins == 2 && host.ends == 2 && restored == 1 && !active);
    assert(doubletakeRunning == 15 && cleanRunning == 24);
}

class ProofRuntime final : public ProofHost, public m::Runtime {
public:
    m::Identity identity{8,42};
    bool installed = true, canBindShout = false, movesResolved = true;
    unsigned movementRuns{}, swaps{};
    std::vector<std::string_view> requestedShouts;
    std::vector<m::Notice> notices;
    std::optional<m::Identity> activeDirty() const override {
        return installed ? std::optional{identity} : std::nullopt;
    }
    std::optional<m::MotionFacts> motion(j::EntityId actor, m::Identity dirty) const override {
        assert(actor == 1 && dirty == identity);
        return m::MotionFacts{m::dirtyObject,"kit","kit",installed,m::Point{100,12},m::Point{103,20}};
    }
    std::optional<m::Combo> combo() const override { return m::Combo{0,280}; }
    j::ActorJobQueue::Job makeMovement(const m::Move& move) override {
        assert(move.actor == 1 && move.dirty == identity && move.destination.x == 103);
        assert(move.destination.y == (move.kind == m::Kind::moveToObjectX ? 12 : 20));
        if (!movesResolved) return {};
        return std::make_shared<Call>([this] { ++movementRuns; });
    }
    std::shared_ptr<j::UseTimingJob> makeUse(const m::Use& use) override {
        assert(use.actor == 1);
        assert(use.target == (use.actionName == "clean" ? identity.object : use.actor));
        assert(use.objectName == (use.actionName == "clean" ? m::dirtyObject : m::actor));
        j::ResolvedAction a;
        if (use.actionName == "clean") {
            a.actor_begin = u"use_mid";
            a.actor_after = u"ms0";
            a.duration = 23;
        } else if (use.actionName == "doubletake1") {
            a.actor_begin = u"doubletake1";
            a.duration = 14;
        } else {
            assert(use.actionName == "shout0");
            if (!canBindShout) return {};
            requestedShouts.push_back(use.actionName);
            a.actor_begin = u"shout0";
            a.duration = 25;
        }
        return std::make_shared<j::UseTimingJob>(use.actor,0,false,j::JobTraits{0,2},
            [a](bool) { return j::ResolvedUsePhase{{a},{}}; });
    }
    bool restoreMicrowave(m::Identity dirty) override {
        assert(installed && dirty == identity && ends == 3 && movementRuns == 2);
        installed = false;
        ++swaps;
        return true;
    }
    void emit(const m::Notice& n) override {
        using N = m::NoticeKind;
        assert(n.actor == 1 && n.dirty == identity);
        if (n.kind == N::award) {
            assert(ends == 1 && n.award && n.award->base == 16 && n.award->bonus == 0);
        } else if (n.kind == N::extendCombo) assert(n.numeric == 280 && !n.comboPreviouslyActive);
        else if (n.kind == N::eventSfx) assert(n.numeric == 3);
        else if (n.kind == N::musicCue) assert(n.name == "music/jingle_joke.mp3");
        else if (n.kind == N::resultDirty) assert(ends == 2 && installed);
        else if (n.kind == N::restored) assert(ends == 3 && !installed && n.name == m::cleanObject);
        notices.push_back(n);
    }
};

void testLiveConsumer(RecipeSet recipes, std::string_view trigger, std::string_view tricks) {
    using N = m::NoticeKind;
    assert(m::motionClass(u"ms0",std::nullopt) == 0 && m::motionClass(u"ms1",std::nullopt) == 1);
    assert(m::motionClass(u"ms2",0) == 2 && m::motionClass(u"mg3",0) == 3);
    assert(m::motionClass(u"mg1",2) == 1 && m::motionClass(u"skate1",5) == 0);
    assert(!m::motionClass(u"mg3",std::nullopt) && !m::motionClass(u"ms0",7));
    m::OnceNear latch(recipes,trigger);
    assert(latch.poll({true,true,true,false,"kit","kit",100,103}));
    const auto plan = latch.preview({m::Gate::dispatch,1,false});
    assert(plan);
    const auto authored = nfh84::config::parseTricks(tricks);
    m::ReactionScorer scorer(authored);
    ProofRuntime r;
    r.movesResolved = false;
    assert(!m::buildLiveReaction(*plan,1,r,scorer) && r.notices.empty());
    r.movesResolved = true;
    auto action = m::buildLiveReaction(*plan,1,r,scorer);
    assert(action && r.notices.empty() && scorer.distinctCount() == 0);
    j::ActorJobQueue q;
    q.push(std::move(action));
    // Missing shout binding blocks both the score and downstream repair.
    for (unsigned i = 0; i < 50; ++i) q.update(r);
    assert(r.ends == 1 && r.swaps == 0 && scorer.distinctCount() == 0 && r.notices.size() == 2);
    r.canBindShout = true;
    for (unsigned i = 0; i < 100 && q.size() != 0; ++i) q.update(r);
    assert(q.size() == 0 && scorer.distinctCount() == 1 && r.swaps == 1 && r.ends == 3);
    constexpr std::array expected{N::preludeVisitor68,N::unresolvedPreludeCondition,N::award,
        N::extendCombo,N::eventSfx,N::musicCue,N::shoutTopic,N::resultDirty,N::restored};
    assert(r.requestedShouts.size() == 1 && r.notices.size() == expected.size());
    for (std::size_t i = 0; i < expected.size(); ++i) assert(r.notices[i].kind == expected[i]);

    ProofRuntime stale;
    m::ReactionScorer fresh(authored);
    auto staleJob = m::buildLiveReaction(*plan,1,stale,fresh);
    assert(staleJob);
    ++stale.identity.incarnation;
    q.push(std::move(staleJob));
    q.update(stale);
    assert(q.size() == 0 && stale.notices.empty() && fresh.distinctCount() == 0);
}
} // namespace

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    const auto archive = nfh::bnd::Archive::open(argv[1]);
    const auto recipe = recognizeProvidedRecipeSet(
        view(archive.read("level_peep/combine.xml")), view(archive.read("level_peep/objects.xml")),
        view(archive.read("level_peep/tricks.xml")), view(archive.read("level_peep/level.xml")));
    assert(recipe == RecipeSet::providedArchive);
    auto trigger = archive.read("level_peep/trigger.xml");
    testEarnedEgg(recipe);
    testTrigger(recipe, view(trigger));
    testRealUseQueue(recipe, view(trigger), view(archive.read("level_peep/tricks.xml")));
    testLiveConsumer(recipe, view(trigger), view(archive.read("level_peep/tricks.xml")));
    trigger[0] ^= 1u;
    assert(!m::matchesTriggerSource(recipe, view(trigger)));
}

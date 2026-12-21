#include "peep_stock_neighbor.hpp"

#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_motion/interaction_reach.hpp"
#include "reaction_scorer.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
namespace pn = nfh::b84::rebuild::peep_neighbor;
namespace jobs = nfh::b84::rebuild::timing;
namespace motion = nfh::b84::motion;
using nfh::b84::rebuild::ReactionScorer;
using K = pn::JobKind;
using A = pn::Status;
using Point = nfh::b84::routing::Point;

void require(bool ok, const char* text, int line) {
    if (!ok) throw std::runtime_error(std::string("Line ") + std::to_string(line) + ": " + text);
}
#define CHECK(...) require((__VA_ARGS__), #__VA_ARGS__, __LINE__)

void checkPresenceAndBranches() {
    CHECK(pn::activeFromFlags(0x20) == true && pn::activeFromFlags(0x24) == true);
    CHECK(pn::activeFromFlags(0x04) == false && !pn::activeFromFlags(std::nullopt));
    const auto atApproach = nfh84::episodes::Peep{3, 2, 5};
    const auto selection = [&](std::optional<bool> normal, std::optional<bool> glued) {
        return pn::project(atApproach, {{}, normal, glued, {}});
    };
    CHECK(selection(true, {}).children[0].target == "kit/binoculars");
    CHECK(selection(false, true).children[0].target == "kit/binoculars");
    CHECK(selection(false, false).children[0].target == "kit/window");
    CHECK(selection(false, {}).status == A::blockedByObservation);
    CHECK(selection({}, true).status == A::blockedByObservation);
    const auto atUse = nfh84::episodes::Peep{4, 3, 5};
    auto p = pn::project(atUse, {{}, false, false, {}});
    CHECK(p.children[0].target == "kit/window" && p.children[0].actionOrFallback == "peep_no_binoculars");
    p = pn::project(atUse, {{}, true, false, {}});
    CHECK(p.children[0].target == "kit/binoculars" && p.children[0].actionOrFallback == "peep");
    p = pn::project(atUse, {{}, false, true, {}});
    CHECK(p.status == A::dispatched && p.next.state == 5 && p.count == 4);
    CHECK(p.children[0].kind == K::reactionPrelude47b350);
    CHECK(p.children[1].kind == K::use && p.children[1].actionOrFallback == "peep_glue");
    CHECK(p.children[2].kind == K::trickReaction && p.children[3].kind == K::removeAfterReaction);
    CHECK(pn::project(atUse, {{}, false, {}, {}}).status == A::blockedByObservation);
}

class TimingHarness : public jobs::TimingHost {
public:
    jobs::Name actor = u"neighbor";
    jobs::Name name(jobs::EntityId) const override { return actor; }
    jobs::Name animation(jobs::EntityId) const override { return {}; }
    void set_animation(jobs::EntityId, const jobs::Name&) override {}
    void emit_animation(const jobs::AnimationActivation&) override {}
    std::optional<jobs::EntityId> find_object(const jobs::Name&) const override { return {}; }
    jobs::Point progress_anchor(jobs::EntityId) const override { return {}; }
    void emit_progress(const jobs::ProgressUpdate&) override {}
    void insert_sorted(const jobs::Name&, std::int32_t, std::uint32_t) override {}
    void remove_first_by_name(const jobs::Name&) override {}
    void send_behavior(const jobs::Name&, const jobs::Name&, const jobs::Name&) override {}
    void on_use_begin_phase(jobs::EntityId) override {}
    void on_use_end_phase(jobs::EntityId) override {}
};

// Only a CPU scheduler instrumentation task, NOT a stand-in for a gameplay
// job. Runs two updates to expose accidental continuation through a busy job.
class RecordedChild final : public jobs::ActorJob {
public:
    explicit RecordedChild(std::function<void()> completed) : completed_(std::move(completed)) {}
    jobs::Step run(jobs::ActorJobQueue&, jobs::TimingHost&) override {
        if (!started_) {
            started_ = true;
            return jobs::Step::running;
        }
        completed_();
        return jobs::Step::complete;
    }
private:
    std::function<void()> completed_;
    bool started_ = false;
};

void checkQueueOrdering(const std::vector<nfh84::config::Trick>& tricks) {
    TimingHarness host;
    jobs::ActorJobQueue q;
    bool callbackAvailable = false;
    bool childFinished = false;
    bool installed = false;
    ReactionScorer scorer(tricks);
    std::vector<pn::Request> completed;
    std::vector<std::string_view> topics;
    const auto program = std::make_shared<pn::StockPeepJob>(1, [&] {
        // Component test fixture shape, not a purported player interaction.
        return nfh84::episodes::PeepFacts{false, !installed, installed, false};
    }, [&](const pn::Request& r) -> jobs::ActorJobQueue::Job {
        if (r.kind == K::reactionPrelude47b350 && !callbackAvailable) return {};
        return std::make_shared<RecordedChild>([&, r] {
            completed.push_back(r);
            if (r.kind == K::trickReaction) {
                CHECK(installed);
                const auto award = scorer.recordReaction({r.target,false});
                CHECK(award && award->base == 30);
            }
            if (r.kind == K::removeAfterReaction) {
                CHECK(scorer.score().progress == 30 && scorer.distinctCount() == 1);
                installed = false;
                childFinished = true;
            }
        });
    }, [&](std::string_view cue) { topics.push_back(cue); });

    q.push(program);
    host.actor = u"neighbor2";
    q.update(host);
    CHECK(program->lastStatus() == A::wrongActor && program->state().state == 0);
    CHECK(q.size() == 1 && completed.empty() && topics.empty());
    host.actor = u"neighbor";
    q.update(host);
    CHECK(program->state().state == 2 && completed.empty() && q.size() == 2);
    q.update(host);
    CHECK(program->state().sitIndex == 0 && completed.empty() && q.size() == 2); // busy child

    // Arrange the fixture's committed fields while the script is still busy.
    installed = true;
    for (unsigned i = 0; i != 100 && program->lastStatus() != A::unresolvedChild; ++i) q.update(host);
    CHECK(program->state().state == 4 && program->state().sitIndex == 5);
    CHECK(program->lastStatus() == A::unresolvedChild && q.size() == 1);
    CHECK(completed.size() == 7 && completed[0].kind == K::enterAfterApproach);
    CHECK(completed[1].actionOrFallback == "sit" && completed[2].actionOrFallback == "sit_remo"
          && completed[3].actionOrFallback == "sit" && completed[4].actionOrFallback == "sit_remo"
          && completed[5].actionOrFallback == "sit");
    CHECK(completed[6].kind == K::approach && completed[6].target == "kit/binoculars");
    CHECK(topics == std::vector<std::string_view>({"sofa", "binoculars"}));
    CHECK(scorer.score().progress == 0);

    callbackAvailable = true;
    q.update(host); // only queue the sequence
    CHECK(program->state().state == 5 && scorer.score().progress == 0 && completed.size() == 7);
    q.update(host); // sequence dispatches its first child, does not execute it
    CHECK(scorer.score().progress == 0 && completed.size() == 7);
    for (unsigned i = 0; i != 100 && !childFinished; ++i) q.update(host);
    CHECK(childFinished && scorer.score().progress == 30 && scorer.distinctCount() == 1);
    CHECK(completed.size() == 11 && completed[7].kind == K::reactionPrelude47b350
          && completed[8].kind == K::use && completed[9].kind == K::trickReaction
          && completed[10].kind == K::removeAfterReaction);
}

std::vector<nfh84::config::Trick> showCaseFacts(const std::filesystem::path& path) {
    const auto archive = nfh::bnd::Archive::open(path);
    const auto text = [&](const char* name) {
        const auto raw = archive.read(name);
        return std::string(raw.begin(),raw.end());
    };
    const auto layout = nfh84::config::parseLayout(text("level_peep/level.xml"));
    const auto objects = nfh84::assets::parseObjectsXml(text("level_peep/objects.xml"));
    const auto found = std::find_if(layout.rooms.begin(), layout.rooms.end(), [](const auto& r) {
        return r.name == "lir";
    });
    CHECK(found != layout.rooms.end());
    const auto actor = std::find_if(found->placements.begin(), found->placements.end(), [](const auto& p) {
        return p.kind == nfh84::config::Placement::Kind::actor && p.name == "neighbor";
    });
    CHECK(actor != found->placements.end() && actor->position && actor->position->x == 167 && actor->position->y == 429);
    const auto checkContact = [&](std::string_view id, std::string_view room, Point contact) {
        const auto anchor = motion::resolveAuthoredApproach(layout, objects, id, "neighbor");
        CHECK(anchor.approach && anchor.approach->room == room && anchor.approach->contact == contact);
    };
    checkContact("lir/sofa", "lir", {685,395});
    checkContact("kit/binoculars", "room1", {1573,416});
    const auto route = [&](std::string_view from, std::string_view to, Point start, Point end) {
        const auto edge = motion::resolveAuthoredDoorGeometry(layout, objects, from, to, "neighbor");
        CHECK(edge.leg && edge.leg->departure.approach == start && edge.leg->arrival.exit == end);
        CHECK(!edge.leg->departure.live_flags && !edge.leg->arrival.live_flags);
        const auto* open = objects.object(edge.leg->departure.name)->uniqueAction("enter", "neighbor");
        const auto* leave = objects.object(edge.leg->arrival.name)->uniqueAction("leave", "neighbor");
        CHECK(open && leave && open->explicitTicks == 19 && leave->explicitTicks == 19);
    };
    route("lir", "kit", {763,420}, {279,420});
    route("kit", "room1", {869,409}, {287,416});

    const auto* product = objects.object("kit/binoculars_glue");
    CHECK(product && !motion::resolveAuthoredApproach(layout, objects, "kit/binoculars_glue", "neighbor").approach);
    const auto* glue = product->uniqueAction("peep_glue", "neighbor");
    CHECK(glue && !product->uniqueAction("peep_glue", "neighbor2"));
    CHECK(glue->actorBegin == "burn" && glue->actorAfter == "ms1" && glue->objectBegin == "inv");
    CHECK(!glue->explicitTicks); // authored auto, not 0 or a frame count
    // Model the post-combine active-to-inactive transition without deleting
    // the retained definition/room. The real actor spawns in lir; state 3
    // describes an approach across rooms, never an instant room1 reaction.
    const auto intent = pn::project({3, 2, 5}, {{}, pn::activeFromFlags(0),
                                              pn::activeFromFlags(0x20), {}});
    CHECK(intent.count == 1 && intent.children[0].kind == K::approach);
    const auto retained = motion::resolveAuthoredApproach(layout, objects, intent.children[0].target, "neighbor");
    CHECK(retained.approach && (retained.approach->room != found->name));
    CHECK(retained.approach->contact == Point{1573,416});
    return nfh84::config::parseTricks(text("level_peep/tricks.xml"));
}
} // namespace

int main(int argc, char** argv) {
    try {
        checkPresenceAndBranches();
        if (argc == 1) checkQueueOrdering({{"kit/binoculars_glue", {30,0,0,0}, {}}});
        else if (argc == 2) checkQueueOrdering(showCaseFacts(argv[1]));
        else return 2;
        std::cout << "PEEP_STOCK_NEIGHBOR_PROJECTION_OK presence, route choice, delayed child ordering"
                  << (argc == 2 ? ", exact archive metadata" : "")
                  << "; no live npc/player gameplay\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

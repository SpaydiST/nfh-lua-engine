#include "stock_peep_neighbor.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_host/live_doors.hpp"

#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace nfh::b84::motion;
using nfh::b84::routing::Point;
namespace aas = nfh84::assets;
namespace cfg = nfh84::config;
constexpr nt::EntityId actorId = 4;

#define CHECK(expression) do { \
    if (!(expression)) throw std::runtime_error(std::string("failed: ") + #expression); \
} while (false)

static std::string xml(const nfh::bnd::Archive& archive, const std::string& path) {
    const auto bytes = archive.read(path);
    return {bytes.begin(), bytes.end()};
}

class TestHost final : public nt::TimingHost {
public:
    explicit TestHost(StockPeepNeighbor& actor) : actor_(actor) {}
    nt::Name name(nt::EntityId id) const override { return std::u16string(id == actorId ? u"neighbor" : u"door"); }
    nt::Name animation(nt::EntityId id) const override {
        if (id == actorId) return actor_.snapshot().animation;
        const auto it = doorClips.find(id);
        return it == doorClips.end() ? std::nullopt : it->second;
    }
    void set_animation(nt::EntityId id, const nt::Name& pose) override {
        if (id == actorId) CHECK(actor_.setScheduledPose(pose));
        else doorClips[id] = pose;
    }
    void emit_animation(const nt::AnimationActivation& event) override {
        if (event.object == u"neighbor") actorClips.push_back(event.animation);
    }
    std::optional<nt::EntityId> find_object(const nt::Name&) const override { return std::nullopt; }
    nt::Point progress_anchor(nt::EntityId) const override { return {}; }
    void emit_progress(const nt::ProgressUpdate&) override { throw std::runtime_error("unexpected progress"); }
    void insert_sorted(const nt::Name&, std::int32_t, std::uint32_t) override { throw std::runtime_error("unexpected progress"); }
    void remove_first_by_name(const nt::Name&) override {}
    void send_behavior(const nt::Name&, const nt::Name&, const nt::Name&) override { throw std::runtime_error("unexpected behavior"); }
    void on_use_begin_phase(nt::EntityId id) override {
        CHECK(id == actorId && !actor_.snapshot().room);
        roomlessPoints.push_back(actor_.snapshot().position);
    }
    void on_use_end_phase(nt::EntityId id) override {
        CHECK(id == actorId && !actor_.snapshot().room);
        ++completedPairs;
    }
    StockPeepNeighbor& actor_;
    std::map<nt::EntityId, nt::Name> doorClips;
    std::vector<nt::Name> actorClips;
    std::vector<Point> roomlessPoints;
    unsigned completedPairs = 0;
};

static void drain(nt::ActorJobQueue& q, TestHost& host, unsigned cap = 740) {
    for (unsigned i = 0; q.size() && i < cap; ++i) q.update(host);
    CHECK(q.size() == 0);
}

int main(int argc, char** argv) {
    try {
        if (argc != 2) throw std::runtime_error("usage: test_stock_peep_neighbor /path/to/gamedata.bnd");
        const auto archive = nfh::bnd::Archive::open(argv[1]);
        const auto layout = cfg::parseLayout(xml(archive, "level_peep/level.xml"));
        const auto generic = aas::parseObjectsXml(xml(archive, "generic/objects.xml"));
        const auto episode = aas::parseObjectsXml(xml(archive, "level_peep/objects.xml"));
        auto neighbor = StockPeepNeighbor::bind(layout, generic, episode);
        CHECK(neighbor && neighbor->snapshot().room == "lir" && neighbor->snapshot().position == (Point{167,429}));
        CHECK(neighbor->snapshot().animation == u"ms2");
        const auto sofa = neighbor->authoredContact("lir/sofa");
        const auto bin = neighbor->authoredContact("kit/binoculars");
        const auto window = neighbor->authoredContact("kit/window");
        CHECK(sofa && sofa->room == "lir" && sofa->contact == (Point{685,395}));
        CHECK(bin && bin->room == "room1" && bin->contact == (Point{1573,416}));
        CHECK(window && window->room == "kit" && window->contact == (Point{842,420}));

        auto altered = generic;
        altered.objects.at("neighbor").speeds.front().speed = 99;
        CHECK(!StockPeepNeighbor::bind(layout, altered, episode));
        altered = episode;
        auto& speeds = altered.objects.at("neighbor").speeds;
        speeds.push_back(speeds.front());
        CHECK(!StockPeepNeighbor::bind(layout, generic, altered));

        TestHost host(*neighbor);
        nt::ActorJobQueue q;
        auto goal = neighbor->makeApproach({sofa->room, sofa->contact}, actorId);
        CHECK(goal && !neighbor->makeApproach({"room1", {}}, actorId));
        q.push(std::exchange(goal, {}));
        q.update(host);
        CHECK(neighbor->snapshot().position == (Point{167,426})); // Align to y420 first.
        CHECK(host.actorClips.front() == u"mg0");
        CHECK(!neighbor->applySofaLeave("lir/sofa", sofa->contact, sofa->anchor));
        CHECK(!neighbor->setNativeMotionMode(2));
        drain(q, host);
        CHECK(neighbor->snapshot().phase == StockNeighborPhase::arrived && neighbor->snapshot().position == sofa->contact);

        // The native callback may schedule mode 2 (running), but cannot invent
        // a speed family or override these bounded actor jobs mid-flight.
        CHECK(neighbor->snapshot().mode == MoveMode::normal);
        CHECK(!neighbor->setNativeMotionMode(1));
        CHECK(neighbor->setNativeMotionMode(2));
        CHECK(neighbor->snapshot().mode == MoveMode::mr && neighbor->snapshot().position == sofa->contact);
        goal = neighbor->makeApproach({"lir", Point{685,420}}, actorId);
        CHECK(goal);
        CHECK(!neighbor->applySofaLeave("lir/sofa_fartbag", sofa->contact, {0,0}));
        CHECK(!neighbor->setNativeMotionMode(0)); // Even an accepted queued walk owns movement.
        q.push(std::exchange(goal, {}));
        q.update(host);
        CHECK(neighbor->snapshot().position == (Point{685,404})); // mr2 steps 9, unlike mg2's 3.
        CHECK(host.actorClips.back() == u"mr2");
        drain(q, host);
        CHECK(neighbor->setNativeMotionMode(0) && neighbor->snapshot().mode == MoveMode::normal);
        q.push(neighbor->makeApproach({sofa->room, sofa->contact}, actorId));
        drain(q, host);

        // Only the two exact sofa targets and their authenticated bases can
        // apply a Leave hotspot. Replacement moves within lir, never across it.
        CHECK(!neighbor->applySofaLeave("kit/window", sofa->contact, {0,0}));
        CHECK(!neighbor->applySofaLeave("lir/sofa", {0,0}, sofa->anchor));
        CHECK(!neighbor->applySofaLeave("lir/sofa", sofa->contact, {0,0}));
        CHECK(!neighbor->applySofaLeave("lir/sofa_fartbag", sofa->contact, sofa->anchor));
        const auto beforeLeave = neighbor->snapshot();
        CHECK(neighbor->applySofaLeave("lir/sofa", sofa->contact, sofa->anchor));
        CHECK(neighbor->snapshot().position == sofa->contact);
        CHECK(neighbor->applySofaLeave("lir/sofa_fartbag", sofa->contact, {0,0}));
        CHECK(neighbor->snapshot().room == "lir" && neighbor->snapshot().position == (Point{355,442}));
        CHECK(neighbor->snapshot().animation == beforeLeave.animation && neighbor->snapshot().phase == beforeLeave.phase);
        CHECK(!neighbor->applySofaLeave("lir/sofa_fartbag", sofa->contact, {0,0}));
        goal = neighbor->makeApproach({sofa->room, sofa->contact}, actorId);
        CHECK(goal);
        q.push(std::exchange(goal, {}));
        drain(q,host);

        const auto missing = neighbor->makeApproach({bin->room, bin->contact}, actorId,
            [](auto,auto) -> std::optional<std::uint32_t> { return std::nullopt; },
            [](const auto&, auto) -> std::optional<NeighborDoorLease> { return std::nullopt; });
        CHECK(missing);
        q.push(missing);
        drain(q, host);
        CHECK(neighbor->snapshot().failure == StockNeighborFailure::unavailable_door && neighbor->snapshot().position == sofa->contact);
        auto inactive = neighbor->makeApproach({bin->room, bin->contact}, actorId,
            [](auto,auto) -> std::optional<std::uint32_t> { return 0u; },
            [](const auto&, auto) -> std::optional<NeighborDoorLease> { throw std::runtime_error("inactive door reserved"); });
        CHECK(inactive);
        q.push(std::exchange(inactive, {}));
        drain(q, host);
        CHECK(neighbor->snapshot().failure == StockNeighborFailure::no_route && neighbor->snapshot().position == sofa->contact);

        auto doors = nfh::rebuild::LiveDoors::load(layout);
        CHECK(doors);
        const auto flags = [&](auto name, auto room) -> std::optional<std::uint32_t> {
            return (doors->active(name,room) ? 0x20u : 0u) | (doors->busy(name) ? 0x8u : 0u);
        };
        std::map<std::string, nt::EntityId> ids;
        for (const auto& room : layout.rooms) for (const auto& p : room.placements)
            if (p.kind == cfg::Placement::Kind::door) ids.emplace(p.name,100u + ids.size());
        std::vector<std::pair<std::string,std::string>> used;
        unsigned releaseCount = 0;
        bool releasesOk = true;
        const auto lease = [&](const AuthoredDoorLeg& l, nt::EntityId id) -> std::optional<NeighborDoorLease> {
            auto a = l.departure.name, b = l.arrival.name;
            if (!doors->reserve(a,b,id)) return std::nullopt;
            used.emplace_back(a,b);
            return NeighborDoorLease{ids.at(a),ids.at(b),std::shared_ptr<void>(&releaseCount,[&,a,b,id](void*) {
                releasesOk = doors->release(a,b,id) && releasesOk;
                ++releaseCount;
            })};
        };
        CHECK(doors->reserve("lir/kit", "kit/lir",999));
        goal = neighbor->makeApproach({bin->room, bin->contact}, actorId, flags, lease);
        CHECK(goal);
        q.push(std::exchange(goal, {}));
        for (unsigned i = 0; i < 80 && neighbor->snapshot().phase != StockNeighborPhase::waiting_for_door; ++i) q.update(host);
        CHECK(neighbor->snapshot().phase == StockNeighborPhase::waiting_for_door);
        CHECK(neighbor->snapshot().room == "lir" && neighbor->snapshot().position == (Point{763,420}));
        CHECK(neighbor->snapshot().animation == u"ms3" && host.actorClips.back() == u"ms3");
        const auto count = host.actorClips.size();
        q.update(host);
        CHECK(neighbor->snapshot().phase == StockNeighborPhase::waiting_for_door);
        CHECK(host.actorClips.size() == count && neighbor->snapshot().animation == u"ms3");
        CHECK(used.empty());
        CHECK(doors->release("lir/kit", "kit/lir",999));
        q.update(host);
        CHECK(neighbor->snapshot().phase == StockNeighborPhase::roomless && !neighbor->snapshot().room);
        CHECK(neighbor->snapshot().position == (Point{279,420}));
        CHECK(doors->busy("lir/kit") && doors->busy("kit/lir"));
        CHECK(!neighbor->applySofaLeave("lir/sofa_fartbag", {279,420}, {0,0}));
        CHECK(!neighbor->setNativeMotionMode(2));
        CHECK(neighbor->snapshot().position == (Point{279,420}) && neighbor->snapshot().mode == MoveMode::normal);
        drain(q,host);
        CHECK(neighbor->snapshot().phase == StockNeighborPhase::arrived);
        CHECK(neighbor->snapshot().room == "room1" && neighbor->snapshot().position == bin->contact);
        CHECK(used.size() == 2 && used[0].first == "lir/kit" && used[1].first == "kit/room1");
        CHECK((host.roomlessPoints == std::vector<Point>{{279,420},{287,416}}));
        CHECK(host.completedPairs == 2 && releaseCount == 2 && releasesOk);

        // Same actor, current room+point; room-only completion leaves the exit point intact.
        goal = neighbor->makeApproach({"lir", std::nullopt}, actorId, flags, lease);
        CHECK(goal);
        q.push(std::exchange(goal, {}));
        drain(q,host);
        CHECK(neighbor->snapshot().room == "lir" && neighbor->snapshot().position == (Point{763,420}));
        CHECK(used.size() == 4 && used[2].first == "room1/kit" && used[3].first == "kit/lir");
        CHECK(host.completedPairs == 4 && releaseCount == 4 && releasesOk);
        goal = neighbor->makeApproach({window->room, window->contact}, actorId, flags, lease);
        CHECK(goal);
        q.push(std::exchange(goal, {}));
        drain(q,host);
        CHECK(neighbor->snapshot().room == "kit" && neighbor->snapshot().position == window->contact);
        CHECK(host.completedPairs == 5 && releaseCount == 5 && releasesOk);
        std::cout << "Stock Neighbor: real initial pose, two exact sofa exits, quiet run mode, retained binoculars"
                  << " via live-door leases, roomless transitions, room-only return and exact window; 5 timed pairs\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

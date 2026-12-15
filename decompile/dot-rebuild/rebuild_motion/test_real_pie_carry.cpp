#include "classic_stock_mover.hpp"
#include "../rebuild_host/live_doors.hpp"

#include <array>
#include <iostream>
#include <map>
#include <stdexcept>
#include <vector>

namespace m = nfh::b84::motion;
namespace t = nfh::b84::rebuild::timing;
namespace cfg = nfh84::config;
using m::Point;

#define CHECK(...) do { if (!(__VA_ARGS__)) throw std::runtime_error(\
    std::to_string(__LINE__) + ": " + #__VA_ARGS__); } while (false)

namespace {

// Only simulate the scheduler around movement. No synthesized episode actions,
// score, real-time clock, or duration inferred from the number of sprite frames.
struct Host final : t::TimingHost {
    static constexpr t::EntityId actor = 1;
    m::ClassicStockMover& mover;
    nfh::rebuild::LiveDoors doors;
    std::map<std::string,t::EntityId> ids;
    std::map<t::EntityId,t::Name> names,clips;
    std::vector<std::pair<unsigned,t::Name>> poses;
    std::vector<std::string> crossings;
    std::vector<unsigned> delays;
    unsigned tick = 0, begin = 0;
    bool releaseFailed = false;

    Host(m::ClassicStockMover& stock, const cfg::Layout& layout)
        : mover(stock), doors(nfh::rebuild::LiveDoors::load(layout).value()) {
        for (const auto& r : layout.rooms) for (const auto& p : r.placements) {
            if (p.kind != cfg::Placement::Kind::door) continue;
            const auto id = 2 + static_cast<t::EntityId>(ids.size());
            ids.emplace(p.name,id);
            names.emplace(id,std::u16string(p.name.begin(),p.name.end()));
        }
    }

    t::Name name(t::EntityId id) const override { return id == actor ? t::Name{u"neighbor"} : names.at(id); }
    t::Name animation(t::EntityId id) const override {
        if (id == actor) return mover.snapshot().animation;
        const auto i = clips.find(id);
        return i == clips.end() ? std::nullopt : i->second;
    }
    void set_animation(t::EntityId id, const t::Name& a) override {
        if (id == actor) CHECK(mover.setScheduledPose(a));
        else clips[id] = a;
    }
    void emit_animation(const t::AnimationActivation& a) override {
        if (a.object == u"neighbor") poses.emplace_back(tick,a.animation);
    }
    std::optional<t::EntityId> find_object(const t::Name&) const override { return std::nullopt; }
    t::Point progress_anchor(t::EntityId) const override { return {}; }
    void emit_progress(const t::ProgressUpdate&) override { CHECK(false); }
    void insert_sorted(const t::Name&,std::int32_t,std::uint32_t) override { CHECK(false); }
    void remove_first_by_name(const t::Name&) override {}
    void send_behavior(const t::Name&,const t::Name&,const t::Name&) override { CHECK(false); }
    void on_use_begin_phase(t::EntityId a) override {
        CHECK(a == actor && !mover.snapshot().room && !mover.setNativeMotionMode(6));
        begin = tick;
    }
    void on_use_end_phase(t::EntityId a) override {
        CHECK(a == actor && !mover.snapshot().room);
        delays.push_back(tick - begin);
    }
    void approach(const m::AuthoredApproach& marker) {
        tick = 0;
        poses.clear();
        const auto mode = mover.snapshot().mode;
        t::ActorJobQueue queue;
        auto job = mover.makeApproach({marker.room,marker.contact},actor,
            [this](auto d,auto r){return doors.flags(d,r);},
            [this](const m::AuthoredDoorLeg& leg,t::EntityId a) -> std::optional<m::NeighborDoorLease> {
                CHECK(a == actor && mover.snapshot().mode == m::MoveMode::normal);
                const auto dep = leg.departure.name, arr = leg.arrival.name;
                CHECK(doors.reserve(dep,arr,a));
                crossings.push_back(dep);
                return m::NeighborDoorLease{ids.at(dep),ids.at(arr),
                    std::shared_ptr<void>(this,[this,dep,arr,a](void*) {
                        if (!doors.release(dep,arr,a)) releaseFailed = true;
                    })};
            });
        CHECK(job && !mover.setNativeMotionMode(mode == m::MoveMode::normal ? 6 : 0));
        queue.push(std::move(job));
        while (queue.size() && tick < 600) {
            ++tick;
            queue.update(*this);
            CHECK(mover.snapshot().mode == mode);
        }
        const auto now = mover.snapshot();
        CHECK(!queue.size() && now.phase == m::StockNeighborPhase::arrived && !releaseFailed);
        CHECK(now.position == marker.contact && now.room == marker.room);
    }
};

void check(const nfh::bnd::Archive& archive) {
    for (const auto stage : {"level_mail","level_sofa"}) {
        auto other = m::ClassicStockMover::bind(archive,stage);
        CHECK(other && !other->authoredSpeed("piewalk0") && !other->setNativeMotionMode(6));
    }
    auto mover = m::ClassicStockMover::bind(archive,"level_pie");
    CHECK(mover && mover->snapshot().position == Point{400,420} && mover->snapshot().room == "kit");
    CHECK(mover->snapshot().animation == u"ms2" && mover->snapshot().mode == m::MoveMode::normal);
    for (const auto mode : {1u,3u,4u,5u,7u}) CHECK(!mover->setNativeMotionMode(mode));
    CHECK(!mover->authoredContact("anc/mailbox") && !mover->authoredContact("lir/sofa"));
    CHECK(!mover->authoredLeg("anc","fro") && !mover->authoredSpeed("mrwc0"));
    constexpr std::array<int,4> speed{3,8,3,8}, start{0,8,0,10};
    for (unsigned i = 0; i < speed.size(); ++i) {
        const auto row = mover->authoredSpeed("piewalk" + std::to_string(i));
        CHECK(row && row->speed == speed[i] && row->start == start[i] && row->noise == 0);
    }
    const auto apple = mover->authoredContact("kit/applepie").value();
    const auto oven = mover->authoredContact("kit/microwave").value();
    const auto cream = mover->authoredContact("kit/whippedcream").value();
    const auto basin = mover->authoredContact("toi/basin").value();
    CHECK(apple.contact == Point{550,395} && oven.contact == Point{298,395});
    CHECK(cream.contact == apple.contact && basin.contact == Point{420,420});
    CHECK(!mover->authoredContact("kit/foamcream"));
    CHECK(mover->liveContact({"kit/foamcream","kit",{0,0}}).value().contact == cream.contact);
    CHECK(!mover->liveContact({"kit/foamcream","toi",{0,0}}));
    CHECK(mover->liveContact({"kit/microwavedirty","kit",{0,0}}).value().contact == oven.contact);
    CHECK(mover->liveContact({"toi/aftershave_glue","toi",{0,0}}).value().contact == Point{475,390});
    CHECK(mover->liveContact({"toi/grease_exchanged","toi",{0,0}}).value().contact == Point{475,390});

    const auto bytes = archive.read("level_pie/level.xml");
    Host host(*mover,cfg::parseLayout(std::string(bytes.begin(),bytes.end())));
    using Events = decltype(host.poses);
    host.approach(apple);
    CHECK(host.tick == 28 && host.poses == Events{{1,u"mg1"},{20,u"mg0"},{28,u"ms0"}});
    CHECK(mover->setNativeMotionMode(6) && mover->snapshot().mode == m::MoveMode::piewalk);
    CHECK(!mover->makeApproach({basin.room,basin.contact},Host::actor));
    CHECK(!mover->makeApproach({"kit",{}},Host::actor));
    // Both carry legs begin off the path: ceil(25/3) + ceil(252/8) + ceil(25/3).
    // The first update is vertical, so neither horizontal start correction applies.
    host.approach(oven);
    CHECK(host.tick == 50 && host.poses == Events{{1,u"piewalk2"},{10,u"piewalk3"},
                                                {42,u"piewalk0"},{50,u"ms0"}});
    host.approach(cream);
    CHECK(host.tick == 50 && host.poses == Events{{1,u"piewalk2"},{10,u"piewalk1"},
                                                {42,u"piewalk0"},{50,u"ms0"}});
    CHECK(host.crossings.empty() && mover->setNativeMotionMode(0));
    CHECK(mover->setScheduledPose(u"ms3")); // eat's authored actornextanim
    host.approach(basin);
    CHECK(host.crossings == std::vector<std::string>{"kit/anc","anc/toi"});
    CHECK(host.delays == std::vector<unsigned>{23,20}); // max(enter,leave) + zero check
    CHECK(!mover->setNativeMotionMode(6));
    CHECK(mover->snapshot().mode == m::MoveMode::normal);
    host.approach(apple);
    CHECK(host.crossings == std::vector<std::string>{"kit/anc","anc/toi","toi/anc","anc/kit"});
    CHECK(mover->setNativeMotionMode(6));
}

} // namespace

int main(int argc,char** argv) {
    try {
        CHECK(argc == 2);
        check(nfh::bnd::Archive::open(argv[1]));
        std::cout << "Pie stock: 28 normal updates, 50+50 carry updates with all four piewalk directions, "
                     "normal reset, four leased door crossings and no carry outside KIT\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

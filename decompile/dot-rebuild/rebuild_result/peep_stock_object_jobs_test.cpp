#include "peep_stock_object_jobs.hpp"

#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_start/live_action_duration.hpp"
#include "../rebuild_motion/interaction_reach.hpp"

#include <algorithm>
#include <array>
#include <filesystem>
#include <functional>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
namespace pn = nfh::b84::rebuild::peep_neighbor;
namespace jobs = nfh::b84::rebuild::timing;
using jobs::Step;
using Job = jobs::ActorJobQueue::Job;
using Phase = pn::SofaPhase;

void require(bool ok, const char* text, int line) {
    if (!ok) throw std::runtime_error(std::string("Line ") + std::to_string(line) + ": " + text);
}
#define CHECK(...) require((__VA_ARGS__), #__VA_ARGS__, __LINE__)

class FixtureJob : public jobs::ActorJob {
public:
    using Run = std::function<Step(jobs::ActorJobQueue&, jobs::TimingHost&)>;
    explicit FixtureJob(Run run) : run_(std::move(run)) {}
    Step run(jobs::ActorJobQueue& q, jobs::TimingHost& host) override { return run_(q,host); }
private:
    Run run_;
};

class FixtureRuntime final : public pn::StockSofaRuntime, public jobs::TimingHost {
public:
    using Durations = std::array<int,4>; // enter, sit, sit_remo, leave
    explicit FixtureRuntime(Durations durations) : durations(durations) {}

    pn::SofaPosition pose{"lir",{167,429}};
    pn::SofaMarker sofa{2, 1, 0x20, {"lir",{685,395}}, {"lir",{685,395}}};
    pn::SofaUsage* session{};
    Durations durations;
    jobs::Name actor = u"neighbor";
    bool canApproach = true, canRelocate = true, canLeave = true, bit4 = false;
    unsigned tick = 0;
    struct Event {
        std::string name;
        unsigned tick;
    };
    std::vector<Event> log;
    std::map<jobs::EntityId,jobs::Name> animations;
    void trace(std::string name) { log.push_back({std::move(name),tick}); }

    std::optional<pn::SofaPosition> observeActor(jobs::EntityId id) const override {
        return id == 1 ? std::optional{pose} : std::nullopt;
    }
    std::optional<pn::SofaMarker> ordinarySofa() const override { return sofa; }

    Job makeApproach(jobs::EntityId id, const pn::SofaMarker& observed) override {
        CHECK(id == 1 && observed.contact == sofa.contact);
        if (!canApproach) return {};
        return std::make_shared<FixtureJob>([this,started=false](auto&,auto&) mutable {
            if (!started) {
                started = true;
                CHECK(session->phase() == Phase::approaching && !session->usedObject());
                trace("approach.begun");
                return Step::running;
            }
            pose = sofa.contact; // the test's instrumented approach; no live teleport used
            trace("approach.finished");
            return Step::complete;
        });
    }

    Job makeUse(const pn::GlueUse& req) override {
        CHECK(req.actor == 1 && req.target == sofa.object && req.objectName == "lir/sofa");
        const auto choice = std::string(req.actionName);
        if (choice == "leave" && !canLeave) return {};
        jobs::ResolvedAction definition;
        definition.object = req.target;
        if (choice == "enter") {
            definition.actor_begin = u"sit_down";
            definition.object_begin = u"ms";
            definition.duration = durations[0];
        } else if (choice == "sit") {
            definition.actor_begin = u"inv";
            definition.object_begin = u"neighbor_sit";
            definition.object_after = u"neighbor_sit";
            definition.duration = durations[1];
        } else if (choice == "sit_remo") {
            definition.actor_begin = u"inv";
            definition.object_begin = u"neighbor_sit_remo";
            definition.object_after = u"neighbor_sit";
            definition.duration = durations[2];
        } else {
            CHECK(choice == "leave");
            definition.actor_begin = u"get_up";
            definition.actor_after = u"ms3";
            definition.object_begin = u"ms";
            definition.duration = durations[3];
        }
        auto actual = std::make_shared<jobs::UseTimingJob>(req.actor,0,false,jobs::JobTraits{0,2},
            [definition](bool){ return jobs::ResolvedUsePhase{{definition},{}}; });
        return std::make_shared<FixtureJob>([this, actual, choice, started=false](auto& q, auto& host) mutable {
            if (!started) {
                started = true;
                if (choice == "leave") {
                    CHECK(!session->usedObject() && session->phase() == Phase::leaving);
                    CHECK(pose == sofa.neighborOut);
                } else CHECK(session->usedObject() == sofa.object);
                trace(choice+".begun");
            }
            const auto outcome = actual->run(q,host);
            if (outcome == Step::complete) trace(choice+".finished");
            return outcome;
        });
    }

    bool setActorPosition(jobs::EntityId id, const pn::SofaPosition& expected,
                          const pn::SofaPosition& target) override {
        CHECK(id == 1 && expected == pose && target == sofa.neighborOut && target.room == pose.room);
        CHECK(!session->usedObject());
        if (!canRelocate) return false;
        pose = target;
        trace("leave.relocated");
        return true;
    }
    void setActorBit4(jobs::EntityId id, bool v) override {
        CHECK(id == 1);
        bit4 = v;
        trace(v ? "bit4.set" : "bit4.clear");
    }
    jobs::Name name(jobs::EntityId id) const override { return id == 1 ? actor : jobs::Name{u"lir/sofa"}; }
    jobs::Name animation(jobs::EntityId id) const override {
        const auto p = animations.find(id);
        return p == animations.end() ? jobs::Name{} : p->second;
    }
    void set_animation(jobs::EntityId id,const jobs::Name& a) override { animations[id] = a; }
    void emit_animation(const jobs::AnimationActivation&) override {}
    std::optional<jobs::EntityId> find_object(const jobs::Name&) const override { return {}; }
    jobs::Point progress_anchor(jobs::EntityId) const override { return {}; }
    void emit_progress(const jobs::ProgressUpdate&) override {}
    void insert_sorted(const jobs::Name&,std::int32_t,std::uint32_t) override {}
    void remove_first_by_name(const jobs::Name&) override {}
    void send_behavior(const jobs::Name&,const jobs::Name&,const jobs::Name&) override {}
    void on_use_begin_phase(jobs::EntityId) override {}
    void on_use_end_phase(jobs::EntityId) override {}
};

std::size_t next(const FixtureRuntime& f, std::size_t cursor, std::string_view key) {
    while (cursor < f.log.size()) {
        if (f.log[cursor].name == key) return cursor;
        ++cursor;
    }
    CHECK(false);
    return cursor;
}

void oneTick(jobs::ActorJobQueue& q, FixtureRuntime& f) {
    ++f.tick;
    q.update(f);
}
void drain(jobs::ActorJobQueue& q, FixtureRuntime& f) {
    for (unsigned i=0; q.size()!=0 && i<256; ++i) oneTick(q,f);
    CHECK(q.size() == 0);
}

void sequence(FixtureRuntime::Durations timings) {
    FixtureRuntime f(timings);
    pn::SofaUsage sofa(1,f);
    f.session = &sofa;
    jobs::ActorJobQueue queue;
    CHECK(sofa.phase() == Phase::free && !sofa.usedObject());
    f.canApproach = false;
    CHECK(!sofa.enterAfterApproach() && !sofa.usedObject());
    f.canApproach = true;
    // Do not falsely make a native branch require the 0x140 mask on actual
    // sofa data; exercise that bit path in this test fixture independently.
    f.sofa.flags |= 0x100u;
    const auto enter = sofa.enterAfterApproach();
    CHECK(enter && f.log.empty());
    queue.push(enter);
    f.actor = u"neighbor2";
    oneTick(queue,f);
    CHECK(sofa.blocker() == pn::SofaBlock::wrongActor && !sofa.usedObject() && f.log.empty());
    f.actor = u"neighbor";
    drain(queue,f);
    CHECK(sofa.phase() == Phase::seated && sofa.usedObjectName() == "lir/sofa");
    CHECK(f.bit4);
    std::size_t i = next(f,0,"approach.begun");
    i = next(f,i+1,"approach.finished");
    i = next(f,i+1,"bit4.set");
    auto begin = next(f,i+1,"enter.begun");
    i = next(f,begin+1,"enter.finished");
    CHECK(f.log[i].tick >= f.log[begin].tick + static_cast<unsigned>(timings[0]));

    for (const auto* action : {"sit","sit_remo","sit","sit_remo","sit"}) {
        const auto step = sofa.sit(action);
        CHECK(step && sofa.usedObject() == f.sofa.object && sofa.phase() == Phase::seated);
        queue.push(step);
        drain(queue,f);
        begin = next(f,i+1,std::string(action)+".begun");
        i = next(f,begin+1,std::string(action)+".finished");
        const auto duration = (std::string_view(action) == "sit" ? timings[1] : timings[2]);
        CHECK(f.log[i].tick >= f.log[begin].tick + static_cast<unsigned>(duration));
        CHECK(sofa.usedObject() == f.sofa.object && sofa.phase() == Phase::seated);
    }

    // The marker can go inactive but still exists; ordinary Leave still uses
    // its actual registered neighbor_out. No fake unseating via force flag.
    f.sofa.flags &= ~0x20u;
    f.canLeave = false;
    bool departureRan = false;
    auto departure = std::make_shared<FixtureJob>([&](auto&, auto&) {
        CHECK(!sofa.usedObject() && sofa.phase() == Phase::free && !f.bit4);
        CHECK(f.pose == f.sofa.neighborOut);
        departureRan = true;
        f.trace("move.begin");
        return Step::complete;
    });
    unsigned reserved = 0;
    queue.push(sofa.leaveBefore([&]() -> Job {
        CHECK(sofa.phase() == Phase::free && !sofa.usedObject() && !f.bit4 && f.pose == f.sofa.neighborOut);
        ++reserved;
        f.trace("move.reserve");
        return departure;
    }));
    CHECK(reserved == 0);
    oneTick(queue,f);
    CHECK(!departureRan && sofa.usedObject() == f.sofa.object && f.bit4);
    CHECK(sofa.blocker() == pn::SofaBlock::unresolvedChild);
    f.canLeave = true;
    f.canRelocate = false;
    oneTick(queue,f);
    CHECK(!departureRan && sofa.usedObject() == f.sofa.object && f.bit4);
    CHECK(sofa.blocker() == pn::SofaBlock::relocateFailed);
    f.canRelocate = true;
    oneTick(queue,f);
    CHECK(sofa.phase() == Phase::leaving && !sofa.usedObject() && f.bit4 && !departureRan && reserved == 0);
    drain(queue,f);
    CHECK(departureRan && !sofa.usedObject() && !f.bit4 && reserved == 1);
    i = next(f,i+1,"leave.relocated");
    begin = next(f,i+1,"leave.begun");
    i = next(f,begin+1,"leave.finished");
    CHECK(f.log[i].tick >= f.log[begin].tick + static_cast<unsigned>(timings[3]));
    i = next(f,i+1,"bit4.clear");
    i = next(f,i+1,"move.reserve");
    (void)next(f,i+1,"move.begin");
}

FixtureRuntime::Durations fixture(int argc, char** argv) {
    if (argc == 1) return {10,17,1,10};
    CHECK(argc == 2);
    const auto bnd = nfh::bnd::Archive::open(std::filesystem::path(argv[1]));
    const auto text = [&](const char* path) {
        const auto bytes = bnd.read(path);
        return std::string(bytes.begin(),bytes.end());
    };
    const auto timings = nfh::b84::rebuild::startup::bind_peep_live_action_timings(
        text("generic/objects.xml"),text("generic/anims.xml"),
        text("level_peep/objects.xml"),text("level_peep/anims.xml"));
    CHECK(timings && timings->sofa_enter == 10 && timings->sofa_sit == 17
          && timings->sofa_sit_remo == 1 && timings->sofa_leave == 10);
    return {timings->sofa_enter,timings->sofa_sit,timings->sofa_sit_remo,timings->sofa_leave};
}
} // namespace

int main(int argc, char** argv) {
    try {
        sequence(fixture(argc,argv));
        std::cout << "PEEP_STOCK_SOFA_OK approach -> enter -> 5 uses -> relocate -> leave -> movement"
                  << (argc == 2 ? ", bound live action durations" : "") << "; queue regression only\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

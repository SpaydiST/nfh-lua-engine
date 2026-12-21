#include "peep_handoff.hpp"

#include <cstdlib>
#include <iostream>

using namespace nfh::b84::rebuild::startup;

#define CHECK(expr) do { \
    if (!(expr)) { \
        std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
        std::exit(EXIT_FAILURE); \
    } \
} while (false)

static IntroEndObservation observed() {
    return {true, true, 7u, std::u16string(u"woody"), std::u16string(u"room3"),
            ScenePoint{364, 375}, std::u16string(u"start")};
}

static FirstDoorFacts first_door() {
    return {true, true, 0x22u, FirstDoorFacts::Neighbor::exact_first_leg};
}

static void bind_copies_only_observed_pose() {
    auto input = observed();
    const auto verified = bind_observed_peep_intro_end(input);
    CHECK(verified.status == PoseStatus::verified && verified.pose);
    CHECK(verified.pose->actor == u"woody" && verified.pose->room == u"room3");
    CHECK((verified.pose->position == ScenePoint{364, 375}));
    CHECK(verified.pose->animation == u"start" && verified.pose->observed_frame == 7u);

    input.intro_job_retired = false;
    CHECK(bind_observed_peep_intro_end(input).status == PoseStatus::intro_incomplete);
    input = observed();
    input.saw_intro_normal_context = false;
    CHECK(bind_observed_peep_intro_end(input).status == PoseStatus::intro_incomplete);
    input = observed();
    input.position.reset();
    CHECK(bind_observed_peep_intro_end(input).status == PoseStatus::evidence_missing);
    input = observed();
    input.animation.reset();
    CHECK(bind_observed_peep_intro_end(input).status == PoseStatus::evidence_missing);
    input = observed();
    input.room = std::u16string(u"ancy");
    CHECK(bind_observed_peep_intro_end(input).status == PoseStatus::disagrees);
    input = observed();
    input.animation = std::u16string(u"normal");
    CHECK(bind_observed_peep_intro_end(input).status == PoseStatus::disagrees);
    input = observed();
    input.position = ScenePoint{365, 375};
    CHECK(bind_observed_peep_intro_end(input).status == PoseStatus::disagrees);
    input = observed();
    input.actor = std::u16string(u"neighbor");
    CHECK(bind_observed_peep_intro_end(input).status == PoseStatus::disagrees);
}

static void priority_gate_scans_to_first_relevant_blocker() {
    CHECK(can_interrupt_at_one({}) == true);
    CHECK(can_interrupt_at_one({timed::JobTraits{1, 1}}) == true); // fallback idle
    CHECK(can_interrupt_at_one({timed::JobTraits{0, 1}}) == false); // startup
    CHECK(can_interrupt_at_one({timed::JobTraits{1, 2}, timed::JobTraits{0, 1}}) == false);
    CHECK(can_interrupt_at_one({timed::JobTraits{1, 2}, timed::JobTraits{0, 2}}) == false);
    CHECK(can_interrupt_at_one({timed::JobTraits{1, 2}, timed::JobTraits{0, 0},
                                timed::JobTraits{0, 4}}) == true);
    CHECK(can_interrupt_at_one({timed::JobTraits{0, 0xffffffffu}}) == true); // signed priority -1
    CHECK(!can_interrupt_at_one({timed::JobTraits{1, 2}, std::nullopt}));
}

static void first_input_requires_named_request_and_uses_native_gate_order() {
    const auto pose = bind_observed_peep_intro_end(observed());
    const auto unverified = bind_observed_peep_intro_end({});
    auto facts = first_door();
    CHECK(plan_first_named_door(pose, u"", facts).status == DoorInputStatus::not_this_door);
    CHECK(plan_first_named_door(pose, u"room2/room3", facts).status == DoorInputStatus::not_this_door);
    CHECK(plan_first_named_door(unverified, first_departure, facts).status == DoorInputStatus::pose_unverified);
    CHECK(plan_first_named_door(pose, first_departure, {}).status == DoorInputStatus::observation_missing);

    facts.resolved_target = false;
    facts.priority_one_allows = false;
    CHECK(plan_first_named_door(pose, first_departure, facts).status == DoorInputStatus::target_missing);
    facts.resolved_target = true;
    facts.target_flags.reset();
    facts.neighbor = FirstDoorFacts::Neighbor::unobserved;
    const auto deferred = plan_first_named_door(pose, first_departure, facts);
    CHECK(deferred.status == DoorInputStatus::defer_latest && !deferred.departure_approach);
    facts.priority_one_allows = true;
    CHECK(plan_first_named_door(pose, first_departure, facts).status == DoorInputStatus::observation_missing);
}

static void declared_pair_is_not_a_room_transfer() {
    const auto pose = bind_observed_peep_intro_end(observed());
    auto facts = first_door();
    facts.target_flags = 0x12u;
    CHECK(plan_first_named_door(pose, first_departure, facts).status == DoorInputStatus::different_action);
    facts.target_flags = 0x8u;
    CHECK(plan_first_named_door(pose, first_departure, facts).status == DoorInputStatus::different_action);
    facts.target_flags = 0x2u; // named input doesn't itself test 0x20
    facts.neighbor = FirstDoorFacts::Neighbor::absent;
    const auto approach_only = plan_first_named_door(pose, first_departure, facts);
    CHECK(approach_only.status == DoorInputStatus::approach_only && !approach_only.arrival_while_roomless);
    CHECK((approach_only.departure_approach == ScenePoint{282, 413}));
    facts.neighbor = FirstDoorFacts::Neighbor::exact_first_leg;
    const auto transition = plan_first_named_door(pose, first_departure, facts);
    CHECK(transition.status == DoorInputStatus::request_paired_transition);
    CHECK((transition.departure_approach == ScenePoint{282, 413}));
    CHECK((transition.arrival_while_roomless == ScenePoint{518, 420}));
    CHECK(transition.arrival_door == u"room2/room3" && transition.final_room == u"room2");
    CHECK(transition.enter_action_ticks == 18 && transition.leave_action_ticks == 23);
    CHECK(pose.pose->room == u"room3"); // no state mutation
}


namespace {
// This is only a queue-scheduling fixture, not a reconstruction of native
// walking or world geometry. A separate static check pins the real branches.
struct QueueHost final : timed::TimingHost {
    int tick = 0;
    int arrival = 0;
    int paired_start = 0;
    int paired_end = 0;
    int room_commit = 0;
    int wrapper_end = 0;

    timed::Name name(timed::EntityId) const override { return std::nullopt; }
    timed::Name animation(timed::EntityId) const override { return std::nullopt; }
    void set_animation(timed::EntityId, const timed::Name&) override {}
    void emit_animation(const timed::AnimationActivation&) override {}
    std::optional<timed::EntityId> find_object(const timed::Name&) const override { return std::nullopt; }
    timed::Point progress_anchor(timed::EntityId) const override { return {0, 0}; }
    void emit_progress(const timed::ProgressUpdate&) override {}
    void insert_sorted(const timed::Name&, std::int32_t, std::uint32_t) override {}
    void remove_first_by_name(const timed::Name&) override {}
    void send_behavior(const timed::Name&, const timed::Name&, const timed::Name&) override {}
    void on_use_begin_phase(timed::EntityId) override { paired_start = tick; }
    void on_use_end_phase(timed::EntityId) override { paired_end = tick; }
};

class FixtureStep final : public timed::ActorJob {
public:
    using Run = std::function<timed::Step(timed::ActorJobQueue&, timed::TimingHost&)>;
    explicit FixtureStep(Run run) : run_(std::move(run)) {}
    timed::Step run(timed::ActorJobQueue& jobs, timed::TimingHost& host) override {
        return run_(jobs, host);
    }
private:
    Run run_;
};

void verify_paired_queue_order(int calls_until_arrival, int expected_start_tick) {
    QueueHost host;
    timed::ActorJobQueue queue;
    const auto walk_step = std::make_shared<FixtureStep>(
        [&](auto&, auto&) {
            if (--calls_until_arrival != 0) return timed::Step::running;
            host.arrival = host.tick;
            return timed::Step::complete;
        });
    const auto move = std::make_shared<FixtureStep>(
        [&, entered = false](auto& q, auto& h) mutable {
            if (entered) return timed::Step::complete;
            entered = true;
            q.queue_and_run_immediately(walk_step, h);
            return timed::Step::running;
        });
    const auto room = std::make_shared<FixtureStep>(
        [&, entered = false](auto& q, auto& h) mutable {
            if (entered) {
                host.room_commit = host.tick;
                return timed::Step::complete;
            }
            entered = true;
            q.queue_and_run_immediately(std::make_shared<timed::UseTimingJob>(
                1, 0, false, timed::JobTraits{1, 2}, [](bool) {
                    timed::ResolvedAction enter, leave;
                    enter.duration = 18;
                    leave.duration = 23;
                    return timed::ResolvedUsePhase{{enter, leave}, std::nullopt};
                }), h);
            return timed::Step::running;
        });
    const auto approach = std::make_shared<FixtureStep>(
        [&, phase = 0](auto& q, auto& h) mutable {
            switch (phase++) {
            case 0:
                q.queue_and_run_immediately(move, h);
                return timed::Step::running;
            case 1:
                CHECK(host.arrival != 0);
                q.queue_and_run_immediately(room, h);
                return timed::Step::running;
            default:
                return timed::Step::complete;
            }
        });
    const auto wrapper = std::make_shared<FixtureStep>(
        [&, entered = false](auto& q, auto& h) mutable {
            if (entered) {
                host.wrapper_end = host.tick;
                return timed::Step::complete;
            }
            entered = true;
            q.queue_and_run_immediately(approach, h);
            return timed::Step::running;
        });

    const int expected_first_step_arrival = calls_until_arrival;
    queue.push(wrapper); // named dispatch never invokes wrapper immediately
    CHECK(host.arrival == 0 && host.paired_start == 0);
    for (host.tick = 1; host.tick < expected_start_tick; ++host.tick) {
        queue.update(host);
        CHECK(host.paired_start == 0 && host.room_commit == 0);
    }
    queue.update(host);
    CHECK(host.paired_start == expected_start_tick);
    CHECK(host.arrival == expected_first_step_arrival);
    const int expected_commit = expected_start_tick + 24;
    for (++host.tick; host.tick < expected_commit; ++host.tick) {
        queue.update(host);
        CHECK(host.paired_end == 0 && host.room_commit == 0);
    }
    queue.update(host);
    CHECK(host.paired_end == expected_commit && host.room_commit == expected_commit);
    CHECK(host.wrapper_end == expected_commit && queue.size() == 0);
}
} // namespace

int main() {
    bind_copies_only_observed_pose();
    priority_gate_scans_to_first_relevant_blocker();
    first_input_requires_named_request_and_uses_native_gate_order();
    declared_pair_is_not_a_room_transfer();
    verify_paired_queue_order(3, 3); // scheduled WalkStep head completes into same-update RoomTransition
    verify_paired_queue_order(1, 2); // first immediate WalkStep completes; suspended parents wrap to next tick
    std::cout << "Build 84 Peep intro/first-door handoff: 6 deterministic cases passed\n";
}

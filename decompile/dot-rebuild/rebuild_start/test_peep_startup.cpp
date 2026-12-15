#include "peep_startup.hpp"

#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace nfh::b84::rebuild::startup;

#define CHECK(expr) do { \
    if (!(expr)) { \
        std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
        std::exit(EXIT_FAILURE); \
    } \
} while (false)

struct Host final : timed::TimingHost {
    std::uint32_t frame = 0;
    timed::Name animation_state;
    std::vector<std::pair<std::uint32_t, timed::Name>> animations;
    std::vector<std::pair<std::uint32_t, Signal>> signals;
    std::vector<std::uint32_t> reads;
    std::optional<unsigned> choice = 0u;
    std::size_t removals = 0;
    std::size_t begins = 0;
    std::size_t ends = 0;

    static timed::Name name_woody() { return std::u16string(u"woody"); }
    timed::Name name(timed::EntityId actor) const override {
        CHECK(actor == 1);
        return name_woody();
    }
    timed::Name animation(timed::EntityId actor) const override {
        CHECK(actor == 1);
        return animation_state;
    }
    void set_animation(timed::EntityId actor, const timed::Name& value) override {
        CHECK(actor == 1);
        animation_state = value;
    }
    void emit_animation(const timed::AnimationActivation& value) override {
        CHECK(value.object == name_woody() && value.frame == 0);
        animations.emplace_back(frame, value.animation);
    }
    std::optional<timed::EntityId> find_object(const timed::Name&) const override {
        CHECK(false);
        return std::nullopt;
    }
    timed::Point progress_anchor(timed::EntityId) const override {
        CHECK(false);
        return {0, 0};
    }
    void emit_progress(const timed::ProgressUpdate&) override { CHECK(false); }
    void insert_sorted(const timed::Name&, std::int32_t, std::uint32_t) override { CHECK(false); }
    void remove_first_by_name(const timed::Name& actor) override {
        CHECK(actor == name_woody());
        ++removals;
    }
    void send_behavior(const timed::Name&, const timed::Name&, const timed::Name&) override {
        CHECK(false);
    }
    void on_use_begin_phase(timed::EntityId actor) override { CHECK(actor == 1); ++begins; }
    void on_use_end_phase(timed::EntityId actor) override { CHECK(actor == 1); ++ends; }

    Hooks hooks() {
        return {
            [&](Signal signal, timed::EntityId actor) {
                CHECK(actor == 1);
                signals.emplace_back(frame, signal);
            },
            [&]() { return frame; },
            [&]() { reads.push_back(frame); return choice; }
        };
    }
};

static constexpr IntroEvidence good_intro{RoomEvidence::exact_name_absent, true, true, true};
static constexpr IdleEligibility good_idle{true, true, true, false, true};

static void absent_exact_room_runs_decline_then_start_without_inventing_placement() {
    CHECK(default_target == u"anc");
    CHECK(supplied_peep_woody.room == u"room3" && supplied_peep_woody.x == 364 &&
          supplied_peep_woody.y == 375 && supplied_peep_woody.layer == 4);
    Host host;
    timed::ActorJobQueue jobs;
    CHECK(install_peep_woody_intro(jobs, 1, good_intro, host.hooks()));
    for (host.frame = 20; host.frame <= 26; ++host.frame) {
        jobs.update(host);
        if (host.frame == 20) CHECK(jobs.size() == 1 && host.signals.empty());
        if (host.frame == 21) CHECK(jobs.size() == 2 && host.signals.size() == 3);
        if (host.frame == 22) CHECK(jobs.size() == 4 && host.animations.empty());
        if (host.frame == 23) CHECK(jobs.size() == 4 && host.animations.size() == 1);
        if (host.frame == 24) CHECK(jobs.size() == 2 && host.animations.size() == 2);
    }
    CHECK(jobs.size() == 0 && host.removals == 2 && host.begins == 2 && host.ends == 2);
    CHECK((host.animations == std::vector<std::pair<std::uint32_t, timed::Name>>{
        {23, std::u16string(u"decline")}, {24, std::u16string(u"ms2")}, {25, std::u16string(u"start")}}));
    CHECK((host.signals == std::vector<std::pair<std::uint32_t, Signal>>{
        {21, Signal::start_route_request}, {21, Signal::event_sfx_5},
        {21, Signal::actor_message_4e7990_flag_0}, {26, Signal::normal_world_context}}));
}

static void only_completed_unoccupied_non_tutorial_woody_updates_are_idle_eligible() {
    Host host;
    timed::ActorJobQueue jobs;
    auto fact = good_intro;
    for (const auto other : {RoomEvidence::present, RoomEvidence::unknown}) {
        fact.destination = other;
        CHECK(!install_peep_woody_intro(jobs, 1, fact, host.hooks()));
    }
    fact = good_intro;
    fact.actor_has_no_used_object = false;
    CHECK(!install_peep_woody_intro(jobs, 1, fact, host.hooks()));
    fact = good_intro;
    fact.supplied_start_decline_actions = false;
    CHECK(!install_peep_woody_intro(jobs, 1, fact, host.hooks()));

    for (auto idle : {IdleEligibility{false, true, true, false, true},
                      IdleEligibility{true, false, true, false, true},
                      IdleEligibility{true, true, false, false, true},
                      IdleEligibility{true, true, true, true, true},
                      IdleEligibility{true, true, true, false, false}}) {
        CHECK(!queue_idle_if_eligible(jobs, 1, idle, host.hooks()));
    }
    CHECK(!queue_idle_if_eligible(jobs, 1, good_idle, {}));
    CHECK(install_peep_woody_intro(jobs, 1, good_intro, host.hooks()));
    CHECK(!queue_idle_if_eligible(jobs, 1, good_idle, host.hooks()));
}

static void idle_deadline_anchor_and_rng_choice_are_exact() {
    for (const auto result : {0u, 1u}) {
        Host host;
        host.choice = result;
        timed::ActorJobQueue jobs;
        host.frame = 53;
        CHECK(queue_idle_if_eligible(jobs, 1, good_idle, host.hooks()));
        CHECK(host.reads.empty());
        host.frame = 54; // first invocation is the anchor, not frame 53 (queue insertion)
        jobs.update(host);
        host.frame = 414; // exact equality: 54 + 360
        jobs.update(host);
        CHECK(host.reads.empty() && host.animations.empty() && jobs.size() == 1);
        host.frame = 415;
        jobs.update(host);
        CHECK((host.reads == std::vector<std::uint32_t>{415}) && jobs.size() == 2);
        CHECK(host.animations.empty()); // nested idle action is queued non-immediately
        host.frame = 416;
        jobs.update(host);
        host.frame = 417;
        jobs.update(host);
        CHECK(host.animations.size() == 2 && jobs.size() == 1);
        CHECK(host.animations[0].first == 416 &&
              host.animations[0].second == std::u16string(result == 0 ? u"idle1" : u"idle2"));
        CHECK(host.animations[1].first == 417 && host.animations[1].second == std::u16string(u"ms2"));
        // Idle component survives and anchors its next interval on frame 415.
        host.frame = 775;
        jobs.update(host);
        CHECK(host.reads.size() == 1);
        host.frame = 776;
        jobs.update(host);
        CHECK((host.reads == std::vector<std::uint32_t>{415, 776}));
    }
}

static void unknown_idle_choice_does_not_invent_asset_selection() {
    Host host;
    host.choice.reset();
    timed::ActorJobQueue jobs;
    CHECK(queue_idle_if_eligible(jobs, 1, good_idle, host.hooks()));
    host.frame = 1;
    jobs.update(host);
    host.frame = 362;
    jobs.update(host);
    host.frame = 363;
    jobs.update(host);
    CHECK((host.reads == std::vector<std::uint32_t>{362, 363}));
    CHECK(host.signals.size() == 1 && host.signals[0].second == Signal::missing_idle_rng_observation);
    CHECK(host.animations.empty() && jobs.size() == 1);
    host.choice = 1;
    host.frame = 364;
    jobs.update(host);
    CHECK(jobs.size() == 2 && host.animations.empty());
}


static void verified_live_durations_wait_for_decline_start_and_idle() {
    Host host;
    timed::ActorJobQueue jobs;
    const WoodyDurations live{18, 8, 30, 21};
    CHECK(!install_peep_woody_intro(jobs, 1, good_intro, host.hooks(), {-1, 8, 30, 21}));
    CHECK(!queue_idle_if_eligible(jobs, 1, good_idle, host.hooks(), {18, 8, 30, -1}));
    CHECK(install_peep_woody_intro(jobs, 1, good_intro, host.hooks(), live));
    for (host.frame = 1; host.frame <= 33; ++host.frame) {
        jobs.update(host);
        if (host.frame < 33) CHECK(host.signals.size() <= 3 && jobs.size() > 0);
    }
    CHECK(jobs.size() == 0 && host.signals.size() == 4 && host.ends == 2);
    CHECK((host.animations == std::vector<std::pair<std::uint32_t, timed::Name>>{
        {4, std::u16string(u"decline")}, {23, std::u16string(u"ms2")}, {24, std::u16string(u"start")}}));
    CHECK(host.signals.back() == std::make_pair(33u, Signal::normal_world_context));
    for (const auto choice : {0u, 1u}) {
        Host idleHost;
        idleHost.choice = choice;
        timed::ActorJobQueue idleJobs;
        CHECK(queue_idle_if_eligible(idleJobs, 1, good_idle, idleHost.hooks(), live));
        idleHost.frame = 1;
        idleJobs.update(idleHost);
        idleHost.frame = 362;
        idleJobs.update(idleHost);
        const auto due = choice == 0 ? 394u : 385u;
        for (idleHost.frame = 363; idleHost.frame < due; ++idleHost.frame) {
            idleJobs.update(idleHost);
            CHECK(idleHost.animations.size() == 1 && idleHost.ends == 0);
        }
        idleJobs.update(idleHost);
        CHECK(idleHost.animations.size() == 2 && idleHost.ends == 1 &&
              idleHost.animations.back() == std::make_pair(due, timed::Name{u"ms2"}));
    }
}

int main() {
    absent_exact_room_runs_decline_then_start_without_inventing_placement();
    only_completed_unoccupied_non_tutorial_woody_updates_are_idle_eligible();
    idle_deadline_anchor_and_rng_choice_are_exact();
    unknown_idle_choice_does_not_invent_asset_selection();
    verified_live_durations_wait_for_decline_start_and_idle();
    std::cout << "Build 84 Peep startup: 5 deterministic cases passed\n";
}

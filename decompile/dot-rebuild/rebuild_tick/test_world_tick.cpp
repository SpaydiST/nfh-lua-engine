#include "world_tick.hpp"

#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <vector>

using namespace nfh::b84::rebuild;
using namespace nfh::b84::rebuild::tick;

#define CHECK(expr) do { \
    if (!(expr)) { \
        std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
        std::exit(EXIT_FAILURE); \
    } \
} while (false)

static Name text(const char16_t* value) { return std::u16string(value); }

struct Host final : TickHost {
    std::map<EntityId, Name> names{{1, text(u"one")}, {2, text(u"two")}, {3, text(u"three")}};
    std::map<EntityId, Name> animations;
    std::vector<std::string> events;
    std::vector<timed::ProgressUpdate> progress;
    std::vector<std::uint32_t> reports;
    std::vector<TimerState> combos;
    std::vector<std::int32_t> mode_checks;
    std::vector<std::int32_t> final_modes;
    std::uint32_t replay_frames = 0;
    int effect_events = 0;

    std::function<void(WorldTick&, EntityId)> on_actor;
    std::function<void(WorldTick&)> input;
    std::function<void(WorldTick&)> ready;
    std::function<bool(WorldTick&, EntityId, const Name&, const Name&, std::uint32_t)> route;
    std::function<std::int32_t(std::int32_t)> mode_fn;

    Name name(EntityId object) const override { return names.at(object); }
    Name animation(EntityId object) const override {
        const auto it = animations.find(object);
        return it == animations.end() ? std::nullopt : it->second;
    }
    void set_animation(EntityId object, const Name& next) override { animations[object] = next; }
    void emit_animation(const timed::AnimationActivation& value) override {
        events.push_back("animation:" + std::to_string(value.frame));
    }
    std::optional<GateObject> find_object(const Name& named) const override {
        for (const auto& item : names) {
            if (item.second == named) return GateObject{item.first, 1u, 0x20u, 9};
        }
        return std::nullopt;
    }
    std::optional<RoomId> find_room(const Name& name) const override {
        return name == text(u"room") ? std::optional<RoomId>{1u} : std::nullopt;
    }
    std::int32_t hotspot_x(const GateObject&, const Name&) const override { return 12; }
    timed::Point progress_anchor(EntityId object) const override {
        return {static_cast<std::int32_t>(object), 22};
    }
    void emit_progress(const timed::ProgressUpdate& value) override {
        events.push_back("progress:" + std::to_string(value.percent));
        progress.push_back(value);
    }
    void on_use_begin_phase(EntityId actor) override {
        events.push_back("begin:" + std::to_string(actor));
    }
    void on_use_end_phase(EntityId actor) override {
        events.push_back("end:" + std::to_string(actor));
    }

    bool load_replay_frame(WorldTick& world, std::uint32_t frame) override {
        CHECK(frame == world.frame());
        events.push_back("load:" + std::to_string(frame));
        return frame < replay_frames;
    }
    void on_replay_exhausted(WorldTick& world, std::uint32_t frame) override {
        CHECK(frame == world.frame());
        events.push_back("eof:" + std::to_string(frame));
    }
    void on_before_input(WorldTick& world, std::uint32_t frame, InputSource source) override {
        CHECK(frame == world.frame());
        events.push_back(std::string(source == InputSource::live ? "live:" : "replay:") +
                         std::to_string(frame));
        if (input) input(world);
    }
    void on_level_ready(WorldTick& world) override { if (ready) ready(world); }
    void on_first_frame(WorldTick& world) override {
        CHECK(world.frame() == 0);
        events.push_back("first");
    }
    std::int32_t evaluate_terminal_mode(WorldTick&, std::int32_t previous) override {
        mode_checks.push_back(previous);
        return mode_fn ? mode_fn(previous) : previous;
    }
    void on_after_actor_update(WorldTick& world, EntityId actor) override {
        events.push_back("actor:" + std::to_string(actor));
        if (on_actor) on_actor(world, actor);
    }
    void on_terminal_mode_changed(WorldTick& world, std::int32_t value) override {
        CHECK(world.mode() == value);
        final_modes.push_back(value);
        events.push_back("mode:" + std::to_string(value));
    }
    void on_effect_expired(WorldTick& world) override {
        CHECK(world.timers().effect_remaining == 0);
        ++effect_events;
        events.push_back("effect");
    }
    void on_combo_update(WorldTick&, const TimerState& value) override {
        combos.push_back(value);
        events.push_back("combo");
    }
    void on_timer_report(WorldTick& world, std::uint32_t elapsed, std::uint32_t limit) override {
        CHECK(world.timers().elapsed == elapsed && world.timers().limit == limit);
        reports.push_back(elapsed);
        events.push_back("timer:" + std::to_string(elapsed));
    }
    void on_after_enabled_work(WorldTick&) override { events.push_back("enabled"); }
    void on_finalize(WorldTick& world) override {
        events.push_back("final:" + std::to_string(world.frame()));
    }
    bool route_behavior(WorldTick& world, EntityId recipient, const Name& message,
                        const Name& target, std::uint32_t flags) override {
        events.push_back("route:" + std::to_string(recipient));
        return route ? route(world, recipient, message, target, flags) : true;
    }
};

struct ExitJob final : timed::ActorJob {
    ExitJob(std::function<void()> action) : action(std::move(action)) {}
    timed::Step run(timed::ActorJobQueue&, timed::TimingHost&) override {
        action();
        return timed::Step::complete;
    }
    std::function<void()> action;
};

static void app_pacing_is_unsigned_strict_and_bounded() {
    LogicPacer clock(1000);
    CHECK(clock.rate() == 12 && clock.interval_ms() == 83u);
    CHECK(!clock.advance_if_due(1200, false) && clock.last_ms() == 1000u);
    CHECK(!clock.advance_if_due(1083, true));
    CHECK(clock.advance_if_due(1084, true) && clock.last_ms() == 1083u);
    CHECK(clock.advance_if_due(1249, true) && clock.last_ms() == 1166u);
    CHECK(!clock.advance_if_due(1249, true));
    CHECK(clock.advance_if_due(2000, true) && clock.last_ms() == 2000u);
    CHECK(!clock.advance_if_due(2000, true));
    clock.set_rate(100);
    CHECK(clock.rate() == 96 && clock.interval_ms() == 10u);
    clock.set_rate(-1);
    CHECK(clock.rate() == 1 && clock.interval_ms() == 1000u);

    const auto max = std::numeric_limits<std::uint32_t>::max();
    LogicPacer wrap(max - 80);
    CHECK(wrap.advance_if_due(max - 79, true) && wrap.last_ms() == max - 79);
}

static void disabled_world_still_advances_inputs_and_finalizes() {
    WorldTick world;
    Host host;
    world.timers().limit = 40;
    const auto actor = std::make_shared<TickActor>(1);
    world.append_actor(actor);
    world.scripts().send_behavior(text(u"m"), text(u"one"), text(u"two"));
    CHECK(!world.updates_enabled());
    CHECK(world.advance(host) == TickResult::advanced && world.frame() == 1);
    CHECK((host.events == std::vector<std::string>{"live:0", "first", "final:1"}));
    CHECK(world.scripts().pending().size() == 1 && world.timers().elapsed == 0);

    CHECK(world.mark_level_ready(host));
    host.events.clear();
    CHECK(world.advance(host) == TickResult::advanced && world.frame() == 2);
    CHECK((host.events == std::vector<std::string>{"live:1", "route:1", "actor:1", "timer:0", "enabled", "final:2"}));
}

static void replay_selection_precedes_messages_and_eof_does_not_finalize() {
    WorldTick world;
    Host host;
    LogicPacer clock(100);
    host.replay_frames = 1;
    CHECK(world.poll(clock, 183, true, host, InputSource::replay) == TickResult::not_due);
    CHECK(host.events.empty() && world.frame() == 0);
    CHECK(world.poll(clock, 184, true, host, InputSource::replay) == TickResult::advanced);
    CHECK((host.events == std::vector<std::string>{"load:0", "replay:0", "first", "final:1"}));
    CHECK(world.poll(clock, 267, true, host, InputSource::replay) == TickResult::replay_exhausted);
    CHECK(world.frame() == 1 && clock.last_ms() == 266u);
    CHECK((std::vector<std::string>(host.events.end() - 2, host.events.end()) ==
           std::vector<std::string>{"load:1", "eof:1"}));
}

static void script_delivery_and_timed_use_share_real_queues() {
    WorldTick world;
    Host host;
    CHECK(world.mark_level_ready(host));
    world.timers().limit = 80;
    world.timers().effect_remaining = 1;
    const auto one = std::make_shared<TickActor>(1);
    const auto two = std::make_shared<TickActor>(2);
    world.append_actor(one);
    world.append_actor(two);
    world.scripts().watch_target(text(u"use"), text(u"one"), text(u"one"), text(u"two"), 0x1004u);
    world.scripts().send_behavior(text(u"missing"), text(u"absent"), text(u"two"));
    int routed = 0;

    host.route = [&](WorldTick& current, EntityId recipient, const Name& message, const Name& target,
                     std::uint32_t flags) {
        ++routed;
        if (message == text(u"use")) {
            CHECK(current.frame() == 1 && recipient == 1 && target == text(u"two") && flags == 0x1004u);
            const auto actor = current.find_actor(recipient);
            CHECK(actor == one);
            auto resolve = [](bool resume) -> timed::ResolvedUsePhase {
                timed::ResolvedAction prepared;
                prepared.object = 2;
                if (!resume) {
                    prepared.actor_begin = text(u"pickup");
                    prepared.object_begin = text(u"turn");
                    prepared.duration = 5;
                    prepared.sorted_key = 19;
                    return {{prepared}, text(u"two")};
                }
                prepared.object_after = text(u"still");
                prepared.behavior = text(u"done");
                prepared.behavior_recipient = text(u"two");
                return {{prepared}, std::nullopt};
            };
            actor->jobs.push(std::make_shared<timed::UseTimingJob>(
                1, 3, true, timed::JobTraits{1, 3}, resolve));
        } else {
            CHECK(message == text(u"done") && current.frame() == 5 && recipient == 2 &&
                  target == text(u"one") && flags == 0);
            two->jobs.push(std::make_shared<ExitJob>([&] { host.events.push_back("followup"); }));
        }
        return true;
    };

    CHECK(world.advance(host) == TickResult::advanced);
    CHECK(one->jobs.size() == 2 && routed == 1 && world.scripts().watches().empty());
    CHECK(world.scripts().pending().empty()); // missing actor discarded without calling host
    CHECK(world.scripts().sorted().front().name == text(u"two"));
    CHECK(world.scripts().sorted().front().key == 19);
    CHECK((host.events == std::vector<std::string>{"live:0", "first", "route:1", "animation:0",
          "animation:3", "begin:1", "actor:1", "actor:2", "effect", "timer:0", "enabled", "final:1"}));

    CHECK(world.advance(host) == TickResult::advanced);
    CHECK(world.advance(host) == TickResult::advanced);
    CHECK(one->jobs.size() == 2 && host.progress.size() == 2);
    CHECK(host.progress[0].percent == 50 && host.progress[1].percent == 100);

    CHECK(world.advance(host) == TickResult::advanced);
    CHECK(one->jobs.size() == 0 && world.scripts().sorted().empty());
    CHECK(host.progress.size() == 3 && !host.progress.back().anchor);
    CHECK(world.scripts().pending().size() == 1 && routed == 1);
    CHECK(world.scripts().pending().front().message == text(u"done"));

    host.events.clear();
    CHECK(world.advance(host) == TickResult::advanced);
    CHECK(routed == 2 && world.scripts().pending().empty());
    CHECK((host.events == std::vector<std::string>{"live:4", "route:2", "actor:1", "followup",
                                                       "actor:2", "enabled", "final:5"}));
}

static void snapshot_retains_removed_actor_and_defers_added_actor() {
    WorldTick world;
    Host host;
    CHECK(world.mark_level_ready(host));
    const auto one = std::make_shared<TickActor>(1);
    auto two = std::make_shared<TickActor>(2);
    const auto three = std::make_shared<TickActor>(3);
    int completed = 0;
    two->jobs.push(std::make_shared<ExitJob>([&] { ++completed; }));
    std::weak_ptr<TickActor> old = two;
    world.append_actor(one);
    world.append_actor(two);
    host.on_actor = [&](WorldTick& current, EntityId actor) {
        if (actor == 1 && two) {
            CHECK(current.remove_actor(two));
            two.reset();
            CHECK(!old.expired());
            current.append_actor(three);
        }
    };
    world.advance(host);
    CHECK(completed == 1 && old.expired());
    CHECK(!world.find_actor(2) && world.find_actor(3) == three);
    CHECK((host.events == std::vector<std::string>{"live:0", "first", "actor:1", "actor:2", "enabled", "final:1"}));
    host.events.clear();
    world.advance(host);
    CHECK((host.events == std::vector<std::string>{"live:1", "actor:1", "actor:3", "enabled", "final:2"}));
}

static void staged_terminal_mode_persists_after_actor_snapshot() {
    WorldTick world;
    Host host;
    CHECK(world.mark_level_ready(host));
    for (EntityId id = 1; id <= 3; ++id) world.append_actor(std::make_shared<TickActor>(id));
    int calls = 0;
    host.mode_fn = [&](std::int32_t) { return ++calls == 1 ? 1 : 3; };
    host.on_actor = [](WorldTick& current, EntityId) {
        CHECK(current.mode() == 0 || current.mode() == 3);
    };
    world.advance(host);
    CHECK((host.mode_checks == std::vector<std::int32_t>{0, 1}));
    CHECK((host.final_modes == std::vector<std::int32_t>{3}));
    CHECK((host.events == std::vector<std::string>{"live:0", "first", "actor:1", "actor:2", "actor:3",
                                                       "mode:3", "enabled", "final:1"}));
    world.advance(host);
    CHECK(calls == 2 && world.mode() == 3 && host.final_modes.size() == 1);
}

static void timers_follow_native_preincrement_reports_and_combo_priority() {
    WorldTick world;
    Host host;
    CHECK(world.mark_level_ready(host));
    world.timers().limit = 24;
    world.timers().effect_remaining = 2;
    world.timers().combo_remaining = 1;
    world.timers().combo_pause = 2;
    world.timers().combo_flag = 1;
    world.timers().combo_baseline = 120;

    for (unsigned i = 0; i != 29; ++i) world.advance(host);
    CHECK((host.reports == std::vector<std::uint32_t>{0u, 12u, 24u}));
    CHECK(world.timers().elapsed == 25u);
    CHECK(host.effect_events == 1);
    CHECK(host.combos.size() == 3);
    CHECK(host.combos[0].combo_pause == 1 && host.combos[0].combo_remaining == 1);
    CHECK(host.combos[1].combo_pause == 0 && host.combos[1].combo_remaining == 1);
    CHECK(host.combos[2].combo_remaining == 0 && host.combos[2].combo_flag == 0);
    CHECK(host.combos[2].combo_baseline == 120);

    world.timers().limit = 0;
    world.advance(host);
    CHECK(world.timers().elapsed == 25u && host.reports.size() == 3);
}

static void readiness_enables_once_and_can_take_effect_in_current_frame() {
    WorldTick world;
    Host host;
    world.timers().limit = 24;
    host.input = [&](WorldTick& current) { CHECK(current.mark_level_ready(host)); };
    host.ready = [&](WorldTick& current) {
        CHECK(current.updates_enabled() && current.frame() == 0);
        host.events.push_back("ready");
    };
    CHECK(world.advance(host) == TickResult::advanced);
    CHECK((host.events == std::vector<std::string>{"live:0", "ready", "first",
                                                   "timer:0", "enabled", "final:1"}));
    CHECK(!world.mark_level_ready(host) && host.events.size() == 6);
}

int main() {
    readiness_enables_once_and_can_take_effect_in_current_frame();
    app_pacing_is_unsigned_strict_and_bounded();
    disabled_world_still_advances_inputs_and_finalizes();
    replay_selection_precedes_messages_and_eof_does_not_finalize();
    script_delivery_and_timed_use_share_real_queues();
    snapshot_retains_removed_actor_and_defers_added_actor();
    staged_terminal_mode_persists_after_actor_snapshot();
    timers_follow_native_preincrement_reports_and_combo_priority();
    std::cout << "Build 84 world tick: 8 deterministic cases passed\n";
}

#include "animation_timing.hpp"

#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace nfh::b84::rebuild::timing;

#define CHECK(expr) do { \
    if (!(expr)) { \
        std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
        std::exit(EXIT_FAILURE); \
    } \
} while (false)

static Name text(const char16_t* value) { return std::u16string(value); }

struct Fixture final : TimingHost {
    std::map<EntityId, Name> names{{1, text(u"actor")}, {2, text(u"object")}};
    std::map<EntityId, Name> playing;
    std::vector<AnimationActivation> starts;
    std::vector<ProgressUpdate> progress;
    std::vector<std::string> events;
    mutable std::vector<EntityId> anchors;
    std::vector<Name> inserted;
    std::vector<std::int32_t> sorted_keys;
    std::vector<Name> removed;

    Name name(EntityId object) const override { return names.at(object); }
    Name animation(EntityId object) const override {
        const auto it = playing.find(object);
        return it == playing.end() ? std::nullopt : it->second;
    }
    void set_animation(EntityId object, const Name& value) override {
        events.push_back("set");
        playing[object] = value;
    }
    void emit_animation(const AnimationActivation& activation) override {
        CHECK(!events.empty() && events.back() == "set");
        events.push_back("animate");
        starts.push_back(activation);
    }
    std::optional<EntityId> find_object(const Name& named) const override {
        for (const auto& entry : names) if (entry.second == named) return entry.first;
        return std::nullopt;
    }
    Point progress_anchor(EntityId object) const override {
        anchors.push_back(object);
        return {10 + static_cast<std::int32_t>(object), 6};
    }
    void emit_progress(const ProgressUpdate& event) override {
        events.push_back("progress");
        progress.push_back(event);
    }
    void insert_sorted(const Name& object, std::int32_t key, std::uint32_t flags) override {
        CHECK(flags == 0);
        events.push_back("insert");
        inserted.push_back(object);
        sorted_keys.push_back(key);
    }
    void remove_first_by_name(const Name& object) override {
        events.push_back("remove");
        removed.push_back(object);
    }
    void send_behavior(const Name& message, const Name& recipient, const Name& target) override {
        CHECK(message == text(u"finished") && recipient == text(u"neighbor") && target == text(u"actor"));
        events.push_back("behavior");
    }
    void on_use_begin_phase(EntityId actor) override {
        CHECK(actor == 1);
        events.push_back("begin");
    }
    void on_use_end_phase(EntityId actor) override {
        CHECK(actor == 1);
        events.push_back("end");
    }
};

struct TraceJob final : ActorJob {
    explicit TraceJob(std::string label) : label(std::move(label)) {}
    Step run(ActorJobQueue&, TimingHost& host) override {
        static_cast<Fixture&>(host).events.push_back(label);
        return Step::complete;
    }
    std::string label;
};

static void animation_is_by_name() {
    Fixture host;
    CHECK(!play_animation_if_changed(host, 1, std::nullopt, 0));
    CHECK(play_animation_if_changed(host, 1, text(u"run"), 4));
    CHECK(!play_animation_if_changed(host, 1, text(u"run"), 5));
    CHECK(play_animation_if_changed(host, 1, text(u""), -1));
    CHECK(play_animation_if_changed(host, 1, std::nullopt, 0));
    CHECK(host.starts.size() == 3);
    CHECK(host.starts[0].object == text(u"actor") && host.starts[0].frame == 4);
    CHECK(host.starts[1].animation == text(u"") && host.starts[1].frame == -1);
    CHECK(!host.starts[2].animation);
}

static void timed_wait_is_pre_decrement_test() {
    Fixture host;
    ActorJobQueue queue;
    auto wait = std::make_shared<TimedWaitJob>(2, JobTraits{0x2a, 11});
    CHECK(wait->traits().flags == 0x2a && wait->traits().priority == 11);
    queue.push(std::make_shared<TraceJob>("next"));
    queue.push(wait);
    queue.update(host);
    CHECK(host.events.empty() && wait->remaining() == 1);
    queue.update(host);
    CHECK(host.events.empty() && wait->remaining() == 0);
    queue.update(host);
    CHECK(queue.size() == 0 && wait->remaining() == -1);
    CHECK((host.events == std::vector<std::string>{"next"}));
    TimedWaitJob already_zero(0, {});
    CHECK(already_zero.run(queue, host) == Step::complete && already_zero.remaining() == -1);
}

static void progress_in_progress_and_completion_packets() {
    Fixture host;
    ActorJobQueue queue;
    auto progress = std::make_shared<ProgressBarJob>(text(u"object"), 3, 0x42);
    CHECK(progress->traits().priority == 2 && progress->traits().flags == 0x42);
    queue.push(std::make_shared<TraceJob>("next"));
    queue.push(progress);
    for (const auto percent : {33, 66, 100}) {
        queue.update(host);
        CHECK(queue.size() == 2 && host.progress.back().percent == percent);
        CHECK(host.progress.back().anchor && host.progress.back().anchor->x == 12);
    }
    queue.update(host);
    CHECK(host.progress.size() == 4 && host.progress.back().percent == 100);
    CHECK(!host.progress.back().anchor && host.progress.back().object == text(u"object"));
    CHECK(progress->elapsed() == 4 && queue.size() == 0 && host.events.back() == "next");
    CHECK((host.anchors == std::vector<EntityId>{2, 2, 2}));
}

static void progress_resolves_each_tick_and_stop_posts_terminal() {
    Fixture host;
    ActorJobQueue queue;
    ProgressBarJob progress(text(u"object"), 2, 0);
    CHECK(progress.run(queue, host) == Step::running);
    const auto old_count = progress.elapsed();
    host.names.erase(2);
    CHECK(progress.run(queue, host) == Step::complete);
    CHECK(progress.elapsed() == old_count);
    CHECK(!host.progress.back().anchor && host.progress.back().percent == 100);

    ProgressBarJob zero(text(u"actor"), 0, 0);
    CHECK(zero.run(queue, host) == Step::complete && zero.elapsed() == 1);
    CHECK(!host.progress.back().anchor && host.progress.back().percent == 100);

    ProgressBarJob never_run(text(u"actor"), 9, 0);
    never_run.post_completion(host);
    CHECK(never_run.elapsed() == 0);
    CHECK(!host.progress.back().anchor && host.progress.back().percent == 100);
    CHECK((host.anchors == std::vector<EntityId>{2}));
}

static void actor_head_insertion_pause_and_immediate() {
    Fixture host;
    ActorJobQueue queue;
    queue.push(std::make_shared<TraceJob>("A"));
    queue.push(std::make_shared<TraceJob>("B"));
    queue.set_paused(true);
    queue.update(host);
    CHECK(queue.size() == 2 && host.events.empty());
    CHECK(queue.queue_and_run_immediately(std::make_shared<TraceJob>("immediate"), host));
    CHECK((host.events == std::vector<std::string>{"immediate"}));
    CHECK(queue.size() == 2 && !queue.queue_and_run_immediately(nullptr, host));
    queue.set_paused(false);
    queue.update(host);
    CHECK((host.events == std::vector<std::string>{"immediate", "B", "A"}));

    queue.push(std::make_shared<TraceJob>("blocked"));
    queue.push(nullptr);
    queue.update(host);
    CHECK(queue.size() == 2 && host.events.size() == 3);
}

static void use_plays_both_waits_then_advances() {
    Fixture host;
    ActorJobQueue queue;
    ResolvedAction first;
    first.object = 2;
    first.actor_begin = text(u"actor-start");
    first.object_begin = text(u"object-start");
    first.duration = 5;
    first.sorted_key = 12;
    ResolvedAction second;
    second.duration = 2;
    second.sorted_key = 5;
    int resolution_count = 0;
    auto job = std::make_shared<UseTimingJob>(
        1, 3, false, JobTraits{7, 9},
        [&](bool resuming) -> ResolvedUsePhase {
            ++resolution_count;
            if (!resuming) return {{first, second}, text(u"object")};
            // Resuming can resolve different names or fields than at start.
            ResolvedAction after;
            after.object = 2;
            after.actor_after = text(u"actor-next");
            after.object_after = text(u"object-next");
            after.behavior = text(u"finished");
            after.behavior_recipient = text(u"neighbor");
            return {{after}, std::nullopt};
        });
    queue.push(std::make_shared<TraceJob>("next"));
    queue.push(job);
    queue.update(host);
    CHECK(host.starts.size() == 2 && host.starts[0].frame == 0 && host.starts[1].frame == 3);
    CHECK((host.events == std::vector<std::string>{"set", "animate", "set", "animate", "insert", "insert", "begin"}));
    CHECK((host.inserted == std::vector<Name>{text(u"object"), text(u"actor")}));
    CHECK((host.sorted_keys == std::vector<std::int32_t>{12, 5}));
    CHECK(job->resuming() && resolution_count == 1 && queue.size() == 3);
    auto child = std::dynamic_pointer_cast<TimedWaitJob>(queue.head());
    CHECK(child && child->remaining() == 2 && child->traits().priority == 9);
    queue.update(host);
    queue.update(host);
    CHECK(queue.size() == 3 && resolution_count == 1 && host.starts.size() == 2);
    queue.update(host);
    CHECK(resolution_count == 2 && queue.size() == 0 && host.starts.size() == 4);
    CHECK(host.starts[2].animation == text(u"actor-next") && host.starts[2].frame == 0);
    CHECK(host.starts[3].animation == text(u"object-next") && host.starts[3].frame == 0);
    CHECK((host.removed == std::vector<Name>{text(u"object")}));
    CHECK((std::vector<std::string>(host.events.end() - 4, host.events.end()) ==
           std::vector<std::string>{"remove", "behavior", "end", "next"}));
}

static void use_child_progress_selection_and_missing_target() {
    Fixture host;
    ActorJobQueue queue;
    ResolvedAction entry;
    entry.duration = 2;
    const auto make = [&](Name target) {
        return std::make_shared<UseTimingJob>(
            1, 0, true, JobTraits{9, 7}, [=](bool) { return ResolvedUsePhase{{entry}, target}; });
    };
    queue.push(make(std::nullopt));
    queue.update(host);
    CHECK(std::dynamic_pointer_cast<TimedWaitJob>(queue.head()));
    queue.update(host);
    queue.update(host);
    queue.update(host);
    CHECK(queue.size() == 0 && host.progress.empty());

    queue.push(make(text(u"missing")));
    queue.update(host);
    CHECK(std::dynamic_pointer_cast<ProgressBarJob>(queue.head()));
    const auto old_events = host.events.size();
    queue.update(host);
    CHECK(host.progress.size() == 1 && host.progress.back().percent == 100);
    CHECK(!host.progress.back().anchor && queue.size() == 0);
    CHECK((std::vector<std::string>(host.events.begin() + old_events, host.events.end()) ==
           std::vector<std::string>{"progress", "remove", "end"}));
}

static void use_no_delay_still_needs_second_update() {
    Fixture host;
    ActorJobQueue queue;
    ResolvedAction entry;
    entry.duration = 2;
    entry.sorted_key = -1;
    auto job = std::make_shared<UseTimingJob>(
        1, 3, true, JobTraits{}, [&](bool) { return ResolvedUsePhase{{entry}, text(u"object")}; });
    queue.push(job);
    queue.update(host);
    CHECK(queue.size() == 1 && queue.head() == job);
    CHECK((host.events == std::vector<std::string>{"begin"}));
    queue.update(host);
    CHECK(queue.size() == 0 && host.progress.empty());
    CHECK((host.events == std::vector<std::string>{"begin", "remove", "end"}));
}

int main() {
    animation_is_by_name();
    timed_wait_is_pre_decrement_test();
    progress_in_progress_and_completion_packets();
    progress_resolves_each_tick_and_stop_posts_terminal();
    actor_head_insertion_pause_and_immediate();
    use_plays_both_waits_then_advances();
    use_child_progress_selection_and_missing_target();
    use_no_delay_still_needs_second_update();
    std::cout << "Build 84 animation timing: 8 deterministic cases passed\n";
}

#ifndef NFH_B84_WORLD_TICK_HPP
#define NFH_B84_WORLD_TICK_HPP

#include "../rebuild_jobs/script_queue.hpp"
#include "../rebuild_timing/animation_timing.hpp"

#include <algorithm>
#include <cstdint>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace nfh::b84::rebuild::tick {

namespace timed = nfh::b84::rebuild::timing;
using EntityId = timed::EntityId;

enum class InputSource { live, replay };
enum class TickResult { not_due, advanced, replay_exhausted };

// App's gameplay pacer (0x408210, 0x408e68), distinct from graphics/statistics FPS.
class LogicPacer {
public:
    explicit LogicPacer(std::uint32_t last_ms, std::int32_t rate = 12) noexcept
        : last_ms_(last_ms) { set_rate(rate); }

    void set_rate(std::int32_t rate) noexcept { rate_ = std::clamp(rate, 1, 96); }
    std::int32_t rate() const noexcept { return rate_; }
    std::uint32_t interval_ms() const noexcept { return 1000u / static_cast<std::uint32_t>(rate_); }
    std::uint32_t last_ms() const noexcept { return last_ms_; }
    // A wait hint only. The native strict unsigned comparison still lives
    // in advance_if_due(). A wrap or wall-clock anomaly cannot sleep forever.
    std::uint32_t pending_ms(std::uint32_t now_ms) const noexcept {
        const auto next=last_ms_+interval_ms();
        if(now_ms>next)return 0;
        return std::min(next-now_ms,interval_ms())+1u;
    }

    bool advance_if_due(std::uint32_t now_ms, bool app_gate_open) noexcept {
        if (!app_gate_open) return false;
        // Exact unsigned double deadline comparisons, including 32-bit modular addition.
        // Never run catch-up steps in this poll.
        const auto step = interval_ms();
        const auto next = last_ms_ + step;
        if (now_ms <= next) return false;
        last_ms_ = now_ms > next + step ? now_ms : next;
        return true;
    }

private:
    std::uint32_t last_ms_;
    std::int32_t rate_ = 12;
};

struct TimerState {
    std::uint32_t elapsed = 0;          // World +0x58, active timer only
    std::uint32_t limit = 0;            // World +0x5c, 0 disables count and reporting
    std::uint32_t effect_remaining = 0; // World +0x6c, expiration helper 0x437f70
    std::uint32_t combo_remaining = 0;  // World +0x70
    std::uint32_t combo_baseline = 0;   // World +0x74, copied to 0x4e0a04
    std::uint32_t combo_pause = 0;      // World +0x78, takes precedence over +0x70
    std::uint8_t combo_flag = 0;        // World +0x7c
};

struct TickActor {
    explicit TickActor(EntityId id) : id(id) {}
    EntityId id;
    timed::ActorJobQueue jobs;
};

class WorldTick;

class TickHost {
public:
    virtual ~TickHost() = default;

    // Live and replay engines resolve messages outside this adapter. Optional hooks
    // denote the specified native phase, not a reconstruction of its packet contents.
    virtual bool load_replay_frame(WorldTick&, std::uint32_t) { return false; }
    virtual void on_replay_exhausted(WorldTick&, std::uint32_t) {}
    virtual void on_before_input(WorldTick&, std::uint32_t, InputSource) {}
    virtual void on_level_ready(WorldTick&) {}
    virtual void on_first_frame(WorldTick&) {}
    virtual std::int32_t evaluate_terminal_mode(WorldTick&, std::int32_t previous) { return previous; }
    virtual void on_after_actor_update(WorldTick&, EntityId) {} // deterministic observer
    virtual void on_terminal_mode_changed(WorldTick&, std::int32_t) {}
    virtual void on_effect_expired(WorldTick&) {}
    virtual void on_combo_update(WorldTick&, const TimerState&) {}
    virtual void on_timer_report(WorldTick&, std::uint32_t elapsed, std::uint32_t limit) {
        (void)elapsed;
        (void)limit;
    }
    virtual void on_after_enabled_work(WorldTick&) {} // optional native +0x48 event boundary
    virtual void on_finalize(WorldTick&) {}
    virtual void on_use_begin_phase(EntityId) {}
    virtual void on_use_end_phase(EntityId) {}

    virtual Name name(EntityId object) const = 0;
    virtual Name animation(EntityId object) const = 0;
    virtual void set_animation(EntityId object, const Name& next) = 0;
    virtual void emit_animation(const timed::AnimationActivation&) = 0;
    virtual std::optional<GateObject> find_object(const Name&) const = 0;
    virtual std::optional<RoomId> find_room(const Name&) const = 0;
    virtual std::int32_t hotspot_x(const GateObject&, const Name& actor_name) const = 0;
    virtual timed::Point progress_anchor(EntityId object) const = 0;
    virtual void emit_progress(const timed::ProgressUpdate&) = 0;
    virtual bool route_behavior(WorldTick&, EntityId recipient, const Name& message,
                                const Name& target, std::uint32_t flags) = 0;
};

class WorldTick {
public:
    using ActorRef = std::shared_ptr<TickActor>;

    explicit WorldTick(std::uint32_t frame = 0) : frame_(frame) {}
    std::uint32_t frame() const noexcept { return frame_; }
    bool updates_enabled() const noexcept { return enabled_; }
    // 0x4417a0 checks the ready getter, sets +0x88 once, then posts its event.
    bool mark_level_ready(TickHost& host) {
        if (enabled_) return false;
        enabled_ = true;
        host.on_level_ready(*this);
        return true;
    }
    std::int32_t mode() const noexcept { return mode_; }
    void set_initial_mode(std::int32_t mode) noexcept { mode_ = mode; }
    TimerState& timers() noexcept { return timers_; }
    const TimerState& timers() const noexcept { return timers_; }
    ScriptQueue& scripts() noexcept { return scripts_; }
    const ScriptQueue& scripts() const noexcept { return scripts_; }

    void append_actor(ActorRef actor) {
        if (actor) actors_.push_back(std::move(actor));
    }
    bool remove_actor(const ActorRef& actor) {
        const auto it = std::find(actors_.begin(), actors_.end(), actor);
        if (it == actors_.end()) return false;
        actors_.erase(it);
        return true;
    }
    ActorRef find_actor(EntityId id) const {
        const auto it = std::find_if(actors_.begin(), actors_.end(),
                                    [&](const auto& actor) { return actor->id == id; });
        return it == actors_.end() ? ActorRef{} : *it;
    }

    TickResult poll(LogicPacer& pacer, std::uint32_t now_ms, bool app_gate_open, TickHost& host,
                    InputSource source = InputSource::live) {
        if (!pacer.advance_if_due(now_ms, app_gate_open)) return TickResult::not_due;
        return advance(host, source);
    }

    // One world update. Do not reenter it from callbacks. While ScriptQueue is
    // walking, callbacks may push actor jobs but must not mutate ScriptQueue itself.
    TickResult advance(TickHost& host, InputSource source = InputSource::live) {
        // 0x43af30: EOF returns without changing frame, updating actors or finalizing.
        if (source == InputSource::replay && !host.load_replay_frame(*this, frame_)) {
            host.on_replay_exhausted(*this, frame_);
            return TickResult::replay_exhausted;
        }
        host.on_before_input(*this, frame_, source);
        if (frame_ == 0) host.on_first_frame(*this);
        ++frame_;

        if (enabled_) {
            GateAdapter gate{host};
            scripts_.tick_world(gate, [&](const BehaviorRecord& behavior) {
                const auto recipient = host.find_object(behavior.route_actor);
                if (!recipient) return Delivery::no_actor;
                return host.route_behavior(*this, recipient->id, behavior.message,
                                           behavior.probe_target, behavior.flags)
                    ? Delivery::accepted : Delivery::deferred;
            });
            update_actors(host);
            update_timers(host);
            host.on_after_enabled_work(*this);
        }
        host.on_finalize(*this);
        return TickResult::advanced;
    }

private:
    struct GateAdapter {
        const TickHost& host;
        std::optional<GateObject> find_object(const Name& name) const { return host.find_object(name); }
        std::optional<RoomId> find_room(const Name& name) const { return host.find_room(name); }
        std::int32_t hotspot_x(const GateObject& object, const Name& actor) const {
            return host.hotspot_x(object, actor);
        }
    };

    class TimingAdapter final : public timed::TimingHost {
    public:
        TimingAdapter(TickHost& host, ScriptQueue& scripts) : host_(host), scripts_(scripts) {}
        Name name(EntityId object) const override { return host_.name(object); }
        Name animation(EntityId object) const override { return host_.animation(object); }
        void set_animation(EntityId object, const Name& next) override {
            host_.set_animation(object, next);
        }
        void emit_animation(const timed::AnimationActivation& activation) override {
            host_.emit_animation(activation);
        }
        std::optional<EntityId> find_object(const Name& name) const override {
            const auto object = host_.find_object(name);
            return object ? std::optional<EntityId>{object->id} : std::nullopt;
        }
        timed::Point progress_anchor(EntityId object) const override {
            return host_.progress_anchor(object);
        }
        void emit_progress(const timed::ProgressUpdate& value) override { host_.emit_progress(value); }
        void insert_sorted(const Name& object, std::int32_t key, std::uint32_t flags) override {
            scripts_.insert_sorted({object, key, flags});
        }
        void remove_first_by_name(const Name& object) override { scripts_.remove_first_by_name(object); }
        void send_behavior(const Name& message, const Name& recipient, const Name& target) override {
            scripts_.send_behavior(message, recipient, target);
        }
        void on_use_begin_phase(EntityId actor) override { host_.on_use_begin_phase(actor); }
        void on_use_end_phase(EntityId actor) override { host_.on_use_end_phase(actor); }

    private:
        TickHost& host_;
        ScriptQueue& scripts_;
    };

    void update_actors(TickHost& host) {
        // Native 0x439cd0 first copies retained actor refs in list order.
        auto proposed = mode_;
        const auto snapshot = actors_;
        TimingAdapter timing_host(host, scripts_);
        for (const auto& actor : snapshot) {
            if (proposed == 0 || proposed == 1) proposed = host.evaluate_terminal_mode(*this, proposed);
            actor->jobs.update(timing_host);
            host.on_after_actor_update(*this, actor->id);
        }
        if (proposed != 0 && proposed != 1 && proposed != mode_) {
            mode_ = proposed;
            host.on_terminal_mode_changed(*this, proposed);
        }
    }

    void update_timers(TickHost& host) {
        if (timers_.effect_remaining != 0 && --timers_.effect_remaining == 0) {
            host.on_effect_expired(*this);
        }
        if (timers_.combo_remaining != 0 || timers_.combo_pause != 0) {
            if (timers_.combo_pause != 0) {
                --timers_.combo_pause;
            } else if (--timers_.combo_remaining == 0) {
                timers_.combo_flag = 0;
            }
            host.on_combo_update(*this, timers_);
        }
        if (timers_.limit == 0) return;
        if (timers_.elapsed > timers_.limit) {
            // The clamping path emits no message, then still applies INC.
            timers_.elapsed = timers_.limit;
        } else if (timers_.elapsed % 12u == 0) {
            host.on_timer_report(*this, timers_.elapsed, timers_.limit);
        }
        ++timers_.elapsed;
    }

    ScriptQueue scripts_;
    std::vector<ActorRef> actors_;
    TimerState timers_;
    std::uint32_t frame_;
    bool enabled_ = false;  // 0x43bb4b: common World init clears +0x88
    std::int32_t mode_ = 0;
};

} // namespace nfh::b84::rebuild::tick

#endif

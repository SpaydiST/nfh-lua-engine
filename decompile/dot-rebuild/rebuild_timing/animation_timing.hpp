#ifndef NFH_B84_ANIMATION_TIMING_HPP
#define NFH_B84_ANIMATION_TIMING_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nfh::b84::rebuild::timing {

using Name = std::optional<std::u16string>;
using EntityId = std::uint32_t;
struct Point { std::int32_t x, y; };
enum class Step { running, complete };

struct AnimationActivation {
    Name object;
    Name animation;
    std::int32_t frame;
};

struct ProgressUpdate {
    Name object;
    std::optional<Point> anchor; // native position fields not written in terminal packet
    std::int32_t percent;
};

class TimingHost {
public:
    virtual ~TimingHost() = default;
    virtual Name name(EntityId object) const = 0;
    virtual Name animation(EntityId object) const = 0;
    virtual void set_animation(EntityId object, const Name& animation) = 0;
    virtual void emit_animation(const AnimationActivation& activation) = 0;
    virtual std::optional<EntityId> find_object(const Name& name) const = 0;
    virtual Point progress_anchor(EntityId object) const = 0; // object hotspot "progressbar"
    virtual void emit_progress(const ProgressUpdate& event) = 0;

    // ScriptQueue operations from the selected phase of UseJob and begin/end notifications.
    virtual void insert_sorted(const Name& object, std::int32_t key, std::uint32_t flags) = 0;
    virtual void remove_first_by_name(const Name& object) = 0;
    virtual void send_behavior(const Name& message, const Name& recipient, const Name& target) = 0;
    virtual void on_use_begin_phase(EntityId actor) = 0;
    virtual void on_use_end_phase(EntityId actor) = 0;
};

inline bool play_animation_if_changed(TimingHost& host, EntityId object, const Name& animation,
                                      std::int32_t start_frame) {
    // 0x4377f0 compares name only, not start frame; updates state before posting.
    if (host.animation(object) == animation) return false;
    host.set_animation(object, animation);
    host.emit_animation({host.name(object), animation, start_frame});
    return true;
}

constexpr std::int32_t signed_bits(std::uint32_t value) noexcept {
    return value <= 0x7fffffffu ? static_cast<std::int32_t>(value)
                               : -1 - static_cast<std::int32_t>(~value);
}

class ActorJobQueue;
struct JobTraits {
    std::uint8_t flags = 0;
    std::uint32_t priority = 0;
};
class ActorJob {
public:
    explicit ActorJob(JobTraits traits = {}) : traits_(traits) {}
    virtual ~ActorJob() = default;
    JobTraits traits() const noexcept { return traits_; }
    virtual Step run(ActorJobQueue& queue, TimingHost& host) = 0;

private:
    JobTraits traits_;
};

class ActorJobQueue {
public:
    using Job = std::shared_ptr<ActorJob>;
    void push(Job job) { jobs_.push_front(std::move(job)); } // 0x478f90 inserts before head
    std::size_t size() const noexcept { return jobs_.size(); }
    Job head() const noexcept { return jobs_.empty() ? Job{} : jobs_.front(); }
    void set_paused(bool paused) noexcept { paused_ = paused; }
    bool paused() const noexcept { return paused_; }
    bool contains(const Job& job) const noexcept {
        return job && std::find(jobs_.begin(),jobs_.end(),job)!=jobs_.end();
    }
    // Narrow host operation for a verified cancellation-safe prefix. Native
    // behavior dispatch also runs virtual interruption callbacks; a caller
    // may use this only for the specific ported leaf/continuations for which
    // dropping references performs their safe cleanup.
    bool has_interruptible_prefix(const Job& anchor,std::size_t length) const noexcept {
        if(paused_ || !anchor || length>=jobs_.size() || jobs_[length]!=anchor)return false;
        for(std::size_t i=0;i<length;++i)if(!jobs_[i] || !jobs_[i]->traits().flags)return false;
        return true;
    }
    bool discard_interruptible_prefix(const Job& anchor,std::size_t length) noexcept {
        if(!has_interruptible_prefix(anchor,length))return false;
        for(std::size_t i=0;i<length;++i)jobs_.pop_front();
        return true;
    }

    // 0x4454a0 / 0x447730 gate. Only for a known complete, cancel-safe
    // order, not a way to bypass interruption callbacks of arbitrary jobs.
    bool whole_interruptible(std::int32_t priority, std::size_t count) const noexcept {
        if(paused_ || count != jobs_.size() || count == 0)return false;
        for(const auto& job:jobs_)
            if(!job || !job->traits().flags || signed_bits(job->traits().priority)<priority)return false;
        return true;
    }
    void swap_orders(ActorJobQueue& other) noexcept { jobs_.swap(other.jobs_); }

    bool queue_and_run_immediately(Job job, TimingHost& host) {
        // 0x444d30 immediate branch; null immediate jobs are outside the model.
        if (!job) return false;
        push(job);
        if (job->run(*this, host) == Step::complete) jobs_.pop_front();
        return true;
    }

    void update(TimingHost& host) {
        if (paused_) return;
        // 0x444db0 tests the actual head again after each completed call. A running
        // parent that added a child means the new head runs on the next update.
        while (const auto current = head()) {
            if (current->run(*this, host) == Step::running) break;
            jobs_.pop_front();
        }
    }

private:
    std::deque<Job> jobs_;
    bool paused_ = false;
};

class TimedWaitJob final : public ActorJob {
public:
    TimedWaitJob(std::int32_t duration, JobTraits traits)
        : ActorJob(traits), remaining_(static_cast<std::uint32_t>(duration)) {}

    std::int32_t remaining() const noexcept { return signed_bits(remaining_); }
    Step run(ActorJobQueue&, TimingHost&) override {
        // 0x47e500: check OLD value, then store old value - 1 in every branch.
        return remaining_-- == 0 ? Step::complete : Step::running;
    }

private:
    std::uint32_t remaining_;
};

class ProgressBarJob final : public ActorJob {
public:
    ProgressBarJob(Name object, std::int32_t duration, std::uint8_t flags)
        : ActorJob({flags, 2}), object_(std::move(object)), duration_(duration) {}

    std::int32_t elapsed() const noexcept { return signed_bits(elapsed_); }
    Step run(ActorJobQueue&, TimingHost& host) override {
        const auto object = host.find_object(object_);
        if (!object || signed_bits(elapsed_++) >= duration_) {
            post_completion(host);
            return Step::complete;
        }
        // Earlier signed comparison implies duration > 0 on all reachable
        // non-overflowing calls from elapsed = 0. Keep native low-32-bit multiply.
        const auto anchor = host.progress_anchor(*object);
        const auto percent = duration_ == 0 ? 100 : signed_bits(elapsed_ * 100u) / duration_;
        host.emit_progress({object_, anchor, percent});
        return Step::running;
    }

    void post_completion(TimingHost& host) const {
        // 0x47f390 sends 100 without hotspot lookup and returns a null replacement.
        host.emit_progress({object_, std::nullopt, 100});
    }

private:
    Name object_;
    std::int32_t duration_;
    std::uint32_t elapsed_ = 0;
};

struct ResolvedAction {
    std::optional<EntityId> object;
    Name actor_begin;
    Name actor_after;
    Name object_begin;
    Name object_after;
    Name behavior;
    Name behavior_recipient;
    std::int32_t duration = 0;
    std::int32_t sorted_key = 0;
};

struct ResolvedUsePhase {
    // In the native job, missing/invalid action slots are skipped before these effects.
    std::vector<ResolvedAction> entries;
    Name progress_target;
};

class UseTimingJob final : public ActorJob {
public:
    using ResolvePhase = std::function<ResolvedUsePhase(bool resuming)>;
    UseTimingJob(EntityId actor, std::int32_t start_offset, bool show_progress,
                 JobTraits traits, ResolvePhase resolve)
        : ActorJob(traits), actor_(actor), start_offset_(start_offset),
          show_progress_(show_progress), resolve_(std::move(resolve)) {}

    bool resuming() const noexcept { return begun_; }

    Step run(ActorJobQueue& queue, TimingHost& host) override {
        // 0x4772f0 resolves action slots again on the second run.
        const auto phase = resolve_(begun_);
        if (begun_) {
            for (const auto& action : phase.entries) {
                if (action.actor_after) play_animation_if_changed(host, actor_, action.actor_after, 0);
                if (action.object && action.object_after) {
                    play_animation_if_changed(host, *action.object, action.object_after, 0);
                }
                host.remove_first_by_name(host.name(action.object.value_or(actor_)));
                if (action.behavior && action.behavior_recipient) {
                    host.send_behavior(action.behavior, action.behavior_recipient, host.name(actor_));
                }
            }
            host.on_use_end_phase(actor_);
            return Step::complete;
        }

        std::int32_t delay = 0;
        for (const auto& action : phase.entries) {
            if (action.actor_begin) play_animation_if_changed(host, actor_, action.actor_begin, 0);
            if (action.object && action.object_begin) {
                play_animation_if_changed(host, *action.object, action.object_begin, start_offset_);
            }
            if (action.sorted_key > 0) {
                host.insert_sorted(host.name(action.object.value_or(actor_)), action.sorted_key, 0);
            }
            const auto remaining = signed_bits(std::uint32_t(action.duration) -
                                               std::uint32_t(start_offset_));
            delay = std::max(delay, remaining);
        }
        host.on_use_begin_phase(actor_);
        begun_ = true;
        if (delay != 0) {
            if (show_progress_ && phase.progress_target) {
                queue.push(std::make_shared<ProgressBarJob>(phase.progress_target, delay, traits().flags));
            } else {
                queue.push(std::make_shared<TimedWaitJob>(delay, traits()));
            }
        }
        // Even a zero remainder leaves the resumed UseJob until another actor update.
        return Step::running;
    }

private:
    EntityId actor_;
    std::int32_t start_offset_;
    bool show_progress_;
    bool begun_ = false;
    ResolvePhase resolve_;
};

} // namespace nfh::b84::rebuild::timing

#endif

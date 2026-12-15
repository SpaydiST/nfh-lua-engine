#ifndef NFH_B84_SCRIPT_QUEUE_HPP
#define NFH_B84_SCRIPT_QUEUE_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <list>
#include <optional>
#include <string>
#include <utility>

namespace nfh::b84::rebuild {

using Name = std::optional<std::u16string>; // null handle is not an allocated empty string

// Opaque room identity from the caller: Build 84 compares room handles, not names.
using RoomId = std::uint32_t;

struct GateObject {
    std::uint32_t id = 0; // symbolic handle for querying its hotspot
    std::optional<RoomId> room;
    std::uint32_t flags = 0;
    std::int32_t x = 0;
};

constexpr bool within_gate_distance(std::int32_t actor_x, std::int32_t hotspot_x) noexcept {
    // 0x471e0c: SUB/CDQ/XOR/SUB followed by signed < 15.
    // Use unsigned arithmetic to keep native 32-bit wraparound without C++ UB.
    const std::uint32_t diff = std::uint32_t(hotspot_x) - std::uint32_t(actor_x);
    const std::uint32_t magnitude = (diff & 0x80000000u) != 0 ? 0u - diff : diff;
    // The native signed compare treats the remaining 0x80000000 value as negative.
    return (magnitude & 0x80000000u) != 0 || magnitude < 15u;
}

// 0x471bc0. The adapter exposes find_object(Name) -> optional<GateObject>,
// find_room(Name) -> optional<RoomId>, hotspot_x(GateObject, Name) -> int32_t.
// The last lookup takes the *actor's name*, and returns world-space X.
template <class World>
bool evaluate_behavior_gate(const World& world, const Name& actor_name, const Name& target_name,
                            std::uint32_t flags) {
    const auto actor = world.find_object(actor_name);
    std::optional<GateObject> target;
    std::optional<RoomId> target_room;
    if ((flags & 0x100u) != 0) {
        target_room = world.find_room(target_name);
    } else {
        target = world.find_object(target_name);
        if (target && (target->flags & 0x20u) != 0) target_room = target->room;
    }

    if (!actor || !target_room || (target && (target->flags & 0x04u) != 0)) return false;
    // Exact precedence: same room > unconditional after guards > same-room proximity.
    if ((flags & 0x01u) != 0) return actor->room == target_room;
    if ((flags & 0x04u) != 0) return true;
    if ((flags & 0x02u) == 0 || !target || actor->room != target_room) return false;
    return within_gate_distance(actor->x, world.hotspot_x(*target, actor_name));
}

struct SortedEntry {
    Name name;
    std::int32_t key = 0;
    std::uint32_t flags = 0;
};

struct BehaviorRecord {
    Name message;      // payload name forwarded to the actor
    Name route_actor;  // object looked up when draining pending delivery
    Name probe_actor;  // first object named in the scheduling predicate
    Name probe_target; // null means use the sorted list instead
    std::int32_t key = 0;
    std::uint32_t flags = 0;
};

// One tick checks each pending delivery once, then leaves deferred entries in place.
enum class Delivery { no_actor, deferred, accepted };

class ScriptQueue {
public:
    const std::list<SortedEntry>& sorted() const noexcept { return sorted_; }
    const std::list<BehaviorRecord>& watches() const noexcept { return watches_; }
    const std::list<BehaviorRecord>& pending() const noexcept { return pending_; }

    void insert_sorted(SortedEntry entry) {
        // 0x4729c0: insert before first >=; equal keys are newest first.
        const auto where = std::find_if(sorted_.begin(), sorted_.end(), [&](const auto& current) {
            return current.key >= entry.key;
        });
        sorted_.insert(where, std::move(entry));
    }

    bool remove_first_by_name(Name name) {
        // 0x472120 walks from head and unlinks only the first matching node.
        const auto where = std::find_if(sorted_.begin(), sorted_.end(), [&](const auto& current) {
            return current.name == name;
        });
        if (where == sorted_.end()) return false;
        sorted_.erase(where);
        return true;
    }

    static bool same_behavior(const BehaviorRecord& a, const BehaviorRecord& b) {
        // 0x471b10 compares four names, NOT key or flags.
        return a.message == b.message && a.route_actor == b.route_actor &&
               a.probe_actor == b.probe_actor && a.probe_target == b.probe_target;
    }

    bool contains_pending(const BehaviorRecord& entry) const {
        return std::any_of(pending_.begin(), pending_.end(), [&](const auto& current) {
            return same_behavior(current, entry);
        });
    }

    void enqueue_unique(BehaviorRecord entry) {
        // 0x4720b0/0x472350: erase every match, then append (replacement moves to tail).
        pending_.remove_if([&](const auto& current) { return same_behavior(current, entry); });
        pending_.push_back(std::move(entry));
    }

    void send_behavior(Name message, Name actor, Name target) {
        // 0x4728d0 copies actor into *two* fields and clears both numeric words.
        enqueue_unique({std::move(message), actor, std::move(actor), std::move(target), 0, 0});
    }

    void watch_target(Name message, Name route_actor, Name probe_actor, Name target,
                      std::uint32_t flags) {
        // 0x4726c0: append, deliberately no de-duplication.
        watches_.push_back({std::move(message), std::move(route_actor), std::move(probe_actor),
                            std::move(target), -1, flags});
    }

    void watch_sorted(Name message, Name route_actor, Name probe_actor,
                      std::int32_t key, std::uint32_t flags) {
        // 0x4727d0: append, null target, retain caller's signed key.
        watches_.push_back({std::move(message), std::move(route_actor), std::move(probe_actor),
                            std::nullopt, key, flags});
    }

    // Callbacks abstract the engine's object condition and actor delivery.
    // They must not mutate this queue or call tick() recursively.
    template <class Gate, class Route>
    void tick(Gate&& gate, Route&& route) {
        for (auto it = watches_.begin(); it != watches_.end();) {
            auto& watch = *it;
            auto candidate = watch; // the delivery retains flags from before watch state change
            bool matched = false;
            if (watch.probe_target) {
                matched = gate(watch.probe_actor, watch.probe_target, watch.flags);
            } else {
                for (const auto& entry : sorted_) {
                    // This is a loop guard in 0x472390, NOT a filter/skip.
                    // A first key below the threshold blocks inspection of later entries.
                    if (watch.key > entry.key) break;
                    candidate.probe_target = entry.name;
                    candidate.flags = watch.flags | entry.flags;
                    matched = gate(watch.probe_actor, candidate.probe_target, candidate.flags);
                    if (matched) break;
                }
            }

            const bool edge = (watch.flags & 0x002u) != 0;
            const bool latched = (watch.flags & 0x200u) != 0;
            if (!matched) {
                if (edge && !contains_pending(candidate)) watch.flags &= ~0x200u;
            } else if (!edge || !latched) {
                watch.flags |= 0x200u;
                enqueue_unique(std::move(candidate));
            }

            if (matched && (watch.flags & 0x1000u) != 0) {
                it = watches_.erase(it);
            } else {
                ++it;
            }
        }

        for (auto it = pending_.begin(); it != pending_.end();) {
            const auto outcome = route(std::as_const(*it));
            if (outcome == Delivery::deferred) {
                ++it;
            } else {
                it = pending_.erase(it);
            }
        }
    }

    // Bind the original scheduling predicate; routing remains an engine boundary.
    template <class World, class Route>
    void tick_world(const World& world, Route&& route) {
        tick([&](const Name& actor, const Name& target, std::uint32_t flags) {
            return evaluate_behavior_gate(world, actor, target, flags);
        }, std::forward<Route>(route));
    }

private:
    std::list<SortedEntry> sorted_;       // native head +0x14, count +0x18
    std::list<BehaviorRecord> watches_;   // native head +0x08, count +0x0c
    std::list<BehaviorRecord> pending_;   // native head +0x20, count +0x24
};

// Symbolic child IDs, never process pointers. A null reference is still a list entry.
using JobRef = std::optional<std::uint32_t>;
enum class SequenceStep { dispatched, already_empty };

class SequenceJob {
public:
    std::size_t pending_count() const noexcept { return children_.size(); }
    void append(JobRef job) { children_.push_back(job); } // 0x4766e0

    template <class Dispatch>
    SequenceStep run(Dispatch&& dispatch) {
        // 0x476530 completes only when invoked *with* an empty queue.
        if (children_.empty()) return SequenceStep::already_empty;
        const auto job = children_.front();
        children_.pop_front();
        dispatch(job);
        return SequenceStep::dispatched;
    }

private:
    std::deque<JobRef> children_;
};

} // namespace nfh::b84::rebuild

#endif

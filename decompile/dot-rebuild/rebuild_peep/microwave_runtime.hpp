#pragma once

#include "microwave_queue.hpp"
#include "../rebuild_result/reaction_scorer.hpp"

namespace nfh84::peep::microwave {
using nfh::b84::rebuild::ReactionAward;
using nfh::b84::rebuild::ReactionScorer;
inline constexpr std::int32_t restoredLayer = 1; // 0x47d957, AddObjectMsg+0x10

struct Identity {
    jobs::EntityId object{};
    std::uint64_t incarnation{};
    friend bool operator==(Identity a, Identity b) noexcept {
        return a.object == b.object && a.incarnation == b.incarnation;
    }
    friend bool operator!=(Identity a, Identity b) noexcept { return !(a == b); }
};
struct Combo {
    std::uint32_t remaining{}, defaultDuration{};
};
struct Move {
    jobs::EntityId actor{};
    Identity dirty;
    Kind kind{};
    Point destination; // room-local; full contact can be rebound at Approach run
};
struct Use {
    jobs::EntityId actor{}, target{};
    std::string_view objectName, actionName;
};
enum class NoticeKind {
    preludeVisitor68, actorMessageB0, unresolvedPreludeCondition, award,
    extendCombo, eventSfx, musicCue, shoutTopic, resultDirty, restored
};
struct Notice {
    NoticeKind kind{};
    jobs::EntityId actor{};
    Identity dirty;
    std::string_view name;
    std::optional<ReactionAward> award;
    std::uint32_t numeric{}; // Combo duration or SFX ID
    bool comboPreviouslyActive{};
};

class Runtime {
public:
    virtual ~Runtime() = default;
    virtual std::optional<Identity> activeDirty() const = 0;
    virtual std::optional<MotionFacts> motion(jobs::EntityId neighbor, Identity dirty) const = 0;
    virtual std::optional<Combo> combo() const = 0;
    virtual std::optional<bool> legacyPreludeFollowsActor(jobs::EntityId) const { return {}; }
    // Child completion must mean actual arrival. A failed route, reservation,
    // or lost actor must not retire as success and let the next child award.
    virtual jobs::ActorJobQueue::Job makeMovement(const Move&) = 0;
    virtual std::shared_ptr<jobs::UseTimingJob> makeUse(const Use&) = 0;
    // Must atomically deactivate exact dirty incarnation and reactivate the
    // ordinary registered object in dirty object's room: ordinary record's
    // retained point, restoredLayer, idle animation "ms".
    virtual bool restoreMicrowave(Identity dirty) = 0;
    virtual void emit(const Notice&) = 0;
};

// 0x47c7f0; stock mode 0 is normal when authoritatively known. With no mode,
// return a class only when all seven native modes produce the same result.
[[nodiscard]] std::optional<int> motionClass(std::u16string_view animation,
                                             std::optional<unsigned> moveMode) noexcept;
// Actor and scene callbacks must live through the job. Call from a trusted
// stock dispatch boundary with an observed trigger plan, not from click/UI.
[[nodiscard]] jobs::ActorJobQueue::Job buildLiveReaction(const Plan&, jobs::EntityId stockNeighbor,
                                                        Runtime&, ReactionScorer&);
} // namespace nfh84::peep::microwave

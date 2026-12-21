#pragma once

#include "../rebuild_episodes/episode_states.hpp"
#include "sofa_profile.hpp"

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace nfh::b84::rebuild::sofa {
namespace episodes=nfh84::episodes;

// Resolved from the live object registry using the applicable native helper's
// precedence; not an inference from the authored initial active flag.
enum class Selection { base, replacement };
struct NeighborFacts {
    std::optional<Selection> sofa{}, beer{}, tv{}, toilet{};
    std::optional<std::int32_t> paperBracketCount{};
    // Sampled while building the queue, not sampled later after its approach.
    std::optional<bool> atBaseToilet{}, atRepairContact{};
    std::optional<std::uint32_t> motionClass{};
};
enum class JobKind {
    sequence, approach, enterWithFallback, walkToRoom, use, leave,
    setMotion, goToObjectX, preReaction, reaction, dirty, replace
};
enum class ReactionFactory {
    none, common, explicitChild, laxativeChild,
};
struct Job {
    JobKind kind;
    std::string_view target{}, actionOrReplacement{};
    std::uint32_t number = 0; // motion mode, replacement layer, or raw Approach+4 byte
    std::uint32_t selector = 0, flags = 0; // raw native argument, not normalized
    ReactionFactory reactionFactory = ReactionFactory::none;
    std::vector<Job> children{};
};
struct NeighborPlan {
    episodes::Status status;
    episodes::Sofa next;
    std::string_view branch{}, topic{};
    std::optional<std::uint32_t> immediateMotion{};
    bool writesContext80ToOne = false;
    std::vector<Job> jobs{};
};

// The returned state and plan are inert. The owner applies the state only after
// successfully mapping jobs to the actual queue. Call the next step only when
// the native scheduling boundary permits another episode switch invocation.
NeighborPlan planNext(const Profile&, const episodes::Sofa&, const NeighborFacts&);

// For an already ACCEPTED level_sofa dirty_microwave nearobj trigger. Do not
// call this merely because a recipe was applied or the object became active.
NeighborPlan planAcceptedMicrowaveTrigger(const Profile&, const episodes::Sofa&, const NeighborFacts&);

} // namespace nfh::b84::rebuild::sofa

#pragma once

#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_bnd/bnd.hpp"

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace nfh::b84::rebuild::pie {

// Fields +0x0c, +0x10, +0x14, +0x15, initialized in 0x4617a0.
struct ScriptState {
    std::int32_t state = 0, resume = 0;
    bool glued = false, exchanged = false;
};

enum class Selection { base, replacement };
struct ScriptFacts {
    // At dispatch only: 0x47a0b0 prefers a present base, even when both
    // are present. Do not select the replacement if neither is placed.
    std::optional<Selection> microwave{}, cream{}, aftershave{}, grease{};
    // 0x47ae70 samples this before it adds the repair sequence.
    std::optional<bool> atRepairContact{};
};

enum class ScriptJobKind { approach, use, preReaction, reaction, replace, topic, remove, place };
struct ScriptJob {
    ScriptJobKind kind;
    // action = action name for use, incoming object for replace, room for place.
    // For a deferred topic, the icon key is in target.
    std::string_view target{}, action{};
    std::uint32_t selector = 0; // raw reaction selector, or layer for replace/place
    std::uint32_t flags = 0;    // raw approach byte or reaction flags
    std::optional<std::int32_t> logicDelay{}; // bound Use only, not wall-clock time
};
struct ScriptPlan {
    ScriptState next{};
    std::string_view topic{}; // immediate, distinct from a topic callback
    std::optional<unsigned> immediateMotion{};
    bool writesContext80ToOne = false;
    // One top-level approach or the ordered children of one SequenceJob.
    std::vector<ScriptJob> jobs{};
    bool sequence = false;
};

struct ScriptTimedAction {
    std::string_view target;
    nfh84::assets::ActionDef definition;
    std::int32_t logicDelay;
};
class ScriptTimings {
public:
    static std::optional<ScriptTimings> bind(const nfh::bnd::Archive& archive);
    const ScriptTimedAction* action(std::string_view target, std::string_view name) const noexcept;
private:
    ScriptTimings() = default;
    std::vector<ScriptTimedAction> actions_;
};

// Inert projection of ONE run dispatch. Never advance on an absent observation,
// invalid variant, unresolved action, or a queue the caller could not materialize.
// The two-argument overload exposes structure only, with unbound Use durations.
std::optional<ScriptPlan> planScript(const ScriptState&, const ScriptFacts&);
std::optional<ScriptPlan> planScript(const ScriptState&, const ScriptFacts&, const ScriptTimings&);

} // namespace nfh::b84::rebuild::pie

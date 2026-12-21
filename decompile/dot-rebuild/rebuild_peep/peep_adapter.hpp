#pragma once

#include "../rebuild_episodes/episode_states.hpp"

#include <array>
#include <cstddef>
#include <string_view>

namespace nfh84::peep {

struct InputEvent {
    std::string_view target, operation, value{};
};

enum class Status {
    stepped, observed, restored, waiting, unsupportedState, invalidInput,
    interaction, rejected
};
enum class CombinePhase { idle, approaching, usingItem };
// Selection is explicit: observations alone cannot authorize an unknown recipe.
// providedArchive describes the fingerprinted local gamedata.bnd, not any Build 84 install.
enum class RecipeSet { none, providedArchive, guideProjection };
enum class Kind {
    branch, opaque, use, reaction, reactionBegin, reactionLeave, reactionUse, reactionEnd,
    deferredReplace, deferredRemove, write, needObservation, approach, removeObject,
    inventoryDelta, placeObject, animation, soundRequest
};

struct OutputEvent {
    Kind kind{};
    std::string_view target{}, action{}, value{};
};

struct Result {
    Status status;
    episodes::Peep state;
    std::array<OutputEvent, 8> events{};
    std::size_t count{};
    const OutputEvent* begin() const noexcept { return events.data(); }
    const OutputEvent* end() const noexcept { return events.data() + count; }
};

class Adapter {
public:
    // The optional model snapshot is for restoring a host checkpoint/test.
    // Observations are intentionally invalidated on construction.
    explicit Adapter(episodes::Peep checkpoint = {}, RecipeSet recipes = RecipeSet::none) noexcept
        : state_(checkpoint), recipes_(recipes) {}

    // Canonical inputs are documented in README.md. Strings are used only during the call.
    Result handle(InputEvent input) noexcept;
    const episodes::Peep& state() const noexcept { return state_; }
    CombinePhase combinePhase() const noexcept { return phase_; }
    RecipeSet recipeSet() const noexcept { return recipes_; }

private:
    enum class Pending { none, binoculars, sofa, microwave };
    Result step() noexcept;
    Result combine(InputEvent e, Pending target) noexcept;
    episodes::Peep state_;
    episodes::PeepFacts facts_{};
    RecipeSet recipes_;
    std::optional<bool> binInventory_{}, superglueInventory_{}, fartbagInventory_{}, eggInventory_{};
    std::optional<bool> normalMicrowave_{}, dirtyMicrowave_{};
    CombinePhase phase_ = CombinePhase::idle;
    Pending pending_ = Pending::none;
};

std::string_view name(Status status) noexcept;
std::string_view name(Kind kind) noexcept;

} // namespace nfh84::peep

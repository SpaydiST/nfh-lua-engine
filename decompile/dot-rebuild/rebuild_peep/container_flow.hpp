#pragma once

#include "peep_adapter.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace nfh84::peep::ark {

// Access gates are resolved by the host just as the actor/message/route
// owner resolves them in the original dispatcher. No guessing from X alone.
struct Access {
    std::optional<bool> targetResolved, hasContainerFlag, canInterrupt, transitionRouteCompatible;
};
struct Contents {
    // Snapshot of the three named raw archive items, in UTF-16 lexical order:
    // egg, fartbag, superglue. Don't omit other positive keys silently.
    std::array<std::int32_t, 3> amounts{};
    bool hasOtherPositiveKeys = false;
};
enum class Phase { idle, approaching, opening, taking, surprised, finalizing };
enum class Signal { approachFinished, openFinished, takeFinished, surpriseFinished, parentFinishes, cancel };
enum class Status { emitted, advanced, completed, waiting, deferred, rejected, unsupported };
enum class Kind { approach, use, inventoryDelta, animation };

struct Event {
    Kind kind{};
    std::string_view target{}, actionOrItem{}, actor{};
    std::int32_t amount{};
};
struct Result {
    Status status;
    Phase phase;
    std::array<Event, 6> events{};
    std::size_t count{};
    const Event* begin() const noexcept { return events.data(); }
    const Event* end() const noexcept { return events.data() + count; }
};

class Flow {
public:
    // Pass the profile returned by recognizeProvidedRecipeSet for Ark use.
    // The Guide's container location and contents are not inferred.
    explicit Flow(RecipeSet recipes = RecipeSet::none) noexcept : enabled_(recipes == RecipeSet::providedArchive) {}
    Phase phase() const noexcept { return phase_; }
    Result requestUse(const Access& access) noexcept;
    // Read a live complete contents snapshot at the open/take/finalize stages.
    // Only application of emitted deltas grants inventory; this adapter stores no counts.
    Result advance(Signal signal, const std::optional<Contents>& contents = std::nullopt) noexcept;
private:
    bool enabled_;
    Phase phase_ = Phase::idle;
};

} // namespace nfh84::peep::ark

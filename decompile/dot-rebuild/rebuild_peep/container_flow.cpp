#include "container_flow.hpp"

namespace nfh84::peep::ark {
namespace {
constexpr std::string_view container = "anc/ark", woody = "woody";
constexpr std::array<std::string_view, 3> items{"egg", "fartbag", "superglue"};
using K = Kind;
using S = Status;
using P = Phase;

Result one(S status, P phase, Event event) noexcept { return {status, phase, {event}, 1}; }

bool empty(const Contents& c) noexcept {
    for (const auto n : c.amounts) if (n > 0) return false;
    return true;
}
bool covered(const Contents& c) noexcept {
    if (c.hasOtherPositiveKeys) return false;
    for (const auto n : c.amounts) if (n < 0) return false;
    return true;
}
} // namespace

Result Flow::requestUse(const Access& access) noexcept {
    if (!enabled_) return {S::unsupported, phase_};
    if (phase_ != P::idle) return {S::rejected, phase_};
    if (!access.targetResolved || !access.hasContainerFlag) return {S::waiting, phase_};
    if (!*access.targetResolved || !*access.hasContainerFlag) return {S::rejected, phase_};
    // Original code keeps/defer-retries the message rather than opening when
    // either actor guard fails. This host projection asks the caller to retry.
    if (!access.canInterrupt) return {S::waiting, phase_};
    if (!*access.canInterrupt) return {S::deferred, phase_};
    if (!access.transitionRouteCompatible) return {S::waiting, phase_};
    if (!*access.transitionRouteCompatible) return {S::deferred, phase_};
    phase_ = P::approaching;
    return one(S::emitted, phase_, {K::approach, container, {}, woody, 0});
}

Result Flow::advance(Signal signal, const std::optional<Contents>& contents) noexcept {
    if (!enabled_) return {S::unsupported, phase_};
    if (signal == Signal::cancel) {
        if (phase_ == P::idle) return {S::rejected, phase_};
        // Explicit host cancellation only stops this projection. The original
        // scheduler controls interruption callbacks for already-running jobs.
        phase_ = P::idle;
        return {S::advanced, phase_};
    }
    if (phase_ == P::approaching && signal == Signal::approachFinished) {
        phase_ = P::opening;
        return one(S::emitted, phase_, {K::use, container, "open", woody, 0});
    }
    if (phase_ == P::surprised && signal == Signal::surpriseFinished) {
        phase_ = P::finalizing;
        return {S::advanced, phase_};
    }
    if ((phase_ != P::opening || signal != Signal::openFinished) &&
        (phase_ != P::taking || signal != Signal::takeFinished) &&
        (phase_ != P::finalizing || signal != Signal::parentFinishes))
        return {S::rejected, phase_};
    if (!contents) return {S::waiting, phase_};
    if (!covered(*contents)) return {S::unsupported, phase_};

    if (phase_ == P::opening) {
        if (empty(*contents)) {
            phase_ = P::surprised;
            return one(S::emitted, phase_, {K::use, woody, "surprise", woody, 0});
        }
        phase_ = P::taking;
        return one(S::emitted, phase_, {K::use, container, "take", woody, 0});
    }
    if (phase_ == P::taking) {
        phase_ = P::finalizing;
        Result result{S::advanced, phase_};
        // Re-enumerate current contents, not the snapshot at open completion.
        // 0x47ec60 grants one unit per positive key, not the entire stack.
        for (std::size_t i = 0; i < items.size(); ++i) if (contents->amounts[i] > 0) {
            result.events[result.count++] = {K::inventoryDelta, woody, items[i], {}, +1};
            result.events[result.count++] = {K::inventoryDelta, container, items[i], {}, -1};
        }
        if (result.count) result.status = S::emitted;
        return result;
    }

    // OpenObjectJob's completion callback (0x475050), after transfer returned.
    // This non-closing transfer didn't queue the separate "close" use action.
    phase_ = P::idle;
    return one(S::completed, phase_, {K::animation, container, empty(*contents) ? "empty" : "ms", {}, 0});
}

} // namespace nfh84::peep::ark

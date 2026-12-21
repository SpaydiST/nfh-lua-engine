#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace nfh84::episodes {

// Logical state only. These are not the original memory layouts or x86 ABIs.
struct Peep {
    std::uint32_t state = 0, resume = 0, sitIndex = 0; // +0x0c, +0x10, +0x14
};
struct Mail {
    std::uint32_t state = 0, resume = 0; // +0x10, +0x14
    bool takesBoomCandle = false, didBoomCelebration = false; // bytes +0x18, +0x19
};
struct Sofa {
    std::uint32_t state = 0, resume = 0, sitIndex = 0, intactVisits = 0;
    bool tookLaxativeBeer = false; // +0x0c, +0x10, +0x14, +0x18, byte +0x1c
};

struct PeepFacts {
    std::optional<bool> fartbagSofa, normalBinoculars, gluedBinoculars, twistedAntenna;
};
struct MailFacts {
    std::optional<bool> boomCandlebox, trappedMailbox;
};
struct SofaFacts {
    std::optional<bool> brokenSofa, laxativeBeer, twistedAntenna, hasToiletPaper, stuffedToilet;
};

enum class Status { modeled, missingObservation, outsideModel };
struct UseAction {
    std::string_view target, action;
};
struct NestedReaction {
    std::string_view trick, leaveTarget;
    std::optional<UseAction> followupUse{};
};
struct Tick {
    Status status;
    // A branch label for modeled cases, or the missing observation's name.
    std::string_view branch;
    // Selected named actions from the branch. Not the complete job queue.
    std::array<std::string_view, 4> selectedActions{};
    // Only the explicit numeric writes made directly in the switch body.
    std::optional<std::uint32_t> actorField38{};
    bool writesContext80ToOne = false;
    // Confirmed child jobs carried by the reaction descriptor, not immediate
    // actions. Runtime timing and other jobs added by the reaction are not modeled.
    std::optional<NestedReaction> nestedReaction{};
};

// One invocation of the selected switch (not one frame or game tick).
// Missing/unsupported cases leave the episode state unchanged.
Tick runOnce(Peep& state, const PeepFacts& facts = {}) noexcept;
Tick runOnce(Mail& state, const MailFacts& facts = {}) noexcept;
Tick runOnce(Sofa& state, const SofaFacts& facts = {}) noexcept;

// The state write before the shared dispatcher in each wrapper, not
// a simulation of trigger acceptance, search, or shared dispatch (0x47e120).
inline void restoreForSharedBehavior(Peep& state) noexcept { state.state = state.resume; }
inline void restoreForSharedBehavior(Mail& state) noexcept { state.state = state.resume; }
inline void restoreForSharedBehavior(Sofa& state) noexcept { state.state = state.resume; }

} // namespace nfh84::episodes

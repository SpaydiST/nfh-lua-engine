#pragma once

#include "stage_terminal.hpp"

#include <utility>

namespace nfh::b84::rebuild {
namespace peep_tick = stage_tick;
using PeepTerminalActor = StageTerminalActor;
using PeepTerminalPresence = StageTerminalPresence;
using PeepSaveStatus = StageSaveStatus;
using PeepGameOverNotice = StageGameOverNotice;
using PeepTerminalReport = StageTerminalReport;

// Compatibility facade for the already validated Peep-only run session.
class PeepTerminal final : public StageTerminal {
public:
    [[nodiscard]] static std::optional<PeepTerminal> begin(peep_tick::WorldTick& world,
                                                           const Level& stage,
                                                           bool timeLimitEnabled = true) {
        if (stage.name != "level_peep") return {};
        auto terminal=StageTerminal::begin(world,stage,timeLimitEnabled);
        if (!terminal) return {};
        return PeepTerminal(std::move(*terminal));
    }

private:
    explicit PeepTerminal(StageTerminal base) : StageTerminal(std::move(base)) {}
};
} // namespace nfh::b84::rebuild

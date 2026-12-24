#pragma once

#include "stage_terminal.hpp"

#include <map>
#include <memory>

namespace nfh::bnd { class Archive; }

namespace nfh::b84::rebuild {

// The houses this engine runs under the referee: episodes and lessons.
inline bool playableStage(std::string_view id) noexcept {
    return id.rfind("level_",0)==0 || id.rfind("tutorial_",0)==0;
}

enum class ShowcaseStageAccess { available, unknown_catalog_key, unsupported_stage, locked_set, locked_stage };

// Archive-backed application owner. It owns the effective rebuilt profile and
// one live result bridge; the host still owns actors, movement, GUI, and child
// cancellation. Merely returning available does not certify gameplay support.
class ShowcaseCampaign final {
public:
    // The optional path must be an existing app-owned directory. Only the
    // rebuilt profile name may be loaded/updated; no original save is opened.
    [[nodiscard]] static ShowcaseCampaign fromArchive(const nfh::bnd::Archive& archive,
        std::optional<std::filesystem::path> rebuiltProfileDirectory = {});

    ShowcaseCampaign(const ShowcaseCampaign&) = delete;
    ShowcaseCampaign& operator=(const ShowcaseCampaign&) = delete;
    ShowcaseCampaign(ShowcaseCampaign&&) noexcept = default;
    ShowcaseCampaign& operator=(ShowcaseCampaign&&) = delete;

    const Catalog& catalog() const noexcept { return profile_.catalog(); }
    [[nodiscard]] ShowcaseStageAccess availability(std::string_view stage) const noexcept;
    // Null when stage is not supported. Metadata is available even if locked.
    const nfh84::config::Layout* layout(std::string_view stage) const noexcept;

    // Use once before ready/frame 1. End the previous run and retire its
    // callbacks before starting a new one. Rejection changes no world/profile.
    [[nodiscard]] bool begin(stage_tick::WorldTick& world,std::string_view stage,
                             bool timeLimitEnabled = true);
    [[nodiscard]] bool end(const stage_tick::WorldTick& world) noexcept;
    std::string_view activeStage() const noexcept;
    // Only the typed runtime reaction job may mutate this, never install/menu/UI.
    ReactionScorer* scorer(const stage_tick::WorldTick& world) noexcept;
    const StageTerminalReport* report() const noexcept;
    bool missingPresence() const noexcept;

    std::int32_t evaluate(stage_tick::WorldTick& world,std::int32_t previous,
                          const std::optional<StageTerminalPresence>& pair);
    bool onModeChanged(const stage_tick::WorldTick& world,std::int32_t mode,
                       const StageTerminal::PostGameOver& post = {});

private:
    struct Authored {
        nfh84::config::Layout layout;
        std::vector<nfh84::config::Trick> tricks;
    };
    struct Active {
        const stage_tick::WorldTick* world;
        ReactionScorer scorer;
        std::optional<StageTerminal> terminal;
    };
    using AuthoredMap = std::map<std::string,Authored,std::less<>>;
    ShowcaseCampaign(UserData profile,AuthoredMap authored,std::optional<std::filesystem::path> directory);
    UserData profile_;
    AuthoredMap authored_;
    std::optional<std::filesystem::path> rebuiltProfileDirectory_;
    std::unique_ptr<Active> active_;
};
} // namespace nfh::b84::rebuild

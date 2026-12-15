#pragma once
#include "../rebuild_integration/campaign_catalog.hpp"
#include "../rebuild_integration/level_resources.hpp"
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace nfh::rebuild {
enum class OpenStage { opened, not_in_catalog, locked, invalid_resources };
class HostSession {
public:
    explicit HostSession(const std::filesystem::path& dataDirectory);
    const b84::rebuild::Catalog& catalog() const noexcept { return catalog_; }
    const LevelResources* active() const noexcept;
    const bnd::Archive& levelData() const noexcept { return gamedata_; }
    const nfh84::config::Room* observedRoom() const noexcept;
    const std::string& activeId() const noexcept { return active_id_; }
    const std::string& lastError() const noexcept { return last_error_; }
    OpenStage openStage(const std::string& id);
    // Inspect a real room from the loaded data. No movement, timing, or unlock
    // side effects until a separately verified game actor drives this host.
    bool inspectRoom(const std::string& roomName);
private:
    friend class RunSession;
    OpenStage openResources(const std::string& id);
    bnd::Archive gamedata_;
    b84::rebuild::Catalog catalog_;
    std::optional<LevelResources> stage_;
    std::optional<std::size_t> room_;
    std::string active_id_,last_error_;
};
}

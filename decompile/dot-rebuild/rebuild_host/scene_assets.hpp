#pragma once
#include "../rebuild_bnd/media_archives.hpp"
#include "../rebuild_tga/tga.hpp"
#include <filesystem>
#include <string>
namespace nfh::rebuild {
class SceneAssets {
public:
    explicit SceneAssets(const std::filesystem::path& dataDirectory,
                         const std::filesystem::path& graphicsOverride={});
    // Exact logical path, with unique full-path ASCII case equivalence for
    // Windows physical names. No basename search, traversal or external fetch.
    b84::tga::Result sprite(const std::string& archiveEntry) const;
private:
    bnd::MediaSource graphics_;
};
}

#pragma once
#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include <optional>
#include <string>
#include <vector>

namespace nfh::rebuild {
class SceneBindings {
public:
    // Only the scopes actually found in this BND. No generic/level precedence
    // is inferred: conflicting explicit definitions are left unresolved.
    SceneBindings(const bnd::Archive& gameData,const std::string& stageId);
    std::optional<std::string> frame(std::string_view object,std::string_view animation,
                                     std::size_t index) const;
    // Honor the actual <inventar>/<image> rows, not a filename inferred from a key.
    std::optional<std::string> inventoryImage(std::string_view item,nfh84::assets::State state) const;
private:
    std::vector<nfh84::assets::ObjectIndex> definitions_;
    std::vector<nfh84::assets::AnimationIndex> animations_;
};
}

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
    // Action resolution requires a single full definition, not merely
    // equivalent object kinds and cursor flags.
    const nfh84::assets::Object* exactObject(std::string_view name) const noexcept {
        const nfh84::assets::Object* out=nullptr;
        for(const auto& index:definitions_)if(const auto* def=index.object(name)){
            if(out)return nullptr;
            out=def;
        }
        return out;
    }
    // Scoped to the live scene; never infer flags from a graphics key.
    const nfh84::assets::Object* cursorObject(std::string_view name) const noexcept {
        const nfh84::assets::Object* out=nullptr;
        for(const auto& index:definitions_)if(const auto* def=index.object(name)){
            if(out && (out->kind!=def->kind || out->flags!=def->flags ||
                        out->defaultActions!=def->defaultActions))return nullptr;
            out=def;
        }
        return out;
    }
private:
    std::vector<nfh84::assets::ObjectIndex> definitions_;
    std::vector<nfh84::assets::AnimationIndex> animations_;
};
}

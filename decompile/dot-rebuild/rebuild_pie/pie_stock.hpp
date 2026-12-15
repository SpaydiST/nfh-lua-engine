#pragma once

#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_loader/classic_container.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace nfh84::pie {

// Metadata only. A matching row is not a request to consume inventory,
// spawn a product, run the neighbor or award points.
struct PieRecipe {
    std::string_view source, ingredient, product, room;
    classic_container::Source container;
    bool removeSource, removeIngredient;
    std::int32_t quota; // tricks.xml quota1, not a catalog threshold.
    std::optional<std::int32_t> logicDelay; // no object action for room soap
};

class PieStock {
public:
    // Narrow, isolated projection. Does not require or inject a leveldata row.
    static std::optional<PieStock> bind(const nfh::bnd::Archive& archive);
    // Per-target evidence only. A malformed unrelated row must not hide a
    // valid install. The host checks real inventory, time, poses, and the
    // receiver separately. Returned descriptors borrow static rule literals.
    static const PieRecipe* verifiedInstaller(std::string_view combinationsXml,
                                              std::string_view product);
    const std::vector<classic_container::Binding>& containers() const noexcept { return sources_; }
    const std::array<PieRecipe, 8>& recipes() const noexcept;
    const PieRecipe* recipe(std::string_view source, std::string_view ingredient) const noexcept;
    // Explicit non-consuming wrong_soap rows are not successful recipes.
    bool wrongSoap(std::string_view room) const noexcept;
private:
    PieStock() = default;
    std::vector<classic_container::Binding> sources_;
};

} // namespace nfh84::pie

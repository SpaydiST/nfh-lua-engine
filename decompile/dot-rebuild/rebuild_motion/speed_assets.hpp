#ifndef NFH_B84_MOTION_SPEED_ASSETS_HPP
#define NFH_B84_MOTION_SPEED_ASSETS_HPP

#include "actor_motion.hpp"
#include "../rebuild_assetmap/asset_map.hpp"

namespace nfh::b84::motion {

struct BoundActorSpeeds {
    SpeedTable table;
    std::vector<std::string> incomplete; // IDs missing any explicit numeric field.
};

// A level.xml actor placement selects by exact name, never its graphics key.
// The caller chooses a single source index. Build 84's precedence across
// generic and episode objects.xml has not been reconstructed.
[[nodiscard]] inline std::optional<BoundActorSpeeds> bindActorSpeeds(
    const nfh84::assets::ObjectIndex& objects, std::string_view placed_actor_name) {
    const auto* definition = objects.object(placed_actor_name);
    if (!definition || definition->kind != nfh84::assets::DefKind::actor) return std::nullopt;
    BoundActorSpeeds result;
    for (const auto& entry : definition->speeds) {
        if (entry.speed && entry.start && entry.noise)
            result.table.set(entry.animation, {*entry.speed, *entry.start, *entry.noise});
        else
            result.incomplete.push_back(entry.animation);
    }
    return result;
}

} // namespace nfh::b84::motion

#endif

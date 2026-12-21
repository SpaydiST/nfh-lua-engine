#pragma once
#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_core/room_routing.hpp"
#include "../rebuild_loader/level_config.hpp"

namespace nfh::rebuild {
struct LevelResources {
    nfh84::config::Layout layout;
    std::vector<nfh84::config::Trick> tricks;
};
LevelResources readLevel(const bnd::Archive& archive, const std::string& archive_prefix);
// Door positions, hotspot offsets and flags must come from the runtime resolver.
// Deliberately rejects unresolved dynamic doors instead of silently fabricating them.
b84::routing::RoomGraph buildRoutingGraph(const nfh84::config::Layout& layout,
                                        const std::vector<b84::routing::Door>& resolved_doors);
}

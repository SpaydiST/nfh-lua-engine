#ifndef NFH_B84_AUTHORED_INTERACTION_REACH_HPP
#define NFH_B84_AUTHORED_INTERACTION_REACH_HPP

#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_core/room_routing.hpp"
#include "../rebuild_loader/level_config.hpp"

#include <optional>
#include <string>
#include <string_view>

namespace nfh::b84::motion {

enum class ReachStatus {
    resolved,
    missing_placement,
    ambiguous_placement,
    missing_position,
    missing_definition,
    kind_mismatch,
    ambiguous_hotspot,
    missing_hotspot_value,
};

struct AuthoredApproach {
    std::string object;
    std::string room; // The actual placement's room, not a prefix of object.
    routing::Point anchor;
    std::optional<routing::Point> named_offset; // Absent: original uses anchor alone.
    routing::Point contact;
};

struct StaticReach {
    ReachStatus status;
    std::optional<AuthoredApproach> approach;
};

// Bind one already selected object definition index; no implicit generic/level
// merge. This derives the initial authored position, not live World state.
[[nodiscard]] StaticReach resolveAuthoredApproach(
    const nfh84::config::Layout& layout, const nfh84::assets::ObjectIndex& objects,
    std::string_view target_object, std::string_view actor_name);

enum class DoorGeometryStatus {
    resolved,
    no_link,
    unresolved_placement_or_hotspot,
    endpoint_has_wrong_room_or_kind,
    missing_explicit_hotspots,
};

struct AuthoredDoorEndpoint {
    std::string name, room;
    routing::Point anchor, approach, exit; // actor key versus actor + "_out".
    std::optional<std::uint32_t> live_flags; // Always unset by authored resolver.
};

struct AuthoredDoorLeg {
    AuthoredDoorEndpoint departure, arrival;
    std::uint32_t link_cost;
};

struct StaticDoorGeometry {
    DoorGeometryStatus status;
    std::optional<AuthoredDoorLeg> leg;
};

// 0x44bc30 selects the first matching outgoing link. Require explicit actor
// and actor_out offsets on both correctly placed doors; no gate or queue state.
[[nodiscard]] StaticDoorGeometry resolveAuthoredDoorGeometry(
    const nfh84::config::Layout& layout, const nfh84::assets::ObjectIndex& objects,
    std::string_view from_room, std::string_view to_room, std::string_view actor_name,
    std::string_view through = {}); // which door, when several lead there

} // namespace nfh::b84::motion
#endif

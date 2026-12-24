#include "interaction_reach.hpp"

#include <algorithm>
#include <cstdint>
#include <utility>

namespace nfh::b84::motion {
namespace {

using nfh84::config::Placement;
using nfh84::assets::DefKind;
using routing::Point;

// 0x445aa0 does each add in a 32-bit register.
constexpr std::int32_t addWord(std::int32_t a, std::int32_t b) noexcept {
    const auto u = static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b);
    const auto i = static_cast<std::int64_t>(u);
    return static_cast<std::int32_t>(i < (std::int64_t{1} << 31)
                                      ? i : i - (std::int64_t{1} << 32));
}

bool matchingKind(Placement::Kind placed, DefKind defined) noexcept {
    switch (placed) {
        case Placement::Kind::object: return defined == DefKind::object;
        case Placement::Kind::door: return defined == DefKind::door;
        case Placement::Kind::actor: return defined == DefKind::actor;
    }
    return false;
}

struct EndpointResult {
    DoorGeometryStatus status;
    std::optional<AuthoredDoorEndpoint> endpoint;
};

EndpointResult endpoint(const nfh84::config::Layout& layout,
                        const nfh84::assets::ObjectIndex& objects, std::string_view name,
                        std::string_view expected_room, std::string_view actor,
                        std::string_view actor_out) {
    const auto* def = objects.object(name);
    if (def && def->kind != DefKind::door)
        return {DoorGeometryStatus::endpoint_has_wrong_room_or_kind, std::nullopt};
    auto enter = resolveAuthoredApproach(layout, objects, name, actor);
    if (enter.status == ReachStatus::kind_mismatch ||
        (enter.approach && enter.approach->room != expected_room))
        return {DoorGeometryStatus::endpoint_has_wrong_room_or_kind, std::nullopt};
    auto exit = resolveAuthoredApproach(layout, objects, name, actor_out);
    if (!enter.approach || !exit.approach)
        return {DoorGeometryStatus::unresolved_placement_or_hotspot, std::nullopt};
    if (!enter.approach->named_offset || !exit.approach->named_offset)
        return {DoorGeometryStatus::missing_explicit_hotspots, std::nullopt};
    return {DoorGeometryStatus::resolved,
            AuthoredDoorEndpoint{std::move(enter.approach->object), std::move(enter.approach->room),
                                 enter.approach->anchor, enter.approach->contact,
                                 exit.approach->contact, std::nullopt}};
}

} // namespace

StaticReach resolveAuthoredApproach(const nfh84::config::Layout& layout,
                                    const nfh84::assets::ObjectIndex& objects,
                                    std::string_view target_object, std::string_view actor_name) {
    const Placement* placed = nullptr;
    const nfh84::config::Room* room = nullptr;
    for (const auto& candidate : layout.rooms)
        for (const auto& item : candidate.placements)
            if (item.name == target_object) {
                if (placed) return {ReachStatus::ambiguous_placement, std::nullopt};
                placed = &item;
                room = &candidate;
            }
    if (!placed) return {ReachStatus::missing_placement, std::nullopt};
    if (!placed->position) return {ReachStatus::missing_position, std::nullopt};
    const auto* def = objects.object(target_object);
    if (!def) return {ReachStatus::missing_definition, std::nullopt};
    if (!matchingKind(placed->kind, def->kind)) return {ReachStatus::kind_mismatch, std::nullopt};

    const nfh84::assets::HotspotDef* slot = nullptr;
    for (const auto& hotspot : def->hotspots)
        if (hotspot.name == actor_name) {
            if (slot) return {ReachStatus::ambiguous_hotspot, std::nullopt};
            slot = &hotspot;
        }
    const Point anchor{placed->position->x, placed->position->y};
    if (!slot)
        return {ReachStatus::resolved, AuthoredApproach{placed->name, room->name, anchor,
                                                        std::nullopt, anchor}};
    if (!slot->offset) return {ReachStatus::missing_hotspot_value, std::nullopt};
    const Point delta{slot->offset->x, slot->offset->y};
    return {ReachStatus::resolved,
            AuthoredApproach{placed->name, room->name, anchor, delta,
                             {addWord(anchor.x, delta.x), addWord(anchor.y, delta.y)}}};
}

StaticDoorGeometry resolveAuthoredDoorGeometry(const nfh84::config::Layout& layout,
                                              const nfh84::assets::ObjectIndex& objects,
                                              std::string_view from_room, std::string_view to_room,
                                              std::string_view actor_name, std::string_view through) {
    const auto room = std::find_if(layout.rooms.begin(), layout.rooms.end(),
                                   [=](const auto& r) { return r.name == from_room; });
    if (room == layout.rooms.end() || from_room == to_room)
        return {DoorGeometryStatus::no_link, std::nullopt};
    const auto link = std::find_if(room->edges.begin(), room->edges.end(),
                                   [=](const auto& e) { return e.target == to_room && (through.empty() || e.doorIn == through); });
    if (link == room->edges.end()) return {DoorGeometryStatus::no_link, std::nullopt};
    std::string actor_out(actor_name);
    actor_out += "_out";
    auto in = endpoint(layout, objects, link->doorIn, from_room, actor_name, actor_out);
    if (!in.endpoint) return {in.status, std::nullopt};
    auto out = endpoint(layout, objects, link->doorOut, to_room, actor_name, actor_out);
    if (!out.endpoint) return {out.status, std::nullopt};
    return {DoorGeometryStatus::resolved,
            AuthoredDoorLeg{std::move(*in.endpoint), std::move(*out.endpoint), link->cost}};
}

} // namespace nfh::b84::motion

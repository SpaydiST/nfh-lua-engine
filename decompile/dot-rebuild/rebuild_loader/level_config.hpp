#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace nfh84::config {

struct Error : std::runtime_error { using std::runtime_error::runtime_error; };
struct Point { std::int32_t x, y; };
struct Stage {
    std::string id, state;
    std::uint32_t reachable, minQuota, time;
};
struct StageGroup {
    std::string id, state;
    std::optional<std::string> next;
    std::vector<Stage> stages;
};
struct Edge {
    std::string target, doorIn, doorOut;
    std::uint32_t cost;
};
struct Placement {
    enum class Kind { door, actor, object } kind;
    std::string name;
    // Effective AddObjectMsg layer; missing level.xml layer is zero.
    std::int32_t layer;
    std::optional<Point> position;
    std::optional<std::string> animation;
    // Authored level.xml only; absence is not a resolved AddObjectMsg value.
    std::optional<bool> visible = std::nullopt;
    // Preserve the difference between omission and an explicit layer="0".
    // An aggregate constructed with a layer by hand is explicit by default.
    bool layerAuthored = true;
};
struct InitialRoomPlacement {
    Point position;
    std::int32_t layer;
    std::string animation;
    bool visible;
};
// Scalar values of the initial AddObject and animation messages emitted by
// Loader.dll for the typed XML subset. Keeps authored fields distinct.
InitialRoomPlacement initializeRoomPlacement(const Placement& placement);
// Only the native flag/list effects after AddObject successfully resolves
// its object and room. This does not resolve authored XML defaults or move
// the object: the native consumer updates position and room separately.
struct AddObjectFlagEffect {
    std::uint32_t flags;
    bool appendActor;
};
AddObjectFlagEffect addObjectFlagEffect(std::uint32_t existingFlags, bool messageVisible) noexcept;
struct Floor {
    Point offset, size;
    std::optional<Point> hotspot;
    std::optional<bool> wall;
};
struct Room {
    std::string name;
    Point offset, path1, path2;
    std::vector<Edge> edges;
    std::vector<Placement> placements;
    std::vector<Floor> floors;
};
struct Layout {
    std::string alias;
    Point size;
    std::uint32_t angryTime;
    std::vector<Room> rooms;
    // Unique direct house object before the first room. Other root
    // placements (including special graphics layers) remain unprojected.
    std::optional<Placement> globalHouse = std::nullopt;
};
struct Trick {
    std::string name;
    std::array<std::optional<std::int32_t>, 4> quota;
    std::optional<std::int32_t> angryTime;
};
struct TrickValues {
    std::array<std::int32_t, 4> quota{};
    std::uint32_t rewardIndex = 0;
    std::int32_t angryTime = -1;
};

// Projects XML presence + values onto the verified Build 84 runtime defaults.
// This is a value object, not the native record ABI.
TrickValues initializeTrickValues(const Trick& trick) noexcept;
std::vector<Stage> parseLevelData(std::string_view xml);
// Native grouped catalog. Preserves source ordering and named empty sets.
std::vector<StageGroup> parseGroupedLevelData(std::string_view xml);
Layout parseLayout(std::string_view xml);
// Piano's level.xml places lir/score twice, identically. The world has one
// object per name, so only the first row may stay.
inline void dropRepeatedPlacements(Layout& layout) {
    std::set<std::string> seen;
    for (auto& room : layout.rooms)
        for (auto p = room.placements.begin(); p != room.placements.end();)
            p = seen.insert(p->name).second ? p + 1 : room.placements.erase(p);
}
std::vector<Trick> parseTricks(std::string_view xml);
struct NearObjectOnce {
    std::string actor, behavior, object;
};
// Typed subset used by Mail: preserve the authored order, including repeats.
std::vector<NearObjectOnce> parseNearObjectOnceTriggers(std::string_view xml);

} // namespace nfh84::config

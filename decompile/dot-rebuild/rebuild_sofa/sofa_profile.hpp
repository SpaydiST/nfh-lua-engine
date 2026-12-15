#ifndef NFH_B84_SOFA_PROFILE_HPP
#define NFH_B84_SOFA_PROFILE_HPP

#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_core/room_routing.hpp"
#include "../rebuild_loader/level_config.hpp"
#include "../rebuild_motion/interaction_reach.hpp"

#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace nfh::b84::rebuild::sofa {
namespace cfg=nfh84::config;
namespace asset=nfh84::assets;

struct RawXml {
    std::string_view catalog, genericObjects, genericAnims;
    std::string_view layout, objects, anims, combine, tricks, trigger;
};
struct Placement {
    std::string room;
    routing::Point anchor;
    std::int32_t layer;
};
struct BoundAction { asset::ActionDef definition; std::int32_t duration; };
using UseKey=std::tuple<std::string,std::string,std::string>; // target, actor, action
struct DoorLeg {
    motion::AuthoredDoorLeg geometry;
    std::int32_t enterTicks, leaveTicks;
    std::string arrivalPose;
};
struct Startup {
    Placement woody;
    Placement neighbor;
    DoorLeg scriptedEntry;
    std::int32_t startDuration;
    // Derived from "fro/anc" and "anc/fro" stdaction="end". The script
    // uses WalkToRoom anyway; do not dispatch the developer manual door UI.
    bool endsThroughExteriorDoor;
};
enum class CollectionMode { openContainer, examineContainer };
struct ItemSource {
    std::string item, object, room;
    routing::Point woodyContact;
    CollectionMode authoredCommand;
};
struct Recipe {
    std::string base, ingredient, result, action; // empty ingredient = single-use unary
    std::string room;
    routing::Point woodyContact;
    std::int32_t duration;
    std::int32_t awardFirstUse;
};
struct Profile {
    Startup startup;
    std::array<ItemSource,4> items;
    std::array<Recipe,5> recipes;
    cfg::Layout layout;
    cfg::Stage stage;
    std::vector<cfg::Trick> tricks;
    std::map<UseKey,BoundAction,std::less<>> actions;
    std::map<std::string,motion::AuthoredApproach,std::less<>> neighborContacts;
    // Verified ten Woody-directed edges, eight Neighbor-directed edges
    // (Neighbor has no authored exterior doorway action).
    std::vector<DoorLeg> woodyDoors, neighborDoors;
    std::array<asset::AnimationSpeedDef,4> toiletRun; // mrwc0..3, native Actor+0x38 mode3.

    const motion::AuthoredApproach* neighborContact(std::string_view target) const;
    const BoundAction* use(std::string_view object,std::string_view actor,std::string_view action) const;
};
// Exact supplied archive only, not stock retail or Guide text. Omitted
// room positions are normalized for binding only, via recovered Loader rule.
std::optional<Profile> bindProvidedProfile(const RawXml&);
} // namespace nfh::b84::rebuild::sofa
#endif

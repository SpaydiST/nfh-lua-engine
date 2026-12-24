#ifndef NFH_B84_LIVE_ACTION_DURATION_HPP
#define NFH_B84_LIVE_ACTION_DURATION_HPP

#include "peep_startup.hpp"
#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_peep/recipe_fingerprint.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <string_view>

namespace nfh::b84::rebuild::startup {
namespace asset = nfh84::assets;

// Loader.dll's 0x1000a84a..0x1000aa28, for an action with independently
// established actor and object graphics keys. The live animation map merges
// generic and episode catalogs. The level's clip replaces the generic one of the
// same key. This bounded binder rejects missing clips. Known loops contribute native -1; a valid other operand may
// still supply duration. We do not emulate the error path when max stays -1.
// A zero-frame oneshot is present (e.g. Peep's Ark 'open').
inline std::optional<std::int32_t> resolve_live_action_duration(
    const asset::ActionDef& action,
    std::optional<std::string_view> actor_gfx,
    std::optional<std::string_view> object_gfx,
    const asset::AnimationIndex& generic,
    const asset::AnimationIndex& episode) {
    if (action.explicitTicks) {
        return *action.explicitTicks >= 0 ? action.explicitTicks : std::nullopt;
    }
    const auto count = [&](const std::optional<std::string>& name,
                           const std::optional<std::string_view>& key) -> std::optional<std::int32_t> {
        if (!name || *name == "inv") return 0; // 0x1002757c: operand skipped, not looked up
        if (!key || key->empty()) return std::nullopt;
        const auto* base = generic.find(*key, *name);
        const auto* extra = episode.find(*key, *name);
        if (!base && !extra) return std::nullopt;
        const auto& exact = *(extra ? extra : base);
        if (exact.playback == asset::Playback::loop) return -1; // 0x10005482..8e
        if (exact.frames.size() > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max())) {
            return std::nullopt;
        }
        // Every XML frame is counted, including one with no gfx attribute.
        return static_cast<std::int32_t>(exact.frames.size());
    };
    const auto actor_count = count(action.actorBegin, actor_gfx);
    const auto object_count = count(action.objectBegin, object_gfx);
    if (!actor_count || !object_count) return std::nullopt;
    // Loader initializes actor length to zero, but a known actor loop
    // replaces that zero with -1. It only compares object length when the
    // object operand exists and is not inv; a missing object does not add 0.
    const bool compare_object = action.objectBegin && *action.objectBegin != "inv";
    const auto longest = compare_object ? std::max(*actor_count, *object_count) : *actor_count;
    if (longest < 0) return std::nullopt;
    return longest > 0 ? longest - 1 : 0;
}

// Art's doors are the only ones timed "auto". Fill in what the Loader would,
// so every door consumer keeps reading one explicit number.
// anims() -> {generic, level} is only called when a door needs it.
template<class Anims> void resolve_door_ticks(asset::ObjectIndex& objects, Anims&& anims) {
    std::optional<std::pair<asset::AnimationIndex, asset::AnimationIndex>> loaded;
    for (auto& [name, door] : objects.objects) {
        if (door.kind != asset::DefKind::door || !door.gfxKey) continue;
        for (auto& action : door.actions) if (!action.explicitTicks) {
            if (!loaded) loaded.emplace(anims());
            action.explicitTicks = resolve_live_action_duration(action, std::nullopt, *door.gfxKey,
                                                                loaded->first, loaded->second);
        }
    }
}

struct PeepLiveActionTimings {
    WoodyDurations woody;
    std::int32_t ark_open = 0, ark_close = 0, ark_take = 0, woody_surprise = 0;
    // Stock generic keys (with identically timed Peep definitions) and
    // Peep's separate 'dirty_react' are identified by their actual action names.
    std::map<std::string, std::int32_t, std::less<>> neighbor;
    std::int32_t sofa_enter=0, sofa_leave=0, sofa_sit=0, sofa_sit_remo=0, sofa_surprise=0;
    std::int32_t binoculars_peep=0, binoculars_peep_glue=0;
};

// Resolve only actions and clips the Peep host actually calls.
inline std::optional<PeepLiveActionTimings> bind_peep_runtime_action_timings(
    std::string_view genericObjects, std::string_view genericAnims,
    std::string_view episodeObjects, std::string_view episodeAnims) {
    try {
        const auto definitions = asset::parseObjectsXml(genericObjects);
        const auto levelDefinitions = asset::parseObjectsXml(episodeObjects);
        const auto animations = asset::parseAnimsXml(genericAnims);
        const auto levelAnimations = asset::parseAnimsXml(episodeAnims);
        const auto* woody = definitions.object("woody");
        const auto* ark = levelDefinitions.object("anc/ark");
        const auto* sofa = levelDefinitions.object("lir/sofa");
        const auto* binoculars = levelDefinitions.object("kit/binoculars");
        const auto* binocularsGlue = levelDefinitions.object("kit/binoculars_glue");
        const auto* stockNeighbor = definitions.object("neighbor");
        const auto* peepNeighbor = levelDefinitions.object("neighbor");
        const auto object_is = [](const asset::Object* object, std::string_view gfx) {
            return object && object->kind == asset::DefKind::object && object->gfxKey == gfx;
        };
        if (!woody || woody->kind != asset::DefKind::actor || woody->gfxKey != "woody" ||
            levelDefinitions.object("woody") || !object_is(ark, "anc/ark") ||
            !object_is(sofa, "lir/sofa") || !object_is(binoculars, "kit/binoculars") ||
            !object_is(binocularsGlue, "kit/binoculars_glue") ||
            !stockNeighbor || stockNeighbor->kind != asset::DefKind::actor ||
            stockNeighbor->gfxKey != "neighbor" || !peepNeighbor ||
            peepNeighbor->kind != asset::DefKind::actor || peepNeighbor->gfxKey != "neighbor") {
            return std::nullopt;
        }
        const auto checked = [&](const asset::Object& object, std::string_view name,
                                 std::string_view actor, std::string_view expectedActorAnim,
                                 std::optional<std::string_view> expectedObjectAnim)
                -> std::optional<std::int32_t> {
            const auto* action = object.uniqueAction(name, actor);
            if (!action || action->explicitTicks || action->actorBegin != expectedActorAnim ||
                action->objectBegin != expectedObjectAnim) return std::nullopt;
            return resolve_live_action_duration(*action, actor, *object.gfxKey, animations, levelAnimations);
        };
        const auto decline = checked(*woody, "decline", "woody", "decline", std::nullopt);
        const auto start = checked(*woody, "start", "woody", "start", std::nullopt);
        const auto idle1 = checked(*woody, "idle1", "woody", "idle1", std::nullopt);
        const auto idle2 = checked(*woody, "idle2", "woody", "idle2", std::nullopt);
        const auto open = checked(*ark, "open", "woody", "open", "open");
        const auto close = checked(*ark, "close", "woody", "close", "ms");
        const auto take = checked(*ark, "take", "woody", "take0", std::nullopt);
        const auto surprise = checked(*woody, "surprise", "woody", "lose", std::nullopt);
        if (!decline || !start || !idle1 || !idle2 || !open || !close || !take || !surprise) {
            return std::nullopt;
        }
        const auto sofa_enter = checked(*sofa, "enter", "neighbor", "sit_down", "ms");
        const auto sofa_leave = checked(*sofa, "leave", "neighbor", "get_up", "ms");
        const auto sofa_sit = checked(*sofa, "sit", "neighbor", "inv", "neighbor_sit");
        const auto sofa_sit_remo = checked(*sofa, "sit_remo", "neighbor", "inv", "neighbor_sit_remo");
        const auto sofa_surprise = checked(*sofa, "surprise", "neighbor", "sit_scream", "ms");
        const auto peep = checked(*binoculars, "peep", "neighbor", "phone", "ms");
        const auto peep_glue = checked(*binocularsGlue, "peep_glue", "neighbor", "burn", "inv");
        if (!sofa_enter || !sofa_leave || !sofa_sit || !sofa_sit_remo || !sofa_surprise || !peep || !peep_glue) {
            return std::nullopt;
        }
        PeepLiveActionTimings out{{*decline, *start, *idle1, *idle2},*open,*close,*take,*surprise,{},
            *sofa_enter,*sofa_leave,*sofa_sit,*sofa_sit_remo,*sofa_surprise,*peep,*peep_glue};
        for (const auto& action : stockNeighbor->actions) {
            const auto a = checked(*stockNeighbor, action.name, "neighbor", action.name, std::nullopt);
            const auto b = checked(*peepNeighbor, action.name, "neighbor", action.name, std::nullopt);
            if (!a || a != b || !out.neighbor.emplace(action.name, *a).second) return std::nullopt;
        }
        const auto dirty = checked(*peepNeighbor, "dirty_react", "neighbor", "eshock", std::nullopt);
        if (!dirty || out.neighbor.size() != 15 || !out.neighbor.emplace("dirty_react", *dirty).second) {
            return std::nullopt;
        }
        return out;
    } catch (const asset::Error&) {
        return std::nullopt;
    }
}

// Archive provenance API retained for callers that require exact evidence.
inline std::optional<PeepLiveActionTimings> bind_peep_live_action_timings(
    std::string_view genericObjects, std::string_view genericAnims,
    std::string_view episodeObjects, std::string_view episodeAnims) {
    using Digest = std::array<std::uint32_t, 8>;
    using nfh84::peep::fingerprint_detail::sha256;
    if (genericObjects.size() != 5808 || genericAnims.size() != 92450 ||
        episodeObjects.size() != 29075 || episodeAnims.size() != 25313 ||
        sha256(genericObjects) != Digest{{0x0633da6d,0x81dcebd7,0xe9327a1d,0xc9c33f66,
            0x583f8102,0x51101f12,0xd9767899,0xde298b23}} ||
        // The reused SHA helper caps each input at 32768 bytes. Pin all
        // 92450 bytes as three adjacent exact chunks (no normalization).
        sha256(genericAnims.substr(0,32000)) != Digest{{0xe8618f31,0xcfb5c871,0x86bb580e,0x1f8176bd,
            0x8998843b,0x735b30eb,0x93f1cb84,0x2050be02}} ||
        sha256(genericAnims.substr(32000,32000)) != Digest{{0x4b216c12,0xff08f75c,0x0bf8f824,0x04403755,
            0x6762f655,0xeed1a45e,0x4ba69fd2,0xf6b04551}} ||
        sha256(genericAnims.substr(64000,28450)) != Digest{{0x7918be6f,0x065ed345,0xc25b35ad,0x103220d1,
            0xabf4ac2c,0xe547e05e,0x79e68f96,0x37685e65}} ||
        sha256(episodeObjects) != Digest{{0xd3d1decf,0x2e43a454,0xa4743696,0x9b101686,
            0xd48dbaf8,0x248ae1d4,0x0378c5ce,0x0d553352}} ||
        sha256(episodeAnims) != Digest{{0x039f20e7,0x657e1276,0x345987e5,0x13410475,
            0x4ba90f3d,0x3e4fbcbb,0x929f209b,0x6252e61a}}) return std::nullopt;

    return bind_peep_runtime_action_timings(genericObjects,genericAnims,episodeObjects,episodeAnims);
}

} // namespace nfh::b84::rebuild::startup

#endif

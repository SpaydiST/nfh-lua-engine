#pragma once

#include "recipe_fingerprint.hpp"
#include "../rebuild_assetmap/asset_map.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace nfh84::peep::microwave {
inline constexpr std::string_view actor = "neighbor", cleanObject = "kit/microwave",
    dirtyObject = "kit/microwavedirty", behavior = "dirty_microwave";
inline constexpr std::int32_t cleanDuration = 23; // explicit Loader action time, not visual frame count

// Exact raw trigger member in addition to the four-member recipe provenance.
// The local stage ID alone cannot enable this native trigger projection.
[[nodiscard]] inline bool matchesTriggerSource(RecipeSet recipes, std::string_view xml) noexcept {
    using Sha = std::array<std::uint32_t, 8>;
    return recipes == RecipeSet::providedArchive && xml.size() == 711 &&
        fingerprint_detail::sha256(xml) ==
        Sha{{0xef6143fe,0x5cf70d2e,0xe61be736,0x4266b898,0x2c644245,0x1e4e8fcc,0xcb4754bd,0x4ccab77d}};
}

[[nodiscard]] inline bool hasAuthoredTrigger(std::string_view xml) {
    using Node=assets::AttributeNode;
    const auto get=[](const Node& n,std::string_view k)->std::string_view {
        const auto it=n.attrs.find(k);return it==n.attrs.end()?std::string_view{}:it->second;
    };
    unsigned matches=0;
    try {
        const auto roots=assets::parseAttributeXml(xml);
        if(roots.size()!=1 || roots.front().tag!="triggers")return false;
        for(const auto& a:roots.front().children)if(a.tag=="actor" && get(a,"name")==actor)
            for(const auto& b:a.children)if(b.tag=="behavior" && get(b,"name")==behavior && get(b,"trick")=="true")
                for(const auto& t:b.children)if(t.tag=="trigger" && t.attrs.size()==4 && t.children.empty() &&
                    get(t,"object")==dirtyObject && get(t,"position")=="nearobj" && get(t,"type")=="once" &&
                    get(t,"reaction")=="dirty_react")++matches;
    } catch (const assets::Error&) {return false;}
    return matches==1;
}

enum class Kind { prelude, moveToObjectX, use, trickReaction, approach, restoreObject };
struct Child {
    Kind kind{};
    std::string_view target{}, action{};
    std::optional<std::int32_t> delay{}; // unset requires a resolved live action
};
struct Plan {
    // Arguments passed by 0x47d928 into 0x47c290. No nested authored action.
    static constexpr int shoutSelector = 0, reactionMode = 0;
    std::array<Child, 7> children{};
    std::size_t count{};
    const Child* begin() const noexcept { return children.data(); }
    const Child* end() const noexcept { return children.data() + count; }
};

struct Near {
    // Call only with resolved current records, not an inventory observation.
    bool actorRegistered{}, productRegistered{}, productActive{}, productFlag4{};
    std::string_view actorRoom, productRoom; // empty is unresolved/no room
    std::int32_t actorX{}, contactX{}; // computed world X via 0x445aa0, not raw offset
};
enum class Gate { retry, consume, dispatch };
// retry: first accepting job found behind a noninterruptible blocker.
// consume: actor paused or no job accepts; native queue drops this message.
// dispatch: first accepting job reachable and receives the trigger.
struct Dispatch {
    Gate gate{};
    std::optional<int> motionClass;
    std::optional<bool> exactlyAtDirtyAtConstruction; // room and both coordinates
};

class OnceNear {
public:
    explicit OnceNear(bool enabled) noexcept : state_(enabled?State::registered:State::disabled) {}
    explicit OnceNear(RecipeSet recipes, std::string_view rawTrigger) noexcept
        : state_(matchesTriggerSource(recipes, rawTrigger) ? State::registered : State::disabled) {}
    // Latches once on a spatial match, before actor dispatch succeeds.
    // The host owns the actual loaded object/actor identity and resolves their facts.
    [[nodiscard]] bool poll(const Near& live) noexcept;
    [[nodiscard]] bool pending() const noexcept { return state_ == State::pending; }
    // Prepare/validate children first, then resolve the exact same observation
    // at dispatch. Pending remains pending on a failed prototype binding.
    [[nodiscard]] std::optional<Plan> preview(const Dispatch& live) const noexcept;
    [[nodiscard]] std::optional<Plan> resolve(const Dispatch& live) noexcept;
private:
    enum class State { disabled, registered, pending, spent };
    State state_;
};
} // namespace nfh84::peep::microwave

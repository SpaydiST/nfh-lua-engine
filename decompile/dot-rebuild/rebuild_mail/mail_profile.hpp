#pragma once

#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_episodes/episode_states.hpp"
#include "../rebuild_loader/level_config.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace nfh84::mail {

struct Spawn {
    std::string room;
    config::InitialRoomPlacement placement;
};
struct Container {
    std::string_view target;
    std::string_view room;
    std::vector<std::pair<std::string,std::int32_t>> contents;
};
enum class Evaluation { stockCandle, stockMailbox, sharedOnceNear, producerOnly };
struct Recipe {
    std::string_view source, ingredient, product, room, container;
    // Absent means omitted by the archive, not verified equivalent to layer 0.
    std::optional<std::int32_t> authoredProductLayer;
    std::int32_t quota;
    Evaluation evaluation;
};
struct FloorSoap {
    std::string_view room, product;
    config::Point hotspot;
    std::int32_t layer;
};
struct TimedAction {
    std::string_view target;
    assets::ActionDef definition;
    std::int32_t logicDelay;
};

class Profile {
public:
    // Recognizes only supplied Build 84 episode and timing assets. No staged
    // Guide substitutes and no opt-in by episode name or layout alias alone.
    static std::optional<Profile> bind(const nfh::bnd::Archive& archive);
    const config::Stage& stage() const noexcept { return stage_; }
    const config::Layout& layout() const noexcept { return layout_; }
    const Spawn& woody() const noexcept { return woody_; }
    const Spawn& neighbor() const noexcept { return neighbor_; }
    const std::vector<config::Trick>& allAuthoredTricks() const noexcept { return tricks_; }
    const std::array<Container,4>& containers() const noexcept { return containers_; }
    const std::array<Recipe,5>& supportedRecipes() const noexcept;
    const Recipe* recipe(std::string_view source, std::string_view item) const noexcept;
    const FloorSoap* floorSoap(std::string_view room) const noexcept;
    std::string_view wrongFloorKey(std::string_view room,std::string_view item) const noexcept;
    const TimedAction* action(std::string_view target, std::string_view action,
                              std::string_view actor) const noexcept;

private:
    Profile() = default;
    config::Stage stage_;
    config::Layout layout_;
    Spawn woody_, neighbor_;
    std::vector<config::Trick> tricks_;
    std::array<Container,4> containers_;
    std::vector<TimedAction> actions_;
};

enum class StepKind { approach, use, enter, prelude, reaction, restore };
struct StockStep {
    StepKind kind;
    std::string_view target;
    // For Reaction, this is its nested Use name, not a sibling queued Use.
    // For Restore, target is the outgoing variant and action is the incoming.
    std::string_view action{};
    std::optional<std::int32_t> logicDelay{};
    std::optional<int> selectorOrLayer{};
    // Approach interruptibility byte per 0x479da0; reactions use mode 0.
    std::uint8_t flags = 0;
};
enum class Variant { normal, replacement };
struct Observations {
    // Null means the host cannot establish which unique live incarnation owns
    // the object. It must not be interpreted as inactive replacement.
    std::optional<Variant> candlebox, mailbox;
};
struct StockPlan {
    episodes::Mail next;
    std::string_view topic;
    std::optional<std::uint32_t> motionModeBeforeQueue;
    bool writesContext80ToOne = false;
    std::vector<StockStep> children;
};
// Plan a single native stock-script invocation. No movement, score, action,
// or state mutation occurs in this function. The owner must wait for active
// children, validate real host bindings and enqueue them non-immediately.
std::optional<StockPlan> plan(const Profile&, episodes::Mail, const Observations& = {});

} // namespace nfh84::mail

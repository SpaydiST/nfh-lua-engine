#pragma once
#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_timing/animation_timing.hpp"

namespace nfh::rebuild {
namespace door_timing=b84::rebuild::timing;

// 474e99..474ec3, a signed clamp after low-32-bit arithmetic.
// Zero is the original unset effective-start sentinel.
constexpr std::int32_t reversedDoorOffset(std::uint32_t effectiveStart,
        std::uint32_t atFrame,std::int32_t reversedDuration) noexcept {
    if(effectiveStart==0)return 0;
    const auto signedOffset=door_timing::signed_bits(
        effectiveStart-atFrame+static_cast<std::uint32_t>(reversedDuration)-1u);
    return signedOffset<0?0:signedOffset;
}

inline std::optional<door_timing::ResolvedAction> bindQuietAction(const nfh84::assets::ActionDef& record,
        door_timing::EntityId id, std::optional<std::int32_t> verifiedAuto=std::nullopt,
        bool loud=false) {
    const auto ticks=record.explicitTicks?record.explicitTicks:verifiedAuto;
    if(!ticks || *ticks<0 || (!loud && record.noise!=0) || record.behavior || record.behaviorActor ||
       record.hasAlwaysAttribute || !record.actorBegin)return std::nullopt;
    door_timing::ResolvedAction out{};
    out.object=id;
    out.duration=*ticks;
    out.sorted_key=record.noise.value_or(0);
    const auto copyName=[](const auto& str,door_timing::Name& dest){
        if(!str)return true;
        std::u16string result;
        for(unsigned char c:*str) {
            if(c>=128)return false;
            result+=static_cast<char16_t>(c);
        }
        dest=std::move(result);
        return true;
    };
    if(!copyName(record.actorBegin,out.actor_begin) || !copyName(record.actorAfter,out.actor_after) ||
       !copyName(record.objectBegin,out.object_begin) || !copyName(record.objectAfter,out.object_after))
        return std::nullopt;
    return out;
}

// Binding only. Room membership, door reservations, first-frame input and the
// launch offset come from the transition owner, not from an XML <action>.
struct DoorPair {
    door_timing::ResolvedUsePhase actions;

    std::shared_ptr<door_timing::UseTimingJob> makeJob(door_timing::EntityId actor,
        std::int32_t verifiedStartOffset, door_timing::JobTraits traits) const {
        if(verifiedStartOffset<0)return {};
        return std::make_shared<door_timing::UseTimingJob>(actor,verifiedStartOffset,false,traits,
            [bound=actions](bool){return bound;});
    }
};

inline std::optional<DoorPair> bindDoorPair(const nfh84::assets::Object& departure,
        const nfh84::assets::Object& arrival, door_timing::EntityId departureId,
        door_timing::EntityId arrivalId, std::string_view actor) {
    using nfh84::assets::DefKind;
    if(departure.kind!=DefKind::door || arrival.kind!=DefKind::door || departureId==arrivalId)
        return std::nullopt;
    const auto* enter=departure.uniqueAction("enter",actor);
    const auto* leave=arrival.uniqueAction("leave",actor);
    if(!enter || !leave)return std::nullopt;
    DoorPair result;
    for(const auto& [record,id]:{std::pair{enter,departureId},std::pair{leave,arrivalId}}) {
        // Restrict to the observed quiet pair; native behavior/always keys
        // for other kinds of doors have not been reconstructed here.
        auto out=bindQuietAction(*record,id,std::nullopt,true); // a mod's door may creak
        if(!out || !out->object_begin || !out->object_after)return std::nullopt;
        result.actions.entries.push_back(std::move(*out));
    }
    return result;
}
}

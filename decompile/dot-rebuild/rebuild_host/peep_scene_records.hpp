#pragma once
#include "door_pair.hpp"
#include "../rebuild_loader/level_config.hpp"
#include "../rebuild_start/live_action_duration.hpp"
#include "../rebuild_core/room_routing.hpp"
#include <limits>

namespace nfh::rebuild {
class PeepSceneRecords {
public:
    enum class Trap { binoculars, sofa, microwave, antenna, ancySwitch, room2Overlay };
    static constexpr std::string_view overlaySource="room2/6cc79edfcdccb61c78965abe7e6f16324ce04eb1";
    struct Record {
        door_timing::EntityId id;
        std::string name;
        std::optional<std::string> room;
        std::optional<b84::routing::Point> point;
        door_timing::Name animation;
        bool active;
        std::uint64_t incarnation=0;
        std::optional<std::int32_t> layer;
        // Relative insertion among verified ordinary nonactors, not a
        // global native ID or an object's private incarnation counter.
        std::optional<std::uint64_t> gfxOrder = std::nullopt;
    };
    static std::optional<PeepSceneRecords> build(const nfh84::config::Layout& layout,
        const nfh84::assets::ObjectIndex& generic,const nfh84::assets::ObjectIndex& local) {
        PeepSceneRecords result;
        for(const auto& room:layout.rooms)for(const auto& p:room.placements){
            if(p.kind==nfh84::config::Placement::Kind::actor && p.name!="neighbor")continue;
            const auto* def=local.object(p.name);
            if(!def)def=generic.object(p.name);
            if(!def)continue;
            const auto v=nfh84::config::initializeRoomPlacement(p);
            // These identifiers go through the portable ASCII animation ABI.
            if(!ascii(p.name) || !ascii(v.animation))return std::nullopt;
            if(!result.add(p.name,room.name,b84::routing::Point{v.position.x,v.position.y},
                           toName(v.animation),v.visible,v.layer))return std::nullopt;
            using Kind=nfh84::assets::DefKind;
            const auto placement=p.kind;
            if(v.visible && ordinary(v.layer) && def->gfxKey &&
               ((placement==nfh84::config::Placement::Kind::door && def->kind==Kind::door) ||
                (placement==nfh84::config::Placement::Kind::object && def->kind==Kind::object))){
                if(!result.hasOrderSpace())return std::nullopt;
                result.records_.at(p.name).gfxOrder=++result.lastOrder_;
            }
        }
        for(const std::string_view variant:{"kit/binoculars_glue","lir/sofa_fartbag","lir/twistedantenna","kit/microwavedirty","gey","invsg"}) {
            const auto* def=local.object(variant);
            if(!def)continue; // An absent replacement disables its own install.
            if(def->kind!=nfh84::assets::DefKind::object || result.find(variant) ||
               !result.add(variant,std::nullopt,std::nullopt,std::nullopt,false,std::nullopt))return std::nullopt;
        }
        for(const auto id:{"neighbor","lir/sofa","kit/binoculars","kit/window"})if(!result.find(id))return std::nullopt;
        return result;
    }
    const Record* find(std::string_view name) const noexcept {
        const auto i=records_.find(name);return i==records_.end()?nullptr:&i->second;
    }
    const Record* get(door_timing::EntityId id) const noexcept {
        const auto i=ids_.find(id);return i==ids_.end()?nullptr:find(i->second);
    }
    std::vector<Record> snapshot() const {
        std::vector<Record> out;
        out.reserve(ids_.size());
        for(const auto& item:ids_)out.push_back(records_.at(item.second));
        return out;
    }
    bool setPose(door_timing::EntityId id,const door_timing::Name& pose) {
        const auto i=ids_.find(id);
        if(i==ids_.end())return false;
        records_.at(i->second).animation=pose;
        return true;
    }
    bool installGlue(std::string room,b84::routing::Point point) {
        return placeVariant(Trap::binoculars,std::move(room),point);
    }
    bool canInstall(Trap trap,std::string_view room) const noexcept {
        const auto [base,variant]=names(trap);
        const auto* normal=find(base);const auto* product=find(variant);
        return normal && product && normal->active && !product->active && normal->room==room && normal->point &&
               product->incarnation!=std::numeric_limits<std::uint64_t>::max() && hasOrderSpace();
    }
    bool placeVariant(Trap trap,std::string room,b84::routing::Point directClickPoint) {
        if(!canInstall(trap,room))return false;
        const auto [base,variant]=names(trap);
        auto normal=records_.find(base), product=records_.find(variant);
        // The native GL record isn't destroyed or relocated when removed.
        // Clear its activation/animation and keep its last room and point.
        product->second.room=std::move(room);
        // The separate legacy antenna-repair model still requires the TV anchor.
        // Other products use the actual CombineMsg point, not the approach point.
        product->second.point=trap==Trap::antenna?*normal->second.point:directClickPoint;
        // Loader 0x10009f8d defaults to 1; 0x10009fd5..fa clamps 12/13 to 3.
        // 0x449f80 first adds the object, then applies any explicit animation.
        product->second.layer=trap==Trap::antenna || trap==Trap::room2Overlay?3:1;
        product->second.animation=trap==Trap::room2Overlay?u"msi":u"ms";
        product->second.active=true;
        ++product->second.incarnation;
        product->second.gfxOrder=++lastOrder_;
        normal->second.active=false;
        normal->second.gfxOrder.reset();
        normal->second.animation.reset();
        return true;
    }
    bool restoreVariant(Trap trap,door_timing::EntityId baseId,std::uint64_t baseGeneration,
                        door_timing::EntityId productId,std::uint64_t productGeneration,door_timing::Name pose,
                        std::optional<std::int32_t> layer=std::nullopt) {
        if(trap==Trap::binoculars)return false; // native reaction retires it, never restores normal.
        const auto [base,variant]=names(trap);
        auto normal=records_.find(base), product=records_.find(variant);
        if(normal==records_.end() || product==records_.end() || normal->second.active || !product->second.active ||
           normal->second.id!=baseId || normal->second.incarnation!=baseGeneration ||
           product->second.id!=productId || product->second.incarnation!=productGeneration ||
           !normal->second.room || normal->second.room!=product->second.room || !normal->second.point ||
           baseGeneration==std::numeric_limits<std::uint64_t>::max() || !hasOrderSpace())return false;
        // Switch/repair uses the original destination marker's saved coordinates.
        normal->second.animation=std::move(pose);
        if(layer)normal->second.layer=layer;
        normal->second.active=true;
        ++normal->second.incarnation;
        if(ordinary(normal->second.layer))normal->second.gfxOrder=++lastOrder_;
        else normal->second.gfxOrder.reset();
        product->second.active=false;
        product->second.gfxOrder.reset();
        product->second.animation.reset();
        return true;
    }
    bool retireGlue(door_timing::EntityId id,std::uint64_t incarnation) {
        auto product=records_.find("kit/binoculars_glue");
        if(product==records_.end() || product->second.id!=id || !product->second.active ||
           product->second.incarnation!=incarnation)return false;
        product->second.active=false;
        product->second.gfxOrder.reset();
        product->second.animation.reset();
        return true;
    }
    static std::string_view variantName(Trap trap) noexcept {return names(trap).second;}
    static door_timing::Name toName(std::string_view value) {return std::u16string(value.begin(),value.end());}
private:
    static std::pair<std::string_view,std::string_view> names(Trap trap) noexcept {
        switch(trap){
        case Trap::binoculars:return {"kit/binoculars","kit/binoculars_glue"};
        case Trap::sofa:return {"lir/sofa","lir/sofa_fartbag"};
        case Trap::microwave:return {"kit/microwave","kit/microwavedirty"};
        case Trap::antenna:return {"lir/tv","lir/twistedantenna"};
        case Trap::ancySwitch:return {"demon","gey"};
        case Trap::room2Overlay:return {overlaySource,"invsg"};
        }
        return {};
    }
    std::map<std::string,Record,std::less<>> records_;
    std::map<door_timing::EntityId,std::string> ids_;
    // Loader queues initial placements in document order; GFXEngine
    // 0x10025653..82 appends each new drawable before its layer sentinel.
    // Removing and re-adding a variant therefore gets a fresh rank, but a
    // setPose on the same drawable never relinks it.
    std::uint64_t lastOrder_=0;
    bool hasOrderSpace() const noexcept {return lastOrder_!=std::numeric_limits<std::uint64_t>::max();}
    static bool ordinary(std::optional<std::int32_t> layer) noexcept {return layer && *layer>=0 && *layer<=4;}
    static bool ascii(std::string_view s) noexcept {
        return std::all_of(s.begin(),s.end(),[](unsigned char c){return c<128;});
    }
    bool add(std::string_view name,std::optional<std::string> room,std::optional<b84::routing::Point> point,
             door_timing::Name pose,bool active,std::optional<std::int32_t> layer) {
        const auto id=static_cast<door_timing::EntityId>(100u+ids_.size());
        if(!records_.emplace(std::string(name),Record{id,std::string(name),std::move(room),point,std::move(pose),active,0,layer}).second)
            return false;
        ids_.emplace(id,name);
        return true;
    }
};
}

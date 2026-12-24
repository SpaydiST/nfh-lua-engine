#pragma once
#include "peep_scene_records.hpp"
#include <set>

namespace nfh::rebuild {
// Rebuilt logical GL records, distinct from a list of drawn/active objects.
// Ordinary records keep their last room, position and ID after deactivation:
// native stock jobs can still find the old marker or leave an inactive seat.
class ClassicSceneRegistry {
public:
    using Record=PeepSceneRecords::Record;
    using Id=door_timing::EntityId;
    static std::optional<ClassicSceneRegistry> build(const nfh84::config::Layout& layout,
        const nfh84::assets::ObjectIndex& generic,const nfh84::assets::ObjectIndex& local) {
        ClassicSceneRegistry result;
        using Kind=nfh84::assets::DefKind;
        for(const auto* index:{&generic,&local})for(const auto& [name,def]:index->objects){
            if(def.kind==Kind::icon || name=="woody")continue;
            if(std::any_of(name.begin(),name.end(),[](unsigned char c){return c>=128;}))return {};
            const auto prior=result.kinds_.find(name);
            if(prior!=result.kinds_.end()){
                continue; // 0x4435c0 keeps the object made first
            }
            const auto id=static_cast<Id>(200u+result.ids_.size());
            result.ids_.emplace(id,name);
            result.kinds_.emplace(name,def.kind);
            result.records_.emplace(name,Record{id,name,std::nullopt,std::nullopt,std::nullopt,false,0,std::nullopt});
            // A logical marker or an actor is not evidence of an ordinary
            // GFX registration. Neither is a conflicting cross-scope key.
            const auto* other=local.object(name);
            if((def.kind==Kind::object || def.kind==Kind::door) && def.gfxKey && !def.gfxKey->empty() &&
               (!other || other->gfxKey==def.gfxKey))result.ordinaryGfx_.insert(id);
        }
        for(const auto& room:layout.rooms)for(const auto& p:room.placements){
            auto i=result.records_.find(p.name);
            if(i==result.records_.end())continue;
            if(i->second.room)return {};
            const auto live=nfh84::config::initializeRoomPlacement(p);
            i->second.room=room.name;i->second.point=b84::routing::Point{live.position.x,live.position.y};
            i->second.layer=live.layer;i->second.animation=PeepSceneRecords::toName(live.animation);
            i->second.active=live.visible;
            // GFX 10025653..82 appends at the tail. Number actual visible
            // placements in the Loader's XML order, not ids_ / map order.
            if(p.kind!=nfh84::config::Placement::Kind::actor && live.visible && result.ranked(i->second)){
                if(result.lastGfxOrder_==std::numeric_limits<std::uint64_t>::max())return {};
                i->second.gfxOrder=++result.lastGfxOrder_;
            }
        }
        return result;
    }
    // Authored routes also place, remove and swap actor records (Piano's
    // football) and may put an object back in a different room.
    void allowAuthoredMoves() noexcept {authoredMoves_=true;}
    const Record* find(std::string_view key) const noexcept {
        const auto i=records_.find(key);return i==records_.end()?nullptr:&i->second;
    }
    const Record* get(Id id) const noexcept {
        const auto i=ids_.find(id);return i==ids_.end()?nullptr:find(i->second);
    }
    std::vector<Record> snapshot() const {
        std::vector<Record> result;
        result.reserve(ids_.size());
        for(const auto& item:ids_)result.push_back(records_.at(item.second));
        return result;
    }
    bool setPose(Id id,const door_timing::Name& a){
        const auto i=ids_.find(id);
        if(i==ids_.end())return false;
        records_.at(i->second).animation=a;return true;
    }
    // Native remove/place jobs keep the same logical object ID and marker.
    // Rank describes a particular live drawable registration, not that ID.
    bool remove(Id id,std::uint64_t generation) {
        const auto key=ids_.find(id);
        if(key==ids_.end() || !movable(key->second))return false;
        auto& row=records_.at(key->second);
        if(!row.active || row.incarnation!=generation || !row.room || !row.point)return false;
        row.active=false;
        row.gfxOrder.reset();
        row.animation.reset();
        return true;
    }
    bool place(Id id,std::uint64_t generation,std::string_view room,std::int32_t layer,
               std::optional<b84::routing::Point> newAnchor=std::nullopt) {
        const auto key=ids_.find(id);
        if(key==ids_.end() || !movable(key->second))return false;
        auto& row=records_.at(key->second);
        if(row.active || row.incarnation!=generation || generation==std::numeric_limits<std::uint64_t>::max() ||
           room.empty() || (!authoredMoves_ && row.room && *row.room!=room) ||
           (!newAnchor && (!row.room || !row.point)) || layer<0 || layer>4)return false;
        auto next=row;
        next.room=room;
        if(newAnchor)next.point=newAnchor;
        next.layer=layer;
        // Native Place (0x4794b0) starts the default ms clip at frame 0.
        next.animation=u"ms";
        next.active=true;
        ++next.incarnation;
        next.gfxOrder.reset();
        if(ranked(next)){
            if(lastGfxOrder_==std::numeric_limits<std::uint64_t>::max())return false;
            next.gfxOrder=lastGfxOrder_+1;
        }
        row=std::move(next);
        if(row.gfxOrder)lastGfxOrder_=*row.gfxOrder;
        return true;
    }
    bool replace(Id oldId,std::uint64_t oldGeneration,Id newId,std::uint64_t newGeneration,
        std::optional<b84::routing::Point> newAnchor,std::optional<std::int32_t> layer,
        door_timing::Name animation={}) {
        const auto oldKey=ids_.find(oldId), nextKey=ids_.find(newId);
        if(oldKey==ids_.end() || nextKey==ids_.end() || oldKey==nextKey ||
           !movable(oldKey->second) || !movable(nextKey->second))return false;
        auto& outgoing=records_.at(oldKey->second);auto& incoming=records_.at(nextKey->second);
        if(!outgoing.active || !outgoing.room || incoming.active || oldGeneration!=outgoing.incarnation ||
           newGeneration!=incoming.incarnation || newGeneration==std::numeric_limits<std::uint64_t>::max() ||
           (!newAnchor && !incoming.point))return false;
        // Validate and prepare before either old variant loses activation.
        auto next=incoming;
        next.room=outgoing.room;
        if(newAnchor)next.point=newAnchor;
        if(layer)next.layer=layer;
        next.animation=std::move(animation);
        next.active=true;
        ++next.incarnation;
        // GFX 100256c0 unlinks the old drawable. Both installation and
        // repair append a fresh registration; pose-only updates never do.
        next.gfxOrder.reset();
        if(ranked(next)){
            if(lastGfxOrder_==std::numeric_limits<std::uint64_t>::max())return false;
            next.gfxOrder=lastGfxOrder_+1;
        }
        incoming=std::move(next);
        if(incoming.gfxOrder)lastGfxOrder_=*incoming.gfxOrder;
        outgoing.active=false;
        outgoing.gfxOrder.reset();
        outgoing.animation.reset();
        return true;
    }
private:
    bool movable(const std::string& name) const {
        const auto kind=kinds_.at(name);
        return kind==nfh84::assets::DefKind::object || (authoredMoves_ &&
            (kind==nfh84::assets::DefKind::actor || kind==nfh84::assets::DefKind::door));
    }
    bool authoredMoves_=false;
    bool ranked(const Record& record) const {
        return record.layer && *record.layer>=0 && *record.layer<=4 && ordinaryGfx_.count(record.id)!=0;
    }
    std::uint64_t lastGfxOrder_=0;
    std::set<Id> ordinaryGfx_;
    std::map<std::string,Record,std::less<>> records_;
    std::map<std::string,nfh84::assets::DefKind,std::less<>> kinds_;
    std::map<Id,std::string> ids_;
};
}

#pragma once

#include "run_session.hpp"
#include <algorithm>
#include <string>
#include <vector>

namespace nfh::rebuild {

// This is a list of named commands, not a reconstruction of cursor hit areas.
// Keep only values here: opening another stage must not leave pointers to the
// old stage's objects, layout or inventory in a native popup.
enum class DiagnosticActionKind { route, approach, take, hide, leave, combine, antenna, singleUse };
struct DiagnosticAction {
    DiagnosticActionKind kind;
    std::uint64_t scene;
    std::uint32_t frame;
    std::string stage, room, target, item, destination, label;
};

inline std::vector<std::string> diagnosticItems(const RunSession& s) {
    namespace cc=nfh84::classic_container;
    std::vector<std::string> items;
    const auto append=[&](std::string_view key) {
        if(s.heldItem(key)>0)items.emplace_back(key);
    };
    if(const auto* route=s.routeStage()){
        for(const auto& key:route->itemNames())append(key);
    } else if(s.peepRecipeSet()==nfh84::peep::RecipeSet::providedArchive) {
        for(auto key:ArkLedger::keys)append(key);
    } else {
        for(std::size_t i=0;i<cc::Stock{}.size();++i)append(cc::name(static_cast<cc::Item>(i)));
    }
    return items;
}

inline std::string diagnosticInventory(const RunSession& s) {
    std::string list;
    for(const auto& key:diagnosticItems(s)){
        if(!list.empty())list+=", ";
        list+=key;
        const auto count=s.heldItem(key);
        if(count!=1)list+=" x"+std::to_string(count);
    }
    return list.empty()?"Inventory: empty":"Inventory: "+list;
}

struct DiagnosticActionQuery {
    enum class Source { menu, pointer, doorPreview };
    // A door preview is a read-only preflight in a candidate room. It
    // never grants a submit() row while the actor queue has the pair open.
    static std::vector<DiagnosticAction> collect(const RunSession& s,std::string_view candidateRoom={},
                                                 Source source=Source::menu) {
        const bool doorPreview=source==Source::doorPreview;
        // 43f6e8 tests the container flag, not its first content. Empty
        // boxes get a genuine Open/Surprise on direct use, but no menu
        // hint promising a transfer. Keep diagnostic Pie out of this.
        const bool allowEmpty=source!=Source::menu && !s.isPieDiagnostic();
        namespace cc=nfh84::classic_container;
        using Kind=DiagnosticActionKind;
        using Phase=b84::motion::HidePhase;
        std::vector<DiagnosticAction> actions;
        const auto* room=s.data().observedRoom();
        const auto* actor=s.actor();
        if(!room || !s.walker_ || s.startupPending() || s.terminalReport() || s.hideCommandPending() ||
           (!s.stageOwned() && !s.isPieDiagnostic()))return actions;
        if(doorPreview){
            if(!s.door_ || candidateRoom.empty() || !s.door_->post.actor())return actions;
        }else if(!actor || !actor->actor() || room->name!=actor->room() || actor->target() ||
                 s.walker_->jobs.size()!=0)return actions;
        if(!candidateRoom.empty()){
            // Remote preflight only. Never change which room the host
            // observes; dispatch will independently re-resolve on arrival.
            if(!s.data().active() || s.hidePhase()!=Phase::free)return actions;
            room=nullptr;
            for(const auto& r:s.data().active()->layout.rooms)if(r.name==candidateRoom){
                if(room)return {};
                room=&r;
            }
            if(!room)return actions;
        }
        const auto add=[&](Kind kind,std::string_view target,std::string label,
                           std::string_view item={},std::string_view destination={}) {
            actions.push_back({kind,s.sceneSerial(),s.sceneFrame(),s.data().activeId(),room->name,
                               std::string(target),std::string(item),std::string(destination),std::move(label)});
        };
        const auto here=[&](std::string_view name) {
            const auto reach=s.authoredReach(name,"woody");
            return reach && reach->approach && reach->approach->room==room->name;
        };
        const bool wardrobe=s.hideBinding_ && s.hideObject_ && s.hideBinding_->approach().room==room->name;
        const auto word=[](std::string_view object){return object=="anc/wardrobe"?std::string("wardrobe"):std::string(object);};
        if(s.hidePhase()==Phase::inside) {
            if(wardrobe && s.hideActor_)add(Kind::leave,s.hideBinding_->approach().object,"Leave "+word(s.hideBinding_->approach().object));
            return actions;
        }
        if(!doorPreview && s.commandPending())return actions;

        // Test actual room membership, not the name prefix: Peep's
        // kit/binoculars, for example, is physically in room1.
        const auto recipe=[&](std::string_view target,std::string_view item) {
            if(item.empty()) {
                if(target=="lir/tv")add(Kind::antenna,target,"Twist TV antenna");
                else if(s.stock_)add(Kind::singleUse,target,"Use "+std::string(target));
            } else if(s.heldItem(item)>0) {
                add(Kind::combine,target,"Use "+std::string(item)+" on "+std::string(target),item);
            }
        };
        if(s.stock_ && s.ledger_ && s.liveTimings_ &&
           s.peepRecipeSet()==nfh84::peep::RecipeSet::providedArchive) {
            const auto& stock=s.ledger_->stock.amounts;
            const bool stocked=std::any_of(stock.begin(),stock.end(),[](auto n){return n>0;});
            if((stocked || allowEmpty) && s.activePeepObject("anc/ark")==true && here("anc/ark"))
                add(Kind::take,"anc/ark",stocked?"Take from anc/ark":"Open anc/ark");
            for(const auto& r:s.peepRecipes)
                if(s.stock_->canInstall(r.trap,room->name) && here(r.target))recipe(r.target,r.item);
        }
        if(const auto* route=s.routeStage()){
            for(const auto& record:route->drawRecords()){
                if(!record.active || record.room!=room->name || !here(record.name))continue;
                if(route->isContainer(record.name)){
                    const auto all=route->contents(record.name);
                    const bool stocked=std::any_of(all.begin(),all.end(),[](const auto& x){return x.second>0;});
                    if(stocked || allowEmpty)add(Kind::take,record.name,(stocked?"Take from ":"Open ")+record.name);
                }
                for(const auto& r:route->recipes()){
                    if(r.floor || r.target!=record.name || !route->canInstall(r,room->name))continue;
                    if(r.item.empty())add(Kind::singleUse,r.target,"Use "+r.target);
                    else recipe(r.target,r.item);
                }
            }
        }
        if(s.classicLedger_) {
            for(const auto& [name,box]:s.classicBoxes_) {
                const auto& binding=box.binding;
                if((box.flags&0x30u)!=0x30u || binding.contact().room!=room->name ||
                   !s.classicLedger_->seeded(binding))continue;
                bool stocked=false;
                for(std::size_t i=0;i<binding.initialStock().size() && !stocked;++i)
                    stocked=s.classicLedger_->stock(binding.source(),static_cast<cc::Item>(i))>0;
                if(stocked || allowEmpty)add(Kind::take,name,(stocked?"Take from ":"Open ")+name);
            }
            for(std::size_t i=0;i<s.pieInstalls_.size();++i){
                const auto& spec=s.pieInstalls_[i];
                if(s.pieInstallTicket(i,room->name))recipe(spec.contact.object,cc::name(spec.ingredient));
            }
            if(s.mailStock_)for(const auto& r:s.mailStock_->profile().supportedRecipes()) {
                if(!s.mailStock_->canInstall(r,room->name) || !here(r.source))continue;
                const auto* use=s.mailStock_->profile().action(r.source,r.ingredient,"woody");
                if(use && bindQuietAction(use->definition,2,use->logicDelay))recipe(r.source,r.ingredient);
            }
            if(s.sofaStock_)for(const auto& r:s.sofaStock_->profile().recipes) {
                if(!s.sofaStock_->canInstall(r,room->name) || !s.sofaStock_->bindInstall(r,2))continue;
                const auto reach=s.authoredReach(r.base,"woody");
                if(reach && reach->approach && reach->approach->room==room->name &&
                   reach->approach->contact==r.woodyContact)recipe(r.base,r.ingredient);
            }
        }
        for(const auto& x:s.hideouts_)if(x.object.room==room->name &&
            (!s.routeStock_ || s.routeStock_->record(x.object.name)->active))
            add(Kind::hide,x.object.name,"Hide in "+word(x.object.name));

        if(!candidateRoom.empty())return actions;
        // A directed room route need not be the door's default object use.
        // The same preflight as scheduleDoor checks both active endpoints,
        // geometry, timing, actor placement and the arrival pose.
        for(const auto& edge:room->edges) {
            if(edge.target==room->name || std::count_if(room->edges.begin(),room->edges.end(),
               [&](const auto& other){return other.target==edge.target;})!=1 ||
               !s.validatedDoor(edge.doorIn,true))continue;
            if(!s.doorBusy(edge.doorIn) && !s.doorBusy(edge.doorOut))
                add(Kind::route,edge.doorIn,"Go to "+edge.target+" via "+edge.doorIn,{},edge.target);
            if(here(edge.doorIn))add(Kind::approach,edge.doorIn,"Walk up to "+edge.doorIn);
        }
        return actions;
    }
    static bool submit(RunSession& s,const DiagnosticAction& chosen,FloorPace pace);
};

inline std::vector<DiagnosticAction> diagnosticActions(const RunSession& s) {
    return DiagnosticActionQuery::collect(s);
}

// Direct pointer controls use exact action names already checked by the
// portable runtime. A held item is never inferred from the target.
inline std::optional<DiagnosticAction> matchClickAction(std::vector<DiagnosticAction> rows,
        std::string_view target,std::string_view selectedItem) {
    std::optional<DiagnosticAction> result;
    for(auto& row:rows) {
        if(row.target!=target)continue;
        if(selectedItem.empty()) {
            if(row.kind==DiagnosticActionKind::combine || row.kind==DiagnosticActionKind::approach)continue;
        } else if(row.kind!=DiagnosticActionKind::combine || row.item!=selectedItem)continue;
        if(result)return std::nullopt;
        result=std::move(row);
    }
    return result;
}

inline std::optional<DiagnosticAction> diagnosticClickAction(const RunSession& s,
        std::string_view target,std::string_view selectedItem={}) {
    return matchClickAction(DiagnosticActionQuery::collect(s,{},DiagnosticActionQuery::Source::pointer),
                            target,selectedItem);
}
inline std::optional<DiagnosticAction> diagnosticRemoteClickAction(const RunSession& s,
        std::string_view room,std::string_view target,std::string_view selectedItem={}) {
    if(room.empty() || (!selectedItem.empty() && s.heldItem(selectedItem)<=0))return {};
    return matchClickAction(DiagnosticActionQuery::collect(s,room,DiagnosticActionQuery::Source::pointer),
                            target,selectedItem);
}

// Re-resolve the exact row. A stale selection must never turn into the same
// numbered option in another room, tick, or incarnation of the same episode.
inline bool DiagnosticActionQuery::submit(RunSession& s,const DiagnosticAction& chosen,FloorPace pace) {
    using Kind=DiagnosticActionKind;
    if(chosen.scene!=s.sceneSerial() || chosen.frame!=s.sceneFrame() || chosen.stage!=s.data().activeId())
        return false;
    for(const auto& a:collect(s,{},Source::pointer)) {
        if(chosen.kind!=a.kind || chosen.room!=a.room || chosen.target!=a.target ||
           chosen.item!=a.item || chosen.destination!=a.destination || chosen.label!=a.label)continue;
        if(a.kind==Kind::route)return s.routeToAdjacentRoom(a.destination,pace);
        if(pace==FloorPace::sneak && (!s.actor_ || !s.actor_->canSneak()))return false;
        bool started=false;
        switch(a.kind) {
        case Kind::approach:started=s.walkToInteraction(a.target);break;
        case Kind::take:started=s.routeStage()?s.useRouteContainer(a.target):a.target=="anc/ark"?s.useNamedArk():s.useClassicContainer(a.target);break;
        case Kind::hide:{
            auto binding=s.hideBinding_;
            auto object=s.hideObject_;
            started=s.selectHideout(a.target) && s.useNamedHideout();
            if(!started){s.hideBinding_=std::move(binding);s.hideObject_=std::move(object);}
            break;
        }
        case Kind::leave:started=s.useNamedHideout();break;
        case Kind::combine:started=s.combineNamed(a.target,a.item);break;
        case Kind::antenna:started=s.useNamedAntenna();break;
        case Kind::singleUse:
            if(s.routeStage()){started=s.combineNamed(a.target,{});break;}
            for(const auto& r:s.peepRecipes)
                if(r.item.empty() && r.target==a.target){started=s.installNamed(r.trap);break;}
            break;
        case Kind::route:break;
        }
        if(started)s.interactionSneak_=pace==FloorPace::sneak;
        return started;
    }
    return false;
}
inline bool dispatchDiagnosticAction(RunSession& s,const DiagnosticAction& chosen,FloorPace pace=FloorPace::walk) {
    return DiagnosticActionQuery::submit(s,chosen,pace);
}
} // namespace nfh::rebuild

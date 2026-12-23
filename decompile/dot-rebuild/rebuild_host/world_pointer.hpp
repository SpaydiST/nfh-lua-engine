#pragma once
#include "diagnostic_pointer.hpp"
#include <limits>

namespace nfh::rebuild {
struct WorldPointer {
    using Hit=HostMedia::WorldTarget;
    using Status=Hit::Status;
    using Result=DiagnosticPointerResult;
    using Point=b84::routing::Point;
    using Deferred=RunSession::DoorPointer;

    static auto roomGraph(const RunSession& s){
        namespace rt=b84::routing;
        const auto& layout=s.data().active()->layout;
        const auto raw=s.data().levelData().read(s.data().activeId()+"/objects.xml");
        auto defs=nfh84::assets::parseObjectsXml(std::string(raw.begin(),raw.end()));
        rt::RoomGraph graph;
        for(const auto& room:layout.rooms){
            graph.addRoom(room.name);
            for(const auto& p:room.placements){
                if(p.kind!=nfh84::config::Placement::Kind::door)continue;
                const auto flags=s.liveDoors_->flags(p.name,room.name);
                const auto at=b84::motion::resolveAuthoredApproach(layout,defs,p.name,"woody").approach;
                if(!flags || !at || at->room!=room.name)continue;
                const auto id=graph.addDoor(p.name,at->anchor,*flags);
                if(at->named_offset)graph.setHotspot(id,"woody",*at->named_offset);
            }
        }
        for(const auto& room:layout.rooms)for(const auto& edge:room.edges){
            const auto from=graph.findRoom(room.name),to=graph.findRoom(edge.target);
            const auto dep=graph.findDoor(edge.doorIn),arr=graph.findDoor(edge.doorOut);
            // XML may declare a link with no placed pair. Never fabricate
            // an endpoint or connect to a same-prefix room (e.g. Peep).
            if(!from || !to || !dep || !arr ||
               !s.liveDoors_->active(edge.doorIn,room.name) ||
               !s.liveDoors_->active(edge.doorOut,edge.target) ||
               edge.cost>std::uint32_t{(std::numeric_limits<std::int32_t>::max)()})continue;
            graph.addLink(*from,{*to,*dep,*arr,static_cast<std::int32_t>(edge.cost)});
        }
        return std::make_pair(std::move(graph),std::move(defs));
    }

    // 4484d0: when Woody lacks a logical room, each search starts at 0/0
    // and is scored only on the count of route result nodes.
    static bool reverseWins(const RunSession& s,std::string_view target){
        namespace rt=b84::routing;
        if(!s.door_ || !s.door_->started)return false;
        const auto [graph,defs]=roomGraph(s);
        const auto goal=graph.findRoom(target);
        const auto origin=graph.findRoom(s.door_->leg.departure.room);
        const auto arrival=graph.findRoom(s.door_->leg.arrival.room);
        if(!goal || !origin || !arrival)return false;
        const auto from=rt::findRoute(graph,{"woody",*origin,{0,0}},{*goal,std::nullopt});
        const auto to=rt::findRoute(graph,{"woody",*arrival,{0,0}},{*goal,std::nullopt});
        const auto known=[](rt::RouteStatus x){return x==rt::RouteStatus::found || x==rt::RouteStatus::unreachable;};
        return known(from.status) && known(to.status) && from.steps.size()<to.steps.size();
    }

    // 475940 (point) / 475a40 (room). Compute one ordered list of rooms
    // using the live 0x20 flags, not proximity, room names or a guessed BFS.
    static std::vector<std::string> path(const RunSession& s,const Hit& hit,const ActorLab& actor,bool combine=false){
        namespace rt=b84::routing;
        const auto& layout=s.data().active()->layout;
        const auto [graph,defs]=roomGraph(s);
        std::optional<Point> point;
        for(const auto& room:layout.rooms)
            if(room.name==hit.room && hit.status==Status::floor)
                point=combine?Point{hit.hotspot.x,hit.hotspot.y}:b84::motion::projectRoomClick({{room.path1.x,room.path1.y},{room.path2.x,room.path2.y}},
                                                    {hit.local.x,0});
        if(hit.status==Status::object){
            const auto reach=s.authoredReach(hit.object,"woody");
            if(!reach || !reach->approach || reach->approach->room!=hit.room)return {};
            point=reach->approach->contact;
        }
        const auto goal=graph.findRoom(hit.room);
        if(!goal)return {};
        const auto walk=b84::motion::planWalk(graph,*actor.actor(),{*goal,point});
        if(walk.status!=rt::RouteStatus::found || walk.rooms.size()<2)return {};
        std::vector<std::string> rooms;
        for(const auto id:walk.rooms)rooms.push_back(graph.room(id).name);
        if(rooms.front()!=actor.room() || rooms.back()!=hit.room)return {};
        for(std::size_t i=1;i<rooms.size();++i){
            const auto leg=b84::motion::resolveAuthoredDoorGeometry(layout,defs,rooms[i-1],rooms[i],"woody");
            if(!leg.leg)return {};
        }
        return rooms;
    }

    // 43fd00 without a usable recipe: walk there and decline. An authored
    // pair the host cannot install right now stays unresolved instead.
    static bool refused(const RunSession& s,const Hit& hit,std::string_view item){
        if(item.empty())return false;
        if(hit.status==Status::floor)return s.refusal(hit.room,item).has_value();
        return hit.status==Status::object && s.prepareRefusal(hit.room,hit.object,hit.incarnation,item).has_value();
    }
    static bool floorSoap(const RunSession& s,const Hit& hit,std::string_view item){
        return hit.status==Status::floor && s.canFloorSoap(hit.room,item,{hit.hotspot.x,hit.hotspot.y});
    }
    // Which orders give their owner +15=1; see RunSession::audibleOrder.
    static bool audible(const RunSession& s,const Hit& hit,std::string_view item){
        if(!item.empty())return !refused(s,hit,item) && (hit.status==Status::object || floorSoap(s,hit,item));
        if(hit.status!=Status::object)return false;
        if(s.isHideout(hit.object))return true;
        const auto* def=s.bindings_?s.bindings_->exactObject(hit.object):nullptr;
        return def && std::find(def->flags.begin(),def->flags.end(),"container")!=def->flags.end();
    }
    static Hit routeTarget(Hit hit,bool decline){
        // A wrong room recipe uses WalkToRoom, not the successful
        // GoToThenJob's placement coordinates (4367ed..436828).
        if(decline && hit.status==Status::floor)hit.status=Status::roomGoto;
        return hit;
    }
    static DiagnosticPointerDispatch remote(RunSession& s,const Hit& hit,
                                             std::string_view item,FloorPace pace){
        const DiagnosticPointerDispatch rejected{Result::no_action,{}};
        if(!s.liveDoors_ || !s.walker_ || s.walker_->jobs.size()!=0 || s.commandPending() ||
           s.pointerRoute_ || s.actor_->target())return rejected;
        const auto row=hit.status==Status::object?
            diagnosticRemoteClickAction(s,hit.room,hit.object,item):std::nullopt;
        const bool look=hit.status==Status::object && !row && item.empty() &&
            s.prepareLook(hit.room,hit.object,hit.incarnation).has_value();
        const bool decline=!row && refused(s,hit,item);
        if(hit.status==Status::object && !row && !look && !decline)return rejected;
        const bool soap=floorSoap(s,hit,item);
        if(hit.status!=Status::object && !item.empty() && !decline && !soap)return rejected;
        RunSession::PointerRoute route;
        try {route.rooms=path(s,routeTarget(hit,decline),*s.actor_,soap);}catch(const std::exception&){return rejected;}
        if(route.rooms.empty())return rejected;
        route.pace=pace;
        route.audible=audible(s,hit,item);
        if(decline || soap)route.item=std::string(item);
        if(soap)route.combineHotspot=Point{hit.hotspot.x,hit.hotspot.y};
        else if(!decline && hit.status==Status::floor)route.floor=Point{hit.local.x,0};
        if(hit.status==Status::object){
            route.object=hit.object;
            route.item=std::string(item);
            route.incarnation=hit.incarnation;
        }
        if(!s.routeToAdjacentRoom(route.rooms[1],pace))return rejected;
        s.pointerRoute_.emplace(std::move(route));
        if(decline || soap)return {Result::action,{}};
        return row?DiagnosticPointerDispatch{Result::action,row->label}:look?
                   DiagnosticPointerDispatch{Result::action,"Look at "+hit.object}:
                   DiagnosticPointerDispatch{Result::walk,{}};
    }
    // Build a value-only request from a release that already passed the
    // normal world picker. Active time, inventory, and leases are unchanged.
    static DiagnosticPointerDispatch defer(RunSession& s,const Hit& hit,
                                             std::string_view item,FloorPace pace){
        const DiagnosticPointerDispatch rejected{Result::no_action,{}};
        if(!s.door_ || !s.liveDoors_ || !s.door_->post.actor() ||
           s.hidePhase()!=b84::motion::HidePhase::free ||
           (pace==FloorPace::sneak && !s.door_->post.canSneak()) ||
           (!item.empty() && s.heldItem(item)<=0))return rejected;
        const auto& post=s.door_->post;
        const bool sameRoom=hit.room==post.room();
        const auto kind=hit.status==Status::object?Deferred::Kind::object:
                        hit.status==Status::floor?Deferred::Kind::floor:Deferred::Kind::room;
        const bool decline=refused(s,hit,item);
        const bool soap=floorSoap(s,hit,item);
        std::string label;
        if(kind==Deferred::Kind::object){
            const auto row=matchClickAction(
                DiagnosticActionQuery::collect(s,hit.room,DiagnosticActionQuery::Source::doorPreview),
                hit.object,item);
            if(row)label=row->label;
            else if(decline)label={};
            else if(item.empty() && s.prepareLook(hit.room,hit.object,hit.incarnation))
                label="Look at "+hit.object;
            else if(sameRoom && item.empty()){
                const auto& rooms=s.data().active()->layout.rooms;
                const auto room=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){return r.name==hit.room;});
                // A click on a door in the arrival room is an ordinary
                // use, not a use-with or an arbitrary room route.
                if(room==rooms.end() || !s.prepareDoor(*room,hit.object,false))return rejected;
                label="Use door "+hit.object;
            }else return rejected;
        }else if(!item.empty() && !decline && !soap)return rejected;
        bool reverse=false;
        try {
            reverse=reverseWins(s,hit.room);
            if(!reverse && !sameRoom && path(s,routeTarget(hit,decline),post,soap).empty())return rejected;
        }catch(const std::exception&){return rejected;}
        s.doorPointer_.emplace(Deferred{kind,hit.room,hit.object,std::string(item),
            {hit.local.x,hit.local.y},hit.incarnation,pace,reverse,{hit.hotspot.x,hit.hotspot.y}});
        return {kind==Deferred::Kind::object || decline || soap?Result::action:Result::walk,std::move(label)};
    }

    static DiagnosticPointerDispatch deliver(RunSession& s,const Hit& hit,std::string_view item,FloorPace pace){
        const auto* actor=s.actor();
        const auto* current=s.data().observedRoom();
        if(!actor || !actor->actor() || !current || actor->room()!=current->name)
            return {Result::unavailable,{}};
        if(hit.room!=actor->room())return remote(s,hit,item,pace);
        // Keep the accepted world winner, not a second hit-test at the
        // new camera position or a lower overlap at the release point.
        if(hit.status==Status::object){
            const auto row=diagnosticClickAction(s,hit.object,item);
            if(row){
                if(dispatchDiagnosticAction(s,*row,pace))return {Result::action,row->label};
            }else if(item.empty() && s.queueLook(hit.object,hit.incarnation,pace)){
                return {Result::action,"Look at "+hit.object};
            }else if(!item.empty() && s.queueRefusal(hit.object,hit.incarnation,item,pace)){
                return {Result::action,{}};
            }
        }else if(floorSoap(s,hit,item)){
            if(s.queueFloorSoap(item,{hit.hotspot.x,hit.hotspot.y},pace))return {Result::action,{}};
        }else if(refused(s,hit,item)){
            if(s.queueFloorRefusal(item,pace,false))return {Result::action,{}};
        }else if(hit.status==Status::floor && item.empty()){
            if(s.clickWalk({hit.local.x,0},pace))return {Result::walk,{}};
        }else if(hit.status==Status::roomGoto && item.empty()){
            // A room-only command retained while roomless ends at the
            // door exit if its goal is now the actual room.
            return {Result::walk,{}};
        }
        return {Result::no_action,{}};
    }

    static DiagnosticPointerDispatch deliverWithRetarget(RunSession& s,const Hit& hit,
                                        std::string_view item,FloorPace pace){
        const auto* actor=s.actor();
        if(!actor || (!actor->target() && !s.door_ && !s.look_))return deliver(s,hit,item,pace);
        DiagnosticPointerDispatch result{Result::no_action,{}};
        if(!s.replacePointerWalk([&]{
            result=deliver(s,hit,item,pace);
            return result.result==Result::walk || result.result==Result::action;
        }))return {Result::no_action,{}};
        return result;
    }

    static bool afterDoor(RunSession& s,const Deferred& click){
        if(!click.item.empty() && s.heldItem(click.item)<=0)return false;
        if(click.kind==Deferred::Kind::item)return s.startItem(click.item);
        if(click.kind==Deferred::Kind::object){
            const auto records=s.drawRecords();
            if(std::none_of(records.begin(),records.end(),[&](const auto& r){
                return r.active && r.name==click.object && r.room==click.room &&
                       r.incarnation==click.incarnation;
            }))return false;
        }
        const auto result=deliver(s,hitOf(click),click.item,click.pace).result;
        return result==Result::walk || result==Result::action;
    }
    static Hit hitOf(const Deferred& click){
        return {click.kind==Deferred::Kind::object?Status::object:
                click.kind==Deferred::Kind::floor?Status::floor:Status::roomGoto,
                click.room,click.object,{click.local.x,click.local.y},
                {click.hotspot.x,click.hotspot.y},click.incarnation};
    }
    // The order that made Woody leave resumes first, so a newer one interrupts
    // it with its usual sound. A newer order that no longer holds leaves it be.
    static bool afterLeave(RunSession& s,const Deferred& click){
        const auto* old=click.replaces.get();
        const bool sounds=old && audible(s,hitOf(*old),old->item);
        if(!afterDoor(s,click))return old && afterDoor(s,*old);
        if(sounds)s.recordPointerRejection();
        return true;
    }

    // All three original world receivers keep one message when a
    // protected queue prefix rejects priority 1. No UI/invalid pixel
    // overwrites this scope, and for this branch no door may be held.
    static DiagnosticPointerDispatch deferProtected(RunSession& s,const Hit& hit,
                                        std::string_view item,FloorPace pace){
        const auto kind=hit.status==Status::object?Deferred::Kind::object:
                        hit.status==Status::floor?Deferred::Kind::floor:Deferred::Kind::room;
        const bool decline=refused(s,hit,item);
        const bool soap=floorSoap(s,hit,item);
        if((!item.empty() && ((kind!=Deferred::Kind::object && !decline && !soap) || s.heldItem(item)<=0)) ||
           (pace==FloorPace::sneak && !s.actor_->canSneak()))return {Result::no_action,{}};
        s.protectedPointer_.emplace(Deferred{kind,hit.room,hit.object,std::string(item),
            {hit.local.x,hit.local.y},hit.incarnation,pace,false,{hit.hotspot.x,hit.hotspot.y}});
        return {kind==Deferred::Kind::object || decline || soap?Result::action:Result::walk,{}};
    }

    // 475cc6: every order of an actor who uses an object starts with LeaveJob
    // (473ea0). The hideout itself has nothing left to do afterwards (43f860).
    static bool leaveFor(RunSession& s,Deferred click){
        const bool own=click.kind==Deferred::Kind::object && click.object==s.hideBinding_->approach().object;
        if(!s.useNamedHideout())return false;
        if(!own){
            click.running=true;
            s.protectedPointer_.emplace(std::move(click));
        }
        return true;
    }
    // Enter and Leave are protected Uses: the newest order waits (43fa50),
    // and is only resolved once Woody stands outside again.
    static DiagnosticPointerDispatch fromHideout(RunSession& s,const Hit& hit,std::string_view item,FloorPace pace){
        if((!item.empty() && s.heldItem(item)<=0) || (pace==FloorPace::sneak && !s.actor_->canSneak()))
            return {Result::no_action,{}};
        const auto kind=hit.status==Status::object?Deferred::Kind::object:
                        hit.status==Status::floor?Deferred::Kind::floor:Deferred::Kind::room;
        Deferred click{kind,hit.room,hit.object,std::string(item),
            {hit.local.x,hit.local.y},hit.incarnation,pace,false,{hit.hotspot.x,hit.hotspot.y}};
        if(s.hideJob_ || s.classicInstall_){
            if(const auto& last=s.protectedPointer_)
                click.replaces=last->running?std::make_shared<Deferred>(*last):last->replaces;
            s.protectedPointer_.emplace(std::move(click));
        }
        else if(!leaveFor(s,std::move(click)))return {Result::no_action,{}};
        return {kind==Deferred::Kind::object || !item.empty()?Result::action:Result::walk,{}};
    }

    static DiagnosticPointerDispatch dispatch(RunSession& s,const HostMedia& media,scene_media::PointI world,
                                               std::string_view item,WorldButton button){
        if(!media.boundTo(s))return {Result::unavailable,{}};
        const auto hit=media.worldPointerTarget(world,!item.empty());
        switch(hit.status){
        case Status::unavailable:return {Result::unavailable,{}};
        case Status::none:return {Result::no_action,{}};
        case Status::ambiguous:return {Result::ambiguous,{}};
        case Status::illegal:return {Result::illegal,{}};
        case Status::floor:case Status::object:case Status::roomGoto:break;
        }
        const auto pace=button==WorldButton::right?FloorPace::sneak:FloorPace::walk;
        if(s.hideBinding_ && s.actor_ && !s.terminalReport() &&
           (s.hidePhase()!=b84::motion::HidePhase::free || (s.hideJob_ && s.hideJob_->started)))
            return fromHideout(s,hit,item,pace);
        if(s.look_ && s.look_->childQueued && !s.dismissibleLook())return deferProtected(s,hit,item,pace);
        // 475223 -> protected Open; 47529d -> protected Transfer (including
        // take/surprise). The walk *to* the container is still replaceable.
        // Only project the regular stock GoToPos / UseObject paths here.
        const bool protectedBox=(s.arkJob_ && s.arkJob_->phase!=RunSession::ArkJobState::Phase::approach) ||
            (s.classicBox_ && s.classicBox_->child) || (s.routeBox_ && s.routeBox_->stage) ||
            // 43fd00's placement Use has the same {0,2} traits.
            (s.combineJob_ && s.combineJob_->started) ||
            // Also the tick after a walk has arrived and its Use has not begun.
            (s.classicInstall_ && (s.classicInstall_->started || !s.actor_->target()));
        if(protectedBox && !s.isPieDiagnostic()){
            if(hit.status==Status::object && item.empty()){
                const auto* def=s.bindings_?s.bindings_->exactObject(hit.object):nullptr;
                if(!def || (!(def->flags.size()==1 && def->flags.front()=="container") &&
                            !s.prepareLook(hit.room,hit.object,hit.incarnation)))
                    return {Result::no_action,{}};
            }
            return deferProtected(s,hit,item,pace);
        }
        return s.inDoorPair()?defer(s,hit,item,pace):deliverWithRetarget(s,hit,item,pace);
    }
};

// The caller has already mapped physical pixels to the client and applied
// camera.worldPoint. Never apply the camera again here or mutate inspectRoom.
inline DiagnosticPointerDispatch dispatchWorldPointer(RunSession& s,const HostMedia& media,
        scene_media::PointI world,std::string_view selectedItem={},WorldButton button=WorldButton::left){
    return WorldPointer::dispatch(s,media,world,selectedItem,button);
}
}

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

    // 475940 (point) / 475a40 (room). Compute one ordered list of rooms
    // using the live 0x20 flags, not proximity, room names or a guessed BFS.
    static std::vector<std::string> path(const RunSession& s,const Hit& hit,const ActorLab& actor){
        namespace rt=b84::routing;
        const auto& layout=s.data().active()->layout;
        const auto raw=s.data().levelData().read(s.data().activeId()+"/objects.xml");
        const auto defs=nfh84::assets::parseObjectsXml(std::string(raw.begin(),raw.end()));
        rt::RoomGraph graph;
        std::optional<Point> point;
        for(const auto& room:layout.rooms){
            graph.addRoom(room.name);
            if(room.name==hit.room && hit.status==Status::floor)
                point=b84::motion::projectRoomClick({{room.path1.x,room.path1.y},{room.path2.x,room.path2.y}},
                                                    {hit.local.x,0});
            for(const auto& p:room.placements){
                if(p.kind!=nfh84::config::Placement::Kind::door)continue;
                const auto flags=s.liveDoors_->flags(p.name,room.name);
                const auto at=b84::motion::resolveAuthoredApproach(layout,defs,p.name,"woody").approach;
                if(!flags || !at || at->room!=room.name)continue;
                const auto id=graph.addDoor(p.name,at->anchor,*flags);
                if(at->named_offset)graph.setHotspot(id,"woody",*at->named_offset);
            }
        }
        if(hit.status==Status::object){
            const auto reach=s.authoredReach(hit.object,"woody");
            if(!reach || !reach->approach || reach->approach->room!=hit.room)return {};
            point=reach->approach->contact;
        }
        const auto goal=graph.findRoom(hit.room);
        if(!goal)return {};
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

    static DiagnosticPointerDispatch remote(RunSession& s,const Hit& hit,
                                             std::string_view item,FloorPace pace){
        const DiagnosticPointerDispatch rejected{Result::no_action,{}};
        if(!s.liveDoors_ || !s.walker_ || s.walker_->jobs.size()!=0 || s.commandPending() ||
           s.pointerRoute_ || s.actor_->target())return rejected;
        const auto row=hit.status==Status::object?
            diagnosticRemoteClickAction(s,hit.room,hit.object,item):std::nullopt;
        if(hit.status==Status::object && !row)return rejected;
        if(hit.status!=Status::object && !item.empty())return rejected;
        RunSession::PointerRoute route;
        try {route.rooms=path(s,hit,*s.actor_);}catch(const std::exception&){return rejected;}
        if(route.rooms.empty())return rejected;
        route.pace=pace;
        if(hit.status==Status::floor)route.floor=Point{hit.local.x,0};
        if(row){
            route.object=row->target;
            route.item=row->item;
            route.incarnation=hit.incarnation;
        }
        if(!s.routeToAdjacentRoom(route.rooms[1],pace))return rejected;
        s.pointerRoute_.emplace(std::move(route));
        return row?DiagnosticPointerDispatch{Result::action,row->label}:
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
        std::string label;
        if(kind==Deferred::Kind::object){
            const auto row=matchClickAction(DiagnosticActionQuery::collect(s,hit.room,true),hit.object,item);
            if(row)label=row->label;
            else if(sameRoom && item.empty()){
                const auto& rooms=s.data().active()->layout.rooms;
                const auto room=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){return r.name==hit.room;});
                // A click on a door in the arrival room is an ordinary
                // use, not a use-with or an arbitrary room route.
                if(room==rooms.end() || !s.prepareDoor(*room,hit.object,false))return rejected;
                label="Use door "+hit.object;
            }else return rejected;
        }else if(!item.empty() || (sameRoom && kind==Deferred::Kind::room))return rejected;
        if(!sameRoom){
            try {if(path(s,hit,post).empty())return rejected;}
            catch(const std::exception&){return rejected;}
        }
        s.doorPointer_.emplace(Deferred{kind,hit.room,hit.object,std::string(item),
            {hit.local.x,hit.local.y},hit.incarnation,pace});
        return {kind==Deferred::Kind::object?Result::action:Result::walk,std::move(label)};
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
            if(row && dispatchDiagnosticAction(s,*row,pace))return {Result::action,row->label};
        }else if(hit.status==Status::floor && item.empty()){
            if(s.clickWalk({hit.local.x,0},pace))return {Result::walk,{}};
        }
        return {Result::no_action,{}};
    }

    static bool afterDoor(RunSession& s,const Deferred& click){
        if(!click.item.empty() && s.heldItem(click.item)<=0)return false;
        if(click.kind==Deferred::Kind::object){
            const auto records=s.drawRecords();
            if(std::none_of(records.begin(),records.end(),[&](const auto& r){
                return r.active && r.name==click.object && r.room==click.room &&
                       r.incarnation==click.incarnation;
            }))return false;
        }
        const Hit target{click.kind==Deferred::Kind::object?Status::object:
                         click.kind==Deferred::Kind::floor?Status::floor:Status::roomGoto,
                         click.room,click.object,{click.local.x,click.local.y},{},click.incarnation};
        const auto result=deliver(s,target,click.item,click.pace).result;
        return result==Result::walk || result==Result::action;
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
        return s.door_?defer(s,hit,item,pace):deliver(s,hit,item,pace);
    }
};

// The caller has already mapped physical pixels to the client and applied
// camera.worldPoint. Never apply the camera again here or mutate inspectRoom.
inline DiagnosticPointerDispatch dispatchWorldPointer(RunSession& s,const HostMedia& media,
        scene_media::PointI world,std::string_view selectedItem={},WorldButton button=WorldButton::left){
    return WorldPointer::dispatch(s,media,world,selectedItem,button);
}
}

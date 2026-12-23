#pragma once
// Extra level actors that walk the player's own neighbor_path.json from
// data/modloader.bnd. This is the SecondNeighbor mod's format, not a part of
// the original game.exe; the stock Neighbor keeps his native script.
#include "json_reader.hpp"
#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_jobs/walk_room_noise.hpp"
#include "../rebuild_loader/level_config.hpp"
#include "../rebuild_motion/interaction_reach.hpp"
#include "../rebuild_motion/speed_assets.hpp"
#include "../rebuild_start/live_action_duration.hpp"
#include "../rebuild_tick/world_tick.hpp"
#include "../rebuild_host/door_pair.hpp"
#include <algorithm>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace nfh::rebuild::modpath {
namespace jt=b84::rebuild::timing;
namespace mo=b84::motion;
using Json=NeighborJson::Value;
using JsonType=NeighborJson::Type;

// Supported subset. Anything else refuses that one actor with a reason; it is
// never skipped silently, because the rest of the route would then be wrong.
struct Step {
    enum class Kind { approach, use } kind;
    std::string object,action;
};
struct Path { std::string name; std::vector<Step> steps; std::optional<std::string> next; };
struct Route { std::string actor,start; bool loop=true; std::vector<Path> paths; };

inline const Json* member(const Json& value,const char* key) {
    const auto it=value.object.find(key);
    return it==value.object.end()?nullptr:&it->second;
}
inline std::string text(const Json* value,const std::string& where) {
    if(!value || value->type!=JsonType::String || value->text.empty())throw std::runtime_error(where+": expected a name");
    return value->text;
}
inline bool flag(const Json* value,bool fallback,const std::string& where) {
    if(!value)return fallback;
    if(value->type!=JsonType::Bool)throw std::runtime_error(where+": expected true or false");
    return value->text=="true";
}
inline void onlyKeys(const Json& value,std::initializer_list<const char*> keys,const std::string& where) {
    if(value.type!=JsonType::Object)throw std::runtime_error(where+": expected an object");
    for(const auto& item:value.object)
        if(std::none_of(keys.begin(),keys.end(),[&](const char* k){return item.first==k;}))
            throw std::runtime_error(where+": '"+item.first+"' is not supported by the rebuild yet");
}
inline void addStep(const Json& value,const std::string& where,std::vector<Step>& out) {
    if(value.type!=JsonType::Object || !member(value,"do"))
        throw std::runtime_error(where+": conditions are not supported by the rebuild yet");
    const auto op=text(member(value,"do"),where+".do");
    if(op=="approach" || op=="walk_to" || op=="step_to"){
        onlyKeys(value,{"do","object","enter","note"},where);
        if(flag(member(value,"enter"),op!="step_to",where+".enter"))
            throw std::runtime_error(where+": entering an object is not supported by the rebuild yet");
        out.push_back({Step::Kind::approach,text(member(value,"object"),where+".object"),{}});
    } else if(op=="use" || op=="act"){
        const bool alias=op=="act" && member(value,"anim");
        onlyKeys(value,{"do","object","action","actions","anim","note"},where);
        if(text(member(value,"object"),where+".object")!="self")
            throw std::runtime_error(where+": only object \"self\" can be used by the rebuild yet");
        if(const auto* many=member(value,"actions")){
            if(many->type!=JsonType::Array || many->array.empty() || member(value,"action") || alias)
                throw std::runtime_error(where+".actions: expected a list of names");
            for(const auto& one:many->array)out.push_back({Step::Kind::use,"self",text(&one,where+".actions")});
        } else out.push_back({Step::Kind::use,"self",text(member(value,alias?"anim":"action"),where+".action")});
    } else throw std::runtime_error(where+": step '"+op+"' is not supported by the rebuild yet");
}
inline Route readRoute(const Json& actor,const std::string& name) {
    Route out;
    out.actor=name;
    onlyKeys(actor,{"actor","start","loop","paths","note"},name);
    out.loop=flag(member(actor,"loop"),true,name+".loop");
    const auto* paths=member(actor,"paths");
    if(!paths || paths->type!=JsonType::Array || paths->array.empty())throw std::runtime_error(name+": no paths");
    for(const auto& value:paths->array){
        onlyKeys(value,{"name","state","steps","next","note"},name+".paths");
        Path path;
        path.name=text(member(value,"name"),name+".paths.name");
        if(std::any_of(out.paths.begin(),out.paths.end(),[&](const auto& p){return p.name==path.name;}))
            throw std::runtime_error(name+": two paths are named "+path.name);
        const auto where=name+"."+path.name;
        const auto* steps=member(value,"steps");
        if(!steps || steps->type!=JsonType::Array)throw std::runtime_error(where+": expected steps");
        for(const auto& step:steps->array)addStep(step,where,path.steps);
        if(const auto* next=member(value,"next");next && next->type!=JsonType::Null){
            if(next->type==JsonType::Object)onlyKeys(*next,{"go","checkpoint","resume","note"},where+".next");
            path.next=text(next->type==JsonType::Object?member(*next,"go"):next,where+".next");
        }
        out.paths.push_back(std::move(path));
    }
    out.start=member(actor,"start")?text(member(actor,"start"),name+".start"):out.paths.front().name;
    const auto known=[&](const std::string& key){
        return std::any_of(out.paths.begin(),out.paths.end(),[&](const auto& p){return p.name==key;});
    };
    if(!known(out.start))throw std::runtime_error(name+": no path named "+out.start);
    for(const auto& path:out.paths)if(path.next && !known(*path.next))
        throw std::runtime_error(name+"."+path.name+": no path named "+*path.next);
    return out;
}

// One placed actor. Jobs keep plain pointers: the world queue is cleared before
// the owner is destroyed, like every other stock host here.
class Actor {
public:
    struct Leg { Step::Kind kind; b84::routing::Point goal{}; jt::ResolvedAction action{}; };
    struct Scene {
        const nfh84::config::Layout& layout;
        const nfh84::assets::ObjectIndex& generic;
        const nfh84::assets::ObjectIndex& local;
        const nfh84::assets::AnimationIndex& genericAnims;
        const nfh84::assets::AnimationIndex& localAnims;
    };
    Actor(jt::EntityId id,const Route* route,const nfh84::config::Room& room,
          const nfh84::config::Placement& place,const Scene& scene,b84::rebuild::ScriptQueue* scripts)
        : id_(id),room_(room.name),path_{{room.path1.x,room.path1.y},{room.path2.x,room.path2.y}},layer_(place.layer),
          scripts_(scripts) {
        const auto first=nfh84::config::initializeRoomPlacement(place);
        actor_.location={place.name,b84::routing::RoomId{0},{first.position.x,first.position.y}};
        actor_.animation=first.animation;
        visible_=first.visible;
        if(route)bind(*route,scene);
    }
    Actor(const Actor&)=delete;
    Actor& operator=(const Actor&)=delete;

    jt::EntityId id() const noexcept {return id_;}
    const std::string& name() const noexcept {return actor_.location.name;}
    const std::string& room() const noexcept {return room_;}
    b84::routing::Point position() const noexcept {return actor_.location.position;}
    const std::string& animation() const noexcept {return actor_.animation;}
    std::int32_t layer() const noexcept {return layer_;}
    bool visible() const noexcept {return visible_;}
    bool routed() const noexcept {return !paths_.empty();}
    std::string_view activePath() const noexcept {return active_;}
    void setAnimation(std::string pose) {actor_.animation=std::move(pose);}
    b84::rebuild::tick::WorldTick::ActorRef schedule() {
        auto out=std::make_shared<b84::rebuild::tick::TickActor>(id_);
        if(routed())out->jobs.push(std::make_shared<Script>(*this));
        return out;
    }
private:
    struct BoundPath { std::string name; std::vector<Leg> legs; std::size_t next; };
    static constexpr std::size_t finished=static_cast<std::size_t>(-1);
    static jt::Name wide(std::string_view s) {return std::u16string(s.begin(),s.end());}

    class Walk final : public jt::ActorJob {
    public:
        Walk(Actor& owner,b84::routing::Point goal):ActorJob({1,2}),owner_(owner),step_{goal},noise_(owner.scripts_){}
        jt::Step run(jt::ActorJobQueue&,jt::TimingHost& host) override {
            const auto tick=mo::tickWalkStep(owner_.actor_,step_,owner_.path_,owner_.speeds_);
            if(tick.move_animation)host.emit_animation({wide(owner_.name()),wide(tick.move_animation->name),tick.move_animation->frame});
            if(tick.noise)noise_.publish(owner_.room_,*tick.noise);
            if(tick.idle_animation)host.emit_animation({wide(owner_.name()),wide(tick.idle_animation->name),tick.idle_animation->frame});
            return tick.status==mo::StepStatus::arrived?jt::Step::complete:jt::Step::running;
        }
    private:
        Actor& owner_;
        mo::WalkStep step_;
        b84::rebuild::WalkRoomNoise noise_;
    };
    // The mod queues one path as one native sequence, and reads the next path
    // only after the whole sequence retired.
    class Batch final : public jt::ActorJob {
    public:
        Batch(Actor& owner,const std::vector<Leg>& legs):ActorJob({0,1}),owner_(owner),legs_(legs){}
        jt::Step run(jt::ActorJobQueue& queue,jt::TimingHost&) override {
            if(next_==legs_.size())return jt::Step::complete;
            queue.push(owner_.make(legs_[next_++]));
            return jt::Step::running;
        }
    private:
        Actor& owner_;
        const std::vector<Leg>& legs_;
        std::size_t next_=0;
    };
    class Script final : public jt::ActorJob {
    public:
        explicit Script(Actor& owner):ActorJob({0,1}),owner_(owner),at_(owner.start_){}
        jt::Step run(jt::ActorJobQueue& queue,jt::TimingHost&) override {
            if(at_==finished){owner_.active_.clear();return jt::Step::complete;}
            const auto& path=owner_.paths_[at_];
            owner_.active_=path.name;
            at_=path.next;
            if(!path.legs.empty())queue.push(std::make_shared<Batch>(owner_,path.legs));
            return jt::Step::running;
        }
    private:
        Actor& owner_;
        std::size_t at_;
    };
    jt::ActorJobQueue::Job make(const Leg& leg) {
        if(leg.kind==Step::Kind::approach)return std::make_shared<Walk>(*this,leg.goal);
        const jt::ResolvedUsePhase phase{{leg.action},std::nullopt};
        return std::make_shared<jt::UseTimingJob>(id_,0,false,jt::JobTraits{0,2},[phase](bool){return phase;});
    }
    void bind(const Route& route,const Scene& scene) {
        const auto* own=scene.local.object(name());
        const auto& index=own?scene.local:scene.generic;
        if(!own)own=scene.generic.object(name());
        const auto speeds=mo::bindActorSpeeds(index,name());
        if(!own || !own->gfxKey || !speeds)throw std::runtime_error(name()+": no actor definition with speeds in objects.xml");
        speeds_=speeds->table;
        // XmlAliases.h of the mod: an extra neighbor without a hotspot or
        // action of his own takes the one written for "neighbor".
        const std::string spare=own->gfxKey=="neighbor"?"neighbor":name();
        const auto contact=[&](const std::string& object){
            for(const auto* defs:{&scene.local,&scene.generic}){
                if(!defs->object(object))continue;
                auto found=mo::resolveAuthoredApproach(scene.layout,*defs,object,name());
                if(found.approach && !found.approach->named_offset)
                    found=mo::resolveAuthoredApproach(scene.layout,*defs,object,spare);
                if(!found.approach)break;
                if(found.approach->room!=room_)
                    throw std::runtime_error(name()+": "+object+" is in "+found.approach->room+
                                             "; walking to another room is not supported by the rebuild yet");
                return found.approach->contact;
            }
            throw std::runtime_error(name()+": object "+object+" is not placed in the level");
        };
        std::vector<BoundPath> bound;
        for(const auto& path:route.paths){
            BoundPath out{path.name,{},finished};
            for(const auto& step:path.steps){
                Leg leg{step.kind};
                if(step.kind==Step::Kind::approach)leg.goal=contact(step.object);
                if(step.kind==Step::Kind::use){
                    const auto* action=own->uniqueAction(step.action,name());
                    if(!action)action=own->uniqueAction(step.action,spare);
                    if(!action)throw std::runtime_error(name()+": no action "+step.action+" in objects.xml");
                    const auto ticks=b84::rebuild::startup::resolve_live_action_duration(*action,*own->gfxKey,*own->gfxKey,
                                                                                       scene.genericAnims,scene.localAnims);
                    auto quiet=bindQuietAction(*action,id_,ticks);
                    if(!quiet)throw std::runtime_error(name()+": action "+step.action+" has no usable animation");
                    leg.action=std::move(*quiet);
                }
                out.legs.push_back(std::move(leg));
            }
            bound.push_back(std::move(out));
        }
        const auto find=[&](const std::string& key){
            return static_cast<std::size_t>(std::find_if(bound.begin(),bound.end(),[&](const auto& p){return p.name==key;})-bound.begin());
        };
        for(std::size_t i=0;i<bound.size();++i)
            bound[i].next=route.paths[i].next?find(*route.paths[i].next):i+1<bound.size()?i+1:route.loop?0:finished;
        start_=find(route.start);
        paths_=std::move(bound);
    }

    jt::EntityId id_;
    std::string room_;
    mo::RoomWalkPath path_;
    std::int32_t layer_;
    b84::rebuild::ScriptQueue* scripts_;
    mo::Actor actor_;
    mo::SpeedTable speeds_;
    bool visible_=true;
    std::vector<BoundPath> paths_;
    std::size_t start_=0;
    std::string active_;
};

struct Cast { std::vector<std::unique_ptr<Actor>> actors; std::vector<std::string> notes; };

// Every actor placed in level.xml besides Woody and the stock Neighbor. An
// unreadable file or route leaves the actor standing where the level put him.
inline Cast bindCast(const std::string& levelId,const std::string& json,const Actor::Scene& scene,
                     b84::rebuild::ScriptQueue* scripts,jt::EntityId firstId) {
    Cast out;
    Json file;
    std::string error;
    const Json* rows=nullptr;
    if(!NeighborJson::parse(json,file,error))out.notes.push_back("neighbor_path.json: "+error);
    else if(const auto* level=member(file,"level");level && level->text!=levelId)
        out.notes.push_back("neighbor_path.json: written for "+level->text);
    else if(!(rows=member(file,"actors")) || rows->type!=JsonType::Array){
        rows=nullptr;
        out.notes.push_back("neighbor_path.json: no actors");
    }
    std::vector<std::string> placed;
    for(const auto& room:scene.layout.rooms)for(const auto& p:room.placements){
        if(p.kind!=nfh84::config::Placement::Kind::actor || p.name=="woody" || p.name=="neighbor")continue;
        std::optional<Route> route;
        if(rows)try {
            for(const auto& row:rows->array)if(const auto* who=member(row,"actor");who && who->text==p.name){
                if(route)throw std::runtime_error(p.name+": listed twice");
                route=readRoute(row,p.name);
            }
        } catch(const std::exception& e){route.reset();out.notes.push_back(e.what());}
        const auto id=static_cast<jt::EntityId>(firstId+out.actors.size());
        try {out.actors.push_back(std::make_unique<Actor>(id,route?&*route:nullptr,room,p,scene,scripts));}
        catch(const std::exception& e){
            out.notes.push_back(e.what());
            out.actors.push_back(std::make_unique<Actor>(id,nullptr,room,p,scene,scripts));
        }
        placed.push_back(p.name);
    }
    if(rows)for(const auto& row:rows->array){
        const auto* who=member(row,"actor");
        if(who && who->text!="neighbor" && std::find(placed.begin(),placed.end(),who->text)==placed.end())
            out.notes.push_back(who->text+": has a route, but level.xml does not place this actor");
    }
    return out;
}
}

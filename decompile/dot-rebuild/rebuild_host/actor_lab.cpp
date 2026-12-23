#include "actor_lab.hpp"
#include <algorithm>
#include <map>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nfh::rebuild {
namespace {
std::string asText(const bnd::Bytes& data){return {data.begin(),data.end()};}
using Scope=std::shared_ptr<const nfh84::assets::ObjectIndex>;
// Every door a click or a tick considers builds an ActorLab, and parsing these
// two files each time costs ~3 ms. Equal bytes give the same definitions.
Scope parsed(const std::string& path,bnd::Bytes bytes) {
    static thread_local std::map<std::string,std::pair<bnd::Bytes,Scope>> cache;
    auto& slot=cache[path];
    if(!slot.second || slot.first!=bytes) {
        slot.second=std::make_shared<const nfh84::assets::ObjectIndex>(nfh84::assets::parseObjectsXml(asText(bytes)));
        slot.first=std::move(bytes);
    }
    return slot.second;
}
std::vector<Scope> readScopes(const bnd::Archive& archive,const std::string& stage) {
    if(stage.empty()||stage.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")!=std::string::npos)
        throw std::invalid_argument("invalid scope for native actor definitions");
    std::vector<Scope> scopes;
    const auto add=[&](const std::string& path){
        try {
            scopes.push_back(parsed(path,archive.read(path)));
        } catch(const std::out_of_range&) {
            // Archive entry missing. A malformed present scope must fail closed.
        }
    };
    add("generic/objects.xml");
    if(stage!="generic")add(stage+"/objects.xml");
    return scopes;
}
b84::routing::Point point(nfh84::config::Point x) noexcept { return {x.x,x.y}; }
}

ActorLab::ActorLab(const bnd::Archive& archive,const std::string& stage,
                   const nfh84::config::Layout& layout,std::string_view id,
                   const std::optional<ObservedActorPose>& observed) {
    const nfh84::config::Room* room=nullptr;
    const nfh84::config::Placement* spawn=nullptr;
    std::size_t roomIdx=0;
    for(std::size_t i=0;i<layout.rooms.size();++i) {
        const auto& r=layout.rooms[i];
        for(const auto& def:r.placements) if(def.kind==nfh84::config::Placement::Kind::actor && def.name==id) {
            if(spawn){status_=ActorBindStatus::ambiguous_placement;return;}
            room=&r;spawn=&def;roomIdx=i;
        }
    }
    if(!spawn)return;
    b84::routing::Point start{};
    std::string animation;
    if(observed){
        room=nullptr;
        for(std::size_t i=0;i<layout.rooms.size();++i) if(layout.rooms[i].name==observed->room) {
            room=&layout.rooms[i];roomIdx=i;break;
        }
        if(!room || observed->animation.empty()){status_=ActorBindStatus::no_pose;return;}
        start=observed->position;
        animation=observed->animation;
    } else {
        if(!spawn->position||!spawn->animation){status_=ActorBindStatus::no_pose;return;}
        start=point(*spawn->position);
        animation=*spawn->animation;
    }
    auto scopes=readScopes(archive,stage);
    std::optional<b84::motion::BoundActorSpeeds> selected;
    unsigned definitions=0;
    for(const auto& scope:scopes) {
        const auto* def=scope->object(id);
        // A level file may only add actions to the generic actor (Piano).
        if(!def || (def->speeds.empty() && std::any_of(scopes.begin(),scopes.end(),[&](const auto& other){
            const auto* full=other->object(id);
            return full && !full->speeds.empty();
        })))continue;
        if(++definitions>1){status_=ActorBindStatus::ambiguous_definition;return;}
        selected=b84::motion::bindActorSpeeds(*scope,id);
    }
    if(!selected){status_=ActorBindStatus::no_definition;return;}
    // The verified normal walk patterns cover both axes. Prefer exposing
    // missing speed records over moving with guessed defaults.
    for(const char* anim:{"mg0","mg1","mg2","mg3"}) {
        const auto speed=selected->table.lookup(anim);
        if(!speed||speed->speed<=0){status_=ActorBindStatus::unknown_speeds;return;}
    }
    b84::motion::Actor actor{{std::string(id),{roomIdx},start},
                             b84::motion::MoveMode::normal,std::move(animation),false};
    live_.emplace(Live{std::move(actor),room->name,{point(room->path1),point(room->path2)},
                        std::move(selected->table),std::nullopt});
    status_=ActorBindStatus::ready;
}
bool ActorLab::canSneak() const {
    // Preflight before committing any child, even on an object click.
    if(!live_)return false;
    for(const auto* anim:{"sn0","sn1","sn2","sn3"}){
        const auto speed=live_->speeds.lookup(anim);
        if(!speed || speed->speed<=0)return false;
    }
    return true;
}
bool ActorLab::click(std::string_view name,b84::routing::Point roomLocal,FloorPace pace) {
    if(!live_||name!=live_->room || (pace==FloorPace::sneak && !canSneak()))return false;
    cancelFloorSneak();
    live_->pace=pace;
    live_->pending.emplace(b84::motion::WalkStep{b84::motion::projectRoomClick(live_->path,roomLocal)});
    return true;
}
void ActorLab::cancelFloorSneak() noexcept {
    if(!live_ || live_->pace!=FloorPace::sneak)return;
    live_->actor.mode=b84::motion::MoveMode::normal;
    live_->pace=FloorPace::walk;
    live_->pending.reset();
}
bool ActorLab::walkToContact(const b84::motion::AuthoredApproach& contact) {
    if(!live_ || live_->room!=contact.room || live_->pending)return false;
    live_->pending.emplace(b84::motion::WalkStep{contact.contact});
    return true;
}
bool ActorLab::setScheduledPose(std::string_view pose) {
    if(!live_ || live_->pending || pose.empty())return false;
    live_->actor.animation=pose;
    return true;
}
bool ActorLab::walkToEdge(std::string_view name,bool right) {
    if(!live_)return false;
    return click(name,right?live_->path.path2:live_->path.path1);
}
std::optional<b84::motion::MotionTick> ActorLab::step() {
    if(!live_||!live_->pending)return std::nullopt;
    // 0x472ec0: mode 1 starts with the job, not with the release.
    if(live_->pending->first_update && !live_->actor.paused && live_->pace==FloorPace::sneak)
        live_->actor.mode=b84::motion::MoveMode::sneak;
    auto result=b84::motion::tickWalkStep(live_->actor,*live_->pending,live_->path,live_->speeds);
    if(result.status==b84::motion::StepStatus::arrived ||
       result.status==b84::motion::StepStatus::missing_speed ||
       result.status==b84::motion::StepStatus::invalid_mode) {
        cancelFloorSneak(); // 0x472cb0: normal again, even on interruption.
        live_->pending.reset();
    }
    return result;
}
}

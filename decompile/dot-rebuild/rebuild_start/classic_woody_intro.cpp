#include "classic_woody_intro.hpp"
#include "../rebuild_jobs/walk_room_noise.hpp"
#include "live_action_duration.hpp"
#include "../rebuild_motion/speed_assets.hpp"

#include <algorithm>
#include <map>
#include <set>

namespace nfh::b84::rebuild::startup {
namespace starts = nfh84::assets;
namespace conf = nfh84::config;
namespace mo = nfh::b84::motion;
namespace {

std::string read(const nfh::bnd::Archive& archive,const std::string& path) {
    const auto data=archive.read(path);
    return {data.begin(),data.end()};
}
timed::Name name(std::string_view s) { return std::u16string(s.begin(),s.end()); }
std::string narrow(const timed::Name& s) { return s?std::string(s->begin(),s->end()):std::string{}; }

timed::Name optionalName(const std::optional<std::string>& s) { return s ? name(std::string_view(*s)) : timed::Name{}; }

// Woody can take a door whose actions are plain: a known length, no message to
// another actor. Whatever poses the level names are the ones played.
bool plain(const starts::ActionDef* a) {
    return a && a->explicitTicks && *a->explicitTicks>=0 && !a->behavior && !a->behaviorActor;
}
timed::ResolvedAction resolved(const starts::ActionDef& a) {
    timed::ResolvedAction action{};
    action.actor_begin=optionalName(a.actorBegin);
    action.actor_after=optionalName(a.actorAfter);
    action.object_begin=optionalName(a.objectBegin);
    action.object_after=optionalName(a.objectAfter);
    action.duration=*a.explicitTicks;
    return action;
}

} // namespace

struct ClassicWoodyIntro::State {
    struct Leg {
        mo::AuthoredDoorLeg doors;
        mo::RoomWalkPath path; // the floor of the departure room
        timed::ResolvedAction enter, leave;
    };
    ClassicIntroSnapshot current;
    std::vector<Leg> legs; // the way to 'anc'; empty when Woody is there already
    std::size_t leg=0;
    mo::Actor walker;
    mo::SpeedTable speeds;
    std::int32_t startTicks=0;
    bool installed=false,silent=false;
};

std::optional<ClassicWoodyIntro> ClassicWoodyIntro::bind(const nfh::bnd::Archive& archive,std::string_view stage,
                                                         std::string* why) {
    const auto refuse=[&](std::string text)->std::optional<ClassicWoodyIntro>{
        if(why)*why="Woody's entrance: "+std::move(text);
        return {};
    };
    if(stage.substr(0,6)!="level_" && stage.substr(0,9)!="tutorial_")return refuse("not a level");
    // 0x43a0f3: the first lesson starts in the kitchen it is about.
    const std::string goal=stage=="tutorial_1"?"kit":"anc";
    try {
        const auto prefix=std::string(stage)+"/";
        auto layout=conf::parseLayout(read(archive,prefix+"level.xml"));
        conf::dropRepeatedPlacements(layout);
        conf::fillPositions(layout);
        const auto generic=starts::parseAnimsXml(read(archive,"generic/anims.xml"));
        const auto local=starts::parseAnimsXml(read(archive,prefix+"anims.xml"));
        auto objects=starts::overlay(starts::parseObjectsXml(read(archive,"generic/objects.xml")),
                                     starts::parseObjectsXml(read(archive,prefix+"objects.xml")));
        resolve_door_ticks(objects,[&]{return std::pair{generic,local};});
        const auto* woody=objects.object("woody");
        if(!woody || woody->kind!=starts::DefKind::actor || !woody->gfxKey)return refuse("no actor 'woody'");
        const auto* start=woody->uniqueAction("start","woody");
        if(!start || !start->actorBegin)return refuse("no action 'start'");
        const auto startTicks=resolve_live_action_duration(*start,*woody->gfxKey,std::nullopt,generic,local);
        if(!startTicks)return refuse("the clip of 'start' is missing");
        const auto speeds=mo::bindActorSpeeds(objects,"woody");
        if(!speeds || !speeds->table.lookup("mg1") || !speeds->table.lookup("mg3"))return refuse("no walking speeds");

        const conf::Room* home=nullptr;
        const conf::Placement* initial=nullptr;
        bool hall=false;
        for(const auto& room:layout.rooms) {
            hall=hall || room.name==goal;
            for(const auto& p:room.placements)if(p.name=="woody" && p.kind==conf::Placement::Kind::actor){
                if(initial)return refuse("placed twice");
                home=&room;initial=&p;
            }
        }
        // Peep's four rooms have names of their own; it has its own entrance.
        if(!hall)return refuse("no room '"+goal+"'");
        if(!initial)return refuse("Woody is not placed");
        const auto spawn=conf::initializeRoomPlacement(*initial);
        if(!spawn.visible)return refuse("Woody is hidden");

        auto result=std::make_shared<State>();
        result->silent=stage=="tutorial_3";
        result->current={home->name,{spawn.position.x,spawn.position.y},spawn.layer,name(spawn.animation),ClassicIntroPhase::placed};
        result->walker={{"woody",routing::RoomId{0},result->current.position},mo::MoveMode::normal,spawn.animation,false};
        result->speeds=speeds->table;
        result->startTicks=*startTicks;

        // 0x4716f0 sends him to 'anc' by the ordinary walk between rooms. With
        // no way there the walk ends at once and he starts where he stands.
        std::map<std::string,std::pair<std::int64_t,std::string>,std::less<>> best{{home->name,{0,""}}};
        std::map<std::string,State::Leg,std::less<>> into;
        std::set<std::string,std::less<>> done;
        while(home->name!=goal) {
            const conf::Room* next=nullptr;
            for(const auto& room:layout.rooms)if(const auto b=best.find(room.name);b!=best.end() && !done.count(room.name) &&
                (!next || b->second.first<best.find(next->name)->second.first))next=&room;
            if(!next || next->name==goal)break;
            done.insert(next->name);
            for(const auto& edge:next->edges) {
                const auto* in=objects.object(edge.doorIn);
                const auto* out=objects.object(edge.doorOut);
                const auto* enter=in?in->uniqueAction("enter","woody"):nullptr;
                const auto* leave=out?out->uniqueAction("leave","woody"):nullptr;
                const auto doors=mo::resolveAuthoredDoorGeometry(layout,objects,next->name,edge.target,"woody");
                if(!plain(enter) || !plain(leave) || !doors.leg || doors.leg->departure.name!=edge.doorIn)continue;
                const auto cost=best.find(next->name)->second.first+std::max<std::int64_t>(edge.cost,0);
                const auto old=best.find(edge.target);
                if(old!=best.end() && old->second.first<=cost)continue;
                best[edge.target]={cost,next->name};
                into.insert_or_assign(edge.target,State::Leg{*doors.leg,{{next->path1.x,next->path1.y},{next->path2.x,next->path2.y}},
                                                              resolved(*enter),resolved(*leave)});
            }
        }
        if(best.count(goal))for(std::string at=goal;at!=home->name;at=best.find(at)->second.second)
            result->legs.insert(result->legs.begin(),into.find(at)->second);
        return ClassicWoodyIntro(std::move(result));
    } catch(const std::exception& e) { return refuse(e.what()); }
}

const motion::AuthoredDoorLeg* ClassicWoodyIntro::transition() const noexcept {
    return state_->legs.empty()?nullptr:&state_->legs[std::min(state_->leg,state_->legs.size()-1)].doors;
}
ClassicIntroSnapshot ClassicWoodyIntro::snapshot() const { return state_->current; }

// Delegate Use semantics unchanged, but retain an accurate actor snapshot on
// both initial and resumed calls without assuming that UI owns the same pose.
class ClassicIntroUse final : public timed::ActorJob {
public:
    ClassicIntroUse(std::shared_ptr<ClassicWoodyIntro::State> s,timed::EntityId actor,
                    timed::ResolvedUsePhase phase,bool starting)
        : ActorJob({static_cast<std::uint8_t>(starting?0:1),2}), s_(std::move(s)),actor_(actor),starting_(starting),
          use_(actor,0,false,traits(),[phase=std::move(phase)](bool){return phase;}) {}
    timed::Step run(timed::ActorJobQueue& jobs,timed::TimingHost& host) override {
        if(starting_)s_->current.phase=ClassicIntroPhase::start_playing;
        const auto result=use_.run(jobs,host);
        s_->current.animation=host.animation(actor_);
        return result;
    }
private:
    std::shared_ptr<ClassicWoodyIntro::State> s_;
    timed::EntityId actor_;
    bool starting_;
    timed::UseTimingJob use_;
};

class ClassicIntroTravel final : public timed::ActorJob {
public:
    ClassicIntroTravel(std::shared_ptr<ClassicWoodyIntro::State> s,timed::EntityId id,ClassicIntroHooks hooks)
        : ActorJob({1,2}),s_(std::move(s)),id_(id),hooks_(std::move(hooks)), leg_(s_->legs[s_->leg]),walk_{leg_.doors.departure.approach},noise_(hooks_.scripts) {}
    ~ClassicIntroTravel() override {
        if(!finished_)s_->current.phase=ClassicIntroPhase::failed;
    }
    timed::Step run(timed::ActorJobQueue& jobs,timed::TimingHost& host) override {
        auto& current=s_->current;
        if(lease_) {
            if(leg_.leave.actor_after && host.animation(id_)!=leg_.leave.actor_after)return fail();
            current.room=leg_.doors.arrival.room; // paired Use retired; 0x4749a2 sets room
            current.phase=ClassicIntroPhase::arrived;
            lease_.reset();
            finished_=true;
            return timed::Step::complete;
        }
        const auto& from=leg_.doors.departure;
        const auto& dest=leg_.doors.arrival;
        const auto a=hooks_.flags(from.name,from.room);
        const auto b=hooks_.flags(dest.name,dest.room);
        if(!a || !b || !(*a&0x20u) || !(*b&0x20u) || current.room!=from.room ||
           host.animation(id_)!=current.animation)return fail();
        if(s_->walker.location.position!=walk_.target) {
            current.phase=ClassicIntroPhase::approaching;
            const auto prior=current.position;
            const auto receipt=mo::tickWalkStep(s_->walker,walk_,leg_.path,s_->speeds);
            if(receipt.status!=mo::StepStatus::moving && receipt.status!=mo::StepStatus::arrived)return fail();
            if(receipt.move_animation)timed::play_animation_if_changed(host,id_,name(receipt.move_animation->name),receipt.move_animation->frame);
            if(receipt.noise){
                noise_.publish(from.room,*receipt.noise);
                if(hooks_.froWalkNoise)hooks_.froWalkNoise(id_,prior,*receipt.noise);
            }
            current.position=s_->walker.location.position;
            if(receipt.idle_animation)timed::play_animation_if_changed(host,id_,name(receipt.idle_animation->name),receipt.idle_animation->frame);
            current.animation=host.animation(id_);
            if(receipt.status!=mo::StepStatus::arrived)return timed::Step::running;
            noise_.clear();
        }
        // Native tests departure bit 8. The external reservation may choose
        // a stricter both-free policy; a blocked door never implies arrival.
        if(*a&8u) {current.phase=ClassicIntroPhase::waiting_for_door;return timed::Step::running;}
        const auto held=hooks_.reserve(leg_.doors,id_);
        if(!held) {current.phase=ClassicIntroPhase::waiting_for_door;return timed::Step::running;}
        if(!held->reservation || !held->departure || !held->arrival || held->departure==held->arrival ||
           held->departure==id_ || held->arrival==id_)return fail();
        timed::ResolvedUsePhase pair{{leg_.enter,leg_.leave}, {}};
        pair.entries[0].object=held->departure;
        pair.entries[1].object=held->arrival;
        auto use=std::make_shared<ClassicIntroUse>(s_,id_,pair,false);
        lease_=*held;
        current.room.reset();
        current.position=dest.exit;
        s_->walker.location.position=dest.exit;
        current.phase=ClassicIntroPhase::roomless;
        jobs.queue_and_run_immediately(std::move(use),host);
        return timed::Step::running;
    }
private:
    timed::Step fail() {
        finished_=true;
        lease_.reset();
        s_->current.phase=ClassicIntroPhase::failed;
        return timed::Step::complete;
    }
    std::shared_ptr<ClassicWoodyIntro::State> s_;
    timed::EntityId id_;
    ClassicIntroHooks hooks_;
    ClassicWoodyIntro::State::Leg leg_;
    mo::WalkStep walk_;
    WalkRoomNoise noise_;
    std::optional<ClassicDoorLease> lease_;
    bool finished_=false;
};

class ClassicIntroJob final : public timed::ActorJob {
public:
    ClassicIntroJob(std::shared_ptr<ClassicWoodyIntro::State> s,timed::EntityId id,ClassicIntroHooks hooks)
        : ActorJob({0,1}),s_(std::move(s)),id_(id),hooks_(std::move(hooks)) {}
    ~ClassicIntroJob() override {
        if(s_->current.phase!=ClassicIntroPhase::complete)s_->current.phase=ClassicIntroPhase::failed;
    }
    timed::Step run(timed::ActorJobQueue& jobs,timed::TimingHost& host) override {
        if(host.name(id_)!=timed::Name{u"woody"} || s_->current.phase==ClassicIntroPhase::failed)return timed::Step::complete;
        switch(node_++) {
        case 0: return timed::Step::running;
        case 1:
            s_->current.phase=s_->legs.empty()?ClassicIntroPhase::arrived:ClassicIntroPhase::route_queued;
            if(!s_->legs.empty())jobs.push(std::make_shared<ClassicIntroTravel>(s_,id_,hooks_));
            emit(Signal::start_route_request);
            if(hooks_.eventSfxEnabled==true)emit(Signal::event_sfx_5);
            // 0x471765 compares the world name against tutorial_3, whose
            // camera stays with the neighbor; elsewhere post byte zero.
            if(!s_->silent)emit(Signal::actor_message_4e7990_flag_0);
            return timed::Step::running;
        case 2: {
            if(s_->current.phase!=ClassicIntroPhase::arrived)return timed::Step::complete;
            if(s_->leg+1<s_->legs.size()) { // the next door on the way
                ++s_->leg;
                --node_;
                s_->walker.animation=narrow(host.animation(id_));
                s_->current.animation=host.animation(id_);
                jobs.push(std::make_shared<ClassicIntroTravel>(s_,id_,hooks_));
                return timed::Step::running;
            }
            auto action=timed::ResolvedAction{};
            action.object=id_;
            action.actor_begin=u"start";
            action.duration=s_->startTicks;
            jobs.push(std::make_shared<ClassicIntroUse>(s_,id_,timed::ResolvedUsePhase{{std::move(action)},{}},true));
            s_->current.phase=ClassicIntroPhase::start_queued;
            return timed::Step::running;
        }
        default:
            if(s_->current.phase!=ClassicIntroPhase::start_playing || host.animation(id_)!=timed::Name{u"start"})return timed::Step::complete;
            s_->current.phase=ClassicIntroPhase::complete;
            emit(Signal::normal_world_context);
            return timed::Step::complete;
        }
    }
private:
    void emit(Signal signal) const { if(hooks_.emit)hooks_.emit(signal,id_); }
    std::shared_ptr<ClassicWoodyIntro::State> s_;
    timed::EntityId id_;
    ClassicIntroHooks hooks_;
    unsigned node_=0;
};

bool ClassicWoodyIntro::install(timed::ActorJobQueue& jobs,timed::EntityId id,bool actorHasNoUsedObject,ClassicIntroHooks hooks) {
    if(!id || state_->installed || jobs.size()!=0 || !actorHasNoUsedObject || !hooks.flags || !hooks.reserve)return false;
    jobs.push(std::make_shared<ClassicIntroJob>(state_,id,std::move(hooks)));
    state_->installed=true;
    return true;
}

} // namespace nfh::b84::rebuild::startup

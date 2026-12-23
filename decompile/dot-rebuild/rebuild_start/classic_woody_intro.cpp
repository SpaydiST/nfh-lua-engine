#include "classic_woody_intro.hpp"
#include "../rebuild_jobs/walk_room_noise.hpp"
#include "live_action_duration.hpp"
#include "../rebuild_motion/speed_assets.hpp"

#include <algorithm>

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

bool ordinaryDoorAction(const starts::ActionDef& a,std::string_view action,std::int32_t ticks) {
    return a.explicitTicks==ticks && a.actorBegin=="inv" && a.objectBegin==(action=="enter"?"woody_enter":"woody_leave") &&
           a.objectAfter=="ms" && a.noise==0 && !a.behavior && !a.behaviorActor && !a.hasAlwaysAttribute &&
           (action=="enter" ? !a.actorAfter : a.actorAfter=="ms3");
}

timed::ResolvedAction doorAction(bool enter,std::int32_t duration,timed::EntityId id) {
    timed::ResolvedAction action{};
    action.object=id;
    action.actor_begin=u"inv";
    if(!enter)action.actor_after=u"ms3";
    action.object_begin=enter?u"woody_enter":u"woody_leave";
    action.object_after=u"ms";
    action.duration=duration;
    return action;
}

} // namespace

struct ClassicWoodyIntro::State {
    ClassicIntroSnapshot current;
    mo::AuthoredDoorLeg leg;
    mo::RoomWalkPath froPath;
    mo::Actor walker;
    mo::SpeedTable speeds;
    std::int32_t enterTicks=0, leaveTicks=0, startTicks=0;
    bool installed=false;
};

std::optional<ClassicWoodyIntro> ClassicWoodyIntro::bind(const nfh::bnd::Archive& archive,std::string_view stage) {
    const bool pie=stage=="level_pie";
    // The other stages share this entrance; everything below is checked
    // against their own level files, never assumed from the stage name.
    const bool classic=stage=="level_sofa" || stage=="level_mail" || pie;
    if(!classic && (stage.substr(0,6)!="level_" || stage=="level_peep"))return {};
    try {
        const auto prefix=std::string(stage)+"/";
        const auto layout=conf::parseLayout(read(archive,prefix+"level.xml"));
        if(classic?layout.alias!="level01":layout.alias.substr(0,5)!="level")return {};
        const auto common=starts::parseObjectsXml(read(archive,"generic/objects.xml"));
        auto episode=starts::parseObjectsXml(read(archive,prefix+"objects.xml"));
        const auto* woody=common.object("woody");
        if(!woody || woody->kind!=starts::DefKind::actor || woody->gfxKey!="woody")return {};
        // Piano adds one Woody action of its own; the entrance must stay generic.
        if(const auto* extra=episode.object("woody");extra && (classic || !extra->speeds.empty() || extra->uniqueAction("start","woody")))
            return {};
        const auto* start=woody->uniqueAction("start","woody");
        if(!start || start->actorBegin!="start" || start->actorAfter || start->objectBegin || start->objectAfter ||
           start->explicitTicks || (start->noise && *start->noise!=0) || start->behavior || start->behaviorActor ||
           start->hasAlwaysAttribute)return {};
        const auto defaultAnims=starts::parseAnimsXml(read(archive,"generic/anims.xml"));
        const auto localAnims=starts::parseAnimsXml(read(archive,prefix+"anims.xml"));
        if(!classic)resolve_door_ticks(episode,[&]{return std::pair{defaultAnims,localAnims};});
        const auto startTicks=resolve_live_action_duration(*start,"woody",std::nullopt,defaultAnims,localAnims);
        if(startTicks!=8)return {};

        const conf::Room* fro=nullptr;
        unsigned ancCount=0, woodyCount=0;
        const conf::Placement *initial=nullptr;
        bool departurePlacement=false, arrivalPlacement=false;
        for(const auto& room:layout.rooms) {
            if(room.name=="anc")++ancCount;
            if(room.name=="fro") {if(fro)return {}; fro=&room;}
            for(const auto& p:room.placements) {
                if(p.name=="woody") {
                    ++woodyCount;
                    if(room.name=="fro" && p.kind==conf::Placement::Kind::actor && p.position)initial=&p;
                }
                if(p.kind==conf::Placement::Kind::door &&
                   ((p.name=="fro/anc" && room.name=="fro") || (p.name=="anc/fro" && room.name=="anc"))) {
                    const auto placed=conf::initializeRoomPlacement(p);
                    if(pie && (placed.layer!=2 || placed.animation!="ms"))return {};
                    if(room.name=="fro")departurePlacement=placed.visible;
                    else arrivalPlacement=placed.visible;
                }
            }
        }
        if(!fro || !initial || ancCount!=1 || woodyCount!=1 || !departurePlacement || !arrivalPlacement ||
           fro->edges.size()!=1 || fro->edges[0].target!="anc" || fro->edges[0].doorIn!="fro/anc" ||
           fro->edges[0].doorOut!="anc/fro" || fro->path1.x!=50 || fro->path1.y!=218 ||
           fro->path2.y!=218)return {};
        const auto spawn=conf::initializeRoomPlacement(*initial);
        if(!spawn.visible || spawn.layer!=4 || spawn.position.x!=380 || spawn.position.y!=218 || spawn.animation!="ms2")return {};
        const auto door=mo::resolveAuthoredDoorGeometry(layout,episode,"fro","anc","woody");
        if(!door.leg || door.leg->departure.approach!=routing::Point{56,218} || door.leg->arrival.exit!=routing::Point{840,420} ||
           common.object("fro/anc") || common.object("anc/fro"))return {};
        const auto* enterDef=episode.object("fro/anc");
        const auto* leaveDef=episode.object("anc/fro");
        if(!enterDef || !leaveDef)return {};
        // Pie is an opt-in diagnostic, not a fourth catalog entry. Validate
        // its own anchors and clip keys; never fall back to another episode.
        if(pie) {
            if(fro->path2.x!=1840 || door.leg->link_cost!=1000 ||
               door.leg->departure.anchor!=routing::Point{-344,-202} ||
               door.leg->arrival.anchor!=routing::Point{288,0} ||
               enterDef->gfxKey!="doorleft" || leaveDef->gfxKey!="doorright")return {};
            const auto clip=[&](std::string_view key,std::string_view pose,starts::Playback mode) {
                const auto* a=defaultAnims.find(key,pose);
                return a && !localAnims.find(key,pose) && a->playback==mode && !a->frames.empty();
            };
            for(const auto* pose:{"ms2","mg3","ms3"})
                if(!clip("woody",pose,starts::Playback::loop))return {};
            if(!clip("doorleft","ms",starts::Playback::loop) ||
               !clip("doorright","ms",starts::Playback::loop) ||
               !clip("doorleft","woody_enter",starts::Playback::oneshot) ||
               !clip("doorright","woody_leave",starts::Playback::oneshot))return {};
        }
        const auto* enter=enterDef->uniqueAction("enter","woody");
        const auto* leave=leaveDef->uniqueAction("leave","woody");
        if(!enter || !leave || !ordinaryDoorAction(*enter,"enter",18) || !ordinaryDoorAction(*leave,"leave",23))return {};
        const auto speed=mo::bindActorSpeeds(common,"woody");
        if(!speed || !speed->incomplete.empty() ||
           std::count_if(woody->speeds.begin(),woody->speeds.end(),[](const auto& s){return s.animation=="mg3";})!=1)return {};
        const auto mg3=speed->table.lookup("mg3");
        if(!mg3 || mg3->speed!=17 || mg3->start!=12 || mg3->noise!=1)return {};

        auto result=std::make_shared<State>();
        result->current={"fro",{spawn.position.x,spawn.position.y},spawn.layer,name(spawn.animation),ClassicIntroPhase::placed};
        result->leg=*door.leg;
        result->froPath={{fro->path1.x,fro->path1.y},{fro->path2.x,fro->path2.y}};
        result->walker={{"woody",routing::RoomId{0},result->current.position},mo::MoveMode::normal,spawn.animation,false};
        result->speeds=speed->table;
        result->enterTicks=*enter->explicitTicks;
        result->leaveTicks=*leave->explicitTicks;
        result->startTicks=*startTicks;
        return ClassicWoodyIntro(std::move(result));
    } catch(const std::exception&) { return {}; }
}

const motion::AuthoredDoorLeg& ClassicWoodyIntro::transition() const noexcept { return state_->leg; }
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
        : ActorJob({1,2}),s_(std::move(s)),id_(id),hooks_(std::move(hooks)), walk_{s_->leg.departure.approach},noise_(hooks_.scripts) {}
    ~ClassicIntroTravel() override {
        if(!finished_)s_->current.phase=ClassicIntroPhase::failed;
    }
    timed::Step run(timed::ActorJobQueue& jobs,timed::TimingHost& host) override {
        auto& current=s_->current;
        if(lease_) {
            if(host.animation(id_)!=timed::Name{u"ms3"})return fail();
            current.room=s_->leg.arrival.room; // paired Use retired; 0x4749a2 sets room
            current.phase=ClassicIntroPhase::arrived;
            lease_.reset();
            finished_=true;
            return timed::Step::complete;
        }
        const auto& from=s_->leg.departure;
        const auto& dest=s_->leg.arrival;
        const auto a=hooks_.flags(from.name,from.room);
        const auto b=hooks_.flags(dest.name,dest.room);
        if(!a || !b || !(*a&0x20u) || !(*b&0x20u) || current.room!=from.room ||
           host.animation(id_)!=current.animation)return fail();
        if(s_->walker.location.position!=walk_.target) {
            current.phase=ClassicIntroPhase::approaching;
            const auto prior=current.position;
            const auto receipt=mo::tickWalkStep(s_->walker,walk_,s_->froPath,s_->speeds);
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
        const auto held=hooks_.reserve(s_->leg,id_);
        if(!held) {current.phase=ClassicIntroPhase::waiting_for_door;return timed::Step::running;}
        if(!held->reservation || !held->departure || !held->arrival || held->departure==held->arrival ||
           held->departure==id_ || held->arrival==id_)return fail();
        const timed::ResolvedUsePhase pair{{doorAction(true,s_->enterTicks,held->departure),
                                             doorAction(false,s_->leaveTicks,held->arrival)}, {}};
        auto use=std::make_shared<ClassicIntroUse>(s_,id_,pair,false);
        lease_=*held;
        current.room.reset();
        current.position=dest.exit;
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
            s_->current.phase=ClassicIntroPhase::route_queued;
            jobs.push(std::make_shared<ClassicIntroTravel>(s_,id_,hooks_));
            emit(Signal::start_route_request);
            if(hooks_.eventSfxEnabled==true)emit(Signal::event_sfx_5);
            // 0x471765 compares the world name against tutorial_3. None of
            // these stages match, so post actor-tagged byte zero here.
            emit(Signal::actor_message_4e7990_flag_0);
            return timed::Step::running;
        case 2: {
            if(s_->current.phase!=ClassicIntroPhase::arrived || s_->current.room!="anc" ||
               s_->current.position!=s_->leg.arrival.exit || host.animation(id_)!=timed::Name{u"ms3"})return timed::Step::complete;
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

#pragma once

#include "actor_lab.hpp"
#include "peep_scene_records.hpp"
#include "../rebuild_tick/world_random.hpp"
#include "../rebuild_tick/world_tick.hpp"
#include <algorithm>
#include <array>
#include <functional>
#include <memory>

namespace nfh::rebuild {
namespace caught_tick=b84::rebuild::tick;

// GameOverAnimMsg and GameOverMsg are two different native deliveries. Keep
// the same WorldTick, actor order and job queues, but no ordinary AI/command
// producers in this interval. Input, jobs, animation, and rendering remain
// separate: only an advancing WorldTick may run an EndJob.
class CaughtPresentation final : public caught_tick::TickHost {
    using World=caught_tick::WorldTick;
    using Id=door_timing::EntityId;
    using Name=door_timing::Name;
    using Point=b84::routing::Point;
    using Record=PeepSceneRecords::Record;
    using Queue=door_timing::ActorJobQueue;
    using Host=door_timing::TimingHost;
    using Action=door_timing::ResolvedAction;
    using Step=door_timing::Step;
    using Sink=std::function<void(const door_timing::AnimationActivation&)>;
    static constexpr unsigned woody=0,neighbor=1;
public:
    // Pets, birds and a second neighbor keep their own jobs in the same world.
    struct Others {
        std::function<Name(Id)> name,animation;
        std::function<void(Id,const Name&)> setAnimation;
    };
    // Only the ordinary, same-room pair. A missing actor/room/definition
    // must not fabricate a clip, a speed or an unfinishable end job.
    static std::unique_ptr<CaughtPresentation> prepare(
        World& world,const bnd::Archive& data,const std::string& stage,
        const nfh84::config::Layout& layout,const std::vector<Record>& records,
        caught_tick::WorldRandom& random,Sink sink,Others others={}) {
        const auto find=[&](std::string_view key)->const Record*{
            const auto it=std::find_if(records.begin(),records.end(),[&](const auto& r){return r.name==key;});
            if(it==records.end() || !it->active || !it->room || !it->point || !it->animation ||
               !world.find_actor(it->id))return nullptr;
            return &*it;
        };
        const auto* a=find("woody");
        const auto* b=find("neighbor");
        if(!a || !b || a->id==b->id || a->room!=b->room)return {};
        const auto room=std::find_if(layout.rooms.begin(),layout.rooms.end(),[&](const auto& r){return r.name==*a->room;});
        if(room==layout.rooms.end() || room->path1.x>room->path2.x)return {};
        auto seq=std::unique_ptr<CaughtPresentation>(new CaughtPresentation(world,random,std::move(sink)));
        seq->others_=std::move(others);
        seq->path_={{room->path1.x,room->path1.y},{room->path2.x,room->path2.y}};
        for(const auto* row:{a,b}){
            const auto i=row==a?woody:neighbor;
            auto& actor=seq->actors_[i];
            seq->id_[i]=row->id;
            // Shared movement rows are used only after bind() below checks
            // that an episode does not override them with conflicting data.
            actor.emplace(data,"generic",layout,row->name,
                ObservedActorPose{*row->room,*row->point,ascii(row->animation)});
            if(!actor->actor())return {};
        }
        if(!seq->bind(data,stage))return {};
        return seq;
    }
    bool delivered() const noexcept {return delivered_;}
    bool finished() const noexcept {return ready_;}
    const ActorLab& player() const {return *actors_[woody];}
    void project(std::vector<Record>& records) const {
        if(!delivered_)return;
        for(auto& row:records){
            if(row.id!=id_[woody] && row.id!=id_[neighbor])continue;
            const auto& at=*actors_[role(row.id)]->actor();
            row.point=at.location.position;
            row.animation=wide(at.animation);
        }
    }

    // 4782c0 computes a fresh midpoint at *each* actor's first run.
    static Point stagingPoint(b84::motion::RoomWalkPath path,int self,int other,bool isWoody) noexcept {
        constexpr std::int64_t gap=35; // [512da0]
        const std::int64_t lo=path.path1.x,hi=path.path2.x;
        auto center=(std::int64_t{self}+other)/2;
        if(center-gap<lo)center=lo+gap;
        else if(center+gap>hi)center=hi-gap;
        const bool left=self<other || (self==other && isWoody);
        return {static_cast<std::int32_t>(left?std::max(lo,center-gap):std::min(hi,center+gap)),path.path1.y};
    }
private:
    CaughtPresentation(World& world,caught_tick::WorldRandom& random,Sink sink)
        :world_(world),random_(random),sink_(std::move(sink)){}
    World& world_;
    caught_tick::WorldRandom& random_;
    Sink sink_;
    Others others_;
    b84::motion::RoomWalkPath path_{};
    std::array<Id,2> id_{};
    std::array<std::optional<ActorLab>,2> actors_;
    std::array<Action,2> fear_;
    std::array<Action,3> kill_;
    bool delivered_=false,ready_=false;

    static Name wide(std::string_view s){return std::u16string(s.begin(),s.end());}
    static std::string ascii(const Name& n){return n?std::string(n->begin(),n->end()):std::string{};}
    unsigned role(Id id) const noexcept {return id==id_[woody]?woody:neighbor;}
    bool cast(Id id) const noexcept {return id==id_[woody] || id==id_[neighbor];}
    int x(unsigned i) const {return actors_[i]->actor()->location.position.x;}

    bool bind(const bnd::Archive& data,const std::string& stage){
        namespace assets=nfh84::assets;
        const auto text=[&](const std::string& key){const auto bytes=data.read(key);return std::string(bytes.begin(),bytes.end());};
        const auto defs=assets::parseObjectsXml(text("generic/objects.xml"));
        const auto overrides=assets::parseObjectsXml(text(stage+"/objects.xml"));
        for(const auto* name:{"woody","neighbor"}){
            const auto* base=defs.object(name);
            const auto* extra=overrides.object(name);
            if(!base || !base->gfxKey)return false;
            if(!extra)continue;
            if(extra->kind!=assets::DefKind::actor || extra->gfxKey!=base->gfxKey)return false;
            for(const auto& row:extra->speeds)if(row.animation=="mg0" || row.animation=="mg1" ||
                                                 row.animation=="mg2" || row.animation=="mg3"){
                const auto match=std::find_if(base->speeds.begin(),base->speeds.end(),
                    [&](const auto& entry){return entry.animation==row.animation;});
                if(match==base->speeds.end() || match->speed!=row.speed ||
                   match->noise!=row.noise || match->start!=row.start)return false;
            }
        }
        const auto generic=assets::parseAnimsXml(text("generic/anims.xml"));
        const auto local=assets::parseAnimsXml(text(stage+"/anims.xml"));
        const auto* target=defs.object("woody");
        if(!target || !target->gfxKey)return false;
        const auto action=[&](Action& into,const char* key,bool isFear) {
            const auto* who=isFear?"woody":"neighbor";
            const auto* actor=defs.object(who);
            const auto* def=target->uniqueAction(key,who);
            if(!actor || !actor->gfxKey || !def || def->actorBegin!=key || def->explicitTicks ||
               def->objectAfter || def->behavior || def->behaviorActor)return false;
            const auto* clip=generic.find(*actor->gfxKey,key);
            if(!clip || clip->playback!=assets::Playback::oneshot || clip->frames.empty())return false;
            const auto ticks=b84::rebuild::startup::resolve_live_action_duration(
                *def,*actor->gfxKey,*target->gfxKey,generic,local);
            if(!ticks)return false;
            into.duration=*ticks;
            into.actor_begin=wide(*def->actorBegin);
            into.object=id_[woody];
            if(isFear){
                if(def->actorAfter!=std::string(key)+"_loop" || def->objectBegin)return false;
                const auto* loop=generic.find(*actor->gfxKey,*def->actorAfter);
                if(!loop || loop->playback!=assets::Playback::loop || loop->frames.empty() ||
                   local.find(*actor->gfxKey,*def->actorAfter))return false;
                into.actor_after=wide(*def->actorAfter);
            }else{
                if(def->actorAfter || def->objectBegin!="inv")return false;
                into.object_begin=wide(*def->objectBegin);
            }
            return true;
        };
        return action(fear_[0],"fear1",true) && action(fear_[1],"fear3",true) &&
               action(kill_[0],"kill1",false) && action(kill_[1],"kill2",false) && action(kill_[2],"kill3",false);
    }

    class StageWalk final : public door_timing::ActorJob {
    public:
        explicit StageWalk(ActorLab& actor):actor_(actor){}
        Step run(Queue&,Host& h) override {
            const auto receipt=actor_.step();
            if(receipt)for(const auto* change:{&receipt->move_animation,&receipt->idle_animation}){
                if(*change)h.emit_animation({wide(actor_.actor()->location.name),wide((*change)->name),(*change)->frame});
            }
            return actor_.target()?Step::running:Step::complete;
        }
    private:
        ActorLab& actor_;
    };

    class EndJob final : public door_timing::ActorJob {
    public:
        EndJob(CaughtPresentation& owner,unsigned actor):ActorJob({0,1}),s_(owner),self_(actor){}
        Step run(Queue& q,Host& h) override {
            auto& actor=*s_.actors_[self_];
            if(!staged_){
                staged_=true;
                const auto to=stagingPoint(s_.path_,s_.x(self_),s_.x(1-self_),self_==woody);
                actor.click(actor.room(),to);
                q.queue_and_run_immediately(std::make_shared<StageWalk>(actor),h);
                return Step::running;
            }
            if(started_){
                if(self_==neighbor)return Step::complete;
                // 4788a9: check the ACTUAL head, not a duration guess or
                // whether the sprite clock has already shown its last frame.
                if(s_.world_.find_actor(s_.id_[neighbor])->jobs.head())return Step::running;
                s_.ready_=true;
                return Step::complete;
            }
            const Action* selected=nullptr;
            if(self_==woody){
                selected=&s_.fear_[s_.x(neighbor)<s_.x(woody)?1:0];
            }else{
                const auto pose=h.animation(s_.id_[woody]);
                if(pose!=s_.fear_[0].actor_after && pose!=s_.fear_[1].actor_after){
                    door_timing::play_animation_if_changed(h,s_.id_[neighbor],
                        s_.x(woody)<s_.x(neighbor)?u"ms3":u"ms1",0);
                    return Step::running;
                }
                // 47862e -> 435810 -> 419870 (unsigned remainder).
                selected=&s_.kill_[s_.random_.next()%s_.kill_.size()];
            }
            started_=true;
            auto job=std::make_shared<door_timing::UseTimingJob>(s_.id_[self_],0,false,
                door_timing::JobTraits{0,2},[selected](bool){return door_timing::ResolvedUsePhase{{*selected},{}};});
            q.queue_and_run_immediately(std::move(job),h);
            return Step::running;
        }
    private:
        CaughtPresentation& s_;
        unsigned self_;
        bool staged_=false,started_=false;
    };

    void on_before_input(World& w,std::uint32_t,caught_tick::InputSource) override {
        if(delivered_)return;
        delivered_=true;
        for(unsigned i:{woody,neighbor}){
            auto& jobs=w.find_actor(id_[i])->jobs;
            jobs=Queue{}; // release old continuations/leases, never finish the interrupted interaction
            jobs.push(std::make_shared<EndJob>(*this,i));
        }
    }
    Name name(Id id) const override {if(!cast(id))return others_.name?others_.name(id):Name{};return wide(actors_[role(id)]->actor()->location.name);}
    Name animation(Id id) const override {if(!cast(id))return others_.animation?others_.animation(id):Name{};return wide(actors_[role(id)]->actor()->animation);}
    void set_animation(Id id,const Name& n) override {if(!cast(id)){if(others_.setAnimation)others_.setAnimation(id,n);return;}(void)actors_[role(id)]->setScheduledPose(ascii(n));}
    void emit_animation(const door_timing::AnimationActivation& a) override {sink_(a);}
    std::optional<b84::rebuild::GateObject> find_object(const Name&) const override {return {};}
    std::optional<b84::rebuild::RoomId> find_room(const Name&) const override {return {};}
    std::int32_t hotspot_x(const b84::rebuild::GateObject&,const Name&) const override {return 0;}
    door_timing::Point progress_anchor(Id) const override {return {};}
    void emit_progress(const door_timing::ProgressUpdate&) override {}
    bool route_behavior(World&,Id,const Name&,const Name&,std::uint32_t) override {return false;}
};

} // namespace nfh::rebuild

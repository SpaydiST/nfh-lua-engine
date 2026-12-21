#include "sofa_stock_host.hpp"

#include "../rebuild_peep/microwave_runtime.hpp"
#include "../rebuild_sofa/sofa_noise.hpp"

#include <algorithm>
#include <limits>
#include <utility>

namespace nfh::rebuild {
namespace jt=door_timing;
namespace nm=b84::motion;
namespace pmw=nfh84::peep::microwave;
using shs::RuntimeStatus;
namespace {
std::string member(const bnd::Archive& arc,const char* path){const auto b=arc.read(path);return {b.begin(),b.end()};}
constexpr std::string_view neighbor="neighbor";
class Callback final:public jt::ActorJob {
public:
    using Body=std::function<jt::Step(jt::ActorJobQueue&,jt::TimingHost&)>;
    explicit Callback(Body run,std::uint8_t flags=0):ActorJob({flags,2}),run_(std::move(run)){}
    jt::Step run(jt::ActorJobQueue& q,jt::TimingHost& h)override{return run_(q,h);}
private: Body run_;
};
class Sequence final:public jt::ActorJob {
public:
    explicit Sequence(std::vector<SofaStockHost::Job> jobs):ActorJob({0,2}),jobs_(std::move(jobs)){}
    jt::Step run(jt::ActorJobQueue& q,jt::TimingHost&)override{
        if(i_==jobs_.size())return jt::Step::complete;
        q.push(std::move(jobs_[i_++]));
        return jt::Step::running;
    }
private:
    std::vector<SofaStockHost::Job> jobs_;
    std::size_t i_=0;
};

bool sameRecipe(const shs::Recipe& r,const shs::Recipe& t){
    return r.base==t.base && r.ingredient==t.ingredient && r.result==t.result && r.action==t.action &&
           r.room==t.room && r.woodyContact==t.woodyContact && r.duration==t.duration &&
           r.awardFirstUse==t.awardFirstUse;
}
bool isReaction(const shs::ReactionRequest& req,bool hasChild){
    using RF=shs::ReactionFactory;
    if(req.factory==RF::common && !hasChild && req.selector==0 && req.flags==0)
        return req.trick==req.targetName && (req.trick=="kit/microwavedirty" ||
            req.trick=="lir/twistedantenna" || req.trick=="toi/toiletstuffed");
    if(req.factory==RF::explicitChild && hasChild && req.flags==2)
        return (req.trick=="lir/sofa_broken" && req.targetName==req.trick && req.selector==0) ||
               (req.trick=="toiletpaper" && (req.targetName=="toi/toilet" ||
                                            req.targetName=="toi/toiletstuffed") && req.selector==2);
    return req.factory==RF::laxativeChild && hasChild && req.flags==3 && req.selector==0 &&
           req.trick=="kit/laxativebeer" && req.targetName==req.trick;
}
} // namespace

class SofaStockHost::Script final:public jt::ActorJob {
public:
    explicit Script(SofaStockHost& host):ActorJob({0,2}),host_(host){}
    jt::Step run(jt::ActorJobQueue& q,jt::TimingHost& h)override{
        if(!host_.fault_.empty())return jt::Step::running;
        if(h.name(host_.actorId())!=PeepSceneRecords::toName(neighbor)){
            host_.fault_="actorIdentity";
            return jt::Step::running;
        }
        if(host_.pending_){
            if(host_.pending_->status==RuntimeStatus::blocked){
                host_.fault_=host_.pending_->cause;
                return jt::Step::running;
            }
            if(host_.pending_->status!=RuntimeStatus::completed)return jt::Step::running;
            host_.pending_.reset();
        }
        auto p=shs::prepareStock(host_.profile_,host_.state_,host_.actorId(),host_);
        if(p.plan.status!=shs::episodes::Status::modeled){
            host_.fault_=p.plan.branch;
            return jt::Step::running;
        }
        if(p.plan.immediateMotion && !host_.setMotion(host_.actorId(),*p.plan.immediateMotion)){
            host_.fault_="motionMode";
            return jt::Step::running;
        }
        if(!p.plan.topic.empty())host_.topic_=p.plan.topic;
        if(p.plan.writesContext80ToOne)host_.context80_=true;
        host_.state_=p.plan.next;
        if(p.job){host_.pending_=std::move(p.outcome);q.push(std::move(p.job));}
        return jt::Step::running;
    }
private:
    SofaStockHost& host_;
};

SofaStockHost::SofaStockHost(shs::ProfileRef profile,nm::ClassicStockMover mover,ClassicSceneRegistry records,
    LiveDoors& doors,shtick::WorldTick& world,Audio audio,Animation visuals,b84::rebuild::ReactionScorer* campaignScorer)
    :profile_(std::move(profile)),actor_(std::move(mover)),records_(std::move(records)),
     doors_(doors),world_(world),scorer_(profile_->tricks),campaignScorer_(campaignScorer),
     audio_(std::move(audio)),visuals_(std::move(visuals)){}

std::unique_ptr<SofaStockHost> SofaStockHost::bind(const HostSession& session,LiveDoors& doors,
    shtick::WorldTick& world,Audio audio,Animation visuals,b84::rebuild::ReactionScorer* campaignScorer){
    if(!session.active() || session.activeId()!="level_sofa")return {};
    try{
        const auto& arc=session.levelData();
        const auto catalog=member(arc,"leveldata.xml"), layout=member(arc,"level_sofa/level.xml");
        const auto go=member(arc,"generic/objects.xml"), ga=member(arc,"generic/anims.xml");
        const auto local=member(arc,"level_sofa/objects.xml"), anims=member(arc,"level_sofa/anims.xml");
        const auto combine=member(arc,"level_sofa/combine.xml"), tricks=member(arc,"level_sofa/tricks.xml");
        const auto trigger=member(arc,"level_sofa/trigger.xml");
        auto data=shs::bindProvidedProfile({catalog,go,ga,layout,local,anims,combine,tricks,trigger});
        auto mover=nm::ClassicStockMover::bind(arc,"level_sofa");
        if(!data || !mover)return {};
        auto records=ClassicSceneRegistry::build(data->layout,nfh84::assets::parseObjectsXml(go),
                                                nfh84::assets::parseObjectsXml(local));
        if(!records || !records->find(neighbor) || !records->find(neighbor)->active)return {};
        // A key of 1 cannot reach the house alarm (threshold 2). The
        // room-only listeners must really be unplaced, not ignored.
        for(const auto* pet:{"dog","chili"}){
            const auto* entry=records->find(pet);
            if(!entry || entry->room || entry->active)return {};
        }
        auto host=std::unique_ptr<SofaStockHost>(new SofaStockHost(std::make_shared<const shs::Profile>(std::move(*data)),
            std::move(*mover),std::move(*records),doors,world,std::move(audio),std::move(visuals),campaignScorer));
        if(!shs::attachNoiseWatches(world.scripts(),member(arc,"generic/trigger.xml")))return {};
        // Loader 1000492e/46: generic, then level. bindProvidedProfile pins
        // level_sofa/trigger.xml to this one rule (nearobj 2 | once 1000).
        world.scripts().watch_target(u"dirty_microwave",u"neighbor",u"neighbor",
                                     u"kit/microwavedirty",0x1002u);
        return host;
    }catch(const std::exception&){return {};}
}
shtick::WorldTick::ActorRef SofaStockHost::schedule(){
    if(!script_.expired())return {};
    auto id=std::make_shared<shtick::TickActor>(actorId());
    auto script=std::make_shared<Script>(*this);
    script_=script;scheduled_=id;
    id->jobs.push(std::move(script));
    return id;
}
jt::Name SofaStockHost::name(Id id)const{
    const auto* r=records_.get(id);return r?PeepSceneRecords::toName(r->name):jt::Name{};
}
jt::Name SofaStockHost::animation(Id id)const{
    if(id==actorId())return actor_.snapshot().animation;
    const auto* r=records_.get(id);return r?r->animation:jt::Name{};
}
void SofaStockHost::setAnimation(Id id,const jt::Name& pose){
    if(id==actorId())(void)actor_.setScheduledPose(pose);
    else (void)records_.setPose(id,pose);
}
SofaStockHost::Observation SofaStockHost::observation()const{
    const auto status=!fault_.empty()?RuntimeStatus::blocked:(pending_?pending_->status:RuntimeStatus::queued);
    const auto fault=!fault_.empty()?fault_:(pending_?pending_->cause:std::string_view{});
    return {actor_.snapshot(),state_,status,fault,topic_,scorer().score().progress,scorer().distinctCount(),
            scorer().score().dirty,preludeCount_};
}
std::vector<PeepSceneRecords::Record> SofaStockHost::drawRecords()const{
    auto all=records_.snapshot();
    const auto now=actor_.snapshot();
    for(auto& row:all)if(row.id==actorId()){
        row.room=now.room;row.point=now.position;row.animation=now.animation;
    }
    return all;
}
std::uint64_t SofaStockHost::generation(std::string_view key)const noexcept{
    const auto* r=records_.find(key);return r?r->incarnation:0;
}
std::optional<shs::LiveObject> SofaStockHost::object(std::string_view key)const{
    const auto* e=records_.find(key);
    if(!e || !e->room || !e->point)return {};
    return shs::LiveObject{e->id,e->incarnation,{*e->room,*e->point},e->active};
}
std::optional<shs::Position> SofaStockHost::position(Id id)const{
    const auto at=actor_.snapshot();
    if(id!=actorId() || !at.room)return {};
    return shs::Position{*at.room,at.position};
}
std::optional<shs::Engagement> SofaStockHost::engagement(Id id)const{
    if(id!=actorId())return {};
    return shs::Engagement{used_?std::optional{used_->id}:std::nullopt};
}
std::optional<std::int32_t> SofaStockHost::paperBracketCount()const{
    return paperReader_?paperReader_():std::nullopt;
}
std::optional<std::uint32_t> SofaStockHost::motionClass(Id id)const{
    if(id!=actorId())return {};
    const auto at=actor_.snapshot();
    const auto c=pmw::motionClass(at.animation?std::u16string_view(*at.animation):std::u16string_view{},
                                  static_cast<unsigned>(at.mode));
    return c?std::optional{static_cast<std::uint32_t>(*c)}:std::nullopt;
}
const SofaStockHost::Record* SofaStockHost::live(const shs::LiveObject& o,bool active)const noexcept{
    const auto* e=records_.get(o.id);
    return e && e->incarnation==o.incarnation && (!active || e->active) &&
        e->room==o.anchor.room && e->point==o.anchor.point?e:nullptr;
}
std::optional<nm::ClassicStockTarget> SofaStockHost::target(const Record& e){
    if(!e.room || !e.point)return {};
    return nm::ClassicStockTarget{e.name,*e.room,*e.point};
}
SofaStockHost::Job SofaStockHost::approach(nm::StockNeighborGoal goal){
    return actor_.makeApproach(std::move(goal),actorId(),[this](auto door,auto room){return doors_.flags(door,room);},
        [this](const nm::AuthoredDoorLeg& edge,Id actor)->std::optional<nm::NeighborDoorLease>{
            const auto* a=records_.find(edge.departure.name),*b=records_.find(edge.arrival.name);
            if(!a || !b || !doors_.reserve(a->name,b->name,actor))return {};
            auto release=[this,a,b,actor](void*){(void)doors_.release(a->name,b->name,actor);};
            return nm::NeighborDoorLease{a->id,b->id,std::shared_ptr<void>(this,std::move(release))};
        });
}
std::shared_ptr<jt::UseTimingJob> SofaStockHost::timedUse(std::string_view targetName,Id id,const shs::BoundAction& b){
    const auto* r=records_.get(id);
    const auto* a=profile_->use(targetName,neighbor,b.definition.name);
    if(!r || r->name!=targetName || !a || a->duration!=b.duration || b.definition.actor!=neighbor)return {};
    const auto action=bindQuietAction(a->definition,id,a->duration);
    if(!action)return {};
    return std::make_shared<jt::UseTimingJob>(actorId(),0,false,jt::JobTraits{0,2},
        [phase=jt::ResolvedUsePhase{{*action},{}}](bool){return phase;});
}
bool SofaStockHost::exactRoute(const shs::MoveRequest& req)const{
    if(req.actor!=actorId() || req.interruptionByte>1)return false;
    if(req.kind==shs::MoveKind::walkToRoom)
        return !req.marker && !req.contact && req.target==req.room &&
            std::any_of(profile_->layout.rooms.begin(),profile_->layout.rooms.end(),[&](const auto& r){return r.name==req.room;});
    if(!req.marker || !req.contact)return false;
    const auto* e=live(*req.marker,req.kind==shs::MoveKind::goToObjectX);
    if(!e || e->active!=req.marker->active || e->name!=req.target)return false;
    const auto t=target(*e);
    const auto at=t?actor_.liveContact(*t):std::nullopt;
    if(!t || !at || at->room!=req.room)return false;
    if(req.kind==shs::MoveKind::approach)return at->contact==*req.contact;
    const auto one=actor_.goToObjectX(*t);
    return one && one->room==req.room && one->contact==req.contact;
}

shs::Retirable SofaStockHost::movement(const shs::MoveRequest& req){
    if(!exactRoute(req))return {};
    const auto ok=std::make_shared<bool>(false);
    auto outer=std::make_shared<Callback>(
        [this,req,ok,stage=0u,waiting=std::shared_ptr<jt::UseTimingJob>{}]
        (jt::ActorJobQueue& q,jt::TimingHost& h)mutable{
            if(stage==0 && used_ && req.kind!=shs::MoveKind::goToObjectX){
                const auto* e=live(*used_,false);
                const auto g=e?target(*e):std::nullopt;
                const auto* a=e?profile_->use(e->name,neighbor,"leave"):nullptr;
                waiting=a?timedUse(e->name,e->id,*a):nullptr;
                if(!g || !waiting || !actor_.applyLeave(*g))return jt::Step::complete;
                used_.reset();
                stage=1;
                q.queue_and_run_immediately(waiting,h);
                return jt::Step::running;
            }
            if(stage<2){
                if(!exactRoute(req) || (waiting && !waiting->resuming()))return jt::Step::complete;
                auto walk=approach({req.room,req.contact});
                if(!walk)return jt::Step::complete;
                if(req.kind==shs::MoveKind::approach && req.target=="kit/beer" && req.interruptionByte==1){
                    beerApproach_=q.head();
                    beerWalk_=walk;
                }
                stage=2;
                q.queue_and_run_immediately(std::move(walk),h);
                return jt::Step::running;
            }
            const auto at=actor_.snapshot();
            *ok=at.room==req.room && (!req.contact || at.position==*req.contact) &&
                at.phase==nm::StockNeighborPhase::arrived && at.failure==nm::StockNeighborFailure::none;
            return jt::Step::complete;
        },req.interruptionByte);
    return {std::move(outer),[ok]{return *ok;}};
}

shs::Retirable SofaStockHost::enter(const shs::InteractionRequest& req){
    if(req.actor!=actorId() || !live(req.target,true) || req.bound.definition.name!="enter")return {};
    auto use=timedUse(req.name,req.target.id,req.bound);
    if(!use)return {};
    const auto ok=std::make_shared<bool>(false);
    const std::string_view markerName=req.name=="lir/sofa_broken"?"lir/sofa":
                                     req.name=="toi/toiletstuffed"?"toi/toilet":req.name;
    auto child=std::make_shared<Callback>([this,req,ok,markerName,use,started=false]
        (jt::ActorJobQueue& q,jt::TimingHost& h)mutable{
            const auto* r=live(req.target,true);
            if(!r || r->name!=req.name)return jt::Step::complete;
            if(started){
                *ok=use->resuming() && used_==std::optional{req.target};
                return jt::Step::complete;
            }
            const auto selected=target(*r);
            const auto base=actor_.authoredContact(markerName);
            if(used_ || !selected || !base || !actor_.canEnter(*base,*selected))return jt::Step::complete;
            used_=req.target;
            started=true;
            q.queue_and_run_immediately(use,h);
            return jt::Step::running;
        });
    return {std::move(child),[ok]{return *ok;}};
}
shs::Retirable SofaStockHost::leave(const shs::InteractionRequest& req){
    if(req.actor!=actorId() || !live(req.target,false) || req.bound.definition.name!="leave")return {};
    auto use=timedUse(req.name,req.target.id,req.bound);
    if(!use)return {};
    const auto ok=std::make_shared<bool>(false);
    auto child=std::make_shared<Callback>([this,req,ok,use,started=false]
        (jt::ActorJobQueue& q,jt::TimingHost& h)mutable{
            if(started){
                *ok=use->resuming() && !used_;
                return jt::Step::complete;
            }
            const auto* r=live(req.target,false);
            const auto* present=used_?live(*used_,false):nullptr;
            const auto selected=r?target(*r):std::nullopt;
            const auto engaged=present?target(*present):std::nullopt;
            if(!engaged || !selected || !actor_.applyLeave(*engaged,*selected))return jt::Step::complete;
            used_.reset();
            started=true;
            q.queue_and_run_immediately(use,h);
            return jt::Step::running;
        });
    return {std::move(child),[ok]{return *ok;}};
}

shs::Retirable SofaStockHost::reaction(const shs::ReactionRequest& req,Job nativeChild){
    if(req.actor!=actorId() || !req.target || !live(*req.target,true) ||
       !isReaction(req,bool(nativeChild)))return {};
    auto ok=std::make_shared<bool>(false);
    auto failed=std::make_shared<bool>(false);
    auto job=std::make_shared<Callback>([this,req,ok,failed,nativeChild=std::move(nativeChild),started=false]
        (jt::ActorJobQueue& q,jt::TimingHost& h)mutable{
            const auto present=[this,req](const jt::TimingHost& t){
                const auto* r=live(*req.target,true);
                return r && r->name==req.targetName && t.name(r->id)==PeepSceneRecords::toName(req.targetName);
            };
            if(!present(h))return jt::Step::complete;
            if(started){*ok=!*failed;return jt::Step::complete;}
            auto& timers=world_.timers();
            const auto combo=timers.combo_remaining!=0;
            const b84::rebuild::VerifiedReaction input{req.trick,combo};
            const auto quote=scorer().quoteReaction(input);
            if(!quote || quote->angryTime < -1)return jt::Step::complete;
            const auto positive=quote->award.base>0;
            std::vector<Job> jobs;
            if(nativeChild)jobs.push_back(std::move(nativeChild));
            if(positive && !(req.flags&2)){
                const std::string_view shout=combo?"shout2_extra":quote->award.base<=5?"shout0_light":
                    quote->award.base<=10?"shout0_medium":"shout0";
                const auto* a=profile_->use(neighbor,neighbor,shout);
                auto use=a?timedUse(neighbor,actorId(),*a):nullptr;
                if(!use)return jt::Step::complete;
                jobs.push_back(std::make_shared<Callback>([this,present,failed](auto&,auto& now){
                    if(!present(now))*failed=true;
                    else topic_="shout";
                    return jt::Step::complete;
                }));
                jobs.push_back(std::make_shared<Callback>([present,failed,use](auto& queue,auto& now){
                    if(*failed || !present(now)){*failed=true;return jt::Step::complete;}
                    return use->run(queue,now);
                }));
            }
            if(positive && !(req.flags&1))
                jobs.push_back(std::make_shared<Callback>([this,present,failed](auto&,auto& now){
                    if(*failed || !present(now))*failed=true;
                    else scorer().markResultDirty();
                    return jt::Step::complete;
                }));
            const auto award=scorer().recordReaction(input);
            if(!award)return jt::Step::complete;
            if(positive){
                const auto d=quote->angryTime==-1?profile_->layout.angryTime:static_cast<std::uint32_t>(quote->angryTime);
                timers.combo_remaining=std::max(timers.combo_remaining,d);
                timers.combo_baseline=profile_->layout.angryTime;
                timers.combo_pause=60;
                timers.combo_flag=combo?1:0;
                if(audio_){
                    audio_(combo?4u:(award->base>10?3u:2u),{});
                    audio_(std::nullopt,"music/jingle_joke.mp3");
                }
            }
            if(!jobs.empty()){
                if(!positive)q.push(std::move(jobs.front())); // 0x47c04a branch
                else q.push(std::make_shared<Sequence>(std::move(jobs)));
            }
            started=true;
            return jt::Step::running;
        });
    return {std::move(job),[ok]{return *ok;}};
}
bool SofaStockHost::setMotion(Id id,std::uint32_t mode){
    return id==actorId() && actor_.setNativeMotionMode(mode);
}
bool SofaStockHost::preReaction(Id id){
    if(id!=actorId())return false;
    // The logical hook really executed. No claim to implement the legacy
    // presentation visitor/camera-dependent B0 packet from 0x47b350.
    ++preludeCount_;
    return true;
}
bool SofaStockHost::resultDirty(Id id){
    if(id!=actorId())return false;
    scorer().markResultDirty();
    return true;
}
bool SofaStockHost::restore(std::string_view variant,const shs::LiveObject& exactV,std::string_view base,
    const shs::LiveObject& exactB,std::uint32_t layer){
    const auto canonical=std::find_if(profile_->recipes.begin(),profile_->recipes.end(),
        [&](const auto& r){return r.base==base && r.result==variant && r.base!="kit/beer";});
    const auto* old=live(exactV,true),*retained=live(exactB,false);
    if(canonical==profile_->recipes.end() || layer!=1 || !old || !retained || retained->active ||
       old->name!=variant || retained->name!=base || old->room!=retained->room)return false;
    if(!records_.replace(old->id,old->incarnation,retained->id,retained->incarnation,std::nullopt,1,u"ms"))return false;
    if(visuals_)visuals_({PeepSceneRecords::toName(base),u"ms",0});
    return true;
}
std::optional<b84::rebuild::GateObject> SofaStockHost::scriptObject(const jt::Name& name)const{
    const bool dirty=name==u"kit/microwavedirty";
    if(!dirty && name!=u"dog" && name!=u"chili" && name!=u"neighbor" && name!=u"lir/sofa")return {};
    const auto* row=records_.find(std::string(name->begin(),name->end()));
    if(!row)return {};
    auto room=row->room;
    auto x=row->point?row->point->x:0;
    if(row->id==actorId()){
        const auto now=actor_.snapshot();
        room=now.room;
        x=now.position.x;
    }else if(dirty){
        // The only nearobj target in this profile. Its gate X is the live
        // neighbor hotspot, not the sprite anchor. No flag-4 action here.
        if(!row->active || !row->incarnation)return {};
        const auto dst=target(*row);
        const auto contact=dst?actor_.liveContact(*dst):std::nullopt;
        if(!contact || room!=contact->room)return {};
        x=contact->contact.x;
    }
    b84::rebuild::GateObject result{row->id,{},row->active?0x20u:0u,x};
    if(room){
        const auto& rooms=profile_->layout.rooms;
        const auto found=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){return r.name==*room;});
        if(found==rooms.end())return {};
        result.room=static_cast<b84::rebuild::RoomId>(1+(found-rooms.begin()));
    }
    return result;
}
std::optional<jt::ResolvedAction> SofaStockHost::bindInstall(const shs::Recipe& r,Id id)const{
    if(std::none_of(profile_->recipes.begin(),profile_->recipes.end(),
                    [&](const auto& raw){return sameRecipe(raw,r);}))return {};
    const auto* use=profile_->use(r.base,"woody",r.action);
    if(!use || use->duration!=r.duration)return {};
    const auto& a=use->definition;
    if(r.base!="lir/sofa")return bindQuietAction(a,id,use->duration);
    if(r.ingredient!="saw" || a.name!="saw" || a.actor!="woody" || a.noise!=1 ||
       a.explicitTicks!=180 || use->duration!=180 || a.actorBegin!="inv" || a.actorAfter!="smile" ||
       a.objectBegin!="woody_saw" || a.objectAfter!="ms" ||
       a.behavior || a.behaviorActor || a.hasAlwaysAttribute)return {};
    // 4772f0: the object name (not Woody's name or the room) is inserted
    // by UseTimingJob on entry and removed on the separate resume call.
    jt::ResolvedAction action{};
    action.object=id;
    action.actor_begin=PeepSceneRecords::toName(*a.actorBegin);
    action.actor_after=PeepSceneRecords::toName(*a.actorAfter);
    action.object_begin=PeepSceneRecords::toName(*a.objectBegin);
    action.object_after=PeepSceneRecords::toName(*a.objectAfter);
    action.duration=use->duration;
    action.sorted_key=*a.noise;
    return action;
}
bool SofaStockHost::canInstall(const shs::Recipe& r,std::string_view room)const noexcept{
    if(room!=r.room || std::none_of(profile_->recipes.begin(),profile_->recipes.end(),
                                    [&](const auto& raw){return sameRecipe(raw,r);}))return false;
    const auto* base=records_.find(r.base),*variant=records_.find(r.result);
    const auto* shape=profile_->neighborContact(r.base);
    if(!base || !variant || !base->active || variant->active || !shape ||
       base->room!=room || base->point!=shape->anchor ||
       variant->incarnation==std::numeric_limits<std::uint64_t>::max())return false;
    return true;
}
bool SofaStockHost::install(const shs::Recipe& r,std::string_view room){
    if(!canInstall(r,room))return false;
    const auto* old=records_.find(r.base),*next=records_.find(r.result);
    // The pinned Sofa recipe rows omit layer and animation. Loader
    // 0x10009f8d defaults layer to 1; World 0x44a243 -> 0x43ab40
    // activates the replacement's ms clip at frame zero.
    if(!records_.replace(old->id,old->incarnation,next->id,next->incarnation,old->point,1,u"ms"))return false;
    if(visuals_)visuals_({PeepSceneRecords::toName(r.result),u"ms",0});
    return true;
}
bool SofaStockHost::routeBehavior(Id recipient,const jt::Name& message,
                                  const jt::Name& targetName,std::uint32_t flags){
    // 472620 -> 448180 -> 447d90. Only dispatch a genuine pending message
    // from this world's authenticated once watch, not a direct UI request.
    if(!world_.updates_enabled() || recipient!=actorId() || message!=u"dirty_microwave" ||
       targetName!=u"kit/microwavedirty" || flags!=0x1002u || !fault_.empty())return false;
    const auto& scripts=world_.scripts();
    const auto matches=[&](const b84::rebuild::BehaviorRecord& row){
        return row.message==message && row.route_actor==u"neighbor" && row.probe_actor==u"neighbor" &&
               row.probe_target==targetName && row.key==-1 && row.flags==0x1002u;
    };
    if(std::any_of(scripts.watches().begin(),scripts.watches().end(),matches) ||
       std::none_of(scripts.pending().begin(),scripts.pending().end(),matches))return false;
    if(microwave_==Once::spent)return true;
    const auto actor=scheduled_.lock();
    const auto script=script_.lock();
    // 448199..4481a8 consumes a message on a paused actor.
    // 447dd1..447e33 consumes when no +0x14 acceptor remains. Only a
    // blocked prefix before a live accepting script should defer delivery.
    if(!actor || actor->jobs.paused() || !actor->jobs.contains(script)){
        microwave_=Once::spent;
        return true;
    }
    if(used_)return false;
    auto& q=actor->jobs;
    const auto at=actor_.snapshot();
    if(at.failure!=nm::StockNeighborFailure::none)return false;
    const bool bare=q.size()==1 && q.has_interruptible_prefix(script,0) &&
                    (!pending_ || pending_->status==RuntimeStatus::completed);
    // Only the verified case-2 Approach and its own immediate walking child
    // may be retired. Never interrupt paired doors, an Enter/Use or a repair.
    const bool walking=state_.state==3 && state_.resume==2 &&
        at.mode==nm::MoveMode::normal && at.phase==nm::StockNeighborPhase::walking &&
        pending_ && pending_->status==RuntimeStatus::running &&
        q.size()==3 && q.head()==beerWalk_.lock() && q.has_interruptible_prefix(beerApproach_.lock(),1) &&
        q.has_interruptible_prefix(script,2);
    if(!bare && !walking)return false;
    // 47d780 resolves its canonical target against the world at dispatch.
    // A replacement may be live under the same name; do not re-test nearobj
    // or bind a generation until we can deliver. Missing targets are
    // consumed without a repair or score as a bounded safety policy.
    const auto dirty=object(pmw::dirtyObject);
    if(!dirty || !dirty->active || !dirty->incarnation || at.room!="kit"){
        microwave_=Once::spent;
        return true;
    }
    auto p=shs::prepareAcceptedMicrowave(profile_,state_,actorId(),*this);
    if(p.plan.status!=shs::episodes::Status::modeled || !p.job)return false;
    if(walking && (!actor_.interruptLocalWalk(q.head()) || !q.discard_interruptible_prefix(script,2)))return false;
    state_=p.plan.next;
    pending_=std::move(p.outcome);
    q.push(std::move(p.job));
    microwave_=Once::spent;
    return true;
}
} // namespace nfh::rebuild

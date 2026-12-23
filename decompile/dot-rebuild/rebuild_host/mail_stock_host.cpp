#include "mail_stock_host.hpp"
#include "../rebuild_jobs/generic_noise.hpp"
#include <algorithm>

namespace nfh::rebuild {
namespace jt=door_timing;
namespace nm=b84::motion;
namespace {
constexpr std::uint32_t nearOnce=0x1002u;
constexpr mail::SharedTrick localWatches[]={mail::SharedTrick::mum,mail::SharedTrick::microwave,
    mail::SharedTrick::toiletSoap,mail::SharedTrick::kitchenSoap,mail::SharedTrick::toilet};
std::string text(const bnd::Bytes& bytes){return {bytes.begin(),bytes.end()};}
class Continuation final:public jt::ActorJob {
public:
    using Body=std::function<jt::Step(jt::ActorJobQueue&,jt::TimingHost&)>;
    explicit Continuation(Body body,std::uint8_t flags=0):ActorJob({flags,2}),body_(std::move(body)){}
    jt::Step run(jt::ActorJobQueue& q,jt::TimingHost& h) override {return body_(q,h);}
private: Body body_;
};
}

std::unique_ptr<MailStockHost> MailStockHost::bind(const HostSession& session,LiveDoors& doors,
        mtick::WorldTick& world,Audio audio,Animation visuals,b84::rebuild::ReactionScorer* campaignScorer){
    if(!session.active() || session.activeId()!="level_mail")return {};
    try {
        const auto& arc=session.levelData();
        auto profile=mail::Profile::bind(arc);
        auto mover=nm::ClassicStockMover::bind(arc,"level_mail");
        if(!profile || !mover)return {};
        const auto generic=nfh84::assets::parseObjectsXml(text(arc.read("generic/objects.xml")));
        const auto local=nfh84::assets::parseObjectsXml(text(arc.read("level_mail/objects.xml")));
        auto records=ClassicSceneRegistry::build(profile->layout(),generic,local);
        if(!records || !records->find("neighbor") || !records->find("neighbor")->active)return {};
        auto host=std::unique_ptr<MailStockHost>(new MailStockHost(std::move(*profile),std::move(*mover),std::move(*records),
            doors,world,std::move(audio),std::move(visuals),campaignScorer));
        const auto rules=nfh84::config::parseNearObjectOnceTriggers(text(arc.read("level_mail/trigger.xml")));
        std::vector<std::size_t> order;
        for(const auto& row:rules){
            if(row.actor!="neighbor")return {};
            std::size_t slot=0;
            for(;slot<std::size(localWatches);++slot){
                if(!host->watches_[slot] && row.behavior==mail::descriptor(localWatches[slot]).behavior)break;
            }
            if(slot==std::size(localWatches) ||
               (!mail::isSoap(localWatches[slot]) && row.object!=mail::descriptor(localWatches[slot]).variant) ||
               !host->records_.find(row.object))return {};
            for(const auto& previous:host->watches_)
                if(previous && previous->behavior==row.behavior && previous->object==row.object)return {};
            host->watches_[slot]=row;
            order.push_back(slot);
        }
        if(order.size()!=std::size(localWatches) ||
           !b84::rebuild::attachGenericNoiseWatches(world.scripts(),text(arc.read("generic/trigger.xml"))))
            return {};
        // Loader reads generic rules first, then appends local XML rows in order.
        for(const auto slot:order){
            const auto& row=*host->watches_[slot];
            world.scripts().watch_target(PeepSceneRecords::toName(row.behavior),PeepSceneRecords::toName(row.actor),
                                         PeepSceneRecords::toName(row.actor),PeepSceneRecords::toName(row.object),nearOnce);
        }
        return host;
    } catch(const std::exception&) {return {};}
}
mtick::WorldTick::ActorRef MailStockHost::schedule(){
    if(!script_.expired())return {};
    auto character=std::make_shared<mtick::TickActor>(actorId());
    auto script=std::make_shared<mail::StockScript>(profile_,actorId(),*this,scorer());
    script_=script;
    character->jobs.push(std::move(script));
    return character;
}
jt::Name MailStockHost::name(Id id) const {
    const auto* r=records_.get(id);
    return r?PeepSceneRecords::toName(r->name):jt::Name{};
}
jt::Name MailStockHost::animation(Id id) const {
    if(id==actorId())return actor_.snapshot().animation;
    const auto* r=records_.get(id);return r?r->animation:jt::Name{};
}
void MailStockHost::setAnimation(Id id,const jt::Name& pose){
    if(id==actorId())(void)actor_.setScheduledPose(pose);
    else records_.setPose(id,pose);
}
MailStockHost::Observation MailStockHost::observation() const {
    const auto script=script_.lock();
    return {actor_.snapshot(),script?script->state():nfh84::episodes::Mail{},
            script?script->fault():mail::Fault::actorLost,scorer().score().progress,scorer().distinctCount()};
}
std::vector<PeepSceneRecords::Record> MailStockHost::drawRecords() const {
    auto all=records_.snapshot();
    const auto at=actor_.snapshot();
    for(auto& record:all)if(record.id==actorId()){
        record.room=at.room;record.point=at.position;record.animation=at.animation;
    }
    return all;
}
std::uint64_t MailStockHost::generation(std::string_view name) const noexcept {
    const auto* r=records_.find(name);return r?r->incarnation:0;
}
const PeepSceneRecords::Record* MailStockHost::live(mail::Identity identity,bool active) const noexcept {
    const auto* r=records_.get(identity.id);
    return r && r->incarnation==identity.incarnation && (!active || r->active)?r:nullptr;
}
std::optional<mail::Record> MailStockHost::observe(std::string_view key) const {
    const auto* e=records_.find(key);return e?std::optional{mail::Record{{e->id,e->incarnation},e->active}}:std::nullopt;
}
mail::SharedDescriptor MailStockHost::sharedDescriptor(mail::SharedTrick kind) const noexcept {
    auto spec=mail::descriptor(kind);
    for(std::size_t i=0;i<std::size(localWatches);++i)
        if(localWatches[i]==kind && watches_[i]){
            spec.variant=watches_[i]->object;
            break;
        }
    return spec;
}
std::optional<mail::Motion> MailStockHost::motionFor(Id actor,mail::SharedTrick kind,mail::Identity variant) const {
    const auto spec=sharedDescriptor(kind);
    const auto person=observe("neighbor");
    const auto* object=live(variant,true);
    if(actor!=actorId() || !person || !person->active || !object || object->name!=spec.variant ||
       !object->room || !object->incarnation)return {};
    const auto at=actor_.snapshot();
    const auto item=target(*object);
    const auto reach=item?actor_.liveContact(*item):std::nullopt;
    if(!at.room || !reach)return {};
    // Both profile-verified variants start absent and enter the registry only
    // as ordinary object replacements. Neither has a 0x4 source or a flag
    // mutation in this install/clean path. This is not a default for actors.
    return mail::Motion{person->identity,variant,*at.room,reach->room,{at.position.x,at.position.y},
                        {reach->contact.x,reach->contact.y},false,static_cast<std::uint32_t>(at.mode),
                        at.animation.value_or(u"")};
}
std::optional<nm::StockNeighborGoal> MailStockHost::behaviorGoal(const mail::BehaviorMove& move) const {
    const auto* object=live(move.target,true);
    if(used_ || move.actor!=actorId() || !object || object->name!=move.targetName ||
       (object->name!=sharedDescriptor(mail::SharedTrick::mum).variant &&
        object->name!=sharedDescriptor(mail::SharedTrick::microwave).variant &&
        object->name!=sharedDescriptor(mail::SharedTrick::toilet).variant) ||
       object->room!=move.room || actor_.snapshot().room!=move.room)return {};
    const auto item=target(*object);
    if(!item)return {};
    std::optional<nm::StockNeighborGoal> result;
    if(move.kind==mail::MoveKind::objectX)result=actor_.goToObjectX(*item);
    else if(move.kind==mail::MoveKind::fullContact){
        const auto reach=actor_.liveContact(*item);
        if(reach)result=nm::StockNeighborGoal{reach->room,reach->contact};
    }
    if(!result || result->contact!=b84::routing::Point{move.destination.x,move.destination.y})return {};
    return result;
}
MailStockHost::Job MailStockHost::makeBehaviorMove(const mail::BehaviorMove& move){
    auto goal=behaviorGoal(move);
    return goal?actor_.makeApproach(std::move(*goal),actorId()):Job{};
}
bool MailStockHost::arrived(const mail::BehaviorMove& move) const {
    const auto at=actor_.snapshot();
    const auto goal=behaviorGoal(move);
    return goal && at.position==goal->contact && at.phase==nm::StockNeighborPhase::arrived &&
           at.failure==nm::StockNeighborFailure::none;
}
std::optional<b84::rebuild::GateObject> MailStockHost::scriptObject(const jt::Name& name) const {
    // Only the five profile-verified targets can be nearobj targets here.
    // motionFor resolves the live neighbor hotspot, not the sprite anchor.
    b84::rebuild::GateObject result;
    std::optional<std::string> room;
    if(name==u"neighbor"){
        const auto at=actor_.snapshot();
        result={actorId(),{},0x20u,at.position.x};
        room=at.room;
    }else{
        for(const auto kind:localWatches){
            const auto spec=sharedDescriptor(kind);
            if(name!=PeepSceneRecords::toName(spec.variant))continue;
            const auto record=observe(spec.variant);
            if(!record || !record->active)return {};
            const auto motion=motionFor(actorId(),kind,record->identity);
            if(!motion)return {};
            result={record->identity.id,{},motion->targetFlag4?0x24u:0x20u,motion->contact.x};
            room=motion->targetRoom;
            break;
        }
        if(!room)return {};
    }
    if(room){
        const auto& rooms=profile_.layout().rooms;
        const auto found=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){return r.name==*room;});
        if(found==rooms.end())return {};
        result.room=static_cast<b84::rebuild::RoomId>(1+(found-rooms.begin()));
    }
    return result;
}
bool MailStockHost::routeBehavior(Id recipient,const jt::Name& message,const jt::Name& targetName,
                                  std::uint32_t flags){
    if(!world_.updates_enabled() || recipient!=actorId() || flags!=nearOnce)return false;
    mail::OnceNear* rule=nullptr;
    auto activeKind=mail::SharedTrick::mum;
    for(const auto kind:localWatches){
        const auto spec=sharedDescriptor(kind);
        if(message!=PeepSceneRecords::toName(spec.behavior) || targetName!=PeepSceneRecords::toName(spec.variant))continue;
        activeKind=kind;
        switch(kind){
        case mail::SharedTrick::mum:rule=&mum_;break;
        case mail::SharedTrick::microwave:rule=&microwave_;break;
        case mail::SharedTrick::toiletSoap:rule=&toiletSoap_;break;
        case mail::SharedTrick::kitchenSoap:rule=&kitchenSoap_;break;
        case mail::SharedTrick::toilet:rule=&clogged_;break;
        }
    }
    if(!rule)return false;
    // 472390 removes a matched once watch before 472620 delivers it.
    // Never mint a ticket on an out-of-band call or a direct send_behavior.
    const auto& scripts=world_.scripts();
    const auto matches=[&](const b84::rebuild::BehaviorRecord& row){
        return row.message==message && row.route_actor==u"neighbor" && row.probe_actor==u"neighbor" &&
               row.probe_target==targetName && row.key==-1 && row.flags==nearOnce;
    };
    if(std::any_of(scripts.watches().begin(),scripts.watches().end(),matches) ||
       std::none_of(scripts.pending().begin(),scripts.pending().end(),matches))return false;
    if(rule->status()==mail::TriggerStatus::spent)return true;
    // A paired job can remove the other object while its independent XML
    // watch is already pending. With no live target, consume that delivery.
    if(mail::isSoap(activeKind) || activeKind==mail::SharedTrick::toilet){
        const auto liveTarget=observe(sharedDescriptor(activeKind).variant);
        if(!liveTarget || !liveTarget->active){
            rule->consumeUnhandled();
            return true;
        }
    }
    const bool resolveAtDelivery=activeKind==mail::SharedTrick::mum || activeKind==mail::SharedTrick::microwave;
    const auto actor=world_.find_actor(actorId());
    const auto script=script_.lock();
    // 448199..4481a8 (actor paused) / 447dd1..447e33 (no acceptor):
    // consume without interrupting or awarding, not a blocking prefix.
    if(!actor || actor->jobs.paused() || !actor->jobs.contains(script)){
        rule->consumeUnhandled();
        return true;
    }
    if(!resolveAtDelivery && rule->status()==mail::TriggerStatus::armed && !rule->poll(actorId(),*this))return false;
    if(script->fault()!=mail::Fault::none || used_)return false; // preserve the actual mailbox Leave
    auto& q=actor->jobs;
    const auto state=script->state();
    const auto at=actor_.snapshot();
    const bool bare=q.size()==1 && q.has_interruptible_prefix(script,0);
    const bool route=((state.resume<=1 && state.state==2) || (state.resume==3 && state.state==4) ||
                      (state.resume==5 && state.state==6) || (state.resume==7 && state.state==8));
    // The two identities are the exact guarded Approach and the walk it
    // submitted, not arbitrary jobs with flag 1. Never drop a door lease,
    // Enter/Leave, timed use, sequence, or child of another behavior.
    const bool walking=route && at.phase==nm::StockNeighborPhase::walking &&
        at.failure==nm::StockNeighborFailure::none &&
        at.mode==(state.resume==7?nm::MoveMode::mr:nm::MoveMode::normal) &&
        q.size()==3 && q.head()==walkLeaf_.lock() && q.has_interruptible_prefix(approachOwner_.lock(),1) &&
        q.has_interruptible_prefix(script,2);
    if(!bare && !walking)return false;
    // 47e120 -> 47d520/47d780: the message holds names, not an
    // incarnation. Resolve the current active object only on acceptance.
    // For a missing/off-room target the bounded reconstruction preserves
    // the old jobs and drops the ticket, rather than inventing a repair.
    if(resolveAtDelivery && !rule->bindQueuedName(actorId(),*this)){
        rule->consumeUnhandled();
        return true;
    }
    auto ready=rule->prepare(actorId(),*this,scorer());
    if(!ready || (walking && (!actor_.interruptLocalWalk(q.head()) ||
                              !q.discard_interruptible_prefix(script,2))))return false;
    auto job=rule->accept(std::move(*ready));
    if(!job)return false;
    script->resumeForSharedBehavior();
    q.push(std::move(job));
    return true;
}
std::optional<nm::ClassicStockTarget> MailStockHost::target(const Record& entry){
    if(!entry.room || !entry.point)return std::nullopt;
    return nm::ClassicStockTarget{entry.name,*entry.room,*entry.point};
}
MailStockHost::Job MailStockHost::approach(nm::StockNeighborGoal goal){
    return actor_.makeApproach(std::move(goal),actorId(),[this](auto door,auto room){return doors_.flags(door,room);},
        [this](const nm::AuthoredDoorLeg& edge,Id actor)->std::optional<nm::NeighborDoorLease>{
            const auto* a=records_.find(edge.departure.name),*b=records_.find(edge.arrival.name);
            if(!a || !b || !doors_.reserve(a->name,b->name,actor))return std::nullopt;
            auto release=[this,a,b,actor](void*){(void)doors_.release(a->name,b->name,actor);};
            return nm::NeighborDoorLease{a->id,b->id,std::shared_ptr<void>(this,std::move(release))};
        });
}
MailStockHost::Job MailStockHost::makeApproach(const mail::ContactRequest& req){
    const auto* record=live(req.marker,false);
    const auto initial=record?target(*record):std::nullopt;
    if(req.actor!=actorId() || !initial || initial->name!=req.retainedTarget || !actor_.liveContact(*initial))return {};
    return std::make_shared<Continuation>([this,request=req,step=0u](jt::ActorJobQueue& q,jt::TimingHost& h)mutable{
        if(step==0 && used_) {
            const auto* previous=live(*used_,false);
            const auto from=previous?target(*previous):std::nullopt;
            const auto* action=previous?profile_.action(previous->name,"leave","neighbor"):nullptr;
            auto leave=action?timedUse(*used_,*action,false):nullptr;
            if(!from || !leave || !actor_.applyLeave(*from))return jt::Step::complete;
            used_.reset();step=1;
            q.queue_and_run_immediately(std::move(leave),h);
            return jt::Step::running;
        }
        if(step<2) {
            const auto* marker=live(request.marker,false);
            const auto now=marker?target(*marker):std::nullopt;
            const auto contact=now?actor_.liveContact(*now):std::nullopt;
            if(!contact || used_)return jt::Step::complete;
            auto walk=approach({contact->room,contact->contact});
            if(!walk)return jt::Step::complete;
            approachOwner_=q.head();
            walkLeaf_=walk;
            step=2;q.push(std::move(walk));return jt::Step::running;
        }
        return jt::Step::complete;
    },req.flags);
}
bool MailStockHost::atContact(const mail::ContactRequest& req) const {
    const auto* record=live(req.marker,false);
    const auto point=record?target(*record):std::nullopt;
    const auto contact=point?actor_.liveContact(*point):std::nullopt;
    const auto at=actor_.snapshot();
    return req.actor==actorId() && contact && record->name==req.retainedTarget && at.room==contact->room &&
           at.position==contact->contact && at.phase==nm::StockNeighborPhase::arrived &&
           at.failure==nm::StockNeighborFailure::none;
}
std::shared_ptr<jt::UseTimingJob> MailStockHost::timedUse(mail::Identity id,const mail::TimedAction& a,bool active){
    const auto* e=live(id,active);
    if(!e || e->name!=a.target || a.definition.actor!="neighbor")return {};
    const auto action=bindQuietAction(a.definition,id.id,a.logicDelay<0?std::nullopt:std::optional{a.logicDelay});
    if(!action)return {};
    const jt::ResolvedUsePhase inputs{{*action},std::nullopt};
    return std::make_shared<jt::UseTimingJob>(actorId(),0,false,jt::JobTraits{1,2},[inputs](bool){return inputs;});
}
std::shared_ptr<jt::UseTimingJob> MailStockHost::makeUse(const mail::UseRequest& req){
    return req.actor==actorId()?timedUse(req.target,req.action,true):nullptr;
}
MailStockHost::Job MailStockHost::makeEnter(const mail::UseRequest& req){
    if(req.actor!=actorId() || req.action.definition.name!="enter" ||
       (req.action.target!="anc/mailbox" && req.action.target!="anc/mailbox_trap"))return {};
    auto use=makeUse(req);
    if(!use)return {};
    return std::make_shared<Continuation>([this,id=req.target,use=std::move(use),started=false](jt::ActorJobQueue& q,jt::TimingHost& h)mutable{
        if(started)return jt::Step::complete;
        const auto* found=live(id,true);
        const auto selected=found?target(*found):std::nullopt;
        const auto marker=actor_.authoredContact("anc/mailbox");
        if(used_ || !selected || !marker || !actor_.canEnter(*marker,*selected))return jt::Step::complete;
        used_=id;started=true;
        q.queue_and_run_immediately(std::move(use),h);
        return jt::Step::running;
    });
}
bool MailStockHost::entered(const mail::UseRequest& req) const {
    return req.actor==actorId() && used_==req.target && live(req.target,true);
}
bool MailStockHost::restore(const mail::RestoreRequest& req){
    const auto* old=live(req.replaced,true),*next=live(req.ordinary,false);
    const auto& recipes=profile_.supportedRecipes();
    if(std::none_of(recipes.begin(),recipes.end(),[&](const auto& r){
        return r.product==req.outgoing && r.source==req.incoming;
    }))return false;
    if(req.actor!=actorId() || !old || !next || old->name!=req.outgoing || next->name!=req.incoming || req.layer!=1 ||
       old->room!=next->room ||
       !records_.replace(old->id,old->incarnation,next->id,next->incarnation,std::nullopt,req.layer,u"ms"))return false;
    if(visuals_)visuals_({PeepSceneRecords::toName(req.incoming),u"ms",0});
    return true;
}
bool MailStockHost::removeSoap(Id actor,mail::SharedTrick kind,mail::Identity identity){
    if(actor!=actorId() || !mail::isSoap(kind))return false;
    const auto* soap=live(identity,true);
    const auto spec=sharedDescriptor(kind);
    // Keep the registered logical name and anchor; drop only this GFX placement.
    return soap && soap->name==spec.variant && soap->room &&
           actor_.snapshot().room==soap->room && records_.remove(identity.id,identity.incarnation);
}
bool MailStockHost::setMotionMode(Id id,std::uint32_t mode){return id==actorId() && actor_.setNativeMotionMode(mode);}
bool MailStockHost::setContext80ToOne(Id id){if(id!=actorId())return false;context80_=true;return true;}
std::optional<mail::Combo> MailStockHost::combo() const {
    return mail::Combo{world_.timers().combo_remaining!=0,profile_.layout().angryTime};
}
void MailStockHost::emit(const mail::Notice& e){
    preludes_+=e.kind==mail::NoticeKind::preludeVisitor68;
    if(e.actor==actorId() && e.kind==mail::NoticeKind::topic)topic_=e.name;
    if(e.kind==mail::NoticeKind::extendCombo){
        auto& timer=world_.timers();
        timer.combo_remaining=std::max(timer.combo_remaining,e.numeric);
        timer.combo_baseline=profile_.layout().angryTime;
        timer.combo_pause=60;
        timer.combo_flag=e.comboWasActive?1:0;
    }
    if(audio_ && e.kind==mail::NoticeKind::eventSfx)audio_(e.numeric,{});
    if(audio_ && e.kind==mail::NoticeKind::musicCue)audio_(std::nullopt,e.name);
}
bool MailStockHost::canPlaceFloorSoap(std::string_view room,b84::routing::Point hotspot) const noexcept {
    const auto* recipe=profile_.floorSoap(room);
    if(!recipe || hotspot!=b84::routing::Point{recipe->hotspot.x,recipe->hotspot.y})return false;
    const auto* row=records_.find(recipe->product);
    return row && !row->active && !row->gfxOrder &&
           (!row->room || *row->room==room) && row->incarnation!=std::numeric_limits<std::uint64_t>::max();
}
bool MailStockHost::placeFloorSoap(std::string_view room,b84::routing::Point hotspot){
    if(!canPlaceFloorSoap(room,hotspot))return false;
    const auto& recipe=*profile_.floorSoap(room);
    const auto* row=records_.find(recipe.product);
    // 44a203..44a243 places the inactive template at the authored
    // floor point, without removing / replacing any world object.
    if(!records_.place(row->id,row->incarnation,room,recipe.layer,hotspot))return false;
    if(visuals_)visuals_({PeepSceneRecords::toName(recipe.product),u"ms",0});
    return true;
}
bool MailStockHost::canInstall(const mail::Recipe& recipe,std::string_view room) const noexcept {
    const auto* canonical=profile_.recipe(recipe.source,recipe.ingredient);
    if(!canonical || recipe.product!=canonical->product || recipe.room!=canonical->room ||
       recipe.container!=canonical->container || recipe.authoredProductLayer!=canonical->authoredProductLayer ||
       recipe.quota!=canonical->quota || recipe.evaluation!=canonical->evaluation)return false;
    const auto* before=records_.find(recipe.source),*after=records_.find(recipe.product);
    return room==recipe.room && before && before->active && before->room==room && before->point &&
           after && !after->active && after->incarnation!=std::numeric_limits<std::uint64_t>::max();
}
bool MailStockHost::install(const mail::Recipe& recipe,std::string_view room){
    if(!canInstall(recipe,room))return false;
    const auto* before=records_.find(recipe.source),*after=records_.find(recipe.product);
    // Loader 0x10009f8d..0x10009ffa: layer defaults to 1 (Mail's only
    // explicit value is microwave=2). World 0x44a243 -> 0x43ab40 always
    // starts ms at frame zero; these recipes have no animation override.
    const auto layer=recipe.authoredProductLayer.value_or(1);
    // Toilet uses the same held-object message as the existing recipes:
    // supplied offset (0,0), not the authored Woody contact (530,397).
    const auto point=recipe.evaluation==mail::Evaluation::producerOnly?
        std::optional{b84::routing::Point{0,0}}:before->point;
    if(!records_.replace(before->id,before->incarnation,after->id,after->incarnation,point,
                         layer,u"ms"))return false;
    if(visuals_)visuals_({PeepSceneRecords::toName(recipe.product),u"ms",0});
    return true;
}
}

#include "peep_stock_host.hpp"
#include "../rebuild_jobs/generic_noise.hpp"
#include "../rebuild_peep/runtime_contract.hpp"
#include <exception>

namespace nfh::rebuild {
namespace jt=door_timing;
namespace nm=b84::motion;
namespace {
std::string text(const bnd::Bytes& data){return {data.begin(),data.end()};}
// Branch compilation can resolve more than one eventual destination. Do
// not reserve the one mutable motion slot until that child gets the queue.
class VerifiedMotion final : public jt::ActorJob {
public:
    using Make=std::function<jt::ActorJobQueue::Job()>;
    using Arrived=std::function<bool()>;
    VerifiedMotion(Make make,Arrived arrived):ActorJob({1,1}),make_(std::move(make)),arrived_(std::move(arrived)){}
    jt::Step run(jt::ActorJobQueue& q,jt::TimingHost&) override {
        if(!queued_){
            auto movement=make_();
            if(!movement)return jt::Step::running;
            queued_=true;
            q.push(std::move(movement));
            return jt::Step::running;
        }
        // A failed child can retire too; never let that authorize a reaction.
        return arrived_()?jt::Step::complete:jt::Step::running;
    }
private:
    Make make_;
    Arrived arrived_;
    bool queued_=false;
};
}

std::unique_ptr<PeepStockHost> PeepStockHost::bind(const HostSession& session,LiveDoors& doors,
        ptick::WorldTick& world,const Timings& timing,std::optional<b84::rebuild::UserData> checkedProfile,AudioSink audio,
        const std::optional<std::filesystem::path>& rebuiltProfileDirectory,AnimationSink animation,bool timeLimitEnabled) {
    if(!session.active() || session.activeId()!="level_peep")return {};
    try {
        const auto& archive=session.levelData();
        const auto& stage=*session.active();
        auto local=nfh84::assets::parseObjectsXml(text(archive.read("level_peep/objects.xml")));
        auto generic=nfh84::assets::parseObjectsXml(text(archive.read("generic/objects.xml")));
        auto registry=PeepSceneRecords::build(stage.layout,generic,local);
        auto mover=nm::StockPeepNeighbor::bind(stage.layout,generic,local);
        auto antenna=pat::bindRuntimeProfile(text(archive.read("generic/objects.xml")),
            text(archive.read("generic/anims.xml")),text(archive.read("level_peep/objects.xml")),
            text(archive.read("level_peep/anims.xml")),
            text(archive.read("level_peep/level.xml")));
        if(!registry || !mover)return {};
        const auto optionalXml=[&](const char* path){
            return archive.contains(path)?text(archive.read(path)):std::string{};
        };
        auto host=std::unique_ptr<PeepStockHost>(new PeepStockHost(std::move(*registry),std::move(*mover),
            std::move(local),std::move(generic),stage,doors,world,timing,std::move(antenna),
            pmw::hasAuthoredTrigger(optionalXml("level_peep/trigger.xml"))));
        try {
            if(const auto route=session.modText("level_peep/neighbor_path.json"))
                host->mod_=modpath::bindCast("level_peep",*route,{stage.layout,host->generic_,host->local_,
                    nfh84::assets::parseAnimsXml(text(archive.read("generic/anims.xml"))),
                    nfh84::assets::parseAnimsXml(text(archive.read("level_peep/anims.xml")))},&world.scripts(),firstModId);
        } catch(const std::exception& e) {
            host->mod_={};
            host->mod_.notes.push_back(std::string("modloader.bnd: ")+e.what());
        }
        host->recipes_=nfh84::peep::runtimeRecipes(optionalXml("level_peep/combine.xml"));
        if(!host->antennaProfile_)host->recipes_.erase("lir/twistedantenna");
        for(const std::string_view product:{"kit/microwavedirty","lir/twistedantenna","kit/binoculars_glue","lir/sofa_fartbag"})
            if(!nfh84::peep::hasRuntimeReward(stage.tricks,product) ||
               (product=="lir/twistedantenna" &&
                std::none_of(stage.tricks.begin(),stage.tricks.end(),[](const auto& t){
                    return t.name=="lir/twistedantenna" &&
                           nfh84::config::initializeTrickValues(t).quota==std::array<std::int32_t,4>{20,0,0,0} &&
                           t.angryTime.value_or(-1)==-1;
                }))){
                const auto it=host->recipes_.find(product);
                if(it!=host->recipes_.end())host->recipes_.erase(it);
            }
        host->audio_=std::move(audio);
        host->animation_=std::move(animation);
        if(checkedProfile){
            host->profile_=std::move(checkedProfile);
            host->rebuiltProfileDirectory_=rebuiltProfileDirectory;
            const auto* level=host->profile_->findLevel(session.activeId());
            if(!level)return {};
            host->terminal_=b84::rebuild::PeepTerminal::begin(world,*level,timeLimitEnabled);
            if(!host->terminal_)return {};
        }
        if(!b84::rebuild::attachAuthoredGenericNoiseWatches(world.scripts(),optionalXml("generic/trigger.xml")))
            return {};
        return host;
    } catch(const std::exception&) { return {}; }
}
std::int32_t PeepStockHost::evaluateTerminal(std::int32_t previous,
        const std::optional<b84::rebuild::PeepTerminalActor>& woody){
    if(!terminal_)return previous;
    std::optional<b84::rebuild::PeepTerminalPresence> pair;
    const auto n=actor_.snapshot();
    if(woody && (n.room || n.phase==nm::StockNeighborPhase::roomless)) {
        // This bounded profile doesn't issue PauseActorMsg for stock Neighbor.
        // Until that feature is modeled, its established default stays false.
        b84::rebuild::PeepTerminalActor npc{n.room?std::optional<std::string_view>{*n.room}:std::nullopt,actorBit4_?4u:0u};
        pair=b84::rebuild::PeepTerminalPresence{*woody,npc,false};
    }
    return terminal_->evaluate(world_,previous,scorer_,pair);
}
void PeepStockHost::finishTerminal(std::int32_t mode){
    // The original enqueues GameOverAnim and plays its music on the next
    // message drain, not synchronously with this accepted terminal report.
    if(terminal_)terminal_->onModeChanged(world_,mode,scorer_,profile_?&*profile_:nullptr,rebuiltProfileDirectory_);
}

jt::Name PeepStockHost::name(Id id) const {
    if(const auto* extra=modActor(id))return PeepSceneRecords::toName(extra->name());
    const auto* entity=records_.get(id);
    return entity?PeepSceneRecords::toName(entity->name):jt::Name{};
}
jt::Name PeepStockHost::animation(Id id) const {
    if(id==actorId())return actor_.snapshot().animation;
    if(const auto* extra=modActor(id))return PeepSceneRecords::toName(extra->animation());
    const auto* entity=records_.get(id);
    return entity?entity->animation:jt::Name{};
}
void PeepStockHost::setAnimation(Id id,const jt::Name& pose) {
    if(id==actorId())(void)actor_.setScheduledPose(pose);
    else if(auto* extra=modActor(id))extra->setAnimation(pose?std::string(pose->begin(),pose->end()):std::string{});
    else records_.setPose(id,pose);
}

std::optional<psn::GlueIdentity> PeepStockHost::activeGlue() const {
    const auto* e=records_.find(psn::gluedBinoculars);
    if(!e || !e->active || !e->room || !e->point)return std::nullopt;
    return psn::GlueIdentity{e->id,e->incarnation};
}
std::optional<psn::ComboObservation> PeepStockHost::combo() const {
    return psn::ComboObservation{world_.timers().combo_remaining,defaultCombo_};
}
void PeepStockHost::emit(const psn::GlueEvent& event) {
    preludes_+=event.kind==psn::GlueEventKind::preludeVisitor68;
    if(event.kind==psn::GlueEventKind::extendCombo)extendCombo(event.numeric,event.comboPreviouslyActive);
    if(event.kind==psn::GlueEventKind::eventSfx)postAudio(event.numeric);
    if(event.kind==psn::GlueEventKind::musicCue)postAudio(std::nullopt,event.name);
    if(log_.size()<1024){
        const auto at=actor_.snapshot();
        log_.push_back({event.kind,world_.frame(),at.room,at.position});
    }
}
void PeepStockHost::extendCombo(std::uint32_t amount,bool alreadyActive){
    auto& timer=world_.timers();
    timer.combo_remaining=std::max(timer.combo_remaining,amount);
    timer.combo_baseline=defaultCombo_;
    timer.combo_pause=60;
    timer.combo_flag=alreadyActive?1:0;
}
void PeepStockHost::emit(const psn::FartbagEvent& event){
    preludes_+=event.kind==psn::FartbagEventKind::preludeVisitor68;
    if(event.kind==psn::FartbagEventKind::extendCombo)extendCombo(event.numeric,event.comboPreviouslyActive);
    if(event.kind==psn::FartbagEventKind::eventSfx)postAudio(event.numeric);
    if(event.kind==psn::FartbagEventKind::musicCue)postAudio(std::nullopt,event.name);
}
bool PeepStockHost::restoreOrdinarySofa(const psn::FartbagSofaPair& p){
    if(!records_.restoreVariant(PeepSceneRecords::Trap::sofa,p.ordinary.object,p.ordinary.incarnation,
                                p.replacement.object,p.replacement.incarnation,u"ms",1))return false;
    postRestoredAnimation("lir/sofa");
    return true;
}
PeepStockHost::Observation PeepStockHost::observation() const {
    const auto job=script_.lock();
    const auto& score=scorer_.score();
    return {actor_.snapshot(),score.progress,scorer_.distinctCount(),activeGlue().has_value(),score.dirty,
            job?std::optional{job->lastStatus()}:std::nullopt,nearMicrowave_.pending(),
            microwaveSafeChecks_,microwavePlanChecks_,microwaveDispatches_,job?job->state().state:UINT32_MAX};
}
std::vector<PeepSceneRecords::Record> PeepStockHost::drawRecords() const {
    auto records=records_.snapshot();
    const auto at=actor_.snapshot();
    for(auto& record:records)if(record.id==actorId()){
        record.room=at.room;
        record.point=at.position;
        record.animation=at.animation;
    }
    for(const auto& extra:mod_.actors)
        records.push_back({extra->id(),extra->name(),extra->room(),extra->position(),
                           PeepSceneRecords::toName(extra->animation()),extra->visible(),0,extra->layer()});
    return records;
}
psn::StockPeepJob::Observe PeepStockHost::observations(){
    return [this]{
        const auto active=[this](std::string_view name)->std::optional<bool>{
            const auto* e=records_.find(name);return e?std::optional{e->active}:std::nullopt;
        };
        nfh84::episodes::PeepFacts f;
        f.fartbagSofa=active("lir/sofa_fartbag");f.twistedAntenna=active("lir/twistedantenna");
        f.normalBinoculars=active("kit/binoculars");f.gluedBinoculars=active(psn::gluedBinoculars);
        return f;
    };
}
PeepStockHost::Job PeepStockHost::makeUse(const psn::GlueUse& req) {
    const auto* entry=records_.get(req.target);
    const bool retainedLeave=req.objectName=="lir/sofa" && req.actionName=="leave";
    if(req.actor!=actorId() || !entry || entry->name!=req.objectName || (!entry->active && !retainedLeave))return {};
    // Both stock binocular actions approach the retained *normal* marker.
    // A canceled approach also retires from the generic queue, so retirement
    // alone must never pass the use gate or yield a remote reaction.
    if(req.objectName=="kit/binoculars" || req.objectName==psn::gluedBinoculars || req.objectName=="kit/window") {
        const auto marker=actor_.authoredContact(req.objectName=="kit/window"?req.objectName:"kit/binoculars");
        const auto at=actor_.snapshot();
        if(!marker || at.phase!=nm::StockNeighborPhase::arrived || at.failure!=nm::StockNeighborFailure::none ||
           at.room!=marker->room || entry->room!=marker->room || at.position!=marker->contact)return {};
    }
    const auto* def=local_.object(req.objectName);
    if(!def)def=generic_.object(req.objectName);
    if(!def)return {};
    const auto* authored=def->uniqueAction(req.actionName,"neighbor");
    if(!authored)return {};
    std::optional<std::int32_t> autoTime;
    if(req.objectName=="lir/sofa" || req.objectName=="lir/sofa_fartbag"){
        if(req.actionName=="enter")autoTime=timing_.sofa_enter;
        else if(req.actionName=="leave")autoTime=timing_.sofa_leave;
        else if(req.actionName=="sit")autoTime=timing_.sofa_sit;
        else if(req.actionName=="sit_remo")autoTime=timing_.sofa_sit_remo;
        else if(req.actionName=="surprise")autoTime=timing_.sofa_surprise;
    } else if(req.objectName=="kit/binoculars" && req.actionName=="peep") autoTime=timing_.binoculars_peep;
    else if(req.objectName==psn::gluedBinoculars && req.actionName=="peep_glue") autoTime=timing_.binoculars_peep_glue;
    else if(req.objectName=="neighbor") {
        const auto i=timing_.neighbor.find(req.actionName);
        if(i!=timing_.neighbor.end())autoTime=i->second;
    }
    const auto bound=bindQuietAction(*authored,req.target,autoTime);
    if(!bound)return {};
    const jt::ResolvedUsePhase phase{{*bound},std::nullopt};
    return std::make_shared<jt::UseTimingJob>(req.actor,0,false,jt::JobTraits{1,2},[phase](bool){return phase;});
}
PeepStockHost::Job PeepStockHost::useNamed(std::string_view target,std::string_view action) {
    const auto* entity=records_.find(target);
    return entity?makeUse({actorId(),entity->id,target,action}):Job{};
}
PeepStockHost::Job PeepStockHost::approach(nm::StockNeighborGoal goal){
    return actor_.makeApproach(std::move(goal),actorId(),
        [this](auto door,auto room){return doors_.flags(door,room);},
        [this](const nm::AuthoredDoorLeg& leg,Id id)->std::optional<nm::NeighborDoorLease>{
            const auto* a=records_.find(leg.departure.name),*b=records_.find(leg.arrival.name);
            if(!a || !b || !doors_.reserve(a->name,b->name,id))return std::nullopt;
            auto release=[this,a,b,id](void*){(void)doors_.release(a->name,b->name,id);};
            return nm::NeighborDoorLease{a->id,b->id,std::shared_ptr<void>(this,std::move(release))};
        });
}
std::optional<psn::SofaPosition> PeepStockHost::observeActor(Id id) const {
    const auto pose=actor_.snapshot();
    if(id!=actorId() || !pose.room)return std::nullopt;
    return psn::SofaPosition{*pose.room,{pose.position.x,pose.position.y}};
}
std::optional<psn::SofaMarker> PeepStockHost::ordinarySofa() const {
    const auto* sofa=records_.find("lir/sofa");
    const auto* def=local_.object("lir/sofa");
    const auto contact=actor_.authoredContact("lir/sofa");
    if(!sofa || !def || !contact || sofa->room!=contact->room || !sofa->point ||
       *sofa->point!=contact->anchor)return std::nullopt;
    // Both authored offsets are identical for this pinned sofa variant.
    const nfh84::assets::HotspotOffset* out=nullptr;
    for(const auto& hotspot:def->hotspots)if(hotspot.name=="neighbor_out"){
        if(out || !hotspot.offset)return std::nullopt;
        out=&*hotspot.offset;
    }
    if(!out || !contact->named_offset || out->x!=contact->named_offset->x || out->y!=contact->named_offset->y)
        return std::nullopt;
    const psn::SofaPosition point{contact->room,{contact->contact.x,contact->contact.y}};
    return psn::SofaMarker{sofa->id,sofa->incarnation,sofa->active?0x20u:0u,point,point};
}
std::optional<psn::SofaMarker> PeepStockHost::fartbagSofa() const {
    const auto* sofa=records_.find("lir/sofa_fartbag");
    const auto* def=local_.object("lir/sofa_fartbag");
    if(!sofa || !def || sofa->room!="lir" || !sofa->point ||
       *sofa->point!=b84::routing::Point{0,0})return std::nullopt;
    const auto offset=[&](std::string_view key)->std::optional<psn::SofaPosition>{
        const nfh84::assets::HotspotOffset* p=nullptr;
        for(const auto& h:def->hotspots)if(h.name==key){
            if(p || !h.offset)return std::nullopt;
            p=&*h.offset;
        }
        if(!p || p->x!=355 || p->y!=442)return std::nullopt;
        return psn::SofaPosition{*sofa->room,{p->x,p->y}}; // exact base (0,0)
    };
    const auto contact=offset("neighbor"), out=offset("neighbor_out");
    if(!contact || !out)return std::nullopt;
    return psn::SofaMarker{sofa->id,sofa->incarnation,sofa->active?0x20u:0u,*contact,*out};
}
std::optional<psn::FartbagSofaPair> PeepStockHost::sofaPair() const {
    const auto base=ordinarySofa(), product=fartbagSofa();
    if(!base || !product)return {};
    return psn::FartbagSofaPair{*base,*product};
}
PeepStockHost::Job PeepStockHost::makeApproach(Id id,const psn::SofaMarker& marker){
    if(id!=actorId())return {};
    return approach({marker.contact.room,b84::routing::Point{marker.contact.point.x,marker.contact.point.y}});
}
bool PeepStockHost::setActorPosition(Id id,const psn::SofaPosition& expected,const psn::SofaPosition& target){
    if(!(observeActor(id)==std::optional{expected}))return false;
    const auto make=[&](std::string_view name,const auto& marker){
        const auto* record=records_.find(name);
        return marker && marker->neighborOut==target && record && record->point &&
               actor_.applySofaLeave(name,{expected.point.x,expected.point.y},*record->point);
    };
    return make("lir/sofa_fartbag",fartbagSofa()) || make("lir/sofa",ordinarySofa());
}
void PeepStockHost::setActorBit4(Id id,bool set){if(id==actorId())actorBit4_=set;}
std::optional<bool> PeepStockHost::Antenna::baseActive() const{return host_.activeObject(pat::base);}
std::optional<pat::Target> PeepStockHost::Antenna::activeTwisted() const {
    const auto* entry=host_.records_.find(pat::twisted);
    if(!entry || !entry->active || !entry->room || !entry->point)return std::nullopt;
    return pat::Target{entry->id,entry->incarnation,*entry->room,{entry->point->x,entry->point->y}};
}
std::optional<pat::ActorPosition> PeepStockHost::Antenna::actorPosition(Id id) const {
    const auto at=host_.observeActor(id);
    return at?std::optional{pat::ActorPosition{at->room,{at->point.x,at->point.y}}}:std::nullopt;
}
std::optional<pat::Combo> PeepStockHost::Antenna::combo() const {
    const auto c=host_.combo();
    return c?std::optional{pat::Combo{c->remaining,c->defaultDuration}}:std::nullopt;
}
bool PeepStockHost::Antenna::setMoveMode(Id id,std::uint8_t mode){
    return id==host_.actorId() && host_.actor_.setNativeMotionMode(mode);
}
PeepStockHost::Job PeepStockHost::Antenna::approach(Id id,const pat::Target& target,pat::Point point){
    const auto identity=activeTwisted();
    if(id!=host_.actorId() || !identity || *identity!=target || point!=pat::neighbor_contact)return {};
    return host_.sofa_.leaveBefore([this,goal=nm::StockNeighborGoal{target.room,b84::routing::Point{point.x,point.y}}]{
        return host_.approach(goal);
    });
}
bool PeepStockHost::Antenna::restoreBase(const pat::Target& target,std::int32_t layer){
    const auto* base=host_.records_.find(pat::base);
    const auto identity=activeTwisted();
    if(!base || !identity || *identity!=target || !host_.antennaProfile_ || layer!=host_.antennaProfile_->restoredLayer() ||
       !host_.records_.restoreVariant(PeepSceneRecords::Trap::antenna,base->id,base->incarnation,
                                      target.id,target.incarnation,u"ms",layer))return false;
    host_.postRestoredAnimation(pat::base);
    return true;
}
void PeepStockHost::Antenna::emit(const pat::Event& e){
    host_.preludes_+=e.kind==pat::EventKind::preludeVisitor68;
    if(e.kind==pat::EventKind::eventSfx)host_.postAudio(e.number);
    if(e.kind==pat::EventKind::musicCue)host_.postAudio(std::nullopt,e.name);
    if(e.kind!=pat::EventKind::comboTimer || !e.timer)return;
    auto& timer=host_.world_.timers();
    timer.combo_remaining=e.timer->remaining;
    timer.combo_baseline=e.timer->baseline;
    timer.combo_pause=e.timer->pausedFor;
    timer.combo_flag=e.timer->wasActive?1:0;
}
std::optional<pmw::Identity> PeepStockHost::Microwave::activeDirty() const {
    const auto* record=host_.records_.find(pmw::dirtyObject);
    if(!record || !record->active || !record->room || !record->point)return {};
    return pmw::Identity{record->id,record->incarnation};
}
std::optional<pmw::MotionFacts> PeepStockHost::Microwave::motion(Id id,pmw::Identity dirty) const {
    const auto active=activeDirty();
    const auto* record=host_.records_.find(pmw::dirtyObject);
    const auto at=host_.actor_.snapshot();
    // Only the pin-verified dirty placement at origin in its real kit room.
    if(id!=host_.actorId() || !active || *active!=dirty || !record || record->room!="kit" || at.room!=record->room ||
       !record->point || *record->point!=b84::routing::Point{0,0})return {};
    const auto* def=host_.local_.object(pmw::dirtyObject);
    if(!def)return {};
    const nfh84::assets::HotspotOffset* contact=nullptr;
    for(const auto& item:def->hotspots)if(item.name=="neighbor") {
        if(contact || !item.offset)return {};
        contact=&*item.offset;
    }
    if(!contact)return {};
    return pmw::MotionFacts{pmw::dirtyObject,*record->room,*record->room,record->active,
                            pmw::Point{at.position.x,at.position.y},pmw::Point{contact->x,contact->y}};
}
std::optional<pmw::Combo> PeepStockHost::Microwave::combo() const {
    const auto c=host_.combo();
    return c?std::optional{pmw::Combo{c->remaining,c->defaultDuration}}:std::nullopt;
}
PeepStockHost::Job PeepStockHost::Microwave::makeMovement(const pmw::Move& m){
    const auto facts=motion(m.actor,m.dirty);
    if(!facts)return {};
    const auto point=pmw::movementDestination(m.kind,*facts);
    if(!point || point->x!=m.destination.x || point->y!=m.destination.y)return {};
    const nm::StockNeighborGoal goal{std::string(facts->targetRoom),b84::routing::Point{point->x,point->y}};
    return std::make_shared<VerifiedMotion>([this,goal,m]{
        const auto live=motion(m.actor,m.dirty);
        if(!live || live->targetRoom!=goal.room)return PeepStockHost::Job{};
        return host_.approach(goal);
    },[this,goal]{
        const auto at=host_.actor_.snapshot();
        return at.room==goal.room && at.position==*goal.contact && at.phase==nm::StockNeighborPhase::arrived &&
               at.failure==nm::StockNeighborFailure::none;
    });
}
std::shared_ptr<jt::UseTimingJob> PeepStockHost::Microwave::makeUse(const pmw::Use& use){
    return std::dynamic_pointer_cast<jt::UseTimingJob>(host_.makeUse({use.actor,use.target,use.objectName,use.actionName}));
}
bool PeepStockHost::Microwave::restoreMicrowave(pmw::Identity id){
    const auto* normal=host_.records_.find(pmw::cleanObject);
    if(!normal || !host_.records_.restoreVariant(PeepSceneRecords::Trap::microwave,normal->id,
        normal->incarnation,id.object,id.incarnation,u"ms",1))return false;
    host_.postRestoredAnimation(pmw::cleanObject);
    return true;
}
void PeepStockHost::Microwave::emit(const pmw::Notice& e){
    host_.preludes_+=e.kind==pmw::NoticeKind::preludeVisitor68;
    if(e.kind==pmw::NoticeKind::extendCombo)host_.extendCombo(e.numeric,e.comboPreviouslyActive);
    if(e.kind==pmw::NoticeKind::eventSfx)host_.postAudio(e.numeric);
    if(e.kind==pmw::NoticeKind::musicCue)host_.postAudio(std::nullopt,e.name);
}
void PeepStockHost::pollBehaviors(){
    const auto dirty=microwave_.activeDirty();
    if(!dirty)return;
    const auto facts=microwave_.motion(actorId(),*dirty);
    if(!facts || !facts->actorPoint || !facts->liveContact)return;
    (void)nearMicrowave_.poll({true,true,true,false,facts->actorRoom,facts->targetRoom,
                              facts->actorPoint->x,facts->liveContact->x});
    const auto script=script_.lock();
    const auto actor=world_.find_actor(actorId());
    if(!nearMicrowave_.pending() || !actor || !script)return;
    const auto at=actor_.snapshot();
    const bool bare=pmw::safeAtStockHead(actor->jobs,script,false);
    // The projected state-3 Approach has only these two cancel-safe queued
    // owners: in-room WalkStep adapter and ordinary retained Approach. An
    // active door pair, Use, seat, or abstract foreign prefix is not canceled.
    const bool cancelPath=script->state().state==4 && at.phase==nm::StockNeighborPhase::walking && at.mode==nm::MoveMode::normal &&
        sofa_.phase()==psn::SofaPhase::free && actor->jobs.size()==3 &&
        actor->jobs.has_interruptible_prefix(script,2);
    if(!bare && !cancelPath)return;
    ++microwaveSafeChecks_;
    const auto klass=pmw::motionClass(at.animation?std::u16string_view(*at.animation):std::u16string_view{},
                                      static_cast<unsigned>(at.mode));
    const pmw::Dispatch gate{pmw::Gate::dispatch,klass,
        facts->actorPoint->x==facts->liveContact->x && facts->actorPoint->y==facts->liveContact->y};
    const auto plan=nearMicrowave_.preview(gate);
    if(!plan)return;
    ++microwavePlanChecks_;
    auto action=pmw::buildLiveReaction(*plan,actorId(),microwave_,scorer_);
    if(!action)return;
    if(cancelPath && !actor->jobs.discard_interruptible_prefix(script,2))return;
    if(!nearMicrowave_.resolve(gate))return;
    ++microwaveDispatches_;
    script->resumeForSharedBehavior();
    actor->jobs.push(std::move(action));
}
PeepStockHost::Job PeepStockHost::resolve(const psn::Request& req) {
    using K=psn::JobKind;
    if(req.kind==K::enterAfterApproach && req.target=="lir/sofa")return sofa_.enterAfterApproach();
    if(req.kind==K::use){
        if(req.target=="lir/sofa")return sofa_.sit(req.actionOrFallback);
        return useNamed(req.target,req.actionOrFallback);
    }
    if(req.kind==K::walkToRoom)return sofa_.leaveBefore([this,room=std::string(req.target)]{return approach({room,std::nullopt});});
    if(req.kind==K::approach){
        const auto contact=actor_.authoredContact(req.target);
        const auto* marker=records_.find(req.target);
        if(!contact || !marker || marker->room!=contact->room || marker->point!=contact->anchor)return {};
        return sofa_.leaveBefore([this,goal=nm::StockNeighborGoal{contact->room,contact->contact}]{return approach(goal);},true);
    }
    return {};
}
ptick::WorldTick::ActorRef PeepStockHost::schedule(){
    if(!script_.expired())return {};
    auto character=std::make_shared<ptick::TickActor>(actorId());
    auto job=std::make_shared<psn::StockPeepJob>(actorId(),observations(),
        [this](const auto& req){return resolve(req);},[this](std::string_view topic){topic_=topic;},
        [this]{return psn::buildGlueReactionBatch(actorId(),*this,scorer_);},
        [this]{return psn::buildFartbagReactionBatch(actorId(),*this,sofa_,scorer_);},
        [this]{return activeObject("lir/sofa");},
        [this](unsigned step)->std::optional<psn::StockPeepJob::ResolvedBranch>{
            if(!antennaProfile_)
                return activeObject(pat::base)==true && step==6 ?
                    std::optional<psn::StockPeepJob::ResolvedBranch>{{1,6,{}, {}}}:std::nullopt;
            auto plan=pat::prepare(step,actorId(),*antennaProfile_,antenna_,scorer_);
            if(plan.status==pat::Status::blocked)return {};
            return psn::StockPeepJob::ResolvedBranch{plan.next,plan.resume,plan.scriptTopic,std::move(plan.job)};
        });
    script_=job;
    character->jobs.push(std::move(job));
    return character;
}
}

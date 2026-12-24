#include "run_session.hpp"
#include "world_pointer.hpp"
#include "../rebuild_jobs/walk_room_noise.hpp"
#include "../rebuild_pie/pie_stock.hpp"
#include "../rebuild_start/peep_startup.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <functional>

namespace nfh::rebuild {
namespace {
namespace wt=b84::rebuild::tick;
namespace jt=b84::rebuild::timing;
namespace ar=nfh84::peep::ark;
namespace cc=nfh84::classic_container;
constexpr wt::EntityId debugActorId=1;
constexpr wt::EntityId debugDepartureId=2,debugArrivalId=3;
jt::Name actorName(std::string_view name){ return std::u16string(name.begin(),name.end()); }
std::string bytesText(const bnd::Bytes& data){return {data.begin(),data.end()};}
nfh84::assets::ObjectIndex levelObjects(const bnd::Archive& archive,const std::string& id){
    const auto scope=[&](const std::string& path){
        return archive.contains(path)?nfh84::assets::parseObjectsXml(bytesText(archive.read(path))):nfh84::assets::ObjectIndex{};
    };
    return nfh84::assets::overlay(scope("generic/objects.xml"),scope(id+"/objects.xml"));
}
// Named-command world adapter. The stock and player simulation share the
// actor scheduler. Native hit testing, audio and final renderer are separate.
class SessionTickHost final : public wt::TickHost {
public:
    using Presence=std::function<std::optional<b84::rebuild::PeepTerminalActor>()>;
    using AnimationSink=std::function<void(const jt::AnimationActivation&)>;
    explicit SessionTickHost(jt::Name* pose=nullptr,std::array<jt::Name,3>* doorPoses=nullptr,
                          jt::Name depart={},jt::Name arrive={},PeepStockHost* stock=nullptr,Presence woody={},AnimationSink animation={},
                          MailStockHost* mailStock=nullptr,SofaStockHost* sofaStock=nullptr,
                          b84::rebuild::ShowcaseCampaign* classicCampaign=nullptr,
                          ClassicSceneRegistry* pie=nullptr,PieKitchenPrelude* pieStock=nullptr,
                          const nfh84::config::Layout* layout=nullptr)
        : pose_(pose),doorPoses_(doorPoses),names_{jt::Name{u"woody"},std::move(depart),std::move(arrive)},stock_(stock),
          woody_(std::move(woody)), animation_(std::move(animation)), mailStock_(mailStock),sofaStock_(sofaStock),classicCampaign_(classicCampaign),pie_(pie),pieStock_(pieStock),layout_(layout) {}

    RouteStockHost* route=nullptr; // every stage without a host of its own
    jt::Name name(wt::EntityId id) const override {
        if(id>names_.size() && route)return route->name(id);
        return id>=1 && id<=names_.size()?names_[id-1]:stock_?stock_->name(id):mailStock_?mailStock_->name(id):
               sofaStock_?sofaStock_->name(id):pie_ && pie_->get(id)?actorName(pie_->get(id)->name):std::nullopt;
    }
    jt::Name animation(wt::EntityId id) const override {
        if(doorPoses_&&id>=1&&id<=doorPoses_->size())return (*doorPoses_)[id-1];
        if(id>names_.size() && route)return route->animation(id);
        if(id>names_.size() && stock_)return stock_->animation(id);
        if(id>names_.size() && mailStock_)return mailStock_->animation(id);
        if(id>names_.size() && sofaStock_)return sofaStock_->animation(id);
        if(id>names_.size() && pieStock_ && id==pieStock_->actorId())return pieStock_->observation().actor.animation;
        if(id>names_.size() && pie_ && pie_->get(id))return pie_->get(id)->animation;
        return pose_&&id==debugActorId ? *pose_:std::nullopt;
    }
    void set_animation(wt::EntityId id,const jt::Name& next) override {
        if(doorPoses_&&id>=1&&id<=doorPoses_->size())(*doorPoses_)[id-1]=next;
        else if(pose_&&id==debugActorId)*pose_=next;
        else if(id>names_.size()&&route)route->setAnimation(id,next);
        else if(id>names_.size()&&stock_)stock_->setAnimation(id,next);
        else if(id>names_.size()&&mailStock_)mailStock_->setAnimation(id,next);
        else if(id>names_.size()&&sofaStock_)sofaStock_->setAnimation(id,next);
        else if(id>names_.size()&&pieStock_&&id==pieStock_->actorId())pieStock_->setPose(next);
        else if(id>names_.size()&&pie_)(void)pie_->setPose(id,next);
    }
    void emit_animation(const jt::AnimationActivation& packet) override {if(animation_)animation_(packet);}
    std::function<void()> woodyUpdated; // still inside the actor's update slot
    void on_after_actor_update(wt::WorldTick&,wt::EntityId id) override {if(id==debugActorId && woodyUpdated)woodyUpdated();}
    void on_before_input(wt::WorldTick&,std::uint32_t,wt::InputSource) override {
        if(stock_)stock_->pollBehaviors();
    }
    // World::tick 0x43b238..0x43b259 posts a separate MP3 before frame 0
    // advances. Do not infer this music request from SFX event 5.
    std::function<void()> startMusic;
    void on_first_frame(wt::WorldTick&) override { if(startMusic)startMusic(); }
    std::int32_t evaluate_terminal_mode(wt::WorldTick& world,std::int32_t previous) override {
        const auto woody=woody_?woody_():std::nullopt;
        if(stock_)return stock_->evaluateTerminal(previous,woody);
        if(!classicCampaign_ || (!mailStock_ && !sofaStock_ && !route))return previous;
        std::optional<b84::rebuild::StageTerminalPresence> pair;
        const auto actor=route?route->observation().actor:
                         mailStock_?mailStock_->observation().actor:sofaStock_->observation().actor;
        if(woody && (actor.room || actor.phase==b84::motion::StockNeighborPhase::roomless || (route && !route->hasNeighbor()))){
            // Mail's and Sofa's interactions have no hide flag (Pig's bed
            // has); this stock runtime has no source of a PauseActor operation.
            const b84::rebuild::StageTerminalActor next{
                actor.room?std::optional<std::string_view>{*actor.room}:std::nullopt,route?route->actorFlags():0u};
            pair=b84::rebuild::StageTerminalPresence{*woody,next,false};
        }
        return classicCampaign_->evaluate(world,previous,pair);
    }
    void on_terminal_mode_changed(wt::WorldTick& world,std::int32_t mode) override {
        if(stock_)stock_->finishTerminal(mode);
        else if(classicCampaign_)classicCampaign_->onModeChanged(world,mode);
    }
    std::optional<b84::rebuild::GateObject> find_object(const jt::Name& name) const override {
        if(route)return route->scriptObject(name);
        if(mailStock_)return mailStock_->scriptObject(name);
        return sofaStock_?sofaStock_->scriptObject(name):std::nullopt;
    }
    std::optional<b84::rebuild::RoomId> find_room(const jt::Name& name) const override {
        if(!layout_ || !name)return std::nullopt;
        const auto& rooms=layout_->rooms;
        const auto found=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){
            return r.name.size()==name->size() &&
                   std::equal(r.name.begin(),r.name.end(),name->begin());
        });
        if(found==rooms.end())return std::nullopt;
        return static_cast<b84::rebuild::RoomId>(1+(found-rooms.begin()));
    }
    std::int32_t hotspot_x(const b84::rebuild::GateObject& target,const jt::Name& actor) const override {
        if(route && actor!=u"neighbor")return route->hotspotX(target,actor);
        // Mail and Sofa pre-resolve the live neighbor hotspot for nearobj.
        return (mailStock_ || sofaStock_ || route) && actor==u"neighbor" ? target.x : 0;
    }
    jt::Point progress_anchor(wt::EntityId) const override { return {}; }
    void emit_progress(const jt::ProgressUpdate&) override {}
    bool route_behavior(wt::WorldTick&,wt::EntityId id,const jt::Name& message,
                        const jt::Name& target,std::uint32_t flags) override {
        if(route)return route->routeBehavior(id,message,target,flags);
        if(mailStock_)return mailStock_->routeBehavior(id,message,target,flags);
        return sofaStock_ && sofaStock_->routeBehavior(id,message,target,flags);
    }
private:
    jt::Name* pose_;
    std::array<jt::Name,3>* doorPoses_;
    std::array<jt::Name,3> names_;
    PeepStockHost* stock_;
    Presence woody_;
    AnimationSink animation_;
    MailStockHost* mailStock_;
    SofaStockHost* sofaStock_;
    b84::rebuild::ShowcaseCampaign* classicCampaign_;
    ClassicSceneRegistry* pie_;
    PieKitchenPrelude* pieStock_;
    const nfh84::config::Layout* layout_;
};

class DoorContinuation final : public jt::ActorJob {
public:
    using Resume=std::function<jt::Step(jt::ActorJobQueue&,jt::TimingHost&)>;
    explicit DoorContinuation(Resume body): ActorJob({1,1}),body_(std::move(body)) {}
    jt::Step run(jt::ActorJobQueue& q,jt::TimingHost& h) override { return body_(q,h); }
private:
    Resume body_;
};

class WalkJob final : public jt::ActorJob {
public:
    WalkJob(ActorLab& actor,std::optional<b84::motion::MotionTick>& receipt,
            b84::rebuild::ScriptQueue& scripts,bool approach=false)
        : ActorJob({1,2}),actor_(actor),receipt_(receipt),noise_(&scripts),firstApproachTick_(approach) {}
    void retarget() noexcept { noise_.clear(); }
    jt::Step run(jt::ActorJobQueue&,jt::TimingHost& host) override {
        if(!actor_.target())return jt::Step::complete;
        receipt_=actor_.step();
        if(receipt_){
            if(const auto& move=receipt_->move_animation)
                host.emit_animation({u"woody",actorName(move->name),move->frame});
            if(receipt_->noise)noise_.publish(actor_.room(),*receipt_->noise);
            if(const auto& idle=receipt_->idle_animation)
                host.emit_animation({u"woody",actorName(idle->name),idle->frame});
        }
        // Native arrival invokes WalkStep cleanup before any resumed parent.
        if(!actor_.target())noise_.clear();
        // The native immediate helper runs the first WalkStep inside retained
        // parents; an immediate arrival doesn't drain those parents until the
        // next actor update. Later arrivals do drain in their current update.
        const auto defer=std::exchange(firstApproachTick_,false);
        return actor_.target() || (defer && receipt_ && receipt_->status==b84::motion::StepStatus::arrived)
            ?jt::Step::running:jt::Step::complete;
    }
private:
    ActorLab& actor_;
    std::optional<b84::motion::MotionTick>& receipt_;
    b84::rebuild::WalkRoomNoise noise_;
    bool firstApproachTick_;
};
} // namespace

void RunSession::append(TraceKind kind,std::optional<b84::routing::Point> pos) {
    // Diagnostic log, not a save format or a source of simulation state.
    constexpr auto max_trace=4096u;
    if(trace_.size()<max_trace)trace_.push_back({kind,updates_,pos,walkWorld_.frame()});
}
void RunSession::captureAnimation(const jt::AnimationActivation& packet){
    constexpr std::size_t capacity=16384;
    if(!packet.object)return;
    // The renderer follows this journal; a lost packet leaves its clip (and
    // that clip's sounds) looping, so make room by forgetting the oldest.
    if(activations_.size()>=capacity){
        activations_.erase(activations_.begin(),activations_.begin()+capacity/2);
        activationsDropped_+=capacity/2;
    }
    const auto& id=*packet.object;
    if(std::any_of(id.begin(),id.end(),[](char16_t ch){return ch>=128;}))return;
    const auto narrow=std::string(id.begin(),id.end());
    const auto* pieRecord=pieRecords_?pieRecords_->find(narrow):nullptr;
    const auto version=routeStock_?routeStock_->generation(narrow):stock_?stock_->generation(narrow):mailStock_?mailStock_->generation(narrow):
                       sofaStock_?sofaStock_->generation(narrow):pieRecord?pieRecord->incarnation:0;
    // 474af0 sends one shared logical offset for the pair. Mark only the
    // reciprocal departure's enter packet; the renderer will check its
    // exact authored length and bare terminal frame.
    const bool reverseEnter=door_ && door_->reversing && packet.frame==door_->startOffset &&
        narrow==door_->leg.departure.name && packet.animation==jt::Name{u"woody_enter"};
    activations_.push_back({walkWorld_.frame(),packet,version,reverseEnter});
}
void RunSession::captureAudio(std::optional<std::uint32_t> event,std::string_view file){
    if(audioRequests_.size()<2048 && (event.has_value()!=!file.empty()))
        audioRequests_.push_back({walkWorld_.frame(),event,std::string(file),event?worldRandom_.next():0u});
}
std::vector<PeepSceneRecords::Record> RunSession::drawRecords() const {
    // Only the live stage owner may emit records, including inactive variants.
    if(!stageOwned() && !pieRecords_)return {};
    auto out=routeStock_?routeStock_->drawRecords():stock_?stock_->drawRecords():mailStock_?mailStock_->drawRecords():
             sofaStock_?sofaStock_->drawRecords():pieRecords_->snapshot();
    for(auto& record:out){
        if(pieStock_ && record.id==pieStock_->actorId()){
            const auto now=pieStock_->observation().actor;
            record.room=now.room;record.point=now.position;record.animation=now.animation;
        }
        if(door_ && door_->started && record.name==door_->leg.departure.name)record.animation=door_->poses[1];
        if(door_ && door_->started && record.name==door_->leg.arrival.name)record.animation=door_->poses[2];
        if(record.name=="anc/ark") {
            if(arkJob_ && arkJob_->poses[1])record.animation=arkJob_->poses[1];
            else if(arkPose_)record.animation=arkPose_;
        }
        if(combineJob_ && combineJob_->started && record.name==combineJob_->contact.object && combineJob_->poses[1])
            record.animation=combineJob_->poses[1];
        if(classicIntro_ && startup_pending_){
            const auto* edge=classicIntro_->transition();
            if(edge && record.name==edge->departure.name)record.animation=classicPoses_[1];
            if(edge && record.name==edge->arrival.name)record.animation=classicPoses_[2];
        }
        if(const auto box=classicBoxes_.find(record.name);box!=classicBoxes_.end())
            record.animation=classicBox_ && classicBox_->entry.binding.contact().object==record.name?
                classicBox_->poses[1]:box->second.pose;
        if(record.active && classicInstall_ && classicInstall_->started && record.name==classicInstall_->contact.object &&
           classicInstall_->poses[1])record.animation=classicInstall_->poses[1];
        if(routeBox_ && routeBox_->stage && record.name==routeBox_->contact.object)record.animation=routeBox_->poses[1];
        if(hideJob_ && hideJob_->started && record.name==hideBinding_->approach().object)record.animation=hideJob_->poses[1];
    }
    PeepSceneRecords::Record woody{debugActorId,"woody",std::nullopt,std::nullopt,std::nullopt,true,0,
                                    classicIntro_?classicIntro_->snapshot().layer:4};
    if(inDoorPair()){
        woody.point=door_->leg.arrival.exit;
        woody.animation=door_->poses[0];
    } else if(startup_pending_) {
        if(classicIntro_){
            const auto view=classicIntro_->snapshot();
            woody.room=view.room;woody.point=view.position;woody.animation=view.animation;
        } else {
            const auto initial=b84::rebuild::startup::supplied_peep_woody;
            woody.room="room3";
            woody.point=b84::routing::Point{initial.x,initial.y};
            woody.animation=intro_pose_;
        }
    } else if(actor_ && actor_->actor()) {
        woody.room=actor_->room();
        woody.point=actor_->actor()->location.position;
        woody.animation=actorName(actor_->actor()->animation);
        if(arkJob_ && arkJob_->poses[0])woody.animation=arkJob_->poses[0];
        if(classicBox_ && classicBox_->poses[0])woody.animation=classicBox_->poses[0];
        if(routeBox_ && routeBox_->poses[0])woody.animation=routeBox_->poses[0];
        if(combineJob_ && combineJob_->started && combineJob_->poses[0])woody.animation=combineJob_->poses[0];
        if(classicInstall_ && classicInstall_->started && classicInstall_->poses[0])woody.animation=classicInstall_->poses[0];
        if(hideJob_ && hideJob_->started && hideJob_->poses[0])woody.animation=hideJob_->poses[0];
    } else woody.active=false;
    out.push_back(std::move(woody));
    if(caught_)caught_->project(out);
    return out;
}
std::pair<jt::Name,jt::Name> RunSession::hostedActor(jt::EntityId id) const {
    for(auto& r:drawRecords())if(r.id==id)return {actorName(r.name),r.animation};
    return {};
}
// The Peep of the shipped game has the entrance hall of every other episode and
// runs on its route; an edited house without it keeps the Peep host.
bool RunSession::editedPeep(const std::string& id) const {
    if(id!="level_peep")return false;
    try {
        const auto layout=nfh84::config::parseLayout(bytesText(host_.levelData().read("level_peep/level.xml")));
        return std::none_of(layout.rooms.begin(),layout.rooms.end(),[](const auto& r){return r.name=="anc";});
    } catch(const std::exception&){return true;}
}
OpenStage RunSession::openStage(const std::string& id,bool timeLimitEnabled,IntroGate gate) {
    if(!enforceTerminal_ || !b84::rebuild::playableStage(id))return openStageImpl(id,{},{},{},timeLimitEnabled);
    const bool verified=verifiedStages_.count(id)!=0;
    // Freeze the Peep profile before either binding: a file change between
    // probe and live setup must not invalidate an already accepted switch.
    std::optional<b84::rebuild::UserData> peepProfile;
    const bool edited=editedPeep(id);
    if(edited)try {
        peepProfile.emplace(host_.catalog());
        if(rebuiltProfileDirectory_){
            if(!std::filesystem::is_directory(std::filesystem::symlink_status(*rebuiltProfileDirectory_)))
                return OpenStage::invalid_resources;
            peepProfile->load(*rebuiltProfileDirectory_); // Missing file = fresh profile.
        }
    } catch(const std::exception& e){
        host_.last_error_=std::string("Rebuilt profile cannot be used: ")+e.what();
        return OpenStage::invalid_resources;
    }
    // These binders retain references to their own world and door registry;
    // a staged runtime cannot be moved into the live one. Validate a new
    // immutable resource binding while the old scene is still intact. No
    // probe advances a frame or calls the terminal result/profile writer.
    // Classic campaign files are checked before commit in openStageImpl.
    // Do not cache Peep terminal eligibility from a mutable profile.
    if(host_.active() && (!verified || (edited && rebuiltProfileDirectory_))){
        RunSession probe(*this,OpenProbe{});
        const auto result=probe.openStageImpl(id,{},{},peepProfile,timeLimitEnabled);
        if(result!=OpenStage::opened){
            host_.last_error_=probe.data().lastError();
            if(result==OpenStage::invalid_resources && host_.last_error_.empty())
                host_.last_error_="Could not bind scene resources for "+id;
            return result;
        }
    }
    const auto result=openStageImpl(id,{},{},std::move(peepProfile),timeLimitEnabled,gate);
    if(result==OpenStage::opened)verifiedStages_.insert(id);
    return result;
}
// E:43b238 posts the jingle and show event on the first frame; the frame
// counter advances at logic cadence, but +88 is still clear. Never poll
// behaviors, advance actors, or evaluate a terminal result from this path.
bool RunSession::pollEpisodeIntro(std::uint64_t serial,std::uint32_t now) {
    if(!pendingIntro_ || serial!=sceneSerial_ || walkWorld_.updates_enabled())return false;
    if(introPacer_ && !introPacer_->advance_if_due(now,true))return false;
    if(!introPacer_)introPacer_.emplace(now);
    SessionTickHost hooks;
    hooks.startMusic=[this]{captureAudio(std::nullopt,"music/jingle_levelstart.mp3");};
    walkWorld_.advance(hooks);
    return true;
}
// E:4417a0: acknowledge exactly once. The caller owns removal of the UI.
bool RunSession::acknowledgeEpisodeIntro(std::uint64_t serial) {
    if(!pendingIntro_ || serial!=sceneSerial_)return false;
    SessionTickHost hooks;
    if(!walkWorld_.mark_level_ready(hooks))return false;
    pendingIntro_=false;
    introPacer_.reset();
    return true;
}
OpenStage RunSession::openDiagnosticPie() {
    const std::string id="level_pie";
    try {
        const auto& archive=host_.levelData();
        const auto resources=readLevel(archive,id);
        const auto doors=LiveDoors::load(resources.layout);
        if(!doors || !b84::rebuild::startup::ClassicWoodyIntro::bind(archive,id))
            return OpenStage::invalid_resources;
        const auto generic=nfh84::assets::parseObjectsXml(bytesText(archive.read("generic/objects.xml")));
        const auto local=nfh84::assets::parseObjectsXml(bytesText(archive.read(id+"/objects.xml")));
        auto records=ClassicSceneRegistry::build(resources.layout,generic,local);
        if(!records || !records->find("neighbor") || !records->find("kit/applepie"))return OpenStage::invalid_resources;
        auto preview=PieKitchenPrelude::bind(archive,*records);
        // A disabled route must fail before openResources retires the
        // previous scene, not when the stock job first reaches the door.
        if(!preview || !preview->canAttach(*records,*doors))return OpenStage::invalid_resources;
        return openStageImpl(id,std::move(records),std::move(preview));
    } catch (const std::exception&) {return OpenStage::invalid_resources;}
}
OpenStage RunSession::openStageImpl(const std::string& id,std::optional<ClassicSceneRegistry> pieRecords,
                                    std::shared_ptr<PieKitchenPrelude> pieStock,
                                    std::optional<b84::rebuild::UserData> peepProfile,bool timeLimitEnabled,IntroGate gate) {
    const bool edited=editedPeep(id);
    std::optional<b84::rebuild::ShowcaseCampaign> nextClassic;
    if(enforceTerminal_ && !pieRecords && b84::rebuild::playableStage(id) && !edited){
        try {
            nextClassic.emplace(b84::rebuild::ShowcaseCampaign::fromArchive(host_.levelData(),rebuiltProfileDirectory_));
            const auto access=nextClassic->availability(id);
            if(access==b84::rebuild::ShowcaseStageAccess::unknown_catalog_key)return OpenStage::not_in_catalog;
            if(access!=b84::rebuild::ShowcaseStageAccess::available)return OpenStage::locked;
        } catch(const std::exception&) {return OpenStage::invalid_resources;}
    }
    const auto result=pieRecords?host_.openResources(id):host_.openStage(id);
    if(result!=OpenStage::opened)return result;
    ++sceneSerial_;
    pointerRoute_.reset();
    doorPointer_.reset();
    protectedPointer_.reset();
    look_.reset();
    pendingIntro_=gate==IntroGate::waitForPresentation;
    interactionSneak_=false;
    introPacer_.reset();
    walkWorld_=wt::WorldTick{};walker_.reset();pieStock_.reset();pieRecords_=std::move(pieRecords);stock_.reset();mailStock_.reset();sofaStock_.reset();routeStock_.reset();classicIntro_.reset();classicPoses_={};lastWalk_.reset();
    caught_.reset();
    idleJobs_={};
    bindIdle();
    classicCampaign_.reset();
    if(nextClassic){
        classicCampaign_.emplace(std::move(*nextClassic));
        if(!classicCampaign_->begin(walkWorld_,id,timeLimitEnabled))return OpenStage::invalid_resources;
    }
    introFocusFrame_.reset();
    intro_pose_.reset();startup_pending_=false;startup_context_normal_=false;
    actor_.reset();bindings_.reset();trace_.clear();activations_.clear();activationsDropped_=0;audioRequests_.clear();updates_=0;pacer_.reset();peep_.reset();ark_.reset();door_.reset();
    arkJob_.reset();ledger_.reset();liveTimings_.reset();arkPose_.reset();
    classicBox_.reset();classicBoxes_.clear();classicLedger_.reset();pieInstalls_.clear();
    routeBox_.reset();hideouts_.clear();
    hideJob_.reset();hideActor_.reset();hideBinding_.reset();hideObject_.reset();hideState_={};
    combineJob_.reset();classicInstall_.reset();installed_.reset();
    combinations_.clear();declineUse_.reset();declineTextUse_.reset();
    liveDoors_=LiveDoors::load(host_.active()->layout);
    if(edited) {
        // This selects the implemented Peep operations, not archive
        // provenance. PeepStockHost binds each recipe to authored data.
        const auto recipe=nfh84::peep::RecipeSet::providedArchive;
        peep_.emplace(nfh84::episodes::Peep{},recipe);
        ark_.emplace(recipe);
        if(recipe==nfh84::peep::RecipeSet::providedArchive) try {
            const auto& data=host_.levelData();
            const auto local=bytesText(data.read("level_peep/objects.xml"));
            liveTimings_=b84::rebuild::startup::bind_peep_runtime_action_timings(
                bytesText(data.read("generic/objects.xml")),bytesText(data.read("generic/anims.xml")),
                local,bytesText(data.read("level_peep/anims.xml")));
            const auto objects=nfh84::assets::parseObjectsXml(local);
            if(const auto* chest=objects.object("anc/ark"))ledger_=ArkLedger::bind(*chest);
        } catch(const std::exception& e) {
            host_.last_error_=std::string("Peep action data: ")+e.what();
        }
    }
    if(liveDoors_ && liveTimings_ && peepRecipeSet()==nfh84::peep::RecipeSet::providedArchive) {
        stock_=PeepStockHost::bind(host_,*liveDoors_,walkWorld_,*liveTimings_,std::move(peepProfile),
            [this](auto event,auto file){captureAudio(event,file);},rebuiltProfileDirectory_,
            [this](const auto& packet){captureAnimation(packet);},timeLimitEnabled);
        if(stock_){
            // 43a0be appends actors in level.xml order: neighbor2 stands
            // before the stock Neighbor in the supplied Peep.
            auto extra=stock_->modCast().actors.begin();
            for(const auto& room:host_.active()->layout.rooms)for(const auto& p:room.placements){
                if(p.name=="neighbor")walkWorld_.append_actor(stock_->schedule());
                else if(extra!=stock_->modCast().actors.end() && p.name==(*extra)->name())
                    walkWorld_.append_actor((*extra++)->schedule());
            }
        }
        if(stock_)for(const auto& room:host_.active()->layout.rooms)for(const auto& p:room.placements){
            // Same initial placement messages as Loader; unknown definitions
            // don't become sprite events in the rebuilt named scene.
            if(p.name!="woody" && !stock_->activeObject(p.name).has_value())continue;
            const auto pose=nfh84::config::initializeRoomPlacement(p);
            captureAnimation({actorName(p.name),actorName(pose.animation),0});
        }
    }
    if(edited && enforceTerminal_ && !stock_){
        if(host_.last_error_.empty()){
            if(!liveDoors_)host_.last_error_="Peep: invalid door links in level.xml";
            else if(!liveTimings_)host_.last_error_="Peep: unsupported action timings (objects.xml / anims.xml)";
            else host_.last_error_="Peep: scene or Neighbor data does not match the supported profile";
        }
        return OpenStage::invalid_resources;
    }
    host_.last_error_.clear();
    try {
        // Woody starts by his entrance, whatever pose the level gives him.
        auto layout=host_.active()->layout;
        if(!edited)for(auto& room:layout.rooms)for(auto& p:room.placements)if(p.name=="woody")p.animation.reset();
        actor_.emplace(host_.levelData(),host_.activeId(),layout,"woody");
    } catch (const std::exception&) {
        // A missing/unhandled asset may prevent movement, never fabricate it.
    }
    try {
        bindings_.emplace(host_.levelData(),host_.activeId());
    } catch (const std::exception&) {}
    if(edited && actor_ && !actor_->actor() && bindings_){
        startup_pending_=armVerifiedIntro();
        if(!startup_pending_ && actor_->availability()==ActorBindStatus::no_pose){
            // A compatible mod can place Woody somewhere the stock script
            // does not recognize. Start at its actual visible authored pose
            // instead of replaying the stock entrance at invented coordinates.
            if(const auto* room=host_.observedRoom())for(const auto& p:room->placements){
                if(p.name!="woody" || p.kind!=nfh84::config::Placement::Kind::actor || !p.position)continue;
                const auto spawn=nfh84::config::initializeRoomPlacement(p);
                if(spawn.visible && bindings_->frame("woody",spawn.animation,0))try {
                    actor_.emplace(host_.levelData(),host_.activeId(),host_.active()->layout,
                        "woody",ObservedActorPose{room->name,{spawn.position.x,spawn.position.y},spawn.animation});
                } catch(const std::exception&) {}
                break;
            }
        }
    }
    const auto* live=actor_?actor_->actor():nullptr;
    if(edited && enforceTerminal_ && !live && !startup_pending_){
        host_.last_error_="Peep: no usable Woody spawn (placement, animation or walk speeds)";
        return OpenStage::invalid_resources;
    }
    if(live) {
        walker_=std::make_shared<wt::TickActor>(debugActorId);
        walkWorld_.append_actor(walker_);
        SessionTickHost hooks;
        if(!pendingIntro_)walkWorld_.mark_level_ready(hooks);
    } else if(!startup_pending_) {
        startup_pending_=armClassicIntro();
    }
    if(pieRecords_){
        if(!startup_pending_ || !classicIntro_ || !liveDoors_)return OpenStage::invalid_resources;
        pieStock_=std::move(pieStock);
        if(!pieStock_ || !pieStock_->attach(*pieRecords_,*liveDoors_,walkWorld_,
           [this](auto event,auto file){captureAudio(event,file);}))return OpenStage::invalid_resources;
        auto neighbor=std::make_shared<wt::TickActor>(pieStock_->actorId());
        neighbor->jobs.push(pieStock_);
        walkWorld_.append_actor(std::move(neighbor));
        const auto* intro=classicIntro_->transition();
        for(const auto& record:pieRecords_->snapshot())if(record.room && record.animation &&
            (!intro || (record.name!=intro->departure.name && record.name!=intro->arrival.name)))
            captureAnimation({actorName(record.name),record.animation,0});
    }
    if(startup_pending_ && classicIntro_ && liveDoors_){
        auto audio=[this](auto event,auto file){captureAudio(event,file);};
        auto visuals=[this](const auto& packet){captureAnimation(packet);};
        auto* score=classicCampaign_?classicCampaign_->scorer(walkWorld_):nullptr;
        if(classicCampaign_ && !score)return OpenStage::invalid_resources;
        if(id=="level_mail")
            mailStock_=MailStockHost::bind(host_,*liveDoors_,walkWorld_,audio,visuals,score);
        if(id=="level_sofa" && classicLedger_){
            sofaStock_=SofaStockHost::bind(host_,*liveDoors_,walkWorld_,audio,visuals,score);
            if(sofaStock_)sofaStock_->setPaperCountReader([ledger=classicLedger_]{
                return ledger->stock(cc::Source::paperBracket,cc::Item::toiletpaper);
            });
        }
        // Sofa and Mail have exact hosts for their own files. A mod's version
        // of them is run like the other stages, by its route.
        if(!mailStock_ && !sofaStock_ && !edited && !pieRecords_){
            classicBoxes_.clear();
            classicLedger_.reset();
            std::string why;
            routeStock_=RouteStockHost::bind(host_,*liveDoors_,walkWorld_,audio,visuals,score,why);
            if(!routeStock_)host_.last_error_=id+": "+why;
            else {
                routeStock_->setWoodyReader([this]{return woodyPlace();});
                routeStock_->setStartle([this](const char16_t* pose){return startleWoody(pose);});
                for(auto& actor:routeStock_->schedule())walkWorld_.append_actor(std::move(actor));
                const auto* intro=classicIntro_->transition();
                for(const auto& record:routeStock_->drawRecords())if(record.room && record.animation &&
                    (!intro || (record.name!=intro->departure.name && record.name!=intro->arrival.name)))
                    captureAnimation({actorName(record.name),record.animation,0});
            }
        }
        if(mailStock_ || sofaStock_){
            // Authored classic order: the first actor already installed by
            // armClassicIntro is Woody, unlike the Peep placement order.
            walkWorld_.append_actor(mailStock_?mailStock_->schedule():sofaStock_->schedule());
            const auto records=mailStock_?mailStock_->drawRecords():sofaStock_->drawRecords();
            for(const auto& record:records)if(record.room && record.animation)
                captureAnimation({actorName(record.name),record.animation,0});
        }
    }
    if(classicCampaign_ && !mailStock_ && !sofaStock_ && !routeStock_)return OpenStage::invalid_resources;
    loadRefusals();
    append(TraceKind::stage_open,live?std::optional{live->location.position}:std::nullopt);
    return result;
}
// The room and floor point other actors see; none inside a door.
RouteStockHost::Woody RunSession::woodyPlace() const {
    if(inDoorPair())return {};
    if(startup_pending_ && classicIntro_){
        const auto at=classicIntro_->snapshot();
        return {at.room,at.position};
    }
    if(actor_ && actor_->actor())return {std::string(actor_->room()),actor_->actor()->location.position,
                                        hideActor_ && (hideActor_->flags&4u)};
    return {};
}
bool RunSession::armVerifiedIntro() {
    namespace boot=b84::rebuild::startup;
    if (!host_.active() || !liveTimings_ || peepRecipeSet()!=nfh84::peep::RecipeSet::providedArchive ||
        !actor_ || actor_->availability()!=ActorBindStatus::no_pose) return false;
    const auto& rooms=host_.active()->layout.rooms;
    if(std::any_of(rooms.begin(),rooms.end(),[](const auto& r){return r.name=="anc";}))return false;
    const auto* room=host_.observedRoom();
    if(!room || room->name!="room3") return false;
    const nfh84::config::Placement* spawn=nullptr;
    for(const auto& p:room->placements)
        if(p.kind==nfh84::config::Placement::Kind::actor && p.name=="woody" && p.position &&
           p.position->x==boot::supplied_peep_woody.x && p.position->y==boot::supplied_peep_woody.y &&
           p.layer==boot::supplied_peep_woody.layer && !p.animation) {
               if(spawn)return false;
               spawn=&p;
           }
    if(!spawn)return false;
    const auto initial=nfh84::config::initializeRoomPlacement(*spawn);
    if(!initial.visible || initial.animation!="ms2")return false;
    auto actor=std::make_shared<wt::TickActor>(debugActorId);
    boot::Hooks hooks;
    hooks.emit=[this](boot::Signal event,wt::EntityId id){
        if(id==debugActorId && event==boot::Signal::normal_world_context) startup_context_normal_=true;
        if(id==debugActorId && event==boot::Signal::event_sfx_5)captureAudio(5u);
        if(id==debugActorId && event==boot::Signal::actor_message_4e7990_flag_0)introFocusFrame_=sceneFrame();
    };
    if(!boot::install_peep_woody_intro(actor->jobs,debugActorId,
        {boot::RoomEvidence::exact_name_absent,true,true,true},std::move(hooks),liveTimings_->woody))return false;
    intro_pose_=actorName(initial.animation);
    walker_=std::move(actor);
    walkWorld_.append_actor(walker_);
    SessionTickHost host(&intro_pose_);
    if(!pendingIntro_)walkWorld_.mark_level_ready(host);
    return true;
}
bool RunSession::armClassicIntro(){
    namespace boot=b84::rebuild::startup;
    if(!liveDoors_ || !actor_ || actor_->availability()!=ActorBindStatus::no_pose)return false;
    std::string why;
    auto bound=boot::ClassicWoodyIntro::bind(host_.levelData(),host_.activeId(),&why);
    if(!bound)host_.last_error_=host_.activeId()+": "+why;
    if(!bound || !host_.observedRoom() || bound->snapshot().room!=host_.observedRoom()->name)return false;
    if(const auto* leg=bound->transition();leg && (!liveDoors_->active(leg->departure.name,leg->departure.room) ||
                                                   !liveDoors_->active(leg->arrival.name,leg->arrival.room)))return false;
    auto walker=std::make_shared<wt::TickActor>(debugActorId);
    boot::ClassicIntroHooks hooks;
    hooks.flags=[this](auto door,auto room){return liveDoors_->flags(door,room);};
    hooks.reserve=[this](const auto& edge,wt::EntityId actor)->std::optional<boot::ClassicDoorLease>{
        const auto& a=edge.departure.name;
        const auto& b=edge.arrival.name;
        if(!liveDoors_->reserve(a,b,actor))return std::nullopt;
        auto release=[this,a,b,actor](void*){(void)liveDoors_->release(a,b,actor);};
        return boot::ClassicDoorLease{debugDepartureId,debugArrivalId,std::shared_ptr<void>(this,std::move(release))};
    };
    hooks.eventSfxEnabled=true; // World+0x8b constructor default for a fresh run.
    hooks.scripts=&walkWorld_.scripts();
    hooks.emit=[this](boot::Signal event,wt::EntityId id){
        if(id!=debugActorId)return;
        if(event==boot::Signal::normal_world_context)startup_context_normal_=true;
        if(event==boot::Signal::event_sfx_5)captureAudio(5u);
        if(event==boot::Signal::actor_message_4e7990_flag_0)introFocusFrame_=sceneFrame();
    };
    if(!bound->install(walker->jobs,debugActorId,true,std::move(hooks)))return false;
    classicPoses_={bound->snapshot().animation,u"ms",u"ms"};
    classicIntro_=std::move(bound);
    loadClassicContainers();
    loadClassicHideout();
    captureAnimation({u"woody",classicPoses_[0],0});
    if(const auto* t=classicIntro_->transition()){
        captureAnimation({actorName(t->departure.name),classicPoses_[1],0});
        captureAnimation({actorName(t->arrival.name),classicPoses_[2],0});
    }
    walker_=std::move(walker);
    walkWorld_.append_actor(walker_);
    SessionTickHost host;
    if(!pendingIntro_)walkWorld_.mark_level_ready(host);
    return true;
}
void RunSession::loadClassicHideout(){
    if(!classicIntro_ || !host_.active())return;
    try {
        const auto id=host_.activeId();
        const auto& arc=host_.levelData();
        const nfh84::assets::ObjectIndex generic;
        const auto local=levelObjects(arc,id);
        const auto ga=nfh84::assets::parseAnimsXml(bytesText(arc.read("generic/anims.xml")));
        const auto la=nfh84::assets::parseAnimsXml(bytesText(arc.read(id+"/anims.xml")));
        auto layout=host_.active()->layout;
        for(auto& room:layout.rooms)for(auto& p:room.placements)
            if(!p.position)p.position=nfh84::config::initializeRoomPlacement(p).position;
        for(const auto& room:layout.rooms)for(const auto& p:room.placements){
            const auto* def=local.object(p.name);
            if(!def || def->flags!=std::vector<std::string>{"hideout"} ||
               !nfh84::config::initializeRoomPlacement(p).visible)continue;
            auto bound=b84::motion::BoundWoodyHideout::bind(layout,generic,local,ga,la,p.name);
            if(!bound.hideout || bound.hideout->approach().contact!=bound.hideout->exit())continue;
            const auto& info=bound.hideout->approach();
            b84::motion::HideObjectLive live{debugDepartureId,sceneSerial_,info.object,info.room,info.anchor,
                                             0x20u | b84::motion::object_hideout_bit};
            hideouts_.push_back({std::move(*bound.hideout),std::move(live)});
        }
        const auto first=std::find_if(hideouts_.begin(),hideouts_.end(),[](const auto& x){return x.object.name=="anc/wardrobe";});
        if(!hideouts_.empty())selectHideout(first!=hideouts_.end()?first->object.name:hideouts_.front().object.name);
    } catch(const std::exception&) {}
}
bool RunSession::selectHideout(std::string_view name){
    for(const auto& x:hideouts_)if(x.object.name==name){
        hideBinding_=x.binding;hideObject_=x.object;
        return true;
    }
    return false;
}
bool RunSession::isHideout(std::string_view name) const noexcept {
    return std::any_of(hideouts_.begin(),hideouts_.end(),[&](const auto& x){return x.object.name==name;});
}
bool RunSession::useNamedHideout(){
    using Phase=b84::motion::HidePhase;
    const auto phase=hideState_.phase();
    if(!hideBinding_ || !hideObject_ || !actor_ || !actor_->actor() || hideJob_ || terminalReport() ||
       !walker_ || walker_->jobs.size()!=0 || (phase!=Phase::free && phase!=Phase::inside))return false;
    const auto& contact=hideBinding_->approach();
    const auto* room=host_.observedRoom();
    // Hiding locks inspection until Woody leaves. Never allow the named
    // command to strand the observer outside the room that offers Leave.
    if(!room || room->name!=contact.room || actor_->room()!=contact.room)return false;
    const auto entering=phase==Phase::free;
    auto action=std::make_shared<DoorContinuation>([this](jt::ActorJobQueue& q,jt::TimingHost& h){
        auto& current=*hideJob_;
        const auto point=actor_->actor()->location.position;
        if(!current.started){
            if(current.entering)hideActor_=b84::motion::HideActorLive{debugActorId,std::string(actor_->room()),point,0,{},"woody"};
            if(!hideActor_ || hideActor_->position!=point || hideActor_->room!=actor_->room())return jt::Step::complete;
            auto child=current.entering?hideState_.beginEnter(*hideBinding_,*hideActor_,*hideObject_):
                                       hideState_.beginLeave(*hideBinding_,*hideActor_,*hideObject_);
            if(!child)return jt::Step::complete;
            current.poses[0]=actorName(actor_->actor()->animation);
            current.started=q.queue_and_run_immediately(std::move(child),h);
            return jt::Step::running;
        }
        const bool finished=current.entering?hideState_.enterUseFinished(*hideActor_,*hideObject_):hideState_.leaveUseFinished(*hideActor_);
        if(!finished)return jt::Step::running;
        if(routeStock_)routeStock_->setPose(hideObject_->name,current.poses[1]);
        if(const auto& pose=current.poses[0];pose)actor_->setScheduledPose(std::string(pose->begin(),pose->end()));
        if(!current.entering)hideActor_.reset();
        return jt::Step::complete;
    });
    auto walk=entering?std::make_shared<WalkJob>(*actor_,lastWalk_,walkWorld_.scripts(),true):nullptr;
    if(entering && !actor_->walkToContact(contact))return false;
    hideJob_.emplace(HideJobState{entering,false,{std::nullopt,u"ms",std::nullopt}});
    walker_->jobs.push(std::move(action));
    if(walk)walker_->jobs.push(std::move(walk));
    return true;
}
void RunSession::loadClassicContainers(){
    if(!classicIntro_ || !host_.active())return;
    const auto id=host_.activeId();
    if(id!="level_sofa" && id!="level_mail" && !isPieDiagnostic())return;
    const auto ep=isPieDiagnostic()?cc::Episode::pie:(id=="level_sofa"?cc::Episode::sofa:cc::Episode::mail);
    try {
        const auto& arc=host_.levelData();
        const auto local=nfh84::assets::parseObjectsXml(bytesText(arc.read(id+"/objects.xml")));
        const auto generic=nfh84::assets::parseObjectsXml(bytesText(arc.read("generic/objects.xml")));
        const auto localAnims=nfh84::assets::parseAnimsXml(bytesText(arc.read(id+"/anims.xml")));
        const auto genericAnims=nfh84::assets::parseAnimsXml(bytesText(arc.read("generic/anims.xml")));
        const auto* woody=generic.object("woody");
        const auto* surprise=woody?woody->uniqueAction("surprise","woody"):nullptr;
        if(!woody || !woody->gfxKey || !surprise)return;
        const auto timer=[&](const nfh84::assets::ActionDef& a,std::string_view gfx){
            return b84::rebuild::startup::resolve_live_action_duration(a,*woody->gfxKey,gfx,genericAnims,localAnims);
        };
        const auto surprised=timer(*surprise,*woody->gfxKey);
        if(!surprised)return;
        auto layout=host_.active()->layout;
        // The exact classic Loader profile emits (0,0) for missing positions.
        for(auto& room:layout.rooms)for(auto& p:room.placements)
            if(!p.position)p.position=nfh84::config::initializeRoomPlacement(p).position;
        auto seeded=std::make_shared<cc::Ledger>(ep);
        decltype(classicBoxes_) ready;
        for(const auto& descriptor:cc::sources(ep)){
            const auto name=descriptor.target;
            const auto* def=local.object(name);
            if(!def || !def->gfxKey)return;
            const auto* op=def->uniqueAction("open","woody"), *take=def->uniqueAction("take","woody");
            const auto open=op?timer(*op,*def->gfxKey):std::nullopt, taking=take?timer(*take,*def->gfxKey):std::nullopt;
            const auto reach=b84::motion::resolveAuthoredApproach(layout,local,name,"woody");
            if(!open || !taking || !reach.approach)return;
            auto b=cc::Binding::bind(ep,*reach.approach,*def,*woody,{*open,*taking,*surprised});
            if(!b || !seeded->seed(*b))return;
            const nfh84::config::Placement* placed=nullptr;
            for(const auto& room:layout.rooms)if(room.name==reach.approach->room)
                for(const auto& p:room.placements)if(p.name==name)placed=&p;
            if(!placed)return;
            const auto live=nfh84::config::initializeRoomPlacement(*placed);
            ready.emplace(name,ClassicContainerEntry{std::move(*b),live.visible?0x30u:0x10u,actorName(live.animation)});
        }
        classicBoxes_=std::move(ready);classicLedger_=std::move(seeded);
        if(ep!=cc::Episode::pie)return;
        // A missing installation rule does not retire other independently
        // verified combinations. No menu entry for the remaining recipes.
        if(local.object("woody") || *woody->gfxKey!="woody")return;
        const auto combinations=bytesText(arc.read("level_pie/combine.xml"));
        const auto uniqueClip=[&](std::string_view owner,std::string_view pose){
            return bool(genericAnims.find(owner,pose))!=bool(localAnims.find(owner,pose));
        };
        if(!uniqueClip("woody","use_mid") || !uniqueClip("woody","smile"))return;
        const auto add=[&](std::string_view key,b84::routing::Point expected,PieCanInstall permitted){
            const auto* recipe=nfh84::pie::PieStock::verifiedInstaller(combinations,key);
            if(!recipe || recipe->logicDelay!=11 || !local.item(recipe->ingredient) ||
               generic.object(recipe->source) || generic.object(recipe->product))return;
            const auto ingredient=cc::item(recipe->ingredient);
            if(!ingredient || classicLedger_->stock(recipe->container,*ingredient)!=1)return;
            const auto* base=local.object(recipe->source);
            const auto* product=local.object(recipe->product);
            const auto* use=base?base->uniqueAction(recipe->ingredient,"woody"):nullptr;
            if(!base || !product || base->kind!=nfh84::assets::DefKind::object ||
               product->kind!=nfh84::assets::DefKind::object || !base->contents.empty() ||
               !product->contents.empty() || !base->flags.empty() || !product->flags.empty() ||
               base->gfxKey!=recipe->source || product->gfxKey!=recipe->product ||
               !use || use->actorBegin!="use_mid" || use->actorAfter!="smile" || use->explicitTicks!=11 ||
               use->objectBegin!="ms" || use->objectAfter!="ms" ||
               !uniqueClip(recipe->source,"ms") || !uniqueClip(recipe->product,"ms"))return;
            const auto contact=b84::motion::resolveAuthoredApproach(layout,local,recipe->source,"woody");
            const auto bound=bindQuietAction(*use,debugDepartureId,recipe->logicDelay);
            if(!bound || !contact.approach || !contact.approach->named_offset ||
               contact.approach->room!=recipe->room || contact.approach->anchor!=b84::routing::Point{0,0} ||
               contact.approach->contact!=expected)return;
            pieInstalls_.push_back({*contact.approach,*bound,*ingredient,recipe->product,permitted});
        };
        add("toi/aftershave_glue",{475,390},&PieKitchenPrelude::canInstallGlue);
        add("toi/grease_exchanged",{475,390},&PieKitchenPrelude::canInstallGrease);
        add("kit/foamcream",{550,395},&PieKitchenPrelude::canInstallFoam);
    } catch(const std::exception&) {}
}
void RunSession::finishVerifiedIntro() {
    namespace boot=b84::rebuild::startup;
    startup_pending_=false;
    if(!startup_context_normal_)return;
    // The verified missing-room path did not relocate the authored placement.
    std::optional<ObservedActorPose> pose=ObservedActorPose{
        "room3",{boot::supplied_peep_woody.x,boot::supplied_peep_woody.y},"start"};
    if(classicIntro_){
        const auto at=classicIntro_->snapshot();
        if(at.phase!=boot::ClassicIntroPhase::complete || !at.room || at.animation!=jt::Name{u"start"} ||
           !host_.inspectRoom(*at.room))return;
        pose=ObservedActorPose{*at.room,at.position,"start"};
    } else if(intro_pose_!=jt::Name{u"start"})return;
    try {
        actor_.emplace(host_.levelData(),host_.activeId(),host_.active()->layout,"woody",pose);
    } catch (const std::exception&) { actor_.reset(); }
}
bool RunSession::dismissibleLook() const noexcept {
    // Responsiveness override for descriptions and refused items: the original
    // holds priority-1 input during this Use. Only admit our own approach, use
    // and its optional timing child, never a similarly shaped other Use.
    if(!look_ || !look_->childQueued || !walker_)return false;
    const auto& jobs=walker_->jobs;
    // A refusal on the floor of the next room starts without an approach.
    const auto approach=look_->approach.lock(), thought=look_->thought.lock(), head=jobs.head();
    if(jobs.paused() || (approach && !jobs.contains(approach)) || !jobs.contains(thought))return false;
    const auto own=std::size_t{1}+(approach?1u:0u);
    return (jobs.size()==own && head==thought) ||
           (jobs.size()==own+1 && dynamic_cast<const jt::TimedWaitJob*>(head.get())!=nullptr);
}
bool RunSession::replacePointerWalk(const std::function<bool()>& submit) {
    const bool narration=dismissibleLook();
    // Whitelist the model's interruptible leaf/approach chains. A known
    // door approach is safe until it starts its paired UseJob; the owner
    // waiting at a busy departure holds neither lease (47470e/474723).
    if(!actor_ || !actor_->live_ || !walker_ ||
       startupPending() || episodeIntroPending() || terminalReport() ||
       inDoorPair() || hidePhase()!=b84::motion::HidePhase::free ||
       (arkJob_ && arkJob_->phase!=ArkJobState::Phase::approach) ||
       (classicBox_ && classicBox_->child) || (routeBox_ && routeBox_->stage) || (combineJob_ && combineJob_->started) ||
       (classicInstall_ && classicInstall_->started) || (hideJob_ && hideJob_->started) ||
       (look_ && look_->childQueued && !narration))
        return false;
    const auto approach=unsigned(arkJob_.has_value())+unsigned(classicBox_.has_value())+unsigned(routeBox_.has_value())+
                        unsigned(combineJob_.has_value())+unsigned(classicInstall_.has_value())+
                        unsigned(hideJob_.has_value())+unsigned(look_.has_value());
    const bool walking=bool(dynamic_cast<WalkJob*>(walker_->jobs.head().get()));
    if(door_){
        // Exact projected queue: optional approach leaf over the specific,
        // not-started RoomTransition; no child timing or foreign job.
        if(approach || door_->paired || !walker_->jobs.whole_interruptible(1,1+unsigned(walking)) ||
           !walker_->jobs.has_interruptible_prefix(door_->owner,unsigned(walking)))return false;
    }else if(look_){
        // Before the bubble, use normal interruption. Once it is active,
        // require the exact narration chain and let the existing transaction
        // restore it if the new world command is invalid.
        if(approach!=1 || doorPointer_ || pointerRoute_ ||
           (!narration && !walker_->jobs.whole_interruptible(1,1+unsigned(walking))))return false;
    }else if(!actor_->target() || doorPointer_ || pointerRoute_ || approach>1 ||
             !walking || !walker_->jobs.whole_interruptible(1,1+approach))return false;

    // 0x447730 calls cancellation hooks, then puts the new wrapper at the
    // head with immediate=0. The portable approach has not opened a child
    // or taken an item yet. Retain the preflight state for a rejected target
    // and never replace ActorLab, whose address the motion job references.
    const bool audible=audibleOrder();
    jt::ActorJobQueue previous;
    auto& live=*actor_->live_;
    // Replacing a displayed description must not leave the reading pose
    // selected. Preserve it until commit so a rejected click is lossless.
    std::optional<std::string> cancelledPose;
    if(narration && look_->beforeThought && live.actor.animation!=*look_->beforeThought){
        auto restore=*look_->beforeThought;
        cancelledPose=std::exchange(live.actor.animation,std::move(restore));
    }
    const auto priorLeg=std::exchange(live.pending,std::nullopt);
    const auto priorPace=std::exchange(live.pace,FloorPace::walk);
    const auto priorMode=std::exchange(live.actor.mode,b84::motion::MoveMode::normal);
    const auto priorSneak=std::exchange(interactionSneak_,false);
    auto ark=std::exchange(arkJob_,std::nullopt);
    auto box=std::exchange(classicBox_,std::nullopt);
    auto routeBox=std::exchange(routeBox_,std::nullopt);
    auto combine=std::exchange(combineJob_,std::nullopt);
    auto install=std::exchange(classicInstall_,std::nullopt);
    auto hide=std::exchange(hideJob_,std::nullopt);
    auto look=std::exchange(look_,std::nullopt);
    auto door=std::exchange(door_,std::nullopt);
    auto route=std::exchange(pointerRoute_,std::nullopt);
    auto pending=std::exchange(doorPointer_,std::nullopt);
    const auto traceSize=trace_.size();
    walker_->jobs.swap_orders(previous);
    try {
        if(submit() && (!narration || walker_->jobs.size()!=0)){
            if(cancelledPose)captureAnimation({u"woody",actorName(live.actor.animation),0});
            if(audible)recordPointerRejection();
            return true; // enqueue only, do not advance the world
        }
    } catch(const std::exception&) {
        // A failed binding/allocation must not abandon the old walk.
    }
    walker_->jobs.swap_orders(previous);
    door_=std::move(door);
    pointerRoute_=std::move(route);
    doorPointer_=std::move(pending);
    live.pending=priorLeg;
    live.pace=priorPace;
    live.actor.mode=priorMode;
    if(cancelledPose)live.actor.animation=std::move(*cancelledPose);
    interactionSneak_=priorSneak;
    arkJob_=std::move(ark);
    classicBox_=std::move(box);
    routeBox_=std::move(routeBox);
    combineJob_=std::move(combine);
    classicInstall_=std::move(install);
    hideJob_=std::move(hide);
    look_=std::move(look);
    trace_.resize(traceSize);
    return false;
}

bool RunSession::clickWalk(b84::routing::Point p,FloorPace pace) {
    if(commandPending())return false;
    const auto* room=host_.observedRoom();
    if(!actor_||!room||!actor_->click(room->name,p,pace))return false;
    queueWalkJob();
    append(TraceKind::path_request,actor_->target());
    return true;
}
bool RunSession::edgeWalk(bool right) {
    if(commandPending())return false;
    const auto* room=host_.observedRoom();
    if(!actor_||!room||!actor_->walkToEdge(room->name,right))return false;
    queueWalkJob();
    append(TraceKind::path_request,actor_->target());
    return true;
}
bool RunSession::walkToInteraction(std::string_view object) {
    if(commandPending() || (installed_ && object=="kit/binoculars"))return false;
    const auto* room=host_.observedRoom();
    if(!actor_ || !room || actor_->room()!=room->name || !walker_ || walker_->jobs.size()!=0)
        return false;
    const auto reach=authoredReach(object,"woody");
    if(!reach || !reach->approach || !actor_->walkToContact(*reach->approach))return false;
    queueWalkJob();
    append(TraceKind::path_request,actor_->target());
    return true;
}
std::optional<RunSession::LookState> RunSession::prepareLook(std::string_view room,std::string_view target,
                                                   std::uint64_t incarnation) const {
    // 43f8cb ordinary UseObject case after container/door/hide flags.
    // 4077a0 sends singleuse through Combine, not this receiver.
    if(!bindings_ || !stageOwned() ||
       hidePhase()!=b84::motion::HidePhase::free)return {};
    const auto* def=bindings_->exactObject(target);
    const auto* woody=bindings_->exactObject("woody");
    if(!def || def->kind!=nfh84::assets::DefKind::object || !def->flags.empty() ||
       !woody || woody->kind!=nfh84::assets::DefKind::actor)return {};
    const auto reach=authoredReach(target,"woody");
    if(!reach || !reach->approach || !reach->approach->named_offset || reach->approach->room!=room)return {};
    const auto records=drawRecords();
    if(std::count_if(records.begin(),records.end(),[&](const auto& r){
        return r.active && r.name==target && r.room==room && r.point==reach->approach->anchor &&
               r.incarnation==incarnation;
    })!=1)return {};
    // 4732d0 resolves this as Woody's own authored action, not an
    // invented object's action or its localized HUD verb.
    const auto* use=woody->uniqueAction("lookat","woody");
    if(!use || !use->explicitTicks || *use->explicitTicks<0 ||
       use->actorAfter || use->objectBegin || use->objectAfter || (use->noise && *use->noise!=0) ||
       (use->actorBegin && !bindings_->frame("woody",*use->actorBegin,0)))return {};
    jt::ResolvedAction action;
    if(use->actorBegin)action.actor_begin=actorName(*use->actorBegin); // without one he keeps his pose
    action.duration=*use->explicitTicks;
    if(use->behavior && use->behaviorActor){
        action.behavior=actorName(*use->behavior);
        action.behavior_recipient=actorName(*use->behaviorActor);
    }
    return LookState{*reach->approach,std::move(action),incarnation};
}

bool RunSession::queueLook(std::string_view target,std::uint64_t incarnation,FloorPace pace){
    if(commandPending() || !actor_ || !actor_->actor() || !walker_ || walker_->jobs.size()!=0 ||
       (pace==FloorPace::sneak && !actor_->canSneak()))return false;
    const auto* room=host_.observedRoom();
    if(!room || room->name!=actor_->room())return false;
    auto ready=prepareLook(room->name,target,incarnation);
    return ready && queueObjectThought([](const RunSession& s,const LookState& x,std::string_view){
        return s.prepareLook(x.contact.room,x.contact.object,x.incarnation);
    },std::move(*ready),{},pace);
}
// Approach(object, Use): 473690 for a look, 440667 for a refused item.
bool RunSession::queueObjectThought(
        std::optional<LookState>(*again)(const RunSession&,const LookState&,std::string_view),
        LookState ready,std::string_view item,FloorPace pace){
    auto approach=std::make_shared<DoorContinuation>([this,again,held=std::string(item)](jt::ActorJobQueue& q,jt::TimingHost&){
        auto& current=*look_;
        if(current.childQueued)return jt::Step::complete;
        if(!actor_ || !actor_->actor() || actor_->room()!=current.contact.room ||
           actor_->actor()->location.position!=current.contact.contact ||
           !again(*this,current,held))
            return jt::Step::complete;
        pushThoughtUse(q);
        return jt::Step::running;
    });
    auto walk=std::make_shared<WalkJob>(*actor_,lastWalk_,walkWorld_.scripts(),true);
    if(!actor_->walkToContact(ready.contact))return false;
    look_=std::move(ready);
    look_->approach=approach;
    interactionSneak_=pace==FloorPace::sneak;
    walker_->jobs.push(std::move(approach));
    walker_->jobs.push(std::move(walk));
    append(TraceKind::path_request,actor_->target());
    return true;
}
// 47351a (Look) and 4404ba (declinetext) build the same protected
// UseJob with different action / auxiliary string pairs. Only its begin
// and resume phases change the visible thought, never the mouse release.
void RunSession::pushThoughtUse(jt::ActorJobQueue& q){
    const jt::ResolvedUsePhase phase{{look_->definition},std::nullopt};
    auto use=std::make_shared<jt::UseTimingJob>(debugActorId,0,false,jt::JobTraits{0,2},
        [this,phase](bool finishing){
            auto& live=*look_;
            const auto& pose=finishing?live.definition.actor_after:live.definition.actor_begin;
            if(!finishing && actor_ && actor_->actor())
                live.beforeThought=actor_->actor()->animation;
            const bool applied=actor_ && (!pose || actor_->setScheduledPose(std::string(pose->begin(),pose->end())));
            if(finishing || applied){
                live.visible=!finishing;
                append(finishing?TraceKind::look_finished:TraceKind::look_started,live.contact.contact);
            }
            return phase;
        });
    look_->thought=use;
    q.push(std::move(use));
    look_->childQueued=true;
}
b84::rebuild::Catalog RunSession::progressCatalog() const {
    auto out=host_.catalog();
    if(!rebuiltProfileDirectory_)return out;
    b84::rebuild::UserData profile(out);
    if(!profile.load(*rebuiltProfileDirectory_))return out;
    for(auto& level:out.levels){
        const auto* saved=profile.findLevel(level.name);
        if(!saved || level.state<b84::rebuild::LevelState::playable)continue;
        level.state=std::max(level.state,saved->state);
        level.score=saved->score;
        level.quota=saved->quota;
    }
    return out;
}
void RunSession::loadRefusals(){
    if(!bindings_ || !stageOwned())return;
    try {
        const auto& archive=host_.levelData();
        std::vector<AuthoredCombination> rows;
        for(const auto& node:nfh84::assets::parseAttributeXml(bytesText(archive.read(host_.activeId()+"/combine.xml")))){
            const auto name=node.attrs.find("name"),wrong=node.attrs.find("wrong");
            if(node.tag!="combination" || name==node.attrs.end())return;
            AuthoredCombination row{name->second,wrong!=node.attrs.end() && wrong->second=="true",{}};
            for(const auto& child:node.children){
                const auto part=child.attrs.find("name");
                if(child.tag!="ingredient" || part==child.attrs.end())return;
                row.ingredients.push_back(part->second);
            }
            rows.push_back(std::move(row));
        }
        const auto generic=nfh84::assets::parseAnimsXml(bytesText(archive.read("generic/anims.xml")));
        const auto local=nfh84::assets::parseAnimsXml(bytesText(archive.read(host_.activeId()+"/anims.xml")));
        const auto* woody=bindings_->exactObject("woody");
        const auto bind=[&](std::string_view name)->std::optional<jt::ResolvedAction>{
            const auto* use=woody?woody->uniqueAction(name,"woody"):nullptr;
            if(!use || !use->actorBegin || !use->actorAfter || use->objectBegin || use->objectAfter ||
               use->behavior || !bindings_->frame("woody",*use->actorBegin,0) ||
               !bindings_->frame("woody",*use->actorAfter,0))return {};
            const auto ticks=b84::rebuild::startup::resolve_live_action_duration(
                *use,woody->gfxKey,std::nullopt,generic,local);
            if(!ticks)return {};
            jt::ResolvedAction action;
            action.actor_begin=actorName(*use->actorBegin);
            action.actor_after=actorName(*use->actorAfter);
            action.duration=*ticks;
            return action;
        };
        declineUse_=bind("decline");
        declineTextUse_=bind("declinetext");
        combinations_=std::move(rows);
    } catch(const std::exception&) {
        // Incomplete custom data keeps the old "nothing happens" result.
        declineUse_.reset();declineTextUse_.reset();
    }
}
std::optional<std::string_view> RunSession::refusal(std::string_view target,std::string_view item) const {
    if(!declineUse_ || target.empty() || hidePhase()!=b84::motion::HidePhase::free || heldItem(item)<=0)return {};
    // 43c2c0 walks the target's own combinations and takes the first that
    // contains the other operand; no such row is index -1 and a null recipe.
    for(const auto& row:combinations_){
        const auto has=[&](std::string_view name){
            return std::find(row.ingredients.begin(),row.ingredients.end(),name)!=row.ingredients.end();
        };
        if(!has(target) || !has(item))continue;
        if(!row.wrong || !declineTextUse_)return {};
        return std::string_view{row.name};
    }
    return std::string_view{};
}
std::optional<RunSession::LookState> RunSession::prepareRefusal(std::string_view room,std::string_view target,
        std::uint64_t incarnation,std::string_view item) const {
    const auto key=refusal(target,item);
    if(!key)return {};
    const auto reach=authoredReach(target,"woody");
    if(!reach || !reach->approach || reach->approach->room!=room)return {};
    const auto records=drawRecords();
    if(std::none_of(records.begin(),records.end(),[&](const auto& r){
        return r.active && r.name==target && r.room==room && r.incarnation==incarnation;
    }))return {};
    LookState out{*reach->approach,key->empty()?*declineUse_:*declineTextUse_,incarnation};
    out.kind=key->empty()?LookState::Kind::decline:LookState::Kind::wrongText;
    out.wrongKey=*key;
    return out;
}
bool RunSession::queueRefusal(std::string_view target,std::uint64_t incarnation,std::string_view item,FloorPace pace){
    if(commandPending() || !actor_ || !actor_->actor() || !walker_ || walker_->jobs.size()!=0 ||
       (pace==FloorPace::sneak && !actor_->canSneak()))return false;
    const auto* room=host_.observedRoom();
    if(!room || room->name!=actor_->room())return false;
    auto ready=prepareRefusal(room->name,target,incarnation,item);
    return ready && queueObjectThought([](const RunSession& s,const LookState& x,std::string_view held){
        return s.prepareRefusal(x.contact.room,x.contact.object,x.incarnation,held);
    },std::move(*ready),item,pace);
}
bool RunSession::queueFloorRefusal(std::string_view item,FloorPace pace,bool arrived){
    const auto* room=host_.observedRoom();
    if(commandPending() || !room || !actor_ || !actor_->actor() || room->name!=actor_->room() ||
       !walker_ || walker_->jobs.size()!=0 || actor_->target() ||
       (pace==FloorPace::sneak && !actor_->canSneak()))return false;
    const auto key=refusal(room->name,item);
    if(!key)return false;
    const auto at=actor_->actor()->location.position;
    look_=LookState{{{},room->name,at,std::nullopt,at},key->empty()?*declineUse_:*declineTextUse_,0};
    look_->kind=key->empty()?LookState::Kind::decline:LookState::Kind::wrongText;
    look_->wrongKey=*key;
    interactionSneak_=pace==FloorPace::sneak;
    // 4405ad..440606: WalkToRoom, then Use. Arrival from the door
    // chain already completes the room leg, never walk to the floor pixel.
    if(arrived)pushThoughtUse(walker_->jobs);
    else {auto approach=std::make_shared<DoorContinuation>(
        [this,held=std::string(item),phase=0](jt::ActorJobQueue& q,jt::TimingHost&) mutable {
            if(look_->childQueued)return jt::Step::complete;
            // Sequence queues its first child non-immediately (4765d4).
            // WalkToRoom submits the same-room move immediately, then
            // resumes on the next update (476363/47637e).
            if(phase++<2)return jt::Step::running;
            if(!actor_ || actor_->room()!=look_->contact.room ||
               refusal(look_->contact.room,held)!=std::string_view{look_->wrongKey})return jt::Step::complete;
            pushThoughtUse(q);
            return jt::Step::running;
        });
        look_->approach=approach;
        walker_->jobs.push(std::move(approach));
    }
    return true;
}
bool RunSession::useNamedDoor(std::string_view departure){return scheduleDoor(departure,false);}
bool RunSession::routeToAdjacentRoom(std::string_view target,FloorPace pace){
    const auto* room=host_.observedRoom();
    if(!room || !actor_ || actor_->room()!=room->name || room->name==target)return false;
    const nfh84::config::Edge* link=nullptr;
    // A house of tangled doors may have two to the same room.
    for(const auto& edge:room->edges)if(edge.target==target && (!link || (liveDoors_ && !liveDoors_->active(link->doorIn,room->name))))link=&edge;
    return link && scheduleDoor(link->doorIn,true,pace);
}
std::optional<RunSession::DoorState> RunSession::validatedDoor(std::string_view departure,bool roomRoute) const{
    const auto* room=host_.observedRoom();
    if(commandPending() || !liveDoors_ || !room || !actor_ || !actor_->actor() || room->name!=actor_->room() ||
       !walker_ || walker_->jobs.size()!=0 || (peepRecipeSet()!=nfh84::peep::RecipeSet::providedArchive &&
        (!classicIntro_ || classicIntro_->snapshot().phase!=b84::rebuild::startup::ClassicIntroPhase::complete)))
        return std::nullopt;
    return prepareDoor(*room,departure,roomRoute);
}
std::optional<RunSession::DoorState> RunSession::prepareDoor(const nfh84::config::Room& room,
                                                            std::string_view departure,bool roomRoute) const{
    const nfh84::config::Edge* link=nullptr;
    for(const auto& edge:room.edges)if(edge.doorIn==departure){
        if(link)return std::nullopt;
        link=&edge;
    }
    if(!link)return std::nullopt;
    try {
        const auto& archive=host_.levelData();
        const auto& layout=host_.active()->layout;
        // The menu asks this for every door in the room, over and over.
        if(!doorDefs_ || doorDefs_->first!=sceneSerial_){
        auto defs=nfh84::assets::parseObjectsXml(bytesText(archive.read(host_.activeId()+"/objects.xml")));
        if(routeStock_)b84::rebuild::startup::resolve_door_ticks(defs,[&]{
            return std::pair{nfh84::assets::parseAnimsXml(bytesText(archive.read("generic/anims.xml"))),
                             nfh84::assets::parseAnimsXml(bytesText(archive.read(host_.activeId()+"/anims.xml")))};
        });
        doorDefs_.emplace(sceneSerial_,std::move(defs));
        }
        const auto& defs=doorDefs_->second;
        const auto found=b84::motion::resolveAuthoredDoorGeometry(layout,defs,room.name,link->target,"woody",departure);
        if(!found.leg || found.leg->departure.name!=departure || found.leg->arrival.name!=link->doorOut)return std::nullopt;
        const auto* enterDef=defs.object(departure);
        const auto* leaveDef=defs.object(link->doorOut);
        if(!enterDef || !leaveDef || (!roomRoute && enterDef->defaultActions!=std::vector<std::string>{"goto"}))return std::nullopt;
        if(roomRoute && (!liveDoors_->active(found.leg->departure.name,found.leg->departure.room) ||
                          !liveDoors_->active(found.leg->arrival.name,found.leg->arrival.room)))return std::nullopt;
        auto bound=bindDoorPair(*enterDef,*leaveDef,debugDepartureId,debugArrivalId,"woody");
        if(!bound)return std::nullopt;
        const auto* leave=leaveDef->uniqueAction("leave","woody");
        if(!leave || !leave->actorAfter)return std::nullopt;
        auto post=ActorLab(archive,host_.activeId(),layout,"woody",ObservedActorPose{
            found.leg->arrival.room,found.leg->arrival.exit,*leave->actorAfter});
        if(!post.actor())return std::nullopt;
        return DoorState{*found.leg,std::move(*bound),std::move(post),{},false,false,false,0,0,{},{},{}};
    } catch (const std::exception&) { return std::nullopt; }
}
bool RunSession::scheduleDoor(std::string_view departure,bool roomRoute,FloorPace pace){
    if(pace==FloorPace::sneak && (!actor_ || !actor_->canSneak()))return false;
    auto prepared=validatedDoor(departure,roomRoute);
    if(!prepared)return false;
    try {
        auto continuation=std::make_shared<DoorContinuation>([this](jt::ActorJobQueue& q,jt::TimingHost& h){
            if(!door_ || !actor_ || !actor_->actor())return jt::Step::complete;
            if(!door_->started) {
                const auto& from=door_->leg.departure;
                if(!door_->reversing && (actor_->room()!=from.room ||
                   actor_->actor()->location.position!=from.approach)) {
                    return jt::Step::complete;
                }
                // 0x47471d / 0x4748fc: a busy departure selects ms3 at
                // frame zero, retaining the approach until the next tick.
                // While waiting, drawRecords still observes the live actor.
                if(liveDoors_->busy(from.name)){
                    if(jt::play_animation_if_changed(h,debugActorId,u"ms3",0))
                        actor_->setScheduledPose("ms3");
                    return jt::Step::running;
                }
                if(!door_->reversing){
                    door_->poses[0]=actorName(actor_->actor()->animation);
                    for(const auto& record:drawRecords()){
                        if(record.name==from.name)door_->poses[1]=record.animation;
                        if(record.name==door_->leg.arrival.name)door_->poses[2]=record.animation;
                    }
                }
                const auto paired=door_->bound.makeJob(debugActorId,door_->startOffset,{1,2});
                if(!paired)return jt::Step::complete;
                if(!liveDoors_->reserve(from.name,door_->leg.arrival.name,debugActorId))return jt::Step::running;
                door_->saved=door_->poses;
                door_->paired=paired;
                door_->started=q.queue_and_run_immediately(paired,h);
                if(!door_->started) {
                    liveDoors_->release(from.name,door_->leg.arrival.name,debugActorId);
                    return jt::Step::complete;
                }
                door_->effectiveStart=sceneFrame()-static_cast<std::uint32_t>(door_->startOffset);
                append(TraceKind::door_pair_started,door_->leg.arrival.exit);
                return jt::Step::running;
            }
            // Timing child has completed. End pose must come from the pair.
            if(!liveDoors_->release(door_->leg.departure.name,door_->leg.arrival.name,debugActorId))return jt::Step::complete;
            if(door_->poses[0]!=actorName(door_->post.actor()->animation))return jt::Step::complete;
            if(host_.inspectRoom(door_->leg.arrival.room)) {
                actor_=std::move(door_->post);
                door_->committed=true;
                append(TraceKind::door_committed,actor_->actor()->location.position);
            }
            return jt::Step::complete;
        });
        auto walk=std::make_shared<WalkJob>(*actor_,lastWalk_,walkWorld_.scripts(),true);
        const auto& from=prepared->leg.departure;
        if(!actor_->walkToContact({from.name,from.room,from.anchor,std::nullopt,from.approach}))return false;
        door_.emplace(std::move(*prepared));
        interactionSneak_=pace==FloorPace::sneak;
        door_->owner=continuation;
        walker_->jobs.push(std::move(continuation));
        walker_->jobs.push(std::move(walk));
        append(TraceKind::path_request,actor_->target());
        return true;
    } catch (const std::exception&) { return false; }
}
// Subset of 474af0: a reciprocal, placed quiet pair with an identified
// RoomTransition owner and only the paired UseJob/timed wait above it.
bool RunSession::reverseDoor(){
    if(!door_ || !door_->started || !doorPointer_ || !doorPointer_->reverse ||
       !liveDoors_ || !walker_ || terminalReport())return false;
    auto& old=*door_;
    auto& queue=walker_->jobs;
    const auto count=queue.size();
    if(count<2 || count>3 || !queue.has_interruptible_prefix(old.owner,count-1) ||
       !old.paired || !old.paired->resuming() || !queue.has_interruptible_prefix(old.paired,count-2) ||
       (count==3 && !std::dynamic_pointer_cast<jt::TimedWaitJob>(queue.head())))
        return false;
    const auto& rooms=host_.active()->layout.rooms;
    const auto room=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){return r.name==old.leg.arrival.room;});
    if(room==rooms.end())return false;
    auto reverse=prepareDoor(*room,old.leg.arrival.name,true);
    if(!reverse || reverse->leg.arrival.name!=old.leg.departure.name ||
       reverse->leg.arrival.room!=old.leg.departure.room)return false;

    // 4772f0 remembers the previous actor/object name per entry. With a
    // quiet two-door pair this is the initial state for both objects, but
    // the second entry's actor name is the first entry's begin name.
    const auto& entries=old.bound.actions.entries;
    if(entries.size()!=2 || !old.saved[0] || !old.saved[1] || !old.saved[2] ||
       entries[0].object!=debugDepartureId || entries[1].object!=debugArrivalId)
        return false;
    std::int32_t duration=0;
    for(const auto& a:reverse->bound.actions.entries)duration=std::max(duration,a.duration);
    reverse->startOffset=reversedDoorOffset(old.effectiveStart,sceneFrame(),duration);
    reverse->owner=old.owner;

    if(!liveDoors_->release(old.leg.departure.name,old.leg.arrival.name,debugActorId))return false;
    // The full prefix and both object identities were checked above. No
    // other actor/job runs until the old quiet-pair state is restored.
    (void)queue.discard_interruptible_prefix(old.owner,count-1);
    const std::array<jt::Name,3> names{u"woody",actorName(old.leg.departure.name),actorName(old.leg.arrival.name)};
    const auto restore=[&](std::size_t slot,const jt::Name& saved){
        if(!saved || old.poses[slot]==saved)return;
        old.poses[slot]=saved;
        captureAnimation({names[slot],saved,0});
    };
    for(std::size_t n=0;n<entries.size();++n){
        if(entries[n].actor_begin)restore(0,n && entries[0].actor_begin?entries[0].actor_begin:old.saved[0]);
        if(entries[n].object_begin)restore(n+1,old.saved[n+1]);
        walkWorld_.scripts().remove_first_by_name(names[n+1]);
    }
    reverse->poses={std::move(old.poses[0]),std::move(old.poses[2]),std::move(old.poses[1])};
    reverse->reversing=true;
    door_.emplace(std::move(*reverse));
    if(audibleOrder())recordPointerRejection();
    pointerRoute_.reset();
    interactionSneak_=false;
    if(actor_)actor_->interactionSneak(false);
    return true;
}

// A committed door updates both actor_ and the observed room. Resume only
// after the outgoing lease, timings and continuations have all retired.
void RunSession::continuePointerRoute(){
    auto route=std::move(*pointerRoute_);
    pointerRoute_.reset();
    if(!actor_ || !actor_->actor() || route.next>=route.rooms.size() ||
       actor_->room()!=route.rooms[route.next] || commandPending())return;
    if(++route.next<route.rooms.size()){
        if(routeToAdjacentRoom(route.rooms[route.next],route.pace))pointerRoute_.emplace(std::move(route));
        return;
    }
    if(!route.object.empty()){
        // An installation/repair since the click invalidates the target,
        // even if an object with the same spelling is visible again.
        const auto records=drawRecords();
        const auto found=std::find_if(records.begin(),records.end(),[&](const auto& r){
            return r.active && r.name==route.object && r.room==route.rooms.back() &&
                   r.incarnation==route.incarnation;
        });
        if(found==records.end())return;
        if(const auto row=diagnosticClickAction(*this,route.object,route.item))
            (void)dispatchDiagnosticAction(*this,*row,route.pace);
        else if(route.item.empty())(void)queueLook(route.object,route.incarnation,route.pace);
        else (void)queueRefusal(route.object,route.incarnation,route.item,route.pace);
    }else if(route.combineHotspot){
        if(canFloorSoap(actor_->room(),route.item,*route.combineHotspot))
            (void)queueFloorSoap(route.item,*route.combineHotspot,route.pace);
    }else if(!route.item.empty()){
        (void)queueFloorRefusal(route.item,route.pace,true);
    }else if(route.floor){
        (void)clickWalk(*route.floor,route.pace);
    }
    // A wall click ends at the last door's authored exit, with no floor leg.
}

bool RunSession::useNamedArk(){
    if(classicIntro_)return useClassicContainer("anc/ark");
    const auto* room=host_.observedRoom();
    if(commandPending() || !ledger_ || !liveTimings_ || !room || !actor_ || !actor_->actor() || room->name!=actor_->room() ||
       !walker_ || walker_->jobs.size()!=0 || peepRecipeSet()!=nfh84::peep::RecipeSet::providedArchive)
        return false;
    const auto reach=authoredReach("anc/ark","woody");
    if(!reach || !reach->approach || reach->approach->room!=room->name)return false;
    try {
        const auto& archive=host_.levelData();
        const auto local=nfh84::assets::parseObjectsXml(bytesText(archive.read("level_peep/objects.xml")));
        const auto generic=nfh84::assets::parseObjectsXml(bytesText(archive.read("generic/objects.xml")));
        const auto* chest=local.object("anc/ark");const auto* woody=generic.object("woody");
        if(!chest || !woody)return false;
        const auto* open=chest->uniqueAction("open","woody");
        const auto* take=chest->uniqueAction("take","woody");
        const auto* surprise=woody->uniqueAction("surprise","woody");
        if(!open || !take || !surprise)return false;
        const auto a=bindQuietAction(*open,debugDepartureId,liveTimings_->ark_open);
        const auto b=bindQuietAction(*take,debugDepartureId,liveTimings_->ark_take);
        const auto c=bindQuietAction(*surprise,debugActorId,liveTimings_->woody_surprise);
        if(!a || !b || !c)return false;
        ArkJobState job{ar::Flow(peepRecipeSet()),ArkJobState::Phase::approach,
                        {*a,*b,*c},{jt::Name{},arkPose_,jt::Name{}},*reach->approach};
        // Named input: exact placement/parser flag; single actor, current room
        // present, no previous jobs to interrupt. No mouse visibility claim.
        if(job.flow.requestUse({true,true,true,true}).status!=ar::Status::emitted)return false;
        auto continuation=std::make_shared<DoorContinuation>([this](jt::ActorJobQueue& q,jt::TimingHost& h){
            using Phase=ArkJobState::Phase;
            auto& current=*arkJob_;
            const auto start=[&](unsigned index,TraceKind trace){
                const jt::ResolvedUsePhase phase{{current.actions[index]},std::nullopt};
                auto use=std::make_shared<jt::UseTimingJob>(debugActorId,0,false,jt::JobTraits{0,2},
                                                           [phase](bool){return phase;});
                q.queue_and_run_immediately(std::move(use),h);
                append(trace,current.contact.contact);
            };
            if(current.phase==Phase::approach){
                if(actor_->room()!=current.contact.room || actor_->actor()->location.position!=current.contact.contact ||
                   current.flow.advance(ar::Signal::approachFinished).status!=ar::Status::emitted)
                    return jt::Step::complete;
                current.poses[0]=actorName(actor_->actor()->animation);
                current.phase=Phase::opening;
                start(0,TraceKind::ark_open_started);
            } else if(current.phase==Phase::opening) {
                current.phase=Phase::transferReady; // native child queued non-immediately
            } else if(current.phase==Phase::transferReady) {
                const auto next=current.flow.advance(ar::Signal::openFinished,ledger_->stock);
                if(next.status!=ar::Status::emitted || next.count!=1)return jt::Step::complete;
                if(next.phase==ar::Phase::taking) {current.phase=Phase::taking;start(1,TraceKind::ark_take_started);}
                else if(next.phase==ar::Phase::surprised) {current.phase=Phase::surprise;start(2,TraceKind::ark_surprise_started);}
                else return jt::Step::complete;
            } else if(current.phase==Phase::taking) {
                const auto transfer=current.flow.advance(ar::Signal::takeFinished,ledger_->stock);
                if(!ledger_->applyTake(transfer))return jt::Step::complete;
                append(TraceKind::ark_transfer,current.contact.contact);
                current.phase=Phase::finalizing;
            } else {
                if(current.phase==Phase::surprise &&
                   current.flow.advance(ar::Signal::surpriseFinished).status!=ar::Status::advanced)
                    return jt::Step::complete;
                const auto final=current.flow.advance(ar::Signal::parentFinishes,ledger_->stock);
                if(final.status!=ar::Status::completed || final.count!=1)return jt::Step::complete;
                arkPose_=actorName(final.events[0].actionOrItem);
                if(const auto& pose=current.poses[0];pose)
                    actor_->setScheduledPose(std::string(pose->begin(),pose->end()));
                append(TraceKind::ark_finished,current.contact.contact);
                return jt::Step::complete;
            }
            return jt::Step::running;
        });
        auto walk=std::make_shared<WalkJob>(*actor_,lastWalk_,walkWorld_.scripts(),true);
        if(!actor_->walkToContact(*reach->approach))return false;
        arkJob_.emplace(std::move(job));
        walker_->jobs.push(std::move(continuation));
        walker_->jobs.push(std::move(walk));
        append(TraceKind::path_request,actor_->target());
        return true;
    } catch(const std::exception&) { return false; }
}
int RunSession::heldItem(std::string_view key) const noexcept {
    if(routeStock_)return routeStock_->held(key);
    if(ledger_)return ledger_->held(key);
    const auto item=cc::item(key);
    return classicLedger_ && item?classicLedger_->held(*item):0;
}
bool RunSession::useClassicContainer(std::string_view target){
    if(commandPending() || !classicLedger_ || !actor_ || !actor_->actor() || !walker_ || walker_->jobs.size()!=0)
        return false;
    const auto record=classicBoxes_.find(target);
    const auto* visible=host_.observedRoom();
    if(record==classicBoxes_.end() || !(record->second.flags&0x20u) || !visible ||
       record->second.binding.contact().room!=visible->name || actor_->room()!=visible->name)return false;
    const auto& contact=record->second.binding.contact();
    const auto observed=[this]()->std::optional<cc::Observation>{
        if(!classicBox_ || !actor_ || !actor_->actor())return {};
        const auto& b=classicBox_->entry.binding.contact();
        const auto at=actor_->actor()->location.position;
        return cc::Observation{{debugActorId,sceneSerial_},{debugDepartureId,sceneSerial_},"woody",b.object,
            std::string(actor_->room()),b.room,{at.x,at.y},classicBox_->entry.flags};
    };
    auto continuation=std::make_shared<DoorContinuation>([this,observed](jt::ActorJobQueue& q,jt::TimingHost& h){
        auto& current=*classicBox_;
        const auto& b=current.entry.binding.contact();
        if(!current.child){
            current.poses[0]=actorName(actor_->actor()->animation);
            current.child=cc::UseJob::make(current.entry.binding,classicLedger_,observed,[this](const cc::Notice& n){
                using K=cc::NoticeKind;
                const auto point=classicBox_->entry.binding.contact().contact;
                if(n.kind==K::opened)append(TraceKind::ark_open_started,point);
                else if(n.kind==K::takeStarted)append(TraceKind::ark_take_started,point);
                else if(n.kind==K::surpriseStarted)append(TraceKind::ark_surprise_started,point);
                else if(n.kind==K::transfer)append(TraceKind::ark_transfer,point);
                else if(n.kind==K::finalized)append(TraceKind::ark_finished,point);
            });
            if(!current.child)return jt::Step::complete;
            q.queue_and_run_immediately(current.child,h);
            return jt::Step::running;
        }
        if(current.child->phase()!=cc::Phase::completed)return jt::Step::complete;
        if(const auto& p=current.poses[0];p)actor_->setScheduledPose(std::string(p->begin(),p->end()));
        classicBoxes_.at(b.object).pose=current.poses[1];
        return jt::Step::complete;
    });
    auto walk=std::make_shared<WalkJob>(*actor_,lastWalk_,walkWorld_.scripts(),true);
    if(!actor_->walkToContact(contact))return false;
    classicBox_.emplace(ClassicBoxState{record->second,{std::nullopt,record->second.pose,std::nullopt},{}});
    walker_->jobs.push(std::move(continuation));
    walker_->jobs.push(std::move(walk));
    append(TraceKind::path_request,actor_->target());
    return true;
}
// 0x47ef50: open, then take one of every item or shrug at an empty box.
bool RunSession::useRouteContainer(std::string_view target){
    const auto* room=host_.observedRoom();
    if(commandPending() || !routeStock_ || !routeStock_->isContainer(target) || !room || !actor_ || !actor_->actor() ||
       actor_->room()!=room->name || !walker_ || walker_->jobs.size()!=0)return false;
    const auto reach=authoredReach(target,"woody");
    if(!reach || !reach->approach || reach->approach->room!=room->name)return false;
    auto continuation=std::make_shared<DoorContinuation>([this](jt::ActorJobQueue& q,jt::TimingHost& h){
        auto& now=*routeBox_;
        const auto& name=now.contact.object;
        const auto use=[&](std::string_view owner,std::string_view key,bool onBox){
            auto action=routeStock_->action(owner,key,"woody");
            if(!action)return false;
            action->object=onBox?std::optional<jt::EntityId>{debugDepartureId}:std::nullopt;
            const jt::ResolvedUsePhase phase{{*action},std::nullopt};
            return q.queue_and_run_immediately(std::make_shared<jt::UseTimingJob>(debugActorId,0,false,jt::JobTraits{0,2},
                [phase](bool){return phase;}),h);
        };
        const auto stocked=[&]{
            const auto all=routeStock_->contents(name);
            return std::any_of(all.begin(),all.end(),[](const auto& x){return x.second>0;});
        };
        const auto finish=[&]{
            if(const auto& pose=now.poses[0];pose)actor_->setScheduledPose(std::string(pose->begin(),pose->end()));
            routeStock_->setPose(name,stocked()?jt::Name{u"ms"}:jt::Name{u"empty"});
            append(TraceKind::ark_finished,now.contact.contact);
            return jt::Step::complete;
        };
        if(now.stage==0){
            if(actor_->room()!=now.contact.room || actor_->actor()->location.position!=now.contact.contact ||
               !routeStock_->isContainer(name))return jt::Step::complete;
            now.stage=1;
            now.poses[0]=actorName(actor_->actor()->animation);
            now.poses[1]=routeStock_->record(name)->animation;
            append(TraceKind::ark_open_started,now.contact.contact);
            if(use(name,"open",true))return jt::Step::running;
        }
        if(now.stage==1){
            now.stage=2;
            if(stocked()){
                append(TraceKind::ark_take_started,now.contact.contact);
                routeStock_->takeAll(name);
                append(TraceKind::ark_transfer,now.contact.contact);
                if(use(name,"take",true))return jt::Step::running;
            } else {
                append(TraceKind::ark_surprise_started,now.contact.contact);
                if(use("woody","surprise",false))return jt::Step::running;
            }
        }
        return finish();
    });
    auto walk=std::make_shared<WalkJob>(*actor_,lastWalk_,walkWorld_.scripts(),true);
    if(!actor_->walkToContact(*reach->approach))return false;
    routeBox_.emplace(RouteBoxState{*reach->approach,{},0});
    walker_->jobs.push(std::move(continuation));
    walker_->jobs.push(std::move(walk));
    append(TraceKind::path_request,actor_->target());
    return true;
}
const RouteStockHost::Recipe* RunSession::routeRecipe(std::string_view target,std::string_view item,bool floor) const {
    if(!routeStock_)return nullptr;
    const RouteStockHost::Recipe* any=nullptr;
    for(const auto& r:routeStock_->recipes())if(r.floor==floor && (r.target==target || !r.call.empty()) && r.item==item){
        const auto* base=routeStock_->record(target);
        if(routeStock_->canInstall(r,floor?target:base && base->room?std::string_view{*base->room}:std::string_view{}))return &r;
        any=&r;
    }
    return any;
}
bool RunSession::combineRoute(std::string_view target,std::string_view item){
    const auto* room=host_.observedRoom();
    const auto* recipe=routeRecipe(target,item,false);
    if(commandPending() || !recipe || !actor_ || !actor_->actor() || !room || actor_->room()!=room->name ||
       !walker_ || walker_->jobs.size()!=0)return false;
    auto action=routeStock_->action(target,item.empty()?"use":item,"woody");
    // 0x4772f0 passes over a use the object has no action for, and 0x44ae60
    // applies the recipe on its next turn all the same.
    if(!action)action.emplace();
    const auto reach=authoredReach(target,"woody");
    if(!reach || !reach->approach || reach->approach->room!=room->name)return false;
    action->object=debugDepartureId;
    const auto ready=[this,recipe,room=room->name]{return routeStock_->canInstall(*recipe,room);};
    const auto commit=[this,recipe,room=room->name]{return routeStock_->install(*recipe,room);};
    return queueBoundInstall(*reach->approach,*action,item.empty()?reach->approach->anchor:b84::routing::Point{0,0},
                             !item.empty(),ready,commit);
}
bool RunSession::combineNamed(std::string_view target,std::string_view item){
    if(routeStock_)return combineRoute(target,item);
    if(mailStock_ || sofaStock_ || isPieDiagnostic())return combineClassic(target,item);
    for(const auto& recipe:peepRecipes)
        if(!item.empty() && recipe.target==target && recipe.item==item)return installNamed(recipe.trap);
    return false;
}
bool RunSession::combineClassic(std::string_view target,std::string_view item){
    if(commandPending() || !classicLedger_ || !actor_ || !actor_->actor() ||
       !walker_ || walker_->jobs.size()!=0)return false;
    const auto* room=host_.observedRoom();
    if(!room || actor_->room()!=room->name)return false;
    if(isPieDiagnostic()){
        for(std::size_t i=0;i<pieInstalls_.size();++i){
            const auto& spec=pieInstalls_[i];
            if(target!=spec.contact.object || item!=cc::name(spec.ingredient))continue;
            const auto ticket=pieInstallTicket(i,room->name);
            return ticket && queuePieInstall(*ticket);
        }
        return false;
    }
    if(mailStock_){
        const auto* recipe=mailStock_->profile().recipe(target,item);
        const auto* action=mailStock_->profile().action(target,item,"woody");
        if(!recipe || !action || item.empty())return false;
        const auto bound=bindQuietAction(action->definition,debugDepartureId,action->logicDelay);
        const auto reach=authoredReach(target,"woody");
        if(!bound || !reach || !reach->approach || reach->approach->room!=room->name)return false;
        return queueClassicInstall(*mailStock_,*recipe,*reach->approach,*bound);
    }
    if(!sofaStock_)return false;
    const auto& profile=sofaStock_->profile();
    const auto recipe=std::find_if(profile.recipes.begin(),profile.recipes.end(),[&](const auto& r){
        return r.base==target && r.ingredient==item && r.room==room->name;
    });
    if(recipe==profile.recipes.end())return false;
    const auto bound=sofaStock_->bindInstall(*recipe,debugDepartureId);
    const auto reach=authoredReach(target,"woody");
    if(!bound || !reach || !reach->approach || reach->approach->room!=recipe->room ||
       reach->approach->contact!=recipe->woodyContact)return false;
    return queueClassicInstall(*sofaStock_,*recipe,*reach->approach,*bound);
}

std::optional<RunSession::PieInstallTicket> RunSession::pieInstallTicket(
        std::size_t index,std::string_view room) const {
    if(index>=pieInstalls_.size() || !pieRecords_ || !pieStock_ || !classicLedger_ ||
       host_.activeId()!="level_pie")return {};
    const auto& spec=pieInstalls_[index];
    if(room!=spec.contact.room || classicLedger_->held(spec.ingredient)!=1 ||
       !(pieStock_.get()->*spec.permitted)())return {};
    const auto* base=pieRecords_->find(spec.contact.object);
    const auto* product=pieRecords_->find(spec.product);
    if(!base || !product || !base->active || product->active || base->room!=room ||
       base->point!=spec.contact.anchor || base->layer!=1 || !base->gfxOrder ||
       base->animation!=u"ms" || product->gfxOrder)return {};
    return PieInstallTicket{index,sceneSerial_,{base->id,base->incarnation},{product->id,product->incarnation}};
}

bool RunSession::queuePieInstall(const PieInstallTicket& chosen) {
    if(chosen.binding>=pieInstalls_.size())return false;
    const auto& spec=pieInstalls_[chosen.binding];
    const auto ready=[this,chosen,room=spec.contact.room]{
        const auto now=pieInstallTicket(chosen.binding,room);
        return now && now->scene==chosen.scene && now->base==chosen.base && now->product==chosen.product;
    };
    // 0x44b41f -> 0x449f80: inventory click places at (0,0), NOT the
    // actor's contact. The neighbor can latch the base during Woody's use;
    // a stale action spends nothing and never registers a replacement.
    const auto commit=[this,chosen,ingredient=spec.ingredient,product=spec.product]{
        if(!classicLedger_->spendIf(ingredient,[this,chosen]{
            return pieRecords_->replace(chosen.base.id,chosen.base.incarnation,
                chosen.product.id,chosen.product.incarnation,b84::routing::Point{0,0},1,u"ms");
        }))return false;
        captureAnimation({actorName(product),u"ms",0});
        return true;
    };
    return queueBoundInstall(spec.contact,spec.definition,{0,0},true,ready,commit);
}

template<class Stock,class Recipe>
bool RunSession::queueClassicInstall(Stock& stock,const Recipe& recipe,const b84::motion::AuthoredApproach& contact,
                                     const jt::ResolvedAction& action){
    const auto ingredient=cc::item(recipe.ingredient);
    if(!recipe.ingredient.empty() && !ingredient)return false;
    const auto ready=[this,&stock,recipe,ingredient,room=contact.room]{
        return (!ingredient || classicLedger_->held(*ingredient)) && stock.canInstall(recipe,room);
    };
    const auto commit=[this,&stock,recipe,ingredient,room=contact.room]{
        return stock.install(recipe,room) && (!ingredient || classicLedger_->spend(*ingredient));
    };
    return queueBoundInstall(contact,action,ingredient?b84::routing::Point{0,0}:contact.anchor,ingredient.has_value(),ready,commit);
}

template<class Ready,class Commit>
bool RunSession::queueBoundInstall(const b84::motion::AuthoredApproach& contact,const jt::ResolvedAction& action,
                                    b84::routing::Point product,bool withItem,Ready ready,Commit commit,bool approach){
    if(!ready())return false;
    // The queued job retires before its stage's stock owner and ledger. A
    // request is not an install: revalidate location and stock at both edges.
    auto continuation=std::make_shared<DoorContinuation>([this,ready,commit,product](jt::ActorJobQueue& q,jt::TimingHost& h){
        auto& current=*classicInstall_;
        const auto cancel=[&]{
            // The presentation clock only receives journaled activations;
            // dropping the pending use alone would leave use_mid looping.
            if(current.started)jt::play_animation_if_changed(h,debugActorId,
                actorName(actor_->actor()->animation),0);
            return jt::Step::complete;
        };
        if(actor_->room()!=current.contact.room || actor_->actor()->location.position!=current.contact.contact ||
           !ready())return cancel();
        if(!current.started){
            current.poses[0]=actorName(actor_->actor()->animation);
            if(pieRecords_)current.poses[1]=pieRecords_->find(current.contact.object)->animation;
            if(routeStock_)if(const auto* record=routeStock_->record(current.contact.object))current.poses[1]=record->animation;
            const jt::ResolvedUsePhase configured{{current.definition},std::nullopt};
            auto job=std::make_shared<jt::UseTimingJob>(debugActorId,0,false,jt::JobTraits{1,2},
                [configured,ready](bool resuming){
                    // Don't play a success pose for a vanished target.
                    return resuming && !ready()?jt::ResolvedUsePhase{}:configured;
                });
            current.started=q.queue_and_run_immediately(std::move(job),h);
            if(!current.started)return jt::Step::complete;
            append(TraceKind::combine_started,current.contact.contact);
            return jt::Step::running;
        }
        if(!commit())return cancel();
        if(const auto& pose=current.poses[0];pose)actor_->setScheduledPose(std::string(pose->begin(),pose->end()));
        captureAudio(0u);
        append(TraceKind::combine_committed,product);
        return jt::Step::complete;
    });
    auto walk=approach?std::make_shared<WalkJob>(*actor_,lastWalk_,walkWorld_.scripts(),true):nullptr;
    if(approach && !actor_->walkToContact(contact))return false;
    classicInstall_=ClassicInstallState{contact,action,{},withItem,false};
    walker_->jobs.push(std::move(continuation));
    if(walk){
        walker_->jobs.push(std::move(walk));
        append(TraceKind::path_request,actor_->target());
    }
    return true;
}
// 0x436a30: CombineMsg(item, nothing). No approach: in any room, or inside a hideout.
bool RunSession::startItem(std::string_view item){
    using Phase=b84::motion::HidePhase;
    const auto* recipe=routeStock_?routeStock_->directRecipe(item):nullptr;
    const bool hidden=hidePhase()==Phase::inside;
    if(!recipe || !actor_ || !actor_->actor() || !walker_ || walker_->jobs.size()!=0 || hideJob_ ||
       terminalReport() || (!hidden && hidePhase()!=Phase::free))return false;
    const bool call=!recipe->call.empty();
    auto action=routeStock_->action(call?recipe->call:recipe->target,
                                    (hidden?"inv_":"")+std::string(item),"woody");
    const auto* base=routeStock_->record(recipe->target);
    if(!action || (!call && (!base || !base->room)))return false;
    if(call)action->object.reset();
    else action->object=debugDepartureId;
    const std::string here(actor_->room()),room=call?here:*base->room;
    const auto at=actor_->actor()->location.position;
    const auto ready=[this,recipe,room]{return routeStock_->canInstall(*recipe,room);};
    const auto commit=[this,recipe,room,at]{return routeStock_->install(*recipe,room,at);};
    // The zero-length walk leaves a walking pose; in a hideout it would show him.
    return queueBoundInstall({call?std::string{}:recipe->target,here,at,std::nullopt,at},*action,{0,0},true,
                             ready,commit,!hidden);
}
bool RunSession::useItem(std::string_view item){
    using Phase=b84::motion::HidePhase;
    if(!directItem(item) || heldItem(item)<=0 || !actor_ || !walker_ ||
       startupPending() || episodeIntroPending() || terminalReport())return false;
    DoorPointer order{DoorPointer::Kind::item,{},{},std::string(item),{},0,FloorPace::walk};
    if(inDoorPair()){
        protectedPointer_.reset();
        doorPointer_=std::move(order);
        return true;
    }
    // A protected job keeps the latest order until it ends.
    if((hideJob_ && (hideJob_->started || hidePhase()!=Phase::free)) ||
       (arkJob_ && arkJob_->phase!=ArkJobState::Phase::approach) || (classicBox_ && classicBox_->child) ||
       (routeBox_ && routeBox_->stage) || (combineJob_ && combineJob_->started) ||
       (classicInstall_ && (classicInstall_->started || !actor_->target())) ||
       (look_ && look_->childQueued && !dismissibleLook())){
        if(hideJob_ && protectedPointer_)
            order.replaces=protectedPointer_->running?std::make_shared<DoorPointer>(*protectedPointer_):protectedPointer_->replaces;
        doorPointer_.reset();
        protectedPointer_=std::move(order);
        return true;
    }
    if(hidePhase()==Phase::inside || (!actor_->target() && !door_ && !look_))return startItem(item);
    return replacePointerWalk([&]{return startItem(item);});
}
bool RunSession::canFloorSoap(std::string_view room,std::string_view item,b84::routing::Point at) const noexcept {
    if(routeStock_){
        const auto* recipe=item.empty()?nullptr:routeRecipe(room,item,true);
        return recipe && hidePhase()==b84::motion::HidePhase::free && routeStock_->canInstall(*recipe,room);
    }
    return mailStock_ && classicLedger_ && item=="soap" && heldItem(item)>0 &&
           hidePhase()==b84::motion::HidePhase::free && mailStock_->canPlaceFloorSoap(room,at);
}
bool RunSession::queueFloorSoap(std::string_view item,b84::routing::Point at,FloorPace pace){
    const auto* here=host_.observedRoom();
    if(commandPending() || !here || !actor_ || !actor_->actor() || actor_->room()!=here->name ||
       !walker_ || walker_->jobs.size()!=0 || (pace==FloorPace::sneak && !actor_->canSneak()) ||
       !canFloorSoap(here->name,item,at) || !bindings_)return false;
    if(routeStock_){
        const auto* recipe=routeRecipe(here->name,item,true);
        auto action=recipe->call.empty()?routeStock_->action("woody","laydown","woody"):
                                         routeStock_->action(recipe->call,item,"woody");
        if(!action)return false;
        action->object.reset();
        const auto ready=[this,recipe,room=here->name]{return routeStock_->canInstall(*recipe,room);};
        const auto commit=[this,recipe,room=here->name,at]{return routeStock_->install(*recipe,room,at);};
        if(!queueBoundInstall({{},here->name,at,std::nullopt,at},*action,at,true,ready,commit))return false;
        interactionSneak_=pace==FloorPace::sneak;
        return true;
    }
    const auto* use=mailStock_->profile().action("woody","laydown","woody");
    auto action=use?bindQuietAction(use->definition,debugActorId,use->logicDelay):std::nullopt;
    if(!action || !use->definition.actorAfter ||
       !bindings_->frame("woody",*use->definition.actorBegin,0) ||
       !bindings_->frame("woody",*use->definition.actorAfter,0))return false;
    action->object.reset();
    const auto ready=[this,room=here->name,at]{return canFloorSoap(room,"soap",at);};
    const auto commit=[this,room=here->name,at]{
        return classicLedger_->spendIf(cc::Item::soap,[&]{return mailStock_->placeFloorSoap(room,at);});
    };
    // This is the exact GoToThen contact (both axes); ordinary floor
    // clicks instead project cursor X and path1.Y.
    const b84::motion::AuthoredApproach contact{{},here->name,at,std::nullopt,at};
    if(!queueBoundInstall(contact,*action,at,true,ready,commit))return false;
    interactionSneak_=pace==FloorPace::sneak;
    return true;
}
bool RunSession::useNamedAntenna(){
    if(sofaStock_)return combineClassic("lir/tv","");
    return installNamed(PeepSceneRecords::Trap::antenna);
}

bool RunSession::installNamed(PeepSceneRecords::Trap trap){
    using namespace nfh84::peep;
    using Trap=PeepSceneRecords::Trap;
    const auto recipe=std::find_if(peepRecipes.begin(),peepRecipes.end(),[trap](const auto& r){return r.trap==trap;});
    if(recipe==peepRecipes.end())return false;
    const auto ingredient=recipe->target,product=PeepSceneRecords::variantName(trap),item=recipe->item;
    const std::string_view actionName=item.empty()?"use":item;
    const auto* room=host_.observedRoom();
    // Same-room named command, not the native mouse hit test. Both recipe
    // definition and the actual live object incarnation must authorize it.
    if(commandPending() || !stock_ || !liveTimings_ || !ledger_ || (!item.empty() && !ledger_->held(item)) ||
       !room || !actor_ || !actor_->actor() || room->name!=actor_->room() || !walker_ || walker_->jobs.size()!=0 ||
       !stock_->canInstall(trap,room->name) || peepRecipeSet()!=RecipeSet::providedArchive)return false;
    const auto reach=authoredReach(ingredient,"woody");
    if(!reach || !reach->approach || reach->approach->room!=room->name)return false;
    try {
        const auto& archive=host_.levelData();
        const auto local=nfh84::assets::parseObjectsXml(bytesText(archive.read("level_peep/objects.xml")));
        const auto* normal=local.object(ingredient);const auto* replacement=local.object(product);
        if(!normal || !replacement || replacement->kind!=nfh84::assets::DefKind::object)return false;
        const auto* use=normal->uniqueAction(actionName,"woody");
        if(!use)return false;
        if(item.empty() && (normal->defaultActions!=std::vector<std::string>{"use"} ||
           std::count(normal->flags.begin(),normal->flags.end(),"singleuse")!=1))return false;
        std::optional<std::int32_t> autoTime;
        if(!use->explicitTicks){
            // Of these exact recipes only the microwave depends on a frame
            // count: resolve the currently authored animation catalogs.
            if(trap!=Trap::microwave || !normal->gfxKey)return false;
            const auto genericAnimations=nfh84::assets::parseAnimsXml(bytesText(archive.read("generic/anims.xml")));
            const auto episodeAnimations=nfh84::assets::parseAnimsXml(bytesText(archive.read("level_peep/anims.xml")));
            autoTime=b84::rebuild::startup::resolve_live_action_duration(*use,"woody",*normal->gfxKey,
                                                                        genericAnimations,episodeAnimations);
        }
        auto action=bindQuietAction(*use,debugDepartureId,autoTime);
        if(!action)return false;
        CombineJobState job{std::nullopt,false,*action,{},*reach->approach};
        if(!item.empty()){
            job.action.emplace(nfh84::episodes::Peep{},peepRecipeSet());
            if(trap!=Trap::sofa){
                job.action->handle({ingredient,"present",{}});
                job.action->handle({product,"absent",{}});
            } else job.action->handle({ingredient,"variant",ingredient});
            job.action->handle({item,"present",{}});
            const auto request=job.action->handle({ingredient,"combine",item});
            if(request.status!=Status::interaction || request.count!=1 || request.events[0].kind!=Kind::approach)return false;
        }
        auto continuation=std::make_shared<DoorContinuation>([this,ingredient,product,item,trap](jt::ActorJobQueue& q,jt::TimingHost& h){
            auto& current=*combineJob_;
            if(actor_->room()!=current.contact.room || actor_->actor()->location.position!=current.contact.contact ||
               (!item.empty() && !ledger_->held(item)) || !stock_->canInstall(trap,current.contact.room))return jt::Step::complete;
            if(!current.started){
                if(current.action){
                    const auto next=current.action->handle({ingredient,"approach-ready",item});
                    if(next.status!=Status::interaction || next.count!=1 || next.events[0].kind!=Kind::use)
                        return jt::Step::complete;
                }
                current.poses[0]=actorName(actor_->actor()->animation);
                const jt::ResolvedUsePhase phase{{current.definition},std::nullopt};
                const auto job=std::make_shared<jt::UseTimingJob>(debugActorId,0,false,jt::JobTraits{1,2},
                                                                  [phase](bool){return phase;});
                current.started=q.queue_and_run_immediately(job,h);
                if(!current.started)return jt::Step::complete;
                append(TraceKind::combine_started,current.contact.contact);
                return jt::Step::running;
            }
            if(current.action){
                const auto final=current.action->handle({ingredient,"action-finished",item});
                if(final.status!=Status::interaction || final.count!=4 ||
                   final.events[0].kind!=Kind::removeObject || final.events[0].target!=ingredient ||
                   final.events[1].kind!=Kind::inventoryDelta || final.events[1].target!=item || final.events[1].value!="-1" ||
                   final.events[2].kind!=Kind::placeObject || final.events[2].target!=product ||
                   final.events[2].action!="ingredient_room" || !final.events[2].value.empty() ||
                   final.events[3].kind!=Kind::soundRequest || final.events[3].action!="install")
                    return jt::Step::complete;
            }
            // Direct world clicks zero both coordinates (407897,40796e).
            // Preserve the legacy TV repair contract until its separate
            // neighbor contact and timing model can be migrated together.
            const auto point=trap==Trap::antenna?current.contact.anchor:b84::routing::Point{0,0};
            auto placed=InstalledBinoculars{current.contact.room,point};
            if(!stock_->install(trap,placed.room,placed.point))return jt::Step::complete;
            if(!item.empty() && !ledger_->spend(item))return jt::Step::complete;
            if(trap==Trap::binoculars)installed_.emplace(std::move(placed));
            captureAudio(0u);
            if(const auto& pose=current.poses[0];pose)
                actor_->setScheduledPose(std::string(pose->begin(),pose->end()));
            append(TraceKind::combine_committed,point);
            return jt::Step::complete;
        });
        auto walk=std::make_shared<WalkJob>(*actor_,lastWalk_,walkWorld_.scripts(),true);
        if(!actor_->walkToContact(*reach->approach))return false;
        combineJob_.emplace(std::move(job));
        walker_->jobs.push(std::move(continuation));
        walker_->jobs.push(std::move(walk));
        append(TraceKind::path_request,actor_->target());
        return true;
    } catch(const std::exception&) { return false; }
}
void RunSession::bindIdle(){
    idleTimes_.reset();
    if(!host_.active() || host_.activeId().rfind("tutorial_",0)==0)return; // 0x444920
    try {
        const auto& arc=host_.levelData();
        const auto objects=levelObjects(arc,host_.activeId());
        const auto anims=nfh84::assets::parseAnimsXml(bytesText(arc.read("generic/anims.xml")));
        const auto local=nfh84::assets::parseAnimsXml(bytesText(arc.read(host_.activeId()+"/anims.xml")));
        const auto* woody=objects.object("woody");
        if(!woody || !woody->gfxKey)return;
        b84::rebuild::startup::WoodyDurations times;
        for(const auto& [name,out]:{std::pair{"idle1",&times.idle1},std::pair{"idle2",&times.idle2}}){
            const auto* action=woody->uniqueAction(name,"woody");
            if(!action || action->actorBegin!=name || action->actorAfter!="ms2" || action->objectBegin)return;
            const auto ticks=b84::rebuild::startup::resolve_live_action_duration(*action,*woody->gfxKey,*woody->gfxKey,anims,local);
            if(!ticks)return;
            *out=*ticks;
        }
        idleTimes_=times;
    } catch(const std::exception&) {} // custom media without the gestures: Woody just stands
}
bool RunSession::startleWoody(const jt::Name& pose){
    if(!pose || !walker_ || walker_->jobs.size()!=0 || !actor_ || !actor_->actor() || actor_->target() || inDoorPair() ||
       hidePhase()!=b84::motion::HidePhase::free || terminalReport())return false;
    const auto action=routeStock_->action("woody",std::string(pose->begin(),pose->end()),"woody");
    if(!action)return false;
    auto fright=*action;
    fright.object.reset();
    // Same queue as the waiting gestures: any order interrupts it.
    idleJobs_={};
    const jt::ResolvedUsePhase phase{{fright},std::nullopt};
    idleJobs_.push(std::make_shared<jt::UseTimingJob>(debugActorId,0,false,jt::JobTraits{1,2},[phase](bool){return phase;}));
    return true;
}
void RunSession::updateIdle(){
    namespace boot=b84::rebuild::startup;
    // 444db0: only an empty queue and no used object (+30, the wardrobe).
    // A new order interrupts the priority-1 job, so waiting starts over.
    // 447730 -> UseJob+c (476f50) gives a begun gesture its next pose, ms2.
    const auto stop=[this]{
        idleJobs_={};
        if(!actor_ || !actor_->live_)return;
        auto& pose=actor_->live_->actor.animation;
        if(pose!="idle1" && pose!="idle2" && pose!="fear1" && pose!="fear3")return;
        pose="ms2";
        captureAnimation({u"woody",u"ms2",0});
    };
    if(!idleTimes_ || !walker_ || walker_->jobs.size()!=0 || hidePhase()!=b84::motion::HidePhase::free || terminalReport()){
        stop();
        return;
    }
    if(idleJobs_.size()==0){
        boot::Hooks hooks;
        hooks.world_frame=[this]{return walkWorld_.frame();};
        hooks.idle_choice=[this]{return std::optional<unsigned>{worldRandom_.next()%2u};};
        (void)boot::queue_idle_if_eligible(idleJobs_,debugActorId,{true,true,true,false,true},std::move(hooks),*idleTimes_);
        return; // first run belongs to the next update
    }
    if(!actor_ || !actor_->live_)return;
    struct Pose final:jt::TimingHost {
        RunSession& s;
        explicit Pose(RunSession& session):s(session){}
        jt::Name name(jt::EntityId) const override {return u"woody";}
        jt::Name animation(jt::EntityId) const override {return actorName(s.actor_->live_->actor.animation);}
        void set_animation(jt::EntityId,const jt::Name& next) override {
            if(next)s.actor_->live_->actor.animation.assign(next->begin(),next->end());
        }
        void emit_animation(const jt::AnimationActivation& packet) override {s.captureAnimation(packet);}
        std::optional<jt::EntityId> find_object(const jt::Name&) const override {return std::nullopt;}
        jt::Point progress_anchor(jt::EntityId) const override {return {};}
        void emit_progress(const jt::ProgressUpdate&) override {}
        void insert_sorted(const jt::Name&,std::int32_t,std::uint32_t) override {}
        void remove_first_by_name(const jt::Name&) override {}
        void send_behavior(const jt::Name&,const jt::Name&,const jt::Name&) override {}
        void on_use_begin_phase(jt::EntityId) override {}
        void on_use_end_phase(jt::EntityId) override {}
    } host(*this);
    idleJobs_.update(host);
}
void RunSession::queueWalkJob(){
    if(!walker_)return;
    if(walker_->jobs.size()==0)
        walker_->jobs.push(std::make_shared<WalkJob>(*actor_,lastWalk_,walkWorld_.scripts()));
    else if(auto* leaf=dynamic_cast<WalkJob*>(walker_->jobs.head().get()))
        leaf->retarget(); // caller already replaced the old WalkStep input

}
std::optional<b84::motion::MotionTick> RunSession::advanceWalkOnce() {
    if(!walker_||walker_->jobs.size()==0)return std::nullopt;
    return advanceScene();
}
std::optional<b84::motion::MotionTick> RunSession::advanceScene() {
    if(!walkWorld_.updates_enabled() || resultReady())return std::nullopt;
    lastWalk_.reset();
    if(caught_){
        if(!caught_->delivered()){
            // GameOverAnimMsg is consumed at the next input drain. The
            // old actor continuations must not commit inventory or score.
            // 440f04 interrupts Woody's whole queue before 440f63 asks for music.
            if(audibleOrder())recordPointerRejection();
            captureAudio(std::nullopt,terminalReport()->notice.musicCue);
            doorPointer_.reset();
            protectedPointer_.reset();
            look_.reset();
            door_.reset();arkJob_.reset();classicBox_.reset();routeBox_.reset();combineJob_.reset();
            classicInstall_.reset();hideJob_.reset();
        }
        walkWorld_.advance(*caught_);
        if(caught_->finished())captureAudio(6u);
        return std::nullopt;
    }
    if(doorPointer_ && doorPointer_->reverse){
        (void)reverseDoor();
        doorPointer_->reverse=false;
    }
    const auto* classic=classicIntro_ && startup_pending_?classicIntro_->transition():nullptr;
    SessionTickHost hooks(startup_pending_?&intro_pose_:nullptr,
        classicIntro_ && startup_pending_?&classicPoses_:door_?&door_->poses:arkJob_?&arkJob_->poses:
        classicBox_?&classicBox_->poses:combineJob_?&combineJob_->poses:classicInstall_?&classicInstall_->poses:hideJob_?&hideJob_->poses:routeBox_?&routeBox_->poses:nullptr,
        classic?actorName(classic->departure.name):door_?actorName(door_->leg.departure.name):arkJob_?jt::Name{u"anc/ark"}:
        classicBox_?actorName(classicBox_->entry.binding.contact().object):
        combineJob_?actorName(combineJob_->contact.object):classicInstall_?actorName(classicInstall_->contact.object):hideJob_?actorName(hideBinding_->approach().object):
        routeBox_?actorName(routeBox_->contact.object):jt::Name{},
        classic?actorName(classic->arrival.name):door_?actorName(door_->leg.arrival.name):jt::Name{},stock_.get(),[this]()->std::optional<b84::rebuild::PeepTerminalActor>{
            using Actor=b84::rebuild::PeepTerminalActor;
            // Woody has no placed hideout in the exact supplied profile;
            // observing lack of a model pose is not the same as leaving a room.
            if(inDoorPair())return Actor{std::nullopt,0};
            if(startup_pending_ && classicIntro_){
                // The presentation snapshot owns its room string; return the
                // level's own name, never a borrowed temporary.
                const auto at=classicIntro_->snapshot();
                if(!at.room && at.phase==b84::rebuild::startup::ClassicIntroPhase::roomless)return Actor{std::nullopt,0};
                if(at.room)for(const auto& room:host_.active()->layout.rooms)if(room.name==*at.room)return Actor{std::string_view{room.name},0};
                return std::nullopt;
            }
            if(startup_pending_)return Actor{std::string_view{"room3"},0};
            if(actor_ && actor_->actor())return Actor{actor_->room(),hideActor_?hideActor_->flags:0};
            return std::nullopt;
        },[this](const auto& packet){captureAnimation(packet);},mailStock_.get(),sofaStock_.get(),classicCampaign_?&*classicCampaign_:nullptr,
          pieRecords_?&*pieRecords_:nullptr,pieStock_.get(),&host_.active()->layout);
    hooks.route=routeStock_.get();
    if(enforceTerminal_ && (stock_ || classicCampaign_) && audioRequests_.empty())
        hooks.startMusic=[this]{captureAudio(std::nullopt,"music/jingle_levelstart.mp3");};
    hooks.woodyUpdated=[this]{updateIdle();};
    // 43f93c / 440392 / 440667 all pass the release bit to 472dc0.
    // 472ec0 sets mode on the first job tick, not on mouse release.
    if(interactionSneak_ && actor_)actor_->interactionSneak(true);
    // Orders interrupt at the input drain, even one that ends in this update.
    if(walker_ && walker_->jobs.size()!=0)updateIdle();
    walkWorld_.advance(hooks);
    // 473007 / 473078 -> 472cb0 reset on finish or cancellation.
    if(interactionSneak_ && (terminalReport() || !walker_ ||
                            (walker_->jobs.size()==0 && !pointerRoute_))){
        if(actor_)actor_->interactionSneak(false);
        interactionSneak_=false;
    }
    if(const auto* report=terminalReport()){
        if(report->notice.mode==nfh84::rules::Mode::caught && !startup_pending_ && host_.active()){
            try {
                caught_=CaughtPresentation::prepare(walkWorld_,host_.levelData(),host_.activeId(),
                    host_.active()->layout,drawRecords(),worldRandom_,
                    [this](const auto& packet){captureAnimation(packet);},
                    {[this](auto id){return hostedActor(id).first;},[this](auto id){return hostedActor(id).second;},
                     [this](auto id,const auto& pose){
                        if(routeStock_)routeStock_->setAnimation(id,pose);
                        else if(stock_)stock_->setAnimation(id,pose);
                        else if(mailStock_)mailStock_->setAnimation(id,pose);
                        else if(sofaStock_)sofaStock_->setAnimation(id,pose);
                     }});
            } catch(const std::exception&) {
                // Incomplete custom media cannot leave a finished run locked in play.
                caught_.reset();
            }
        }
        if(!caught_ && !report->notice.musicCue.empty())captureAudio(std::nullopt,report->notice.musicCue);
    }
    const bool doorFinished=door_ && walker_->jobs.size()==0;
    const bool doorCommitted=doorFinished && door_->committed;
    if(doorFinished)door_.reset();
    const bool containerFinished=arkCommandPending() && walker_->jobs.size()==0;
    if(containerFinished){
        arkJob_.reset();
        classicBox_.reset();
        routeBox_.reset();
    }
    const bool combineFinished=(combineJob_ || classicInstall_) && walker_->jobs.size()==0;
    if(combineFinished){
        combineJob_.reset();
        classicInstall_.reset();
    }
    const bool hideFinished=hideJob_ && walker_->jobs.size()==0;
    if(hideFinished)hideJob_.reset();
    if(containerFinished || combineFinished || hideFinished || (look_ && walker_->jobs.size()==0)){
        // 43b0fd precedes the next actor update. Stage the latest order
        // after both old owners have retired; do not run the new job here.
        look_.reset();
        if(auto click=std::exchange(protectedPointer_,std::nullopt);click && !terminalReport())
            (void)(hidePhase()==b84::motion::HidePhase::inside && click->kind!=DoorPointer::Kind::item?
                   WorldPointer::leaveFor(*this,std::move(*click)):
                   WorldPointer::afterLeave(*this,*click));
    }

    if(startup_pending_ && walker_->jobs.size()==0) finishVerifiedIntro();
    if(terminalReport()){
        pointerRoute_.reset();
        doorPointer_.reset();
        protectedPointer_.reset();
    }else if(doorFinished && doorPointer_){
        auto click=std::move(*doorPointer_);
        doorPointer_.reset();
        if(doorCommitted){
            auto previous=std::move(pointerRoute_);
            pointerRoute_.reset();
            const bool wasSneaking=interactionSneak_;
            interactionSneak_=false;
            if(WorldPointer::afterDoor(*this,click)){
                if(previous && previous->audible)recordPointerRejection();
                // Keep a continuous right-to-right move, but let a plain
                // floor step own and cancel its pace after this boundary.
                if(wasSneaking && click.pace==FloorPace::sneak && walker_->jobs.size()!=0)
                    actor_->interactionSneak(true);
            }else{
                pointerRoute_=std::move(previous);
                interactionSneak_=wasSneaking && pointerRoute_.has_value();
            }
        }else if(click.kind==DoorPointer::Kind::item){
            pointerRoute_.reset();
            (void)startItem(click.item);
        }
    }
    if(!terminalReport() && pointerRoute_ && !door_){
        // GoToPos retains its movement mode while traversing its room
        // list. This host rebuilds Woody at each door, so copy the mode
        // onto the replacement actor before this frame's music poll.
        const bool continuingSneak=interactionSneak_;
        const bool finalFloor=pointerRoute_->floor && pointerRoute_->next+1>=pointerRoute_->rooms.size();
        continuePointerRoute();
        if(continuingSneak){
            const bool moved=walker_ && walker_->jobs.size()!=0;
            // A plain floor step now owns its own pace. A later left click
            // can replace it without inheriting the old room-route mode.
            interactionSneak_=moved && !finalFloor;
            if(actor_)actor_->interactionSneak(moved);
        }
    }
    if(terminalReport() && actor_)actor_->cancelFloorSneak();
    auto result=lastWalk_;
    if(result) {
        if(updates_<std::numeric_limits<std::uint64_t>::max())++updates_;
        const auto* live=actor_->actor();
        append(TraceKind::walk_update,live?std::optional{live->location.position}:std::nullopt);
    }
    return result;
}
std::optional<b84::motion::MotionTick> RunSession::pollWalk(std::uint32_t now) {
    if(!pacer_||!pacer_->advance_if_due(now,true))return std::nullopt;
    return advanceScene();
}
std::optional<b84::motion::StaticReach> RunSession::authoredReach(
    std::string_view target,std::string_view actor) const {
    if(!host_.active())return std::nullopt;
    // Objects of these stages come, go and change rooms while the level runs.
    if(routeStock_)return routeStock_->reach(target,actor);
    try {
        const auto& archive=host_.levelData();
        auto layout=host_.active()->layout;
        if(classicIntro_)for(auto& room:layout.rooms)for(auto& p:room.placements)
            if(!p.position)p.position=nfh84::config::initializeRoomPlacement(p).position;
        const auto objects=levelObjects(archive,host_.activeId());
        if(!objects.object(target))return std::nullopt;
        return b84::motion::resolveAuthoredApproach(layout,objects,target,actor);
    } catch(const std::exception&) { return std::nullopt; }
}
std::optional<nfh84::peep::ark::Result> RunSession::openPeepArk(const nfh84::peep::ark::Access& access) {
    if(!ark_)return std::nullopt;
    return ark_->requestUse(access);
}
std::optional<nfh84::peep::ark::Result> RunSession::advancePeepArk(
    nfh84::peep::ark::Signal signal, const std::optional<nfh84::peep::ark::Contents>& contents) {
    if(!ark_)return std::nullopt;
    return ark_->advance(signal,contents);
}
std::optional<nfh84::peep::Result> RunSession::submitPeep(nfh84::peep::InputEvent event) {
    if(!peep_)return std::nullopt;
    return peep_->handle(event);
}
}

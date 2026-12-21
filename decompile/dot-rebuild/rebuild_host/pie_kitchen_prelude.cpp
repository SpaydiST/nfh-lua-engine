#include "pie_kitchen_prelude.hpp"
#include "../rebuild_start/live_action_duration.hpp"
#include <algorithm>
#include <limits>

namespace nfh::rebuild {
namespace {
namespace jt=door_timing;
namespace nm=b84::motion;
namespace pie=b84::rebuild::pie;
using Kind=pie::ScriptJobKind;
using Phase=PieKitchenPrelude::Phase;
using Step=jt::Step;
constexpr std::string_view lotion="toi/aftershave",glued="toi/aftershave_glue";
constexpr std::string_view grease="toi/grease",exchanged="toi/grease_exchanged";
constexpr std::string_view cream="kit/whippedcream",foam="kit/foamcream";
constexpr b84::routing::Point defaultAnchor{0,0};
struct Pair {
    std::string_view base,product,room;
    b84::routing::Point contact;
    std::int32_t reward;
};
constexpr Pair pairs[]{
    {lotion,glued,"toi",{475,390},20},
    {grease,exchanged,"toi",{475,390},15},
    {cream,foam,"kit",{550,395},15}
};
const Pair* named(std::string_view product){
    for(const auto& row:pairs)if(row.product==product)return &row;
    return nullptr;
}

class Callback final : public jt::ActorJob {
public:
    using Body=std::function<Step(jt::ActorJobQueue&,jt::TimingHost&)>;
    explicit Callback(Body run,std::uint8_t flags=0):ActorJob({flags,2}),run_(std::move(run)){}
    Step run(jt::ActorJobQueue& q,jt::TimingHost& h) override {return run_(q,h);}
private:
    Body run_;
};

// Preserve the actual marker even while its registration is removed. Basin
// is a logical target: unlike the two bottles it has no drawable of its own.
std::optional<nm::AuthoredApproach> contact(const nm::ClassicStockMover& mover,
                                           const ClassicSceneRegistry::Record& r) {
    if(!r.room || !r.point)return {};
    return mover.liveContact({r.name,*r.room,*r.point});
}

std::optional<Phase> useLabel(const pie::ScriptJob& job) {
    if(job.action=="take"){
        if(job.target=="kit/applepie")return Phase::take;
        if(job.target==lotion || job.target==glued)return Phase::take_aftershave;
        if(job.target==grease || job.target==exchanged)return Phase::take_grease;
    }
    if(job.action=="give"){
        if(job.target=="toi/aftershave")return Phase::give_aftershave;
        if(job.target=="toi/grease")return Phase::give_grease;
    }
    if(job.action=="put_apple_pie")return Phase::put;
    if(job.action=="cook")return Phase::cook;
    if(job.action=="take_apple_pie")return Phase::remove;
    if(job.action=="put_cream")return Phase::cream;
    if(job.action=="eat")return Phase::eat;
    if(job.action=="eat_foam")return Phase::eat_foam;
    if(job.action=="grow_hair")return Phase::grow_hair;
    if(job.action=="shave")return Phase::shave;
    if(job.action=="shave_glue")return Phase::shave_glue;
    if(job.action=="grease_hair")return Phase::grease_hair;
    return {};
}

bool shelf(std::string_view key) {return key==lotion || key==glued || key==grease || key==exchanged;}

std::optional<pie::Selection> clean(const ClassicSceneRegistry& registry,
                                    std::string_view name,std::string_view variant) {
    const auto* a=registry.find(name),*b=registry.find(variant);
    if(!a || !b || !a->active || b->active)return {};
    return pie::Selection::base;
}
} // namespace

std::shared_ptr<PieKitchenPrelude> PieKitchenPrelude::bind(const nfh::bnd::Archive& archive,
                                                         const ClassicSceneRegistry& records) {
    auto mover=nm::ClassicStockMover::bind(archive,"level_pie");
    auto timings=pie::ScriptTimings::bind(archive);
    const auto* live=records.find("neighbor");
    if(!mover || !timings || !live || !live->active || live->room!="kit" || live->incarnation!=0 ||
       mover->snapshot().position!=b84::routing::Point{400,420})return {};
    // Swaps require a live inventory transaction. Never accept an initially
    // installed product as proof that the player performed that transaction.
    if(!clean(records,"kit/microwave","kit/microwavedirty") ||
       !clean(records,"kit/whippedcream","kit/foamcream") ||
       !clean(records,"toi/aftershave","toi/aftershave_glue") ||
       !clean(records,"toi/grease","toi/grease_exchanged"))return {};
    struct Marker {const char* key;const char* room;b84::routing::Point point;};
    constexpr Marker markers[]{
        {"kit/applepie","kit",{550,395}},{"kit/microwave","kit",{298,395}},
        {"kit/whippedcream","kit",{550,395}},{"toi/aftershave","toi",{475,390}},
        {"toi/grease","toi",{475,390}},{"toi/basin","toi",{420,420}}
    };
    for(const auto& m:markers){
        const auto* r=records.find(m.key);
        if(!r || !r->active || r->room!=m.room || r->incarnation!=0)return {};
        const auto anchor=contact(*mover,*r);
        if(!anchor || anchor->contact!=m.point)return {};
        if(shelf(m.key) && (r->layer!=1 || !r->gfxOrder || r->animation!=u"ms"))return {};
    }
    // Reject unsupported side effects at load, not halfway through a
    // sequence after an object has already been removed.
    pie::ScriptFacts base;
    base.microwave=base.cream=base.aftershave=base.grease=pie::Selection::base;
    for(int state=0;state<=12;++state){
        const auto plan=pie::planScript({state,0,false,false},base,*timings);
        if(!plan || plan->jobs.empty())return {};
        for(const auto& job:plan->jobs)if(job.kind==Kind::use){
            const auto* r=records.find(job.target);
            const auto* a=timings->action(job.target,job.action);
            if(!r || !a || !useLabel(job) || !bindQuietAction(a->definition,r->id,job.logicDelay))return {};
        }
    }
    // Shout is a generic actor action, not an extra Pie-specific Use. Resolve
    // from the supplied data; neither the art nor the sound archive picks it.
    const auto text=[&](const char* path){
        const auto bytes=archive.read(path);
        return std::string(bytes.begin(),bytes.end());
    };
    const auto objects=nfh84::assets::parseObjectsXml(text("generic/objects.xml"));
    const auto local=nfh84::assets::parseObjectsXml(text("level_pie/objects.xml"));
    const auto genericClips=nfh84::assets::parseAnimsXml(text("generic/anims.xml"));
    const auto localClips=nfh84::assets::parseAnimsXml(text("level_pie/anims.xml"));
    const auto* actor=objects.object("neighbor");
    const auto* actorExtra=local.object("neighbor");
    if(!actor || !actorExtra)return {};
    for(const auto& row:pairs){
        const auto* product=local.object(row.product);
        const auto* marker=records.find(row.base);
        const auto* variant=records.find(row.product);
        const auto goal=mover->liveContact({std::string(row.product),std::string(row.room),defaultAnchor});
        if(!product || product->gfxKey!=row.product || objects.object(row.product) ||
           !marker || marker->point!=defaultAnchor || marker->layer!=1 || !marker->gfxOrder ||
           marker->animation!=u"ms" || !variant || variant->incarnation || !goal ||
           goal->contact!=row.contact || !localClips.find(row.product,"ms") ||
           genericClips.find(row.product,"ms"))return {};
    }
    const auto shout=[&](std::string_view name,std::string_view after,int ticks)->std::optional<jt::ResolvedAction>{
        const auto* action=actor->uniqueAction(name,"neighbor");
        if(!action || action->actorBegin!=name || action->actorAfter!=after || action->objectBegin ||
           action->objectAfter || action->explicitTicks ||
           std::any_of(actorExtra->actions.begin(),actorExtra->actions.end(),[&](const auto& a){
               return a.name==name && a.actor=="neighbor";}) ||
           bool(genericClips.find("neighbor",after))==bool(localClips.find("neighbor",after)))return {};
        const auto delay=b84::rebuild::startup::resolve_live_action_duration(
            *action,"neighbor","neighbor",genericClips,localClips);
        return delay==ticks?bindQuietAction(*action,live->id,delay):std::nullopt;
    };
    const auto normal=shout("shout2","ms2",25),extra=shout("shout2_extra","ms3",91);
    if(!normal || !extra)return {};
    struct Use {
        std::string_view object,name;
        std::int32_t ticks;
        std::optional<std::string_view> actorAfter,objectAfter;
    };
    constexpr Use uses[]{
        {glued,"take",3,"ms0",{}},{exchanged,"take",3,"ms0",{}},
        {"toi/basin","shave_glue",56,{},{}},{"toi/basin","grow_hair",46,{},{}},
        {foam,"put_cream",30,"ms0","ms"},{"neighbor","eat_foam",39,"spit",{}}
    };
    for(const auto& use:uses){
        const auto* a=timings->action(use.object,use.name);
        const auto* r=records.find(use.object);
        if(!a || !r || a->logicDelay!=use.ticks || a->definition.actorAfter!=use.actorAfter ||
           a->definition.objectAfter!=use.objectAfter || !bindQuietAction(a->definition,r->id,a->logicDelay))return {};
    }
    const auto tricks=nfh84::config::parseTricks(text("level_pie/tricks.xml"));
    const auto angryTime=nfh84::config::parseLayout(text("level_pie/level.xml")).angryTime;
    if(angryTime!=204)return {};
    std::vector<nfh84::config::Trick> reactions;
    for(const auto& p:pairs){
        const auto found=std::find_if(tricks.begin(),tricks.end(),[&](const auto& t){return t.name==p.product;});
        if(found==tricks.end() || found->angryTime ||
           nfh84::config::initializeTrickValues(*found).quota!=std::array<std::int32_t,4>{p.reward,0,0,0})return {};
        reactions.push_back(*found);
    }
    TrickBinding binding{b84::rebuild::ReactionScorer(reactions),*normal,*extra,angryTime};
    return std::shared_ptr<PieKitchenPrelude>(new PieKitchenPrelude(
        std::move(*mover),live->id,std::move(*timings),std::move(binding)));
}

bool PieKitchenPrelude::canAttach(const ClassicSceneRegistry& records,const LiveDoors& doors) const {
    const auto* actor=records.get(actor_);
    if(records_ || doors_ || !actor || actor->name!="neighbor" || !actor->active)return false;
    for(const auto& edge:{std::pair{"kit","anc"},std::pair{"anc","toi"},
                          std::pair{"toi","anc"},std::pair{"anc","kit"}}){
        const auto leg=mover_.authoredLeg(edge.first,edge.second);
        if(!leg)return false;
        for(const auto* endpoint:{&leg->departure,&leg->arrival}){
            const auto* record=records.find(endpoint->name);
            if(!record || !record->active || record->room!=endpoint->room ||
               record->point!=endpoint->anchor || !doors.active(endpoint->name,endpoint->room))return false;
        }
    }
    return true;
}

bool PieKitchenPrelude::attach(ClassicSceneRegistry& records,LiveDoors& doors,
                               b84::rebuild::tick::WorldTick& world,Audio audio) {
    if(!canAttach(records,doors))return false;
    records_=&records;
    doors_=&doors;
    world_=&world;
    audio_=std::move(audio);
    return true;
}

std::optional<pie::Selection> PieKitchenPrelude::choice(std::string_view product) const {
    const auto* p=named(product);
    if(!records_ || !p)return {};
    const auto* base=records_->find(p->base);
    const auto* variant=records_->find(product);
    if(!base || !variant || base->active==variant->active || base->room!=p->room ||
       base->point!=defaultAnchor || base->layer!=1)return {};
    if(base->active)return pie::Selection::base;
    if(!variant->incarnation || variant->room!=p->room || variant->point!=defaultAnchor ||
       variant->layer!=1 || !variant->gfxOrder || variant->animation!=u"ms")return {};
    return pie::Selection::replacement;
}

// Branches 6 and 8 capture their target(s) before the first child executes.
// A visible base during that brief interval cannot safely be swapped.
bool PieKitchenPrelude::canInstallGlue() const {
    return phase_!=Phase::blocked && state_.resume!=8 && !heldGlue_ && choice(glued)==pie::Selection::base;
}
bool PieKitchenPrelude::canInstallGrease() const {
    return phase_!=Phase::blocked && state_.resume!=8 && !heldGrease_ && choice(exchanged)==pie::Selection::base;
}
bool PieKitchenPrelude::canInstallFoam() const {
    return phase_!=Phase::blocked && state_.resume!=6 && choice(foam)==pie::Selection::base;
}

// A bathroom swap is removed before the take, while the kitchen swap stays
// registered through the reaction. Both identities include the old base, so
// retiring then re-adding a prop at the same coordinates is not sufficient.
bool PieKitchenPrelude::validSwap(std::string_view product,const SwapTicket& ticket,const jt::TimingHost& h) const {
    const auto* p=named(product);
    if(!p || !actorMatches(h))return false;
    const auto* item=records_->get(ticket.id);
    const auto* base=records_->find(p->base);
    const bool present=product==foam;
    return item && item->name==product && h.name(item->id)==PeepSceneRecords::toName(product) &&
           item->active==present && bool(item->gfxOrder)==present && item->room==p->room &&
           item->point==defaultAnchor && item->layer==1 && item->incarnation==ticket.incarnation &&
           base && !base->active && !base->gfxOrder && base->incarnation==ticket.baseIncarnation &&
           base->room==p->room && base->point==defaultAnchor && base->layer==1;
}
bool PieKitchenPrelude::held(std::string_view product,const jt::TimingHost& h) const {
    const auto& ticket=product==glued?heldGlue_:heldGrease_;
    return (product==glued || product==exchanged) && ticket && validSwap(product,*ticket,h);
}

bool PieKitchenPrelude::actorMatches(const jt::TimingHost& host) const {
    const auto* actor=records_?records_->get(actor_):nullptr;
    return actor && actor->active && actor->incarnation==0 && actor->name=="neighbor" &&
           host.name(actor_)==u"neighbor";
}
bool PieKitchenPrelude::at(const Record& r) const {
    const auto goal=contact(mover_,r);
    const auto now=mover_.snapshot();
    return goal && now.room==goal->room && now.position==goal->contact &&
        now.phase==nm::StockNeighborPhase::arrived && now.failure==nm::StockNeighborFailure::none;
}
Step PieKitchenPrelude::blocked(){phase_=Phase::blocked;return Step::complete;}

PieKitchenPrelude::Job PieKitchenPrelude::approach(const ScriptJob& op) {
    const auto* r=records_->find(op.target);
    const auto state=state_.state;
    // The approach always uses the base marker. The following dispatch
    // selects the actual variant, even after an installation en route.
    // Branch 11 requires the retained inactive marker regardless of variant.
    if(!r || !contact(mover_,*r) || op.flags!=1)return {};
    const auto valid=[this,state](const Record& marker){
        if(state==5)return marker.name==cream && choice(foam).has_value();
        if(state==7)return marker.name==lotion && choice(glued).has_value();
        if(state==11)return marker.name==lotion && !marker.active;
        return marker.active;
    };
    if(!valid(*r))return {};
    Phase phase;
    switch(state){
    case 0: phase=Phase::pie_approach;break;
    case 1: phase=Phase::returning_to_pie;break;
    case 3: phase=Phase::carrying_to_oven;break;
    case 5: phase=Phase::carrying_to_cream;break;
    case 7: phase=Phase::bathroom_approach;break;
    case 9: phase=Phase::basin_approach;break;
    case 11:phase=Phase::return_to_shelf;break;
    default:return {};
    }
    phase_=phase;
    return std::make_shared<Callback>([this,state,valid,id=r->id,generation=r->incarnation,started=false]
                                      (Queue& q,jt::TimingHost& h)mutable{
        const auto* marker=records_->get(id);
        if(!actorMatches(h) || !marker || marker->incarnation!=generation || !valid(*marker))
            return blocked();
        if(started){
            if(!at(*marker))return blocked();
            if(state==1)++cycles_;
            return Step::complete;
        }
        const auto goal=contact(mover_,*marker);
        if(!goal)return blocked();
        auto walk=mover_.makeApproach({goal->room,goal->contact},actor_,
            [this](auto door,auto room){return doors_->flags(door,room);},
            [this](const nm::AuthoredDoorLeg& edge,Id actor)->std::optional<nm::NeighborDoorLease>{
                const auto* a=records_->find(edge.departure.name),*b=records_->find(edge.arrival.name);
                if(actor!=actor_ || !a || !b || !a->active || !b->active ||
                   !doors_->reserve(a->name,b->name,actor))return {};
                // Never retain an iterator or the script owner in the lease.
                // RunSession drops the world queue before replacing LiveDoors.
                auto release=[doors=doors_,from=a->name,to=b->name,actor](void*){
                    (void)doors->release(from,to,actor);
                };
                return nm::NeighborDoorLease{a->id,b->id,std::shared_ptr<void>(doors_,std::move(release))};
            });
        if(!walk)return blocked();
        started=true;
        q.push(std::move(walk));
        return Step::running;
    },1);
}

PieKitchenPrelude::Job PieKitchenPrelude::leaf(const ScriptJob& op) {
    if(op.kind==Kind::preReaction || op.kind==Kind::reaction)return reaction(op);
    const auto* r=records_->find(op.target);
    if(!r)return {};
    const auto id=r->id;
    const auto generation=r->incarnation;
    const bool bottle=shelf(op.target);
    // Branch 8 captures both active items before removing the first. Its
    // take and branch 12's give run on retained, inactive identities.
    const bool initiallyActive=!bottle || state_.state==8;
    if(r->active!=initiallyActive || (id!=actor_ && !at(*r)))return {};
    if(op.kind==Kind::replace){
        // 0x461940 branch 6 restores the active foam container directly;
        // it does not dispatch the unrelated "clean" action on the product.
        const auto* base=records_->find(cream);
        if(state_.state!=6 || op.target!=foam || op.action!=cream || op.selector!=1 ||
           !base || base->active || choice(foam)!=pie::Selection::replacement)return {};
        const SwapTicket ticket{id,generation,base->incarnation};
        return std::make_shared<Callback>([this,ticket,baseId=base->id](Queue&,jt::TimingHost& h){
            if(!validSwap(foam,ticket,h) || !at(*records_->get(ticket.id)) ||
               !records_->replace(ticket.id,ticket.incarnation,baseId,ticket.baseIncarnation,
                                  std::nullopt,1,u"ms"))return blocked();
            h.emit_animation({h.name(baseId),u"ms",0});
            return Step::complete;
        });
    }
    if(op.kind==Kind::remove || op.kind==Kind::place){
        if(!bottle)return {};
        if(op.kind==Kind::remove && state_.state!=8)return {};
        if(op.kind==Kind::place && (state_.state!=12 || op.action!="toi" || op.selector!=1 ||
           (op.target!=lotion && op.target!=grease) ||
           generation==std::numeric_limits<std::uint64_t>::max()))return {};
        const auto key=op.target==glued || op.target==lotion?glued:exchanged;
        const auto* base=records_->find(named(key)->base);
        if(!base)return {};
        return std::make_shared<Callback>([this,id,generation,op,key,old=base->incarnation](Queue&,jt::TimingHost& h){
            const auto* item=records_->get(id);
            const auto* marker=records_->find(named(key)->base);
            auto& ticket=key==glued?heldGlue_:heldGrease_;
            if(!actorMatches(h) || !item || !at(*item) || !marker || marker->incarnation!=old)return blocked();
            if(op.kind==Kind::remove){
                const bool swapped=item->name==key;
                if(ticket || choice(key)!=(swapped?pie::Selection::replacement:pie::Selection::base) ||
                   !records_->remove(id,generation))return blocked();
                if(swapped)ticket=SwapTicket{id,generation,old};
            }else{
                if(ticket && !held(key,h))return blocked();
                if(!records_->place(id,generation,op.action,static_cast<std::int32_t>(op.selector)))return blocked();
                ticket.reset();
                // Re-adding restarts ms even if the previous incarnation was
                // already displaying that clip. Use the *new* generation.
                h.emit_animation({h.name(id),u"ms",0});
            }
            return Step::complete;
        });
    }
    if(op.kind!=Kind::use)return {};
    const auto* action=timings_.action(op.target,op.action);
    const auto label=useLabel(op);
    if(!action || !label || action->logicDelay!=op.logicDelay)return {};
    const auto resolved=bindQuietAction(action->definition,id,op.logicDelay);
    if(!resolved)return {};
    const jt::ResolvedUsePhase inputs{{*resolved},std::nullopt};
    auto use=std::make_shared<jt::UseTimingJob>(actor_,0,false,jt::JobTraits{1,2},[inputs](bool){return inputs;});
    return std::make_shared<Callback>([this,id,generation,active=!bottle,label,use](Queue& q,jt::TimingHost& h){
        const auto* item=records_->get(id);
        if(!actorMatches(h) || !item || item->incarnation!=generation || item->active!=active ||
           (id!=actor_ && !at(*item)) ||
           ((item->name==glued || *label==Phase::shave_glue) && !held(glued,h)) ||
           ((item->name==exchanged || *label==Phase::grow_hair) && !held(exchanged,h)))return blocked();
        phase_=*label;
        return use->run(q,h);
    },1);
}

PieKitchenPrelude::Job PieKitchenPrelude::reaction(const ScriptJob& op) {
    const auto key=op.target;
    const auto* p=named(key);
    if(!p || !world_)return {};
    const auto* marker=records_->find(key==foam?foam:std::string_view{"toi/basin"});
    if(!marker || !marker->active || !at(*marker))return {};
    SwapTicket target{};
    if(key==foam){
        const auto* base=records_->find(cream);
        if(state_.state!=6 || !base || choice(foam)!=pie::Selection::replacement)return {};
        target={marker->id,marker->incarnation,base->incarnation};
    }else{
        const auto& ticket=key==glued?heldGlue_:heldGrease_;
        if(state_.state!=10 || !(key==glued?state_.glued:state_.exchanged) || !ticket)return {};
        target=*ticket;
    }
    const auto valid=[this,id=marker->id,generation=marker->incarnation,target,key](const jt::TimingHost& h){
        const auto* sink=records_->get(id);
        return phase_!=Phase::blocked && validSwap(key,target,h) &&
               (key==foam || held(key,h)) && sink && sink->active &&
               sink->incarnation==generation && at(*sink);
    };
    if(op.kind==Kind::preReaction){
        // 0x47b350 is a presentation hook, not the award. Observe execution,
        // without inventing a camera move or an extra wait.
        return std::make_shared<Callback>([this,valid](Queue&,jt::TimingHost& h){
            if(!valid(h))return blocked();
            ++preludes_;
            return Step::complete;
        });
    }
    if(op.kind!=Kind::reaction || op.selector!=2 || op.flags)return {};
    // 0x47bd00: resolve combo at job entry, then enqueue topic, shouted Use,
    // and finally the dirty callback. A zero quota executes none of these.
    return std::make_shared<Callback>([this,valid,key,reward=p->reward,started=false](Queue& q,jt::TimingHost& h)mutable{
        if(!valid(h))return blocked();
        if(started)return Step::complete;
        auto& timers=world_->timers();
        const bool combo=timers.combo_remaining!=0;
        const b84::rebuild::VerifiedReaction input{key,combo};
        const auto quote=tricks_.scorer.quoteReaction(input);
        if(!quote || quote->angryTime!=-1 || (quote->award.base!=reward && quote->award.base!=0))return blocked();
        Job children;
        if(quote->award.base){
            const jt::ResolvedUsePhase inputs{{combo?tricks_.extra:tricks_.shout},std::nullopt};
            auto use=std::make_shared<jt::UseTimingJob>(actor_,0,false,jt::JobTraits{0,2},
                [inputs](bool){return inputs;});
            std::vector<Job> jobs;
            // Retain the native shout-topic callback slot even though the
            // diagnostic viewport does not implement thought bubbles.
            jobs.push_back(std::make_shared<Callback>([this,valid](Queue&,jt::TimingHost& now){
                return valid(now)?Step::complete:blocked();
            }));
            jobs.push_back(std::make_shared<Callback>([this,valid,use](Queue& queue,jt::TimingHost& now){
                if(!valid(now))return blocked();
                phase_=Phase::shout;
                return use->run(queue,now);
            }));
            jobs.push_back(std::make_shared<Callback>([this,valid](Queue&,jt::TimingHost& now){
                if(!valid(now))return blocked();
                tricks_.scorer.markResultDirty();
                return Step::complete;
            }));
            children=dispatch(std::move(jobs));
        }
        const auto award=tricks_.scorer.recordReaction(input);
        if(!award)return blocked();
        if(children){
            timers.combo_remaining=std::max(timers.combo_remaining,tricks_.angryTime);
            timers.combo_baseline=tricks_.angryTime;
            timers.combo_pause=60;
            timers.combo_flag=combo?1:0;
            if(audio_){
                audio_(combo?4u:3u,{});
                audio_(std::nullopt,"music/jingle_joke.mp3");
            }
            q.push(std::move(children));
        }
        // Even with zero quota and no child, 0x47bd00 sets +0x1c and
        // returns low byte 0. Only its resumed invocation returns 1.
        started=true;
        return Step::running;
    });
}

PieKitchenPrelude::Job PieKitchenPrelude::sequence(const std::vector<ScriptJob>& ops) {
    std::vector<Job> jobs;
    for(std::size_t n=0;n<ops.size();++n){
        auto op=ops[n];
        if(op.kind==Kind::preReaction){
            // Native pre-reactions are anonymous. Pair one with the exact
            // Use + reaction that follows, not just the first latched flag.
            if(n+2>=ops.size() || ops[n+1].kind!=Kind::use || ops[n+2].kind!=Kind::reaction)return {};
            op.target=ops[n+2].target;
        }
        auto child=leaf(op);
        if(!child)return {};
        jobs.push_back(std::move(child));
    }
    return dispatch(std::move(jobs));
}

PieKitchenPrelude::Job PieKitchenPrelude::dispatch(std::vector<Job> jobs) {
    // 0x476530 dispatches exactly one child per call. Only a subsequent
    // empty call finishes the sequence, including for a one-action state.
    return std::make_shared<Callback>([this,jobs=std::move(jobs),i=std::size_t{}]
                                      (Queue& q,jt::TimingHost& h)mutable{
        if(phase_==Phase::blocked || !actorMatches(h))return blocked();
        if(i==jobs.size())return Step::complete;
        q.push(std::move(jobs[i++]));
        return Step::running;
    });
}

Step PieKitchenPrelude::run(Queue& q,jt::TimingHost& h) {
    if(phase_==Phase::blocked || !actorMatches(h) || !doors_)return blocked();
    pie::ScriptFacts facts;
    switch(state_.state){
    case 4:facts.microwave=clean(*records_,"kit/microwave","kit/microwavedirty");break;
    case 6:facts.cream=choice(foam);break;
    case 8:
        facts.aftershave=choice(glued);
        facts.grease=choice(exchanged);
        break;
    }
    const auto plan=pie::planScript(state_,facts,timings_);
    if(!plan || plan->writesContext80ToOne || plan->jobs.empty())return blocked();
    Job child;
    if(plan->sequence)child=sequence(plan->jobs);
    else if(plan->jobs.size()==1 && plan->jobs.front().kind==Kind::approach)
        child=approach(plan->jobs.front());
    if(!child || (plan->immediateMotion && !mover_.setNativeMotionMode(*plan->immediateMotion)))return blocked();
    q.push(std::move(child));
    state_=plan->next;
    return Step::running;
}
}

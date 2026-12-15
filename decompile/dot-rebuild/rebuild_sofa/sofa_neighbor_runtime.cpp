#include "sofa_neighbor_runtime.hpp"

#include <algorithm>
#include <limits>
#include <map>
#include <utility>
#include <vector>

namespace nfh::b84::rebuild::sofa {
namespace {
using namespace std::literals;
using jt::Step;
using episodes::Status;
constexpr auto actorName="neighbor"sv;
constexpr auto sofaName="lir/sofa"sv, brokenName="lir/sofa_broken"sv;
constexpr auto beerName="kit/beer"sv, laxativeName="kit/laxativebeer"sv;
constexpr auto tvName="lir/tv"sv, antennaName="lir/twistedantenna"sv;
constexpr auto toiletName="toi/toilet"sv, stuffedName="toi/toiletstuffed"sv;
constexpr auto microwaveName="kit/microwavedirty"sv;
constexpr auto paperName="toiletpaper"sv;

jt::Name name(std::string_view x){
    return std::u16string(x.begin(),x.end()); // Pinned archive subset is ASCII.
}
jt::Name optionalName(const std::optional<std::string>& x){return x?name(*x):std::nullopt;}

struct Flow {
    ProfileRef profile;
    Id actor;
    NeighborRuntime& runtime;
    std::shared_ptr<RuntimeOutcome> result=std::make_shared<RuntimeOutcome>();
    std::map<std::string,LiveObject,std::less<>> observed{};
    const motion::AuthoredApproach* geo(std::string_view n)const{return profile->neighborContact(n);}
    std::optional<std::pair<std::string_view,LiveObject>> completedRepair{};
    // Running sequence does not give the right to continue after a child fails.
    bool stop(std::string_view reason){
        result->status=RuntimeStatus::blocked;
        result->cause=reason;
        return false;
    }
    bool blocked()const{return result->status==RuntimeStatus::blocked;}
    bool correctActor(const jt::TimingHost& h)const{return h.name(actor)==name(actorName);}

    // Match the exact retained live identity to its canonical authored anchor.
    // The guard is used before and after deferred leaf execution.
    std::optional<LiveObject> live(std::string_view n,bool marker=false)const{
        const auto pinned=observed.find(n);
        const auto* g=geo(n);
        const auto now=runtime.object(n);
        if(pinned==observed.end() || !g || !now || *now!=pinned->second ||
           now->anchor.room!=g->room || now->anchor.point!=g->anchor || now->id==actor ||
           (!marker && !now->active))return {};
        return now;
    }
    bool identified(const jt::TimingHost& h,std::string_view n,const LiveObject& exact)const{
        return h.name(exact.id)==name(n);
    }
    bool at(std::string_view room,std::optional<routing::Point> contact={})const{
        const auto a=runtime.position(actor);
        return a && a->room==room && (!contact || a->point==*contact);
    }
    std::optional<bool> wasAt(std::string_view n,bool marker=false)const{
        const auto a=runtime.position(actor);
        const auto o=live(n,marker);
        const auto* g=geo(n);
        if(!a || !o || !g)return {};
        return a->room==g->room && a->point==g->contact;
    }
    std::optional<Selection> select(std::string_view base,std::string_view variant)const{
        const auto a=live(base,true);
        const auto b=live(variant,true);
        if(a && a->active && (!b || !b->active))return Selection::base;
        if(a && !a->active && b && b->active)return Selection::replacement;
        return {};
    }
};

struct LeafBody {
    Retirable child;
    std::function<bool(const jt::TimingHost&)> valid;
};
class Leaf final:public jt::ActorJob {
public:
    using Start=std::function<std::optional<LeafBody>(jt::TimingHost&)>;
    Leaf(std::shared_ptr<Flow> flow,std::uint8_t flags,Start start)
        :jt::ActorJob({flags,2}),flow_(std::move(flow)),start_(std::move(start)){}
    Step run(jt::ActorJobQueue& q,jt::TimingHost& h)override{
        if(flow_->blocked())return Step::complete;
        if(!flow_->correctActor(h)){
            flow_->stop("actorIdentity");
            return Step::complete;
        }
        if(!current_)current_=start_(h);
        if(!current_ || !current_->child){
            flow_->stop("unavailableLeaf");
            return Step::complete;
        }
        if(current_->valid && !current_->valid(h)){
            flow_->stop("identityChangedDuringLeaf");
            return Step::complete;
        }
        const auto step=current_->child.job->run(q,h);
        if(step==Step::complete &&
           ((current_->valid && !current_->valid(h)) || !current_->child.succeeded())){
            flow_->stop("retirementNotProven");
        }
        return step;
    }
private:
    std::shared_ptr<Flow> flow_;
    Start start_;
    std::optional<LeafBody> current_;
};
class Once final:public jt::ActorJob {
public:
    using Run=std::function<bool(jt::TimingHost&)>;
    Once(std::shared_ptr<Flow> flow,Run f):jt::ActorJob({0,2}),flow_(std::move(flow)),run_(std::move(f)){}
    Step run(jt::ActorJobQueue&,jt::TimingHost& h)override{
        if(!flow_->blocked() && (!flow_->correctActor(h) || !run_(h)))flow_->stop("unverifiedCallback");
        return Step::complete;
    }
private:
    std::shared_ptr<Flow> flow_;
    Run run_;
};
class Sequence final:public jt::ActorJob {
public:
    Sequence(std::shared_ptr<Flow> flow,std::vector<QueueJob> children)
        :jt::ActorJob({0,2}),flow_(std::move(flow)),children_(std::move(children)){}
    Step run(jt::ActorJobQueue& q,jt::TimingHost&)override{
        if(flow_->blocked() || index_==children_.size())return Step::complete;
        q.push(std::move(children_[index_++]));
        return Step::running;
    }
private:
    std::shared_ptr<Flow> flow_;
    std::vector<QueueJob> children_;
    std::size_t index_=0;
};

// This wrapper delegates in the same queue call; the wrapped leaf or native
// Sequence retains its own running/completed decisions and queued waits.
class ReportCompletion final:public jt::ActorJob {
public:
    ReportCompletion(std::shared_ptr<Flow> flow,QueueJob inner)
        :jt::ActorJob(inner->traits()),flow_(std::move(flow)),inner_(std::move(inner)){}
    ~ReportCompletion()override{
        if(flow_->result->status==RuntimeStatus::running || flow_->result->status==RuntimeStatus::queued)
            flow_->stop("discardedBeforeRetirement");
    }
    Step run(jt::ActorJobQueue& q,jt::TimingHost& h)override{
        if(flow_->blocked())return Step::complete;
        flow_->result->status=RuntimeStatus::running;
        const auto x=inner_->run(q,h);
        if(x==Step::complete && !flow_->blocked())flow_->result->status=RuntimeStatus::completed;
        return x;
    }
private:
    std::shared_ptr<Flow> flow_;
    QueueJob inner_;
};

std::optional<LeafBody> movement(std::shared_ptr<Flow> f,const Job& op,jt::TimingHost& h){
    MoveRequest req{f->actor,MoveKind::approach,op.target,{}, {},{},
                    static_cast<std::uint8_t>(op.number)};
    std::string_view markerName;
    if(op.kind==JobKind::walkToRoom){
        if(std::none_of(f->profile->layout.rooms.begin(),f->profile->layout.rooms.end(),
                        [&](const auto& x){return x.name==op.target;}))return {};
        req.kind=MoveKind::walkToRoom;
        req.room=std::string(op.target);
    }else{
        const auto* g=f->geo(op.target);
        // Only these Approach helpers name an inactive preserved base marker.
        const bool marker=op.target==sofaName || op.target==beerName || op.target==toiletName;
        const auto o=f->live(op.target,marker);
        if(!g || !o || !f->identified(h,op.target,*o))return {};
        markerName=op.target;
        req.marker=o;
        req.room=g->room;
        req.contact=g->contact;
        if(op.kind==JobKind::goToObjectX){
            const auto pos=f->runtime.position(f->actor);
            if(!pos || pos->room!=g->room)return {}; // Native does not walk rooms for this method.
            req.kind=MoveKind::goToObjectX;
            req.contact->y=pos->point.y;
        }
    }
    auto actual=f->runtime.movement(req);
    if(!actual)return {};
    auto proof=std::move(actual.succeeded);
    actual.succeeded=[f,req,proof=std::move(proof)]{
        if(!proof() || !f->at(req.room,req.contact))return false;
        if(req.kind!=MoveKind::approach)return true;
        const auto occupied=f->runtime.engagement(f->actor);
        return occupied && !occupied->target;
    };
    return LeafBody{std::move(actual),[f,req,markerName](const jt::TimingHost& t){
        if(!req.marker)return true;
        // Approach is allowed to hold an inactive base marker. The selected
        // live target for later Enter/Use remains independently authenticated.
        return f->live(markerName,true)==req.marker && f->identified(t,markerName,*req.marker);
    }};
}

std::optional<LeafBody> interaction(std::shared_ptr<Flow> f,const Job& op,jt::TimingHost& h){
    auto target=op.target;
    const bool isEnter=op.kind==JobKind::enterWithFallback;
    if(isEnter){
        const auto selected=f->select(op.target,op.actionOrReplacement);
        if(!selected)return {};
        if(*selected==Selection::replacement)target=op.actionOrReplacement;
        // Native Enter is the continuation of an already reached preserved
        // marker. The fallback itself may have a different authored hotspot.
        const auto* base=f->geo(op.target);
        if(!base || !f->at(base->room,base->contact))return {};
    }
    const bool mayBeRetainedBase=!isEnter && target==sofaName;
    const auto o=f->live(target,mayBeRetainedBase);
    const auto* g=f->geo(target);
    const auto* action=f->profile->use(target,actorName,isEnter?"enter":"leave");
    const auto engaged=f->runtime.engagement(f->actor);
    if(!o || !g || !action || !engaged || !f->identified(h,target,*o))return {};
    const auto alternate=mayBeRetainedBase?f->live(brokenName,true):std::nullopt;
    if(isEnter ? engaged->target.has_value() :
       (engaged->target!=std::optional<Id>{o->id} && (!alternate || engaged->target!=alternate->id)))return {};
    const InteractionRequest req{f->actor,target,*o,g->contact,*action};
    auto actual=isEnter?f->runtime.enter(req):f->runtime.leave(req);
    if(!actual)return {};
    auto proof=std::move(actual.succeeded);
    actual.succeeded=[f,o,g,isEnter,proof=std::move(proof)]{
        const auto now=f->runtime.engagement(f->actor);
        return proof() && now && f->at(g->room) && (isEnter ? now->target==o->id : !now->target);
    };
    return LeafBody{std::move(actual),[f,target,o,mayBeRetainedBase](const jt::TimingHost& t){
        return f->live(target,mayBeRetainedBase)==o && f->identified(t,target,*o);
    }};
}

std::optional<LeafBody> useAction(std::shared_ptr<Flow> f,const Job& op,jt::TimingHost& h){
    const bool self=op.target==actorName;
    const auto o=self?std::optional<LiveObject>{}:f->live(op.target);
    const auto* a=f->profile->use(op.target,actorName,op.actionOrReplacement);
    const auto* g=f->geo(op.target);
    if(!a || a->duration<0 || a->definition.hasAlwaysAttribute ||
       (a->definition.noise && *a->definition.noise!=0))return {};
    if(!self){
        if(!o || !g || !f->identified(h,op.target,*o) || !f->at(g->room))return {};
        const auto occupied=f->runtime.engagement(f->actor);
        // Level_Sofa case 2 approaches the retained base beer hotspot
        // (550,395); case 3 takes the live replacement whose own hotspot
        // (555,395) is never approached in this route.
        const auto* takeMarker=(op.target==laxativeName && op.actionOrReplacement=="take")?f->geo(beerName):g;
        if(!takeMarker ||
           (!(occupied && occupied->target==o->id) && !f->at(takeMarker->room,takeMarker->contact)))return {};
    }
    const auto& d=a->definition;
    jt::ResolvedAction bind;
    if(o)bind.object=o->id;
    bind.actor_begin=optionalName(d.actorBegin);
    bind.actor_after=optionalName(d.actorAfter);
    bind.object_begin=optionalName(d.objectBegin);
    bind.object_after=optionalName(d.objectAfter);
    bind.behavior=optionalName(d.behavior);
    bind.behavior_recipient=optionalName(d.behaviorActor);
    bind.duration=a->duration;
    auto child=std::make_shared<jt::UseTimingJob>(f->actor,0,false,jt::JobTraits{0,2},
        [bind](bool){return jt::ResolvedUsePhase{{bind},{}};});
    return LeafBody{{std::move(child),[f,op,o]{
        // Invoke only on actual timing child retirement, not preparations.
        if(o && (op.actionOrReplacement=="repair" || op.actionOrReplacement=="clean"))
            f->completedRepair=std::make_pair(op.target,*o);
        const auto* point=f->geo(op.target);
        return !o || (point && f->at(point->room));
    }},[f,target=op.target,o](const jt::TimingHost& t){
        return !o || (f->live(target)==o && f->identified(t,target,*o));
    }};
}

std::optional<LeafBody> reaction(std::shared_ptr<Flow> f,const Job& op,QueueJob child,jt::TimingHost& h){
    auto target=op.target;
    if(target==paperName){
        if(op.children.size()!=1)return {};
        target=op.children.front().target;
        const auto count=f->runtime.paperBracketCount();
        if(!count || *count>0)return {};
    }
    const auto o=f->live(target);
    if(!o || !f->identified(h,target,*o))return {};
    if(op.reactionFactory!=ReactionFactory::common && !child)return {};
    if(op.reactionFactory==ReactionFactory::common && child)return {};
    const ReactionRequest req{f->actor,op.target,target,o,op.reactionFactory,op.selector,op.flags};
    // The host's reaction factory may own the timing of the callback, but cannot
    // report success without having run and retired this actual native child.
    class ChildReceipt final:public jt::ActorJob {
    public:
        ChildReceipt(std::shared_ptr<Flow> flow,QueueJob inner)
            :ActorJob(inner->traits()),flow_(std::move(flow)),inner_(std::move(inner)){}
        Step run(jt::ActorJobQueue& q,jt::TimingHost& h)override{
            const auto s=inner_->run(q,h);
            if(s==Step::complete && !flow_->blocked())retired=true;
            return s;
        }
        bool retired=false;
    private:
        std::shared_ptr<Flow> flow_;
        QueueJob inner_;
    };
    auto receipt=child?std::make_shared<ChildReceipt>(f,std::move(child)):nullptr;
    auto actual=f->runtime.reaction(req,receipt);
    if(!actual)return {};
    auto proof=std::move(actual.succeeded);
    actual.succeeded=[receipt,proof=std::move(proof)]{return proof() && (!receipt || receipt->retired);};
    return LeafBody{std::move(actual),[f,target,o](const jt::TimingHost& t){
        return f->live(target)==o && f->identified(t,target,*o);
    }};
}

QueueJob make(std::shared_ptr<Flow> f,const Job& op){
    if(op.kind==JobKind::sequence || (op.kind==JobKind::approach && !op.children.empty())){
        std::vector<QueueJob> out;
        if(op.kind==JobKind::approach){
            auto approach=op;
            approach.children.clear();
            // The Enter continuation is enqueued by Approach's completion
            // update, not by an additional synthetic outer Sequence step.
            if(op.children.size()!=1 || op.children[0].kind!=JobKind::enterWithFallback)return {};
            // Implement the native handoff below via the dedicated bridge.
            const auto after=make(f,op.children[0]);
            if(!after)return {};
            return std::make_shared<Leaf>(f,static_cast<std::uint8_t>(op.number),[f,approach,after](auto& h) {
                auto body=movement(f,approach,h);
                if(!body)return body;
                // 0x44a970 passes immediate=1 to 0x444d30 (0x44a989).
                // Launch only on proof that the actual Approach just retired.
                class Continuation final:public jt::ActorJob {
                public:
                    Continuation(Retirable inner,QueueJob next)
                        :ActorJob(inner.job->traits()),inner_(std::move(inner)),next_(std::move(next)){}
                    Step run(jt::ActorJobQueue& q,jt::TimingHost& host)override{
                        if(queued_)return Step::complete;
                        if(inner_.job->run(q,host)!=Step::complete)return Step::running;
                        if(!inner_.succeeded())return Step::complete;
                        queued_=true;
                        inner_={};
                        q.queue_and_run_immediately(std::move(next_),host);
                        return Step::running;
                    }
                    bool queued()const{return queued_;}
                private:
                    Retirable inner_;
                    QueueJob next_;
                    bool queued_=false;
                };
                auto dependent=std::make_shared<Continuation>(std::move(body->child),after);
                body->child={dependent,[dependent]{return dependent->queued();}};
                return body;
            });
        }
        out.reserve(op.children.size());
        for(const auto& child:op.children){
            auto x=make(f,child);
            if(!x)return {};
            out.push_back(std::move(x));
        }
        return std::make_shared<Sequence>(std::move(f),std::move(out));
    }
    if(op.kind==JobKind::reaction){
        if(op.children.size()>1)return {};
        auto child=op.children.empty()?QueueJob{}:make(f,op.children.front());
        if(!op.children.empty() && !child)return {};
        return std::make_shared<Leaf>(f,0,[f,op,child](auto& h){return reaction(f,op,child,h);});
    }
    if(op.kind==JobKind::approach || op.kind==JobKind::walkToRoom || op.kind==JobKind::goToObjectX)
        return std::make_shared<Leaf>(f,static_cast<std::uint8_t>(op.number),
                                       [f,op](auto& h){return movement(f,op,h);});
    if(op.kind==JobKind::enterWithFallback || op.kind==JobKind::leave)
        return std::make_shared<Leaf>(f,0,[f,op](auto& h){return interaction(f,op,h);});
    if(op.kind==JobKind::use)
        return std::make_shared<Leaf>(f,0,[f,op](auto& h){return useAction(f,op,h);});
    return std::make_shared<Once>(f,[f,op](auto& h){
        if(op.kind==JobKind::setMotion)return f->runtime.setMotion(f->actor,op.number);
        if(op.kind==JobKind::preReaction)return f->runtime.preReaction(f->actor);
        if(op.kind==JobKind::dirty)return f->runtime.resultDirty(f->actor);
        if(op.kind!=JobKind::replace || !f->completedRepair || f->completedRepair->first!=op.target)return false;
        const auto live=f->live(op.target);
        const auto base=f->live(op.actionOrReplacement,true);
        const auto* geo=f->geo(op.target);
        if(!live || *live!=f->completedRepair->second || !base || base->active || !geo ||
           !f->at(geo->room,geo->contact) || !f->identified(h,op.target,*live) ||
           !f->identified(h,op.actionOrReplacement,*base))return false;
        if(base->incarnation==std::numeric_limits<std::uint64_t>::max() ||
           !f->runtime.restore(op.target,*live,op.actionOrReplacement,*base,op.number))return false;
        const auto now=f->runtime.object(op.actionOrReplacement);
        const auto old=f->runtime.object(op.target);
        auto active=*base;
        active.active=true;
        ++active.incarnation;
        return now==std::optional{active} && (!old || !old->active);
    });
}

PreparedNeighbor prepare(ProfileRef profile,const episodes::Sofa& state,Id id,NeighborRuntime& rt,bool trigger){
    if(!profile)return {{Status::outsideModel,state,"archiveNotBound"},{},{}};
    auto f=std::make_shared<Flow>(Flow{std::move(profile),id,rt});
    for(const auto& [n,contact]:f->profile->neighborContacts){
        const auto o=rt.object(n);
        if(o && o->anchor.room==contact.room && o->anchor.point==contact.anchor && o->id!=id)
            f->observed.emplace(n,*o);
    }
    NeighborFacts facts;
    facts.sofa=f->select(sofaName,brokenName);
    facts.beer=f->select(beerName,laxativeName);
    facts.tv=f->select(tvName,antennaName);
    facts.toilet=f->select(toiletName,stuffedName);
    if(state.state==11)facts.paperBracketCount=rt.paperBracketCount();
    if(trigger || state.state==13)facts.motionClass=rt.motionClass(id);
    if(trigger)facts.atRepairContact=f->wasAt(microwaveName);
    else if(state.state==9)facts.atRepairContact=f->wasAt(antennaName);
    else if(state.state==13){
        facts.atBaseToilet=f->wasAt(toiletName,true);
        facts.atRepairContact=f->wasAt(stuffedName);
    }else if(state.state==14)facts.atRepairContact=f->wasAt(brokenName);
    auto plan=trigger?planAcceptedMicrowaveTrigger(*f->profile,state,facts):planNext(*f->profile,state,facts);
    if(plan.status!=Status::modeled){
        f->stop(plan.branch);
        return {std::move(plan),{},f->result};
    }
    if(plan.jobs.empty()){
        f->result->status=RuntimeStatus::completed;
        return {std::move(plan),{},f->result};
    }
    if(plan.jobs.size()!=1 || !rt.position(id)){
        f->stop("unavailableActorOrDispatch");
        return {{Status::missingObservation,state,"unavailableActorOrDispatch"},{},f->result};
    }
    auto inner=make(f,plan.jobs.front());
    if(!inner){
        f->stop("unsupportedJob");
        return {{Status::outsideModel,state,"unsupportedJob"},{},f->result};
    }
    return {std::move(plan),std::make_shared<ReportCompletion>(f,std::move(inner)),f->result};
}
} // namespace

PreparedNeighbor prepareStock(ProfileRef profile,const episodes::Sofa& state,Id actor,NeighborRuntime& rt){
    return prepare(std::move(profile),state,actor,rt,false);
}
PreparedNeighbor prepareAcceptedMicrowave(ProfileRef profile,const episodes::Sofa& state,Id actor,NeighborRuntime& rt){
    return prepare(std::move(profile),state,actor,rt,true);
}
} // namespace nfh::b84::rebuild::sofa

#include "sofa_neighbor_runtime.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <tuple>
#include <vector>

using namespace nfh::b84::rebuild;
using namespace sofa;

#define CHECK(expr) do { \
    if (!(expr)) { std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
                  std::exit(EXIT_FAILURE); } \
} while (false)

namespace {
namespace jt=timing;
constexpr Id actor=11;
struct Delayed final:jt::ActorJob {
    explicit Delayed(std::function<bool()> done):done_(std::move(done)){}
    jt::Step run(jt::ActorJobQueue&,jt::TimingHost&)override{
        if(!started_){started_=true;return jt::Step::running;}
        finished_=done_();
        return jt::Step::complete;
    }
    bool finished()const{return finished_;}
    std::function<bool()> done_;
    bool started_=false,finished_=false;
};
jt::Name ascii(std::string_view n){return std::u16string(n.begin(),n.end());}
struct Harness final:NeighborRuntime,jt::TimingHost{
    explicit Harness(const Profile& profile){
        expected=&profile;
        Id id=100;
        for(const auto& [n,c]:profile.neighborContacts){
            const auto v=std::find_if(profile.recipes.begin(),profile.recipes.end(),[&](const auto& r){return r.result==n;});
            objects.emplace(n,LiveObject{id++,1,{c.room,c.anchor},v==profile.recipes.end()});
        }
    }
    const Profile* expected{};
    std::map<std::string,LiveObject,std::less<>> objects;
    std::map<Id,jt::Name> poses;
    Position pos{"lir",{500,420}};
    std::optional<Id> seated;
    std::uint32_t mode=0;
    int tickNo=0,motion=1,paper=1;
    bool falseMovementProof=false, omitReactionChild=false;
    std::vector<std::pair<int,std::string>> events;
    std::vector<MoveRequest> movementRequests;
    void event(std::string label){events.emplace_back(tickNo,std::move(label));}
    int time(std::string_view label)const{
        const auto i=std::find_if(events.begin(),events.end(),[&](const auto& v){return v.second==label;});
        return i==events.end()?-1:i->first;
    }
    std::optional<LiveObject> object(std::string_view n)const override{
        const auto i=objects.find(n);
        return i==objects.end()?std::optional<LiveObject>{}:i->second;
    }
    std::optional<Position> position(Id n)const override{return n==actor?std::optional{pos}:std::nullopt;}
    std::optional<Engagement> engagement(Id n)const override{return n==actor?std::optional{Engagement{seated}}:std::nullopt;}
    std::optional<std::int32_t> paperBracketCount()const override{return paper;}
    std::optional<std::uint32_t> motionClass(Id)const override{return std::uint32_t(motion);}
    void activate(std::string_view b,std::string_view v){objects.at(std::string(b)).active=false;objects.at(std::string(v)).active=true;}
    void seat(std::string_view name, std::optional<nfh::b84::routing::Point> from={}){
        const auto* c=expected->neighborContact(name);
        CHECK(c);
        pos={c->room,from.value_or(c->contact)};seated=object(name)->id;
    }
    Retirable delayed(std::function<bool()> f){
        auto child=std::make_shared<Delayed>(std::move(f));
        return {child,[child]{return child->finished();}};
    }
    Retirable movement(const MoveRequest& req)override{
        movementRequests.push_back(req);
        return delayed([this,req]{
            event("moved "+req.room);
            if(!falseMovementProof){
                pos={req.room,req.contact.value_or(pos.point)};
                seated.reset();
            }
            return true;
        });
    }
    Retirable enter(const InteractionRequest& req)override{
        return delayed([this,req] {
            event("enter "+std::string(req.name));
            seated=req.target.id;
            return true;
        });
    }
    Retirable leave(const InteractionRequest& req)override{
        return delayed([this,req]{
            event("leave "+std::string(req.name));
            seated.reset();
            return true;
        });
    }
    Retirable reaction(const ReactionRequest& req,QueueJob child)override{
        class TestReaction final:public jt::ActorJob{
        public:
            TestReaction(Harness& host,ReactionRequest r,QueueJob child)
                :host_(host),request_(std::move(r)),child_(std::move(child)){}
            jt::Step run(jt::ActorJobQueue& q,jt::TimingHost&)override{
                if(!sent_){
                    host_.event("reaction "+std::string(request_.trick)+":"+std::to_string(request_.selector)+":"+std::to_string(request_.flags));
                    sent_=true;
                    if(child_)q.push(std::move(child_));
                    return jt::Step::running;
                }
                retired_=true;
                return jt::Step::complete;
            }
            Harness& host_;
            ReactionRequest request_;
            QueueJob child_;
            bool sent_=false,retired_=false;
        };
        auto r=std::make_shared<TestReaction>(*this,req,omitReactionChild?QueueJob{}:child);
        return {r,[r]{return r->retired_;}};
    }
    bool setMotion(Id n,std::uint32_t m)override{mode=m;return n==actor;}
    bool preReaction(Id n)override{event("preReaction");return n==actor;}
    bool resultDirty(Id n)override{event("dirty");return n==actor;}
    bool restore(std::string_view v,const LiveObject& exactV,std::string_view b,const LiveObject& exactB,
                 std::uint32_t layer)override{
        if(layer!=1 || object(v)!=std::optional{exactV} || object(b)!=std::optional{exactB})return false;
        event("restore "+std::string(b));
        activate(v,b);
        ++objects.at(std::string(b)).incarnation;
        return true;
    }
    jt::Name name(Id n)const override{
        if(n==actor)return ascii("neighbor");
        for(const auto& [key,o]:objects)if(o.id==n)return ascii(key);
        return {};
    }
    jt::Name animation(Id n)const override{
        const auto it=poses.find(n);
        return it==poses.end()?jt::Name{}:it->second;
    }
    void set_animation(Id n,const jt::Name& a)override{poses[n]=a;}
    void emit_animation(const jt::AnimationActivation& a)override{
        if(a.animation && a.object==ascii("neighbor")){
            const auto& text=*a.animation;
            event("anim "+std::string(text.begin(),text.end()));
        }
    }
    std::optional<Id> find_object(const jt::Name& n)const override{
        for(const auto& [key,o]:objects)if(ascii(key)==n)return o.id;
        return {};
    }
    jt::Point progress_anchor(Id)const override{return {0,0};}
    void emit_progress(const jt::ProgressUpdate&)override{}
    void insert_sorted(const jt::Name&,std::int32_t,std::uint32_t)override{}
    void remove_first_by_name(const jt::Name&)override{}
    void send_behavior(const jt::Name&,const jt::Name&,const jt::Name&)override{}
    void on_use_begin_phase(Id n)override{CHECK(n==actor);event("use begin");}
    void on_use_end_phase(Id n)override{CHECK(n==actor);event("use end");}
    void step(jt::ActorJobQueue& q){++tickNo;q.update(*this);}
    void finish(jt::ActorJobQueue& q){
        for(int i=0;i<500 && q.size();++i)step(q);
        CHECK(q.size()==0);
    }
};
} // namespace

void testSofaNeighborRuntime(const Profile& profile){
    auto p=std::make_shared<const Profile>(profile);
    CHECK(p->neighborContacts.size()==10);
    {
        Harness h(*p); jt::ActorJobQueue queue;
        auto out=prepareStock(p,{},actor,h);
        CHECK(out.plan.status==episodes::Status::modeled && out.outcome->status==RuntimeStatus::queued);
        CHECK(out.job && h.events.empty() && h.movementRequests.empty());
        queue.push(out.job);
        h.step(queue);
        CHECK(h.events.empty() && h.movementRequests.size()==1 && !h.seated);
        CHECK(h.movementRequests[0].target=="lir/sofa" && h.movementRequests[0].interruptionByte==1);
        h.finish(queue);
        CHECK(h.seated==h.object("lir/sofa")->id && out.outcome->status==RuntimeStatus::completed);
        CHECK(h.time("enter lir/sofa")>h.time("moved lir"));
    }
    {
        Harness h(*p); jt::ActorJobQueue queue;
        h.activate("lir/sofa","lir/sofa_broken");
        auto enter=prepareStock(p,{},actor,h);
        CHECK(enter.job && enter.plan.next.state==14);
        queue.push(enter.job);
        h.finish(queue);
        CHECK(enter.outcome->status==RuntimeStatus::completed);
        CHECK(h.movementRequests[0].marker && !h.movementRequests[0].marker->active);
        CHECK(h.time("enter lir/sofa_broken")>0 && h.seated==h.object("lir/sofa_broken")->id);
        const auto* base=p->neighborContact("lir/sofa");
        const auto* variant=p->neighborContact("lir/sofa_broken");
        CHECK(base&&variant&&base->contact!=variant->contact);
        const auto reaction=prepareStock(p,enter.plan.next,actor,h);
        CHECK(reaction.job && h.time("reaction lir/sofa_broken:0:2")==-1);
        queue.push(reaction.job);
        h.finish(queue);
        CHECK(reaction.outcome->status==RuntimeStatus::completed);
        CHECK(h.time("reaction lir/sofa_broken:0:2")>h.time("preReaction"));
        CHECK(h.time("restore lir/sofa")-h.time("reaction lir/sofa_broken:0:2")>=(78+47));
        CHECK(h.object("lir/sofa")->active && !h.object("lir/sofa_broken")->active);
        CHECK(h.movementRequests.back().target=="lir/sofa_broken" && h.movementRequests.back().interruptionByte==0);
    }
    {
        Harness h(*p); jt::ActorJobQueue queue;
        h.activate("kit/beer","kit/laxativebeer");
        const auto take=prepareStock(p,{3,2,0,1,false},actor,h);
        CHECK(take.job && take.plan.next.state==4 && take.plan.next.tookLaxativeBeer);
        const auto* g=p->neighborContact("kit/beer");
        const auto* variant=p->neighborContact("kit/laxativebeer");
        CHECK(g && variant && g->contact!=variant->contact);
        h.pos={g->room,g->contact};
        queue.push(take.job);
        h.finish(queue);
        CHECK(take.outcome->status==RuntimeStatus::completed && h.time("use end")>=15);
        h.seat("lir/sofa");
        auto lax=prepareStock(p,{7,1,0,2,true},actor,h);
        CHECK(lax.job && lax.plan.next.state==10);
        queue.push(lax.job);h.finish(queue);
        CHECK(lax.outcome->status==RuntimeStatus::completed);
        CHECK(h.time("leave lir/sofa")>h.time("reaction kit/laxativebeer:0:3") && !h.seated);
        CHECK(h.time("anim spit")>=h.time("leave lir/sofa"));
        auto enter=prepareStock(p,lax.plan.next,actor,h);
        CHECK(enter.job && enter.plan.immediateMotion==3);
        h.activate("toi/toilet","toi/toiletstuffed");
        // Prepare again against the now-active variant; never use the stale plan.
        enter=prepareStock(p,lax.plan.next,actor,h);
        CHECK(enter.job && h.setMotion(actor,3));
        queue.push(enter.job);h.finish(queue);
        CHECK(enter.outcome->status==RuntimeStatus::completed && h.seated==h.object("toi/toiletstuffed")->id);
        h.paper=0;
        auto noPaper=prepareStock(p,enter.plan.next,actor,h);
        CHECK(noPaper.job && noPaper.plan.immediateMotion==0 && h.setMotion(actor,0));
        queue.push(noPaper.job);h.finish(queue);
        CHECK(noPaper.outcome->status==RuntimeStatus::completed);
        CHECK(h.time("reaction toiletpaper:2:2")>h.time("enter toi/toiletstuffed"));
        auto leave=prepareStock(p,noPaper.plan.next,actor,h);
        CHECK(leave.job && leave.plan.next.state==13);
        queue.push(leave.job);h.finish(queue);
        CHECK(leave.outcome->status==RuntimeStatus::completed && !h.seated);
        auto clean=prepareStock(p,leave.plan.next,actor,h);
        CHECK(clean.job && clean.plan.next.state==2);
        queue.push(clean.job);h.finish(queue);
        CHECK(clean.outcome->status==RuntimeStatus::completed);
        CHECK(h.time("restore toi/toilet")-h.time("reaction toi/toiletstuffed:0:0")>=47);
    }
    {
        Harness h(*p); jt::ActorJobQueue queue;
        h.falseMovementProof=true;
        const auto out=prepareStock(p,{},actor,h);
        CHECK(out.job);
        queue.push(out.job);h.finish(queue);
        CHECK(out.outcome->status==RuntimeStatus::blocked && !h.seated && h.time("enter lir/sofa")==-1);
    }
    {
        Harness h(*p); jt::ActorJobQueue queue;
        h.activate("lir/sofa","lir/sofa_broken");
        h.seat("lir/sofa_broken");
        const auto out=prepareStock(p,{14,0,0,0,false},actor,h);
        CHECK(out.job);
        queue.push(out.job);
        for(int i=0;i<30 && h.time("use begin")==-1;++i)h.step(queue);
        CHECK(h.time("use begin")!=-1);
        ++h.objects.at("lir/sofa_broken").incarnation;
        h.finish(queue);
        CHECK(out.outcome->status==RuntimeStatus::blocked && h.time("restore lir/sofa")==-1);
        CHECK(!h.object("lir/sofa")->active);
    }
    {
        Harness h(*p); jt::ActorJobQueue queue;
        h.activate("lir/sofa","lir/sofa_broken");
        h.seat("lir/sofa_broken");
        h.omitReactionChild=true;
        const auto out=prepareStock(p,{14,0,0,0,false},actor,h);
        CHECK(out.job);
        queue.push(out.job);h.finish(queue);
        CHECK(out.outcome->status==RuntimeStatus::blocked);
        CHECK(h.time("reaction lir/sofa_broken:0:2")!=-1);
        CHECK(h.time("use begin")==-1 && h.time("restore lir/sofa")==-1);
    }
    std::cout<<"SOFA_NEIGHBOR_RUNTIME_OK real_queue, nested_retirement, no_teleport_proof, stale_identity\n";
}

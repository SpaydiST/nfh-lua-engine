#include "mail_stock_host.hpp"

#include <cassert>
#include <filesystem>
#include <iostream>

#ifdef NDEBUG
#error Mail queue verification requires enabled assertions.
#endif

// Focused interruption harness. Only the test injects jobs or swaps a
// replacement; the separate winning replay uses real front-end input only.
namespace {
using namespace nfh::rebuild;
using namespace nfh::b84::rebuild;
namespace jt=door_timing;
struct Block final:jt::ActorJob {
    jt::Step run(jt::ActorJobQueue&,jt::TimingHost&) override {return jt::Step::complete;}
};
struct Bridge final:mtick::TickHost {
    explicit Bridge(MailStockHost& host):host(host){}
    MailStockHost& host;
    unsigned deliveries=0;
    jt::Name name(jt::EntityId id) const override {return host.name(id);}
    jt::Name animation(jt::EntityId id) const override {return host.animation(id);}
    void set_animation(jt::EntityId id,const jt::Name& k) override {host.setAnimation(id,k);}
    void emit_animation(const jt::AnimationActivation&) override {}
    std::optional<GateObject> find_object(const jt::Name& k) const override {return host.scriptObject(k);}
    std::optional<RoomId> find_room(const jt::Name&) const override {return {};}
    std::int32_t hotspot_x(const GateObject& o,const jt::Name& actor) const override {
        assert(actor==u"neighbor");return o.x;
    }
    jt::Point progress_anchor(jt::EntityId) const override {return {};}
    void emit_progress(const jt::ProgressUpdate&) override {}
    bool route_behavior(mtick::WorldTick& world,jt::EntityId id,const jt::Name& message,
                        const jt::Name& target,std::uint32_t flags) override {
        assert(message==u"dirty_microwave" && target==u"kit/microwavedirty" && flags==0x1002u);
        assert(world.scripts().pending().size()==1 && world.scripts().watches().size()==7);
        assert(!host.routeBehavior(id+1,message,target,flags));
        assert(!host.routeBehavior(id,u"mum_smeared",target,flags));
        assert(!host.routeBehavior(id,message,u"anc/mum_smeared",flags));
        assert(!host.routeBehavior(id,message,target,0));
        assert(!host.routeBehavior(id,u"no_such_behavior",target,flags));
        ++deliveries;
        return host.routeBehavior(id,message,target,flags);
    }
};
enum class Case { retry, paused, noScript, removed, replaced };
void run(const HostSession& session,Case test){
    auto doors=LiveDoors::load(session.active()->layout);
    assert(doors);
    mtick::WorldTick world;
    auto host=MailStockHost::bind(session,*doors,world);
    assert(host);
    Bridge bridge(*host);
    auto actor=host->schedule();
    assert(actor);
    world.append_actor(actor);
    const auto* recipe=host->profile().recipe("kit/microwave","egg");
    assert(recipe && !host->scriptObject(u"kit/microwavedirty"));
    const auto tick=[&]{
        assert(world.advance(bridge)==mtick::TickResult::advanced);
        assert(host->observation().fault==mail::Fault::none);
    };
    tick();
    assert(!bridge.deliveries && world.scripts().watches().size()==8);
    assert(world.mark_level_ready(bridge));
    const auto near=[&]{return evaluate_behavior_gate(bridge,u"neighbor",u"kit/microwavedirty",0x1002u);};
    for(unsigned i=0;i<600 && host->observation().actor.room!="anc";++i)tick();
    assert(host->observation().actor.room=="anc" && host->install(*recipe,"kit"));
    const auto target=host->scriptObject(u"kit/microwavedirty");
    assert(target && target->x==298 && !near());
    for(unsigned i=0;i<1000 && !near();++i)tick();
    assert(near() && !bridge.deliveries && !host->observation().count);
    assert(!host->routeBehavior(actor->id,u"dirty_microwave",u"kit/microwavedirty",0x1002u));
    const auto& pending=world.scripts().pending();
    if(test==Case::paused || test==Case::noScript){
        jt::ActorJobQueue held;
        if(test==Case::paused)actor->jobs.set_paused(true);
        else actor->jobs.swap_orders(held);
        tick();
        assert(bridge.deliveries==1 && pending.empty());
        if(test==Case::paused)actor->jobs.set_paused(false);
        else actor->jobs.swap_orders(held);
        for(unsigned i=0;i<600;++i)tick();
        assert(bridge.deliveries==1 && !host->observation().count && host->observe(recipe->product)->active);
        return;
    }
    // A noninterruptible job guards the walk during dispatch, then retires
    // in the normal actor update. Let the real mover pass the contact.
    do {
        actor->jobs.push(std::make_shared<Block>());
        tick();
        assert(pending.size()==1 && !host->observation().count && bridge.deliveries<60);
    }while(near());
    const auto at=host->observation().actor;
    assert(at.room=="kit" && !within_gate_distance(at.position.x,target->x));
    const auto blocked=bridge.deliveries;
    if(test==Case::removed || test==Case::replaced){
        const auto dirty=host->observe(recipe->product)->identity;
        const auto clean=host->observe(recipe->source)->identity;
        assert(host->restore({actor->id,recipe->product,recipe->source,dirty,clean,1}));
        if(test==Case::replaced)
            assert(host->install(*recipe,"kit") && host->observe(recipe->product)->identity!=dirty);
        // Keep a blocker for one more drain: don't consume, change jobs or
        // score simply because the canonical target was removed/replaced.
        actor->jobs.push(std::make_shared<Block>());
        tick();
        assert(bridge.deliveries==blocked+1 && pending.size()==1 && !host->observation().count);
    }
    const auto tries=bridge.deliveries;
    tick();
    assert(bridge.deliveries==tries+1 && pending.empty() && !host->observation().count);
    // A once rule consumed with no active target is never rearmed.
    if(test==Case::removed)assert(host->install(*recipe,"kit"));
    for(unsigned i=0;i<600;++i)tick();
    assert(bridge.deliveries==tries+1 && pending.empty());
    const bool removed=test==Case::removed;
    assert(host->observation().count==(removed?0:1) && host->observation().points==(removed?0:10));
    assert(host->observe(recipe->product)->active==removed);
}
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    HostSession session{std::filesystem::path(argv[1])};
    assert(session.openStage("level_mail")==OpenStage::opened);
    for(auto c:{Case::retry,Case::paused,Case::noScript,Case::removed,Case::replaced})run(session,c);
    std::cout<<"MAIL_QUEUE_OK blocked deferred; retry outside range; paused/missing receiver consume; removed target drops; same-name replacement reacts once\n";
}

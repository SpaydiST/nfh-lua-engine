#include "sofa_stock_host.hpp"
#include <algorithm>
#include <cassert>
#include <filesystem>
#include <iostream>

#ifdef NDEBUG
#error Sofa route verification requires enabled assertions.
#endif

using namespace nfh::rebuild;
using namespace nfh::b84::rebuild;
namespace jt=door_timing;
struct SofaBridge final:shtick::TickHost {
    explicit SofaBridge(SofaStockHost& host):host(host){}
    SofaStockHost& host;
    unsigned seen=0;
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
    bool route_behavior(shtick::WorldTick& world,jt::EntityId id,const jt::Name& message,
                        const jt::Name& target,std::uint32_t flags) override {
        assert(message==u"dirty_microwave" && target==u"kit/microwavedirty" && flags==0x1002u);
        assert(world.scripts().pending().size()==1 && world.scripts().watches().size()==3);
        ++seen;
        assert(!host.routeBehavior(id,u"no_such_behavior",target,flags));
        return host.routeBehavior(id,message,target,flags);
    }
};
struct Block final:jt::ActorJob {
    jt::Step run(jt::ActorJobQueue&,jt::TimingHost&) override { return jt::Step::complete; }
};
enum class Mode{control,paused,noScript,blocked,removed,replaced};
static void dispatch(const std::filesystem::path& data,Mode mode) {
    HostSession s(data);
    assert(s.openStage("level_sofa")==OpenStage::opened);
    auto doors=LiveDoors::load(s.active()->layout);
    assert(doors);
    shtick::WorldTick world;
    auto host=SofaStockHost::bind(s,*doors,world);
    assert(host);
    host->setPaperCountReader([]{return 1;});
    SofaBridge bridge(*host);
    auto actor=host->schedule();
    world.append_actor(actor);
    using JobQueue=jt::ActorJobQueue;
    auto recipe=std::find_if(host->profile().recipes.begin(),host->profile().recipes.end(),[](const auto& r){
        return r.base=="kit/microwave" && r.ingredient=="egg";
    });
    assert(recipe!=host->profile().recipes.end());
    assert(host->install(*recipe,"kit"));
    assert(world.advance(bridge)==shtick::TickResult::advanced);
    assert(!bridge.seen && world.scripts().watches().size()==4);
    assert(world.mark_level_ready(bridge));
    const auto near=[&]{return evaluate_behavior_gate(bridge,u"neighbor",u"kit/microwavedirty",0x1002u);};
    auto tick=[&]{assert(world.advance(bridge)==shtick::TickResult::advanced);};
    for(unsigned i=0;i<1000 && !near();++i)tick();
    assert(near() && !bridge.seen && host->observation().count==0 && host->observation().fault.empty());
    // Real first hit: actual kit positions (295,420) and (298,395).
    const auto previous=host->observation();
    assert(previous.actor.room=="kit" && previous.actor.position.x==295 && previous.state.state==3);
    const auto target=host->scriptObject(u"kit/microwavedirty");
    assert(target && target->x==298);
    auto& q=actor->jobs;
    auto pending=[&]() {return world.scripts().pending().size();};
    assert(!host->routeBehavior(actor->id,u"dirty_microwave",u"kit/microwavedirty",0x1002u));
    JobQueue detached;
    if(mode==Mode::paused)q.set_paused(true);
    if(mode==Mode::noScript)q.swap_orders(detached);
    if(mode==Mode::blocked || mode==Mode::removed || mode==Mode::replaced){
        do {
            // Non-interruptible prefix that completes only after ScriptQueue dispatch.
            q.push(std::make_shared<Block>());
            tick();
            assert(pending()==1 && !host->observation().count && bridge.seen<60);
        }while(near());
        assert(host->observation().actor.room=="kit" &&
               !within_gate_distance(host->observation().actor.position.x,target->x));
    }
    if(mode==Mode::removed || mode==Mode::replaced){
        const auto dirty=host->object(recipe->result), clean=host->object(recipe->base);
        assert(dirty && clean && host->restore(recipe->result,*dirty,recipe->base,*clean,1));
        if(mode==Mode::replaced){
            assert(host->install(*recipe,"kit"));
            assert(host->object(recipe->result)->incarnation!=dirty->incarnation);
        }
        const auto before=bridge.seen;
        q.push(std::make_shared<Block>());
        tick();
        assert(bridge.seen==before+1 && pending()==1 && !host->observation().count);
    }
    const auto tries=bridge.seen;
    tick();
    assert(bridge.seen==tries+1 && pending()==0 && world.scripts().watches().size()==3);
    const bool consumed=mode==Mode::paused || mode==Mode::noScript || mode==Mode::removed;
    assert(host->observation().state.state==(consumed?3:2) && !host->observation().count);
    if(mode==Mode::paused)q.set_paused(false);
    if(mode==Mode::noScript)q.swap_orders(detached);
    if(mode==Mode::removed)assert(host->install(*recipe,"kit"));
    for(unsigned i=0;i<400;++i)tick();
    assert(bridge.seen==tries+1 && pending()==0 && host->observation().fault.empty());
    const auto after=host->observation();
    assert(after.points==(consumed?0:10) && after.count==(consumed?0:1));
    assert(host->object("kit/microwavedirty")->active==consumed);
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    for(auto mode:{Mode::control,Mode::paused,Mode::noScript,Mode::blocked,Mode::removed,Mode::replaced})dispatch(argv[1],mode);
    std::cout<<"SOFA_QUEUE_OK paused/missing receiver consume; blocker defers; removed target drops; same-name replacement reacts once\n";
}


#include "door_pair.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include <cassert>
#include <iostream>
#include <map>

#ifdef NDEBUG
#error The Peep door verification requires enabled assertions.
#endif

namespace jt=nfh::b84::rebuild::timing;
struct Probe : jt::TimingHost {
    std::map<jt::EntityId,jt::Name> poses{{1,u"ms1"},{2,u"ms"},{3,u"ms"}};
    std::vector<jt::AnimationActivation> events;
    unsigned began=0,ended=0;
    jt::Name name(jt::EntityId id) const override {
        return id==1?jt::Name{u"woody"}:id==2?jt::Name{u"room3/room2"}:jt::Name{u"room2/room3"};
    }
    jt::Name animation(jt::EntityId id) const override { return poses.at(id); }
    void set_animation(jt::EntityId id,const jt::Name& a) override { poses.at(id)=a; }
    void emit_animation(const jt::AnimationActivation& a) override { events.push_back(a); }
    std::optional<jt::EntityId> find_object(const jt::Name&) const override {return std::nullopt;}
    jt::Point progress_anchor(jt::EntityId) const override {return {};}
    void emit_progress(const jt::ProgressUpdate&) override {assert(false);}
    void insert_sorted(const jt::Name&,std::int32_t,std::uint32_t) override {assert(false);}
    void remove_first_by_name(const jt::Name&) override {}
    void send_behavior(const jt::Name&,const jt::Name&,const jt::Name&) override {assert(false);}
    void on_use_begin_phase(jt::EntityId id) override {assert(id==1);++began;}
    void on_use_end_phase(jt::EntityId id) override {assert(id==1);++ended;}
};

int main(int argc,char** argv){
    if(argc!=2)return 2;
    const auto archive=nfh::bnd::Archive::open(argv[1]);
    const auto data=archive.read("level_peep/objects.xml");
    const auto defs=nfh84::assets::parseObjectsXml(std::string(data.begin(),data.end()));
    const auto* depart=defs.object("room3/room2");
    const auto* arrive=defs.object("room2/room3");
    assert(depart && arrive);
    assert(!nfh::rebuild::bindDoorPair(*depart,*arrive,2,2,"woody"));
    assert(!nfh::rebuild::bindDoorPair(*depart,*arrive,2,3,"nobody"));
    const auto pair=nfh::rebuild::bindDoorPair(*depart,*arrive,2,3,"woody");
    assert(pair && pair->actions.entries.size()==2);
    assert(pair->actions.entries[0].duration==18 && pair->actions.entries[1].duration==23);
    assert(!pair->makeJob(1,-1,{}));
    Probe host;
    jt::ActorJobQueue queue;
    assert(queue.queue_and_run_immediately(pair->makeJob(1,0,{}),host));
    assert(host.began==1 && host.ended==0 && queue.size()==2 && host.events.size()==3);
    assert(host.animation(1)==u"inv" && host.animation(2)==u"woody_enter" && host.animation(3)==u"woody_leave");
    for(unsigned i=0;i<23;++i){queue.update(host);assert(host.ended==0 && queue.size()==2);}
    queue.update(host);
    assert(host.began==1 && host.ended==1 && queue.size()==0 && host.events.size()==6);
    assert(host.animation(1)==u"ms3" && host.animation(2)==u"ms" && host.animation(3)==u"ms");
    const auto* chest=defs.object("anc/ark");
    const auto* binocular=defs.object("kit/binoculars");
    assert(chest && binocular);
    assert(chest->uniqueAction("open","woody") && !chest->uniqueAction("open","woody")->explicitTicks);
    assert(chest->uniqueAction("take","woody")->actorBegin=="take0");
    assert(binocular->uniqueAction("superglue","woody")->explicitTicks==23);
    std::cout<<"Raw Peep door actions play in parallel (18/23), single wait, ending ms3; ark and binocular action slots verified\n";
}

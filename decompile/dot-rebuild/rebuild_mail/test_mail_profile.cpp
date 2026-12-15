#include "mail_profile.hpp"
#include "../rebuild_timing/animation_timing.hpp"

#include <cassert>
#include <iostream>
#include <memory>

namespace {
using namespace nfh84::mail;
namespace jt=nfh::b84::rebuild::timing;
constexpr auto n=Variant::normal, r=Variant::replacement;

struct Timing final : jt::TimingHost {
    std::array<jt::Name,3> animations;
    int starts=0, ends=0;
    jt::Name name(jt::EntityId id) const override { return id==1 ? u"neighbor" : u"anc/mailbox_trap"; }
    jt::Name animation(jt::EntityId id) const override { return animations.at(id); }
    void set_animation(jt::EntityId id,const jt::Name& a) override { animations.at(id)=a; }
    void emit_animation(const jt::AnimationActivation&) override {}
    std::optional<jt::EntityId> find_object(const jt::Name&) const override { return {}; }
    jt::Point progress_anchor(jt::EntityId) const override { return {}; }
    void emit_progress(const jt::ProgressUpdate&) override {}
    void insert_sorted(const jt::Name&,std::int32_t,std::uint32_t) override { assert(false); }
    void remove_first_by_name(const jt::Name&) override {}
    void send_behavior(const jt::Name&,const jt::Name&,const jt::Name&) override { assert(false); }
    void on_use_begin_phase(jt::EntityId) override { ++starts; }
    void on_use_end_phase(jt::EntityId) override { ++ends; }
};

jt::Name wide(const std::optional<std::string>& s) {
    return s ? jt::Name(std::u16string(s->begin(),s->end())) : std::nullopt;
}
void checkUseTiming(const TimedAction& action, int delay) {
    assert(action.logicDelay==delay);
    Timing f;
    const auto& a=action.definition;
    const jt::ResolvedUsePhase phases{{{
        2,wide(a.actorBegin),wide(a.actorAfter),wide(a.objectBegin),wide(a.objectAfter),
        {},{},action.logicDelay,0}},{}};
    jt::ActorJobQueue queue;
    queue.push(std::make_shared<jt::UseTimingJob>(1,0,false,jt::JobTraits{0,2},
        [phases](bool){return phases;}));
    queue.update(f);
    assert(f.starts==1 && f.ends==0 && queue.size()==(delay==0?1u:2u));
    for (int i=0;i<delay;++i) {
        queue.update(f);
        assert(f.ends==0);
    }
    queue.update(f);
    assert(f.starts==1 && f.ends==1 && queue.size()==0);
    if (a.objectAfter) assert(f.animation(2)==wide(a.objectAfter));
}
}

int main(int argc,char** argv) {
    using namespace nfh84::mail;
    using S=StepKind;
    if (argc!=2 && argc!=3) return 2;
    const auto p=Profile::bind(nfh::bnd::Archive::open(argv[1]));
    assert(p);
    if(argc==3) assert(!Profile::bind(nfh::bnd::Archive::open(argv[2])));
    assert(p->stage().id=="level_mail" && p->stage().reachable==4 && p->stage().minQuota==50 &&
           p->stage().time==3600 && p->allAuthoredTricks().size()==7);
    assert(p->layout().alias=="level01" && p->layout().angryTime==180 && p->layout().rooms.size()==5);
    assert(p->woody().room=="fro" && p->woody().placement.position.x==380 &&
           p->woody().placement.position.y==218 && p->woody().placement.layer==4);
    assert(p->neighbor().room=="kit" && p->neighbor().placement.position.x==400 &&
           p->neighbor().placement.position.y==420 && p->neighbor().placement.layer==4);
    assert(p->layout().rooms.front().edges.size()==1 && p->layout().rooms.front().edges[0].doorIn=="fro/anc");
    const auto& chests=p->containers();
    assert(chests[0].target=="anc/ark" && chests[0].contents.size()==3 &&
           chests[0].contents[0].first=="marker" && chests[0].contents[1].first=="mousetrap" &&
           chests[0].contents[2].first=="boom" && chests[1].target=="kit/fridge" &&
           chests[1].contents.size()==1 && chests[1].contents[0].first=="egg");
    assert(p->recipe("kit/candlebox","boom")->quota==25);
    assert(p->recipe("anc/mailbox","mousetrap")->quota==20);
    assert(p->recipe("anc/mum","marker")->quota==10);
    assert(p->recipe("kit/microwave","egg")->authoredProductLayer==2);
    assert(!p->recipe("anc/ark","egg") && !p->recipe("kit/microwave","superglue"));
    assert(p->action("kit/microwave","egg","woody")->logicDelay==23); // not Peep's 9
    assert(!p->action("kit/microwave","egg","neighbor"));

    nfh84::episodes::Mail state{};
    const auto takePlan=[&](Observations f={}) {
        const auto next=plan(*p,state,f);
        assert(next);
        state=next->next;
        return *next;
    };
    auto action=takePlan();
    assert(state.state==2 && state.resume==0 && action.topic=="candle" &&
           action.children[0].kind==S::approach && action.children[0].flags==1 &&
           action.children[0].target=="kit/candlebox");
    assert(!plan(*p,state)); // cannot guess a live variant
    action=takePlan({r,{}});
    assert(state.state==3 && state.resume==2 && state.takesBoomCandle && action.children.size()==2);
    assert(action.children[0].target=="kit/candlebox_boom" && action.children[0].logicDelay==15);
    assert(action.children[1].kind==S::restore && action.children[1].selectorOrLayer==1);
    action=takePlan();
    assert(action.topic=="cake" && state.state==4);
    action=takePlan();
    assert(state.state==5 && state.resume==4 && !state.takesBoomCandle && state.didBoomCelebration);
    assert(action.children.size()==5 && action.children[0].kind==S::prelude &&
           action.children[1].action=="put_tnt" && action.children[2].action=="light_tnt" &&
           action.children[3].action=="celebrate_boom" && action.children[3].logicDelay==32 &&
           action.children[4].kind==S::reaction && action.children[4].target=="kit/candlebox_boom" &&
           action.children[4].selectorOrLayer==2 && action.children[4].action.empty());
    action=takePlan();
    assert(state.state==6 && action.topic=="mail" && action.children[0].target=="anc/mailbox");
    assert(!plan(*p,state));
    action=takePlan({{},r});
    assert(state.state==7 && state.resume==6 && action.children.size()==5);
    assert(action.children[0].kind==S::prelude && action.children[1].kind==S::enter &&
           action.children[1].target=="anc/mailbox_trap" && action.children[1].logicDelay==2 &&
           action.children[2].kind==S::use && action.children[2].action=="search_mailbox" &&
           action.children[3].kind==S::reaction && action.children[3].action=="take_trap" &&
           action.children[3].logicDelay==17 && action.children[3].selectorOrLayer==2 &&
           action.children[4].kind==S::restore && action.children[4].selectorOrLayer==1);
    action=takePlan();
    assert(state.state==8 && action.motionModeBeforeQueue==2 && action.topic=="first_aid" &&
           action.children[0].target=="toi/firstaid");
    action=takePlan();
    assert(state.state==1 && action.motionModeBeforeQueue==0 && state.didBoomCelebration);
    assert(action.children[0].action=="take3" && action.children[0].logicDelay==2 &&
           action.children[1].action=="put_plaster" && action.children[1].logicDelay==23);
    (void)takePlan(); (void)takePlan({n,{}}); (void)takePlan();
    action=takePlan();
    assert(action.children.size()==4 && action.children[0].action=="put_candle_dead" &&
           action.children[1].action=="light_candle_dead" && action.children[2].action=="celebrate" &&
           action.children[3].action=="take_candle_dead");
    (void)takePlan();
    action=takePlan({{},n});
    assert(state.state==1 && action.children.size()==4 && action.children[0].kind==S::enter &&
           action.children[2].action=="read_mail" && action.children[2].logicDelay==39 &&
           action.children[3].action=="return_mail");
    nfh84::episodes::restoreForSharedBehavior(state);
    assert(state.state==6 && state.didBoomCelebration);

    checkUseTiming(*p->action("anc/mailbox_trap","search_mailbox","neighbor"),14);
    checkUseTiming(*p->action("anc/mailbox_trap","take_trap","neighbor"),17);
    checkUseTiming(*p->action("anc/mailbox_trap","leave","neighbor"),0);
    checkUseTiming(*p->action("anc/ark","open","woody"),0);
    std::cout << "MAIL_PROFILE_OK stock_delivery=normal,trapped cake=normal,boom,dead prerequisites=4 live_use_timing=yes\n";
}

#include "sofa_neighbor_plan.hpp"
#include <cstdlib>
#include <iostream>

using namespace nfh::b84::rebuild;
using namespace sofa;
using namespace nfh84::episodes;

#define CHECK(expr) do { \
    if (!(expr)) { std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
                  std::exit(EXIT_FAILURE); } \
} while (false)

void testSofaNeighborPlan(const Profile& profile){
    Sofa s{};
    auto checked=[&](const NeighborFacts& f={}) {
        auto out=planNext(profile,s,f);
        if(out.status!=Status::modeled)std::cerr<<"case "<<s.state<<" was not modeled: "<<out.branch<<'\n';
        CHECK(out.status==Status::modeled);
        s=out.next;
        return out;
    };
    CHECK(planNext(profile,s,{}).status==Status::missingObservation);
    NeighborFacts normal{};
    normal.sofa=normal.beer=normal.tv=normal.toilet=Selection::base;
    normal.paperBracketCount=1;
    auto r=checked(normal);
    CHECK(s.state==1 && s.resume==0 && s.intactVisits==1 && r.topic=="sofa");
    CHECK(r.jobs[0].kind==JobKind::approach && r.jobs[0].target=="lir/sofa" && r.jobs[0].number==1);
    CHECK(r.jobs[0].children[0].kind==JobKind::enterWithFallback);
    CHECK(r.jobs[0].children[0].actionOrReplacement=="lir/sofa_broken");
    for(auto action:{"sit_beer","sit_remo","sit","sit","sit_beer"}){
        r=checked(normal);
        CHECK(r.jobs.size()==1 && r.jobs[0].kind==JobKind::use);
        CHECK(r.jobs[0].target=="lir/sofa" && r.jobs[0].actionOrReplacement==action);
    }
    CHECK(s.state==2 && s.resume==1 && s.sitIndex==5);
    r=checked();
    CHECK(s.state==3 && r.topic=="beer" && r.jobs[0].target=="kit/beer" && r.jobs[0].number==1);
    r=checked(normal);
    CHECK(s.state==4 && !s.tookLaxativeBeer && r.jobs[0].children[0].target=="kit/beer");
    r=checked();
    CHECK(s.state==5 && r.jobs[0].kind==JobKind::walkToRoom && r.jobs[0].target=="lir");
    r=checked(normal);
    CHECK(s.state==1 && s.resume==5 && s.intactVisits==2);

    s={0,0,0,0,false};
    auto alternate=normal;
    alternate.sofa=Selection::replacement;
    CHECK(checked(alternate).jobs[0].target=="lir/sofa" && s.state==14);
    CHECK(planNext(profile,s,{}).status==Status::missingObservation);
    alternate.atRepairContact=false;
    r=checked(alternate);
    CHECK(s.state==6 && r.jobs[0].children.size()==5);
    const auto& broken=r.jobs[0].children;
    CHECK(broken[0].kind==JobKind::preReaction && broken[1].target=="lir/sofa_broken");
    CHECK(broken[1].flags==2 && broken[1].children[0].actionOrReplacement=="fall");
    CHECK(broken[2].kind==JobKind::approach && broken[2].number==0);
    CHECK(broken[3].actionOrReplacement=="repair" && broken[4].actionOrReplacement=="lir/sofa");

    s={3,2,0,1,false};
    alternate=normal;
    alternate.beer=Selection::replacement;
    r=checked(alternate);
    CHECK(s.tookLaxativeBeer && r.jobs[0].children[0].target=="kit/laxativebeer");
    checked();
    checked(alternate);
    checked(alternate);
    CHECK(s.state==7 && s.sitIndex==0);
    r=checked(alternate);
    CHECK(s.state==10 && r.jobs[0].children.size()==3);
    const auto& lax=r.jobs[0].children[2];
    CHECK(lax.target=="kit/laxativebeer" && lax.reactionFactory==ReactionFactory::laxativeChild && lax.flags==3);
    CHECK(lax.children.size()==1 && lax.children[0].kind==JobKind::sequence);
    CHECK(lax.children[0].children[0].target=="lir/sofa" && lax.children[0].children[1].actionOrReplacement=="spit");

    r=checked();
    CHECK(s.state==11 && r.immediateMotion==3 && r.topic=="toilet");
    CHECK(r.jobs[0].target=="toi/toilet" && r.jobs[0].number==1);
    CHECK(r.jobs[0].children[0].actionOrReplacement=="toi/toiletstuffed");
    r=checked(normal);
    CHECK(s.state==12 && s.resume==12 && r.immediateMotion==0);
    CHECK(r.jobs[0].children[0].actionOrReplacement=="shit_with_paper");
    CHECK(r.jobs[0].children[1].actionOrReplacement=="grabpaper" && r.jobs[0].children[2].kind==JobKind::dirty);
    r=checked(normal);
    CHECK(s.state==2 && r.jobs[0].kind==JobKind::leave && r.jobs[0].target=="toi/toilet");

    s={11,10,0,0,false};
    alternate=normal;
    alternate.toilet=Selection::replacement;
    alternate.paperBracketCount=0;
    alternate.atBaseToilet=true;
    alternate.atRepairContact=true;
    r=checked(alternate);
    CHECK(s.state==12 && s.resume==12 && r.jobs[0].children.size()==3);
    const auto& paper=r.jobs[0].children[2];
    CHECK(paper.target=="toiletpaper" && paper.selector==2 && paper.flags==2);
    CHECK(paper.children[0].target=="toi/toiletstuffed" && paper.children[0].actionOrReplacement=="nopaper");
    CHECK(checked(alternate).jobs[0].target=="toi/toiletstuffed" && s.state==13);
    r=checked(alternate);
    CHECK(s.state==2 && r.jobs[0].children.size()==4);
    CHECK(r.jobs[0].children[1].target=="toi/toiletstuffed" && r.jobs[0].children[2].actionOrReplacement=="clean");
    CHECK(r.jobs[0].children[3].number==1 && r.jobs[0].children[3].actionOrReplacement=="toi/toilet");
    s.state=13;
    alternate.atBaseToilet=false;
    alternate.atRepairContact=false;
    CHECK(planNext(profile,s,alternate).branch=="motionClass");
    alternate.motionClass=1;
    r=checked(alternate);
    CHECK(r.jobs[0].children[1].kind==JobKind::goToObjectX && r.jobs[0].children[2].actionOrReplacement=="doubletake1");
    CHECK(r.jobs[0].children[3].kind==JobKind::reaction && r.jobs[0].children[4].kind==JobKind::approach);

    s={5,4,0,1,false};
    alternate=normal;
    alternate.tv=Selection::replacement;
    alternate.atRepairContact=true;
    CHECK(checked(alternate).jobs[0].actionOrReplacement=="discover3" && s.state==8);
    r=checked();
    CHECK(s.state==9 && r.topic=="shout" && r.jobs[0].children[0].number==2);
    CHECK(r.jobs[0].children[1].target=="lir/twistedantenna" && r.jobs[0].children[1].number==1);
    CHECK(r.jobs[0].children[2].kind==JobKind::setMotion && r.jobs[0].children[2].number==0);
    r=checked(alternate);
    CHECK(s.state==6 && r.jobs[0].children[1].kind==JobKind::reaction);
    CHECK(r.jobs[0].children[2].actionOrReplacement=="repair" && r.jobs[0].children[3].actionOrReplacement=="lir/tv");

    s={4,3,6,9,true};
    CHECK(planAcceptedMicrowaveTrigger(profile,s,{}).status==Status::missingObservation);
    alternate.motionClass=0;
    r=planAcceptedMicrowaveTrigger(profile,s,alternate);
    CHECK(r.status==Status::modeled && s.state==4 && r.next.state==3 && r.next.resume==3);
    CHECK(r.next.sitIndex==6 && r.next.intactVisits==9 && r.next.tookLaxativeBeer);
    CHECK(r.jobs[0].children[1].kind==JobKind::goToObjectX);
    CHECK(r.jobs[0].children[2].actionOrReplacement=="doubletake3");
    CHECK(r.jobs[0].children[3].target=="kit/microwavedirty");
    CHECK(r.jobs[0].children[4].actionOrReplacement=="clean");
    CHECK(r.jobs[0].children[5].actionOrReplacement=="kit/microwave");

    s.state=16;
    CHECK(checked().writesContext80ToOne && s.state==16);
    s.state=15;
    CHECK(planNext(profile,s,{}).status==Status::outsideModel);
    auto missingTrick=profile;
    missingTrick.tricks.clear();
    CHECK(planAcceptedMicrowaveTrigger(missingTrick,s,alternate).status==Status::outsideModel);
    std::cout<<"SOFA_NEIGHBOR_PLAN_OK normal, broken, laxative, toilet, antenna, microwave\n";
}

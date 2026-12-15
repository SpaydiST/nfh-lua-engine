#include "sofa_profile.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>

using namespace nfh::b84::rebuild;
using nfh::b84::routing::Point;
#define CHECK(expr) do { \
    if (!(expr)) { std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
                  std::exit(EXIT_FAILURE); } \
} while (false)

void testSofaNeighborPlan(const sofa::Profile&);
void testSofaNeighborRuntime(const sofa::Profile&);

int main(int argc,char** argv){
    if(argc!=2)return 2;
    const auto a=nfh::bnd::Archive::open(argv[1]);
    const auto content=[&](const char* n){const auto b=a.read(n);return std::string(b.begin(),b.end());};
    auto x=content("leveldata.xml"),go=content("generic/objects.xml"),ga=content("generic/anims.xml");
    auto l=content("level_sofa/level.xml"),o=content("level_sofa/objects.xml"),an=content("level_sofa/anims.xml");
    auto c=content("level_sofa/combine.xml"),t=content("level_sofa/tricks.xml"),tr=content("level_sofa/trigger.xml");
    const auto bind=[&]{return sofa::bindProvidedProfile({x,go,ga,l,o,an,c,t,tr});};
    const auto p=bind();
    CHECK(p);
    for(auto* bytes:{&x,&go,&ga,&l,&o,&an,&c,&t,&tr}){
        bytes->front()^=1;
        CHECK(!bind());
        bytes->front()^=1;
    }
    const auto& boot=p->startup;
    CHECK((boot.woody.anchor==Point{380,218} && boot.woody.room=="fro" && boot.woody.layer==4));
    CHECK((boot.neighbor.anchor==Point{500,420} && boot.neighbor.room=="lir" && boot.neighbor.layer==4));
    CHECK((boot.scriptedEntry.geometry.departure.approach==Point{56,218}));
    CHECK((boot.scriptedEntry.geometry.arrival.exit==Point{840,420}));
    CHECK(boot.scriptedEntry.enterTicks==18 && boot.scriptedEntry.leaveTicks==23);
    CHECK(boot.scriptedEntry.arrivalPose=="ms3" && boot.startDuration==8 && boot.endsThroughExteriorDoor);
    CHECK(p->woodyDoors.size()==10 && p->neighborDoors.size()==8);
    CHECK(p->stage.reachable==4 && p->stage.minQuota==50 && p->stage.time==3600 && p->layout.angryTime==240);
    const auto count=[&](std::string_view target,std::string_view actor,std::string_view action){
        const auto* use=p->use(target,actor,action);
        CHECK(use);
        return use->duration;
    };
    CHECK((p->items[0].item=="saw" && p->items[0].object=="anc/ark" && p->items[0].woodyContact==Point{640,390}));
    CHECK((p->items[1].item=="egg" && p->items[1].object=="kit/fridge" && p->items[1].woodyContact==Point{640,390}));
    CHECK((p->items[2].item=="laxative" && p->items[2].object=="toi/firstaid" && p->items[2].woodyContact==Point{405,420}));
    CHECK((p->items[3].item=="toiletpaper" && p->items[3].object=="toi/paperbracket" && p->items[3].woodyContact==Point{530,397}));
    CHECK(p->items[3].authoredCommand==sofa::CollectionMode::examineContainer);
    CHECK(count("anc/ark","woody","take")==18 && count("kit/fridge","woody","open")==0);
    CHECK(count("toi/firstaid","woody","take")==14 && count("toi/paperbracket","woody","take")==18);
    CHECK(p->recipes[0].duration==180 && p->recipes[0].awardFirstUse==25);
    for(std::size_t i=1;i<5;++i)CHECK(p->recipes[i].duration==23);
    CHECK(p->recipes[4].ingredient.empty() && p->recipes[4].awardFirstUse==15);
    CHECK(count("lir/sofa","neighbor","enter")==5 && count("lir/sofa","neighbor","leave")==5);
    CHECK(count("lir/sofa","neighbor","sit_beer")==31 && count("lir/sofa","neighbor","sit_remo")==26);
    CHECK(count("lir/sofa","neighbor","sit")==31 && count("lir/sofa","neighbor","surprise")==6);
    CHECK(count("lir/sofa_broken","neighbor","fall")==78 && count("lir/sofa_broken","neighbor","repair")==47);
    CHECK(count("kit/beer","neighbor","take")==15 && count("kit/laxativebeer","neighbor","take")==15);
    CHECK(count("neighbor","neighbor","spit")==18 && count("neighbor","neighbor","discover3")==6);
    CHECK(count("toi/toilet","neighbor","shit_with_paper")==86);
    CHECK(count("toi/toiletstuffed","neighbor","shit_with_paper")==85);
    CHECK(count("toi/toilet","neighbor","grabpaper")==5 && count("toi/toiletstuffed","neighbor","nopaper")==14);
    CHECK(count("kit/microwavedirty","neighbor","clean")==23 && count("toi/toiletstuffed","neighbor","clean")==47);
    testSofaNeighborPlan(*p);
    testSofaNeighborRuntime(*p);
    std::cout<<"SOFA_PROFILE_OK actions="<<p->actions.size()<<" rooms="<<p->layout.rooms.size()
             <<" woody_edges="<<p->woodyDoors.size()<<" neighbor_edges="<<p->neighborDoors.size()<<'\n';
}

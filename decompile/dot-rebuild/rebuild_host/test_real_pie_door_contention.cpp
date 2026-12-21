#include "run_session.hpp"
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error Pie door contention checks require assertions.
#endif

int main(int argc,char** argv){
    using namespace nfh::rebuild;
    namespace motion=nfh::b84::motion;
    if(argc!=2)return 2;
    RunSession s(argv[1],true);
    const auto step=[&]{
        s.advanceScene();
        const auto who=s.pieNeighbor();
        assert(who && who->phase!=PieKitchenPrelude::Phase::blocked &&
               who->actor.failure==motion::StockNeighborFailure::none && !s.terminalReport());
        assert(s.doorBusy("kit/anc")==s.doorBusy("anc/kit"));
        assert(s.doorBusy("toi/anc")==s.doorBusy("anc/toi"));
        return *who;
    };
    // First observe the normal crossing, then discard the live queue DURING
    // the lease. A scene restart must not leak the old reservation or callback.
    assert(s.openDiagnosticPie()==OpenStage::opened);
    while(!s.doorBusy("kit/anc") && s.sceneFrame()<800)step();
    const auto first=s.sceneFrame();
    assert(first>150 && first<800 && s.doorBusy("kit/anc") && !s.pieNeighbor()->actor.room);
    assert(s.openDiagnosticPie()==OpenStage::opened);
    assert(!s.doorBusy("kit/anc") && !s.doorBusy("anc/kit") && !s.pieNeighbor()->completedCycles);
    // Position Woody before the observed approach and claim the other side
    // of the same portal. Never set occupancy or actor pose via a test hook.
    while(s.sceneFrame()<first-10){
        step();
        if(s.sceneFrame()==100)assert(s.walkToInteraction("anc/kit"));
    }
    assert(s.routeToAdjacentRoom("kit"));
    unsigned waited=0;
    bool resumed=false;
    for(unsigned i=0;i<1200;++i){
        const auto who=step();
        if(who.actor.phase==motion::StockNeighborPhase::waiting_for_door){
            assert(!resumed && who.actor.room=="kit" && who.actor.animation==u"ms3");
            assert(s.inDoorPair() && s.doorBusy("kit/anc"));
            ++waited;
        }
        if(waited && !resumed && who.actor.phase==motion::StockNeighborPhase::roomless){
            assert(!s.doorCommandPending() && s.actor()->room()=="kit" &&
                   !who.actor.room && s.doorBusy("kit/anc"));
            resumed=true;
        }
        if(who.completedCycles)break;
    }
    assert(waited && resumed && s.pieNeighbor()->completedCycles==1);
    assert(!s.doorBusy("kit/anc") && !s.doorBusy("toi/anc"));
    std::cout<<"PIE_DOORS_OK dropped_lease="<<first<<" waited="<<waited
             <<" cycle="<<s.sceneFrame()<<" released=1\n";
}

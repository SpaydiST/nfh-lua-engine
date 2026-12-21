#include "run_session.hpp"

#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error Run the engine settings regression with assertions.
#endif

int main(int argc,char** argv){
    using namespace nfh::rebuild;
    if(argc!=2)return 2;
    RunSession s(argv[1],true);
    for(const auto* name:{"level_peep","level_mail","level_sofa"}){
        assert(s.openStage(name,false)==OpenStage::opened);
        const auto serial=s.sceneSerial();
        assert(!s.sceneTimers().limit);
        for(unsigned n=0;n<100;++n)s.advanceScene();
        assert(s.sceneFrame()==100 && !s.sceneTimers().elapsed && !s.terminalReport());
        assert(s.openStage(name,true)==OpenStage::opened && s.sceneSerial()==serial+1);
        assert(s.sceneFrame()==0 && s.sceneTimers().limit==3600 && !s.sceneTimers().elapsed);
        for(unsigned n=0;n<100;++n)s.advanceScene();
        assert(s.sceneTimers().elapsed>0 && s.sceneTimers().elapsed<=100);
        assert(!s.terminalReport());
    }
    assert(s.openDiagnosticPie()==OpenStage::opened && !s.sceneTimers().limit);
    std::cout<<"ENGINE_TIME_LIMIT_OK peep,mail,sofa disabled_by_open restart_default unchanged_pie\n";
}

#include "diagnostic_actions.hpp"
#include <cassert>
#include <chrono>
#include <fstream>
#include <iostream>
#include <iterator>

#ifdef NDEBUG
#error Run the Pie open regression with assertions.
#endif

namespace {
// The Python driver provides a fresh, private test working directory for
// each stage. Never write into the mounted game data or an existing profile.
void brokenCatalogTarget(const std::filesystem::path& data,std::string_view broken) {
    using namespace nfh::rebuild;
    using Profile=nfh::b84::rebuild::UserData;
    namespace fs=std::filesystem;
    const auto profile=fs::current_path()/"isolation-profile";
    assert(fs::create_directory(profile));
    RunSession s(data,true,profile);
    const auto source=broken=="level_sofa" ? "level_mail" : "level_sofa";
    const auto valid=broken=="level_peep" ? "level_mail" : "level_peep";
    // Create a real reconstructed profile with a distinctive timestamp.
    Profile(s.data().catalog()).save(profile);
    const auto file=profile/Profile::filename;
    fs::last_write_time(file,fs::last_write_time(file)-std::chrono::hours(24));
    const auto written=fs::last_write_time(file);
    const auto contents=[&]{
        std::ifstream input(file,std::ios::binary);
        assert(input);
        return std::string(std::istreambuf_iterator<char>{input},{});
    };
    const auto saved=contents();
    const auto unchanged=[&]{
        assert(!saved.empty() && contents()==saved && fs::last_write_time(file)==written);
        assert(std::distance(fs::directory_iterator(profile),fs::directory_iterator{})==1);
    };
    assert(s.openStage(source)==OpenStage::opened);
    for(unsigned n=0;n<22;++n)s.advanceScene();
    const auto old=s.sceneSerial();
    const auto animations=s.activations().size();
    assert(s.doorBusy("anc/fro") && s.doorBusy("fro/anc"));
    s.enableWalkPacer(1000);
    assert(s.openStage(std::string(broken))==OpenStage::invalid_resources);
    assert(s.sceneSerial()==old && s.sceneFrame()==22 && s.data().activeId()==source);
    assert(s.walkPacerEnabled() && s.startupPending() && s.activations().size()==animations);
    assert(s.doorBusy("anc/fro") && s.doorBusy("fro/anc"));
    unchanged();
    s.pollWalk(1084);
    assert(s.sceneFrame()==23);
    for(unsigned n=23;n<56;++n)s.advanceScene();
    assert(s.actor() && s.actor()->room()=="anc" && !s.doorBusy("anc/fro") && !s.startupPending());
    assert(s.openStage(valid)==OpenStage::opened && s.sceneSerial()==old+1);
    assert(s.sceneFrame()==0 && s.startupPending() && !s.walkPacerEnabled());
    unchanged();
}
}

// Invoke via test_pie_invalid_open.py. This specifically checks that the
// preceding scene still *ticks*, not just that its name survives a bad open.
int main(int argc,char** argv){
    using namespace nfh::rebuild;
    if(argc!=3)return 2;
    const std::string_view mode=argv[2];
    if(mode=="level_peep" || mode=="level_mail" || mode=="level_sofa"){
        brokenCatalogTarget(argv[1],mode);
        return 0;
    }
    RunSession s(argv[1],true);
    assert(s.openStage("level_sofa")==OpenStage::opened);
    s.advanceScene();
    const auto serial=s.sceneSerial();
    const auto frame=s.sceneFrame();
    const auto code=s.openDiagnosticPie();
    if(std::string_view(argv[2])=="disabled-install"){
        // A bad player-only recipe must not invent a command or discard
        // the independently verified clean route and stock containers.
        assert(code==OpenStage::opened && s.isPieDiagnostic() && s.sceneSerial()==serial+1);
        while(s.startupPending() && s.sceneFrame()<100)s.advanceScene();
        assert(s.useNamedArk());
        while(s.arkCommandPending() && s.sceneFrame()<200)s.advanceScene();
        assert(s.heldItem("superglue")==1 && s.routeToAdjacentRoom("toi"));
        while(s.doorCommandPending() && s.sceneFrame()<350)s.advanceScene();
        assert(s.actor() && s.actor()->room()=="toi" && !s.doorCommandPending());
        assert(!diagnosticClickAction(s,"toi/aftershave","superglue"));
        assert(!s.combineNamed("toi/aftershave","superglue") && !s.combineCommandPending());
        for(unsigned n=0;n<1200 && !s.pieNeighbor()->completedCycles;++n)s.advanceScene();
        assert(s.pieNeighbor()->completedCycles==1 && s.pieNeighbor()->phase!=PieKitchenPrelude::Phase::blocked);
        assert(s.heldItem("superglue")==1 && !s.terminalReport() && !s.pieNeighbor()->points);
        return 0;
    }
    if(std::string_view(argv[2])=="disabled-foam" || std::string_view(argv[2])=="disabled-grease"){
        const bool foamDisabled=std::string_view(argv[2])=="disabled-foam";
        assert(code==OpenStage::opened && s.isPieDiagnostic() && s.sceneSerial()==serial+1);
        while(s.startupPending() && s.sceneFrame()<100)s.advanceScene();
        assert(s.useNamedArk());
        while(s.arkCommandPending() && s.sceneFrame()<200)s.advanceScene();
        assert(s.heldItem("superglue")==1);
        const auto route=[&](std::string_view next){
            assert(s.routeToAdjacentRoom(next));
            const auto deadline=s.sceneFrame()+180u;
            while(s.doorCommandPending() && s.sceneFrame()<deadline)s.advanceScene();
            assert(s.actor() && s.actor()->room()==next && !s.doorCommandPending());
        };
        route("toi");
        assert(s.useClassicContainer("toi/firstaid"));
        while(s.arkCommandPending() && s.sceneFrame()<400)s.advanceScene();
        assert(!s.arkCommandPending() && s.heldItem("hairrestorer")==1 && s.heldItem("shavingfoam")==1);
        assert(diagnosticClickAction(s,"toi/aftershave","superglue"));
        assert(diagnosticClickAction(s,"toi/grease","hairrestorer").has_value()==foamDisabled);
        if(!foamDisabled)assert(!s.combineNamed("toi/grease","hairrestorer") && !s.combineCommandPending());
        route("anc");
        route("kit");
        assert(diagnosticClickAction(s,"kit/whippedcream","shavingfoam").has_value()!=foamDisabled);
        if(foamDisabled)assert(!s.combineNamed("kit/whippedcream","shavingfoam") && !s.combineCommandPending());
        for(unsigned n=0;n<1200 && !s.pieNeighbor()->completedCycles;++n)s.advanceScene();
        assert(s.pieNeighbor()->completedCycles==1 && s.pieNeighbor()->phase!=PieKitchenPrelude::Phase::blocked);
        assert(s.heldItem("hairrestorer")==1 && s.heldItem("shavingfoam")==1 &&
               s.heldItem("superglue")==1 && !s.terminalReport() && !s.pieNeighbor()->points);
        return 0;
    }
    if(std::string_view(argv[2])=="valid"){
        assert(code==OpenStage::opened && s.isPieDiagnostic() && s.sceneSerial()==serial+1);
        for(unsigned n=0;n<1200 && !s.pieNeighbor()->completedCycles;++n)s.advanceScene();
        assert(s.pieNeighbor()->completedCycles==1 && s.pieNeighbor()->phase!=PieKitchenPrelude::Phase::blocked);
        return 0;
    }
    assert(std::string_view(argv[2])=="invalid" && code==OpenStage::invalid_resources);
    assert(s.sceneSerial()==serial && frame==s.sceneFrame() && s.data().activeId()=="level_sofa");
    assert(!s.isPieDiagnostic() && !s.pieNeighbor() && !s.terminalReport());
    s.advanceScene();
    assert(s.sofaNeighbor() && s.sceneFrame()==frame+1);
}

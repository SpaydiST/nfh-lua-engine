#include "run_session.hpp"
#include <cassert>
#include <filesystem>
#include <iostream>

int main(int argc,char** argv){
    if(argc!=2) return 2;
    using namespace nfh::rebuild;
    RunSession s{std::filesystem::path(argv[1])};
    assert(!s.actor()&&!s.advanceWalkOnce()&&!s.advanceScene()&&s.sceneFrame()==0&&s.trace().empty());
    assert(s.openStage("ready")==OpenStage::opened);
    assert(s.trace().size()==1 && (s.trace()[0].position==nfh::b84::routing::Point{5,12}));
    assert(s.inspectRoom("left")&&!s.clickWalk({1000,9})&&s.trace().size()==1);
    assert(s.inspectRoom("right")&&s.clickWalk({1000,9}));
    assert(s.trace()[1].kind==TraceKind::path_request&&s.trace()[1].update==0);
    assert(s.openStage("missing")==OpenStage::not_in_catalog && s.trace().size()==2);
    unsigned n=0;
    for(;;) {
        auto result=s.advanceWalkOnce();
        if(!result)break;
        ++n;assert(n<32);
    }
    assert(n==9 && s.trace().size()==11 && s.trace().back().update==9);
    assert((s.trace().back().position==nfh::b84::routing::Point{30,12}));
    const auto frame=s.sceneFrame();
    assert(!s.advanceScene() && s.sceneFrame()==frame+1);
    assert(s.openStage("ready")==OpenStage::opened&&s.trace().size()==1&&s.trace()[0].update==0);
    assert(s.edgeWalk(true));
    s.enableWalkPacer(1000);
    assert(s.walkPacerEnabled() && !s.pollWalk(1083));
    assert(s.pollWalk(1084) && s.trace().back().update==1);
    assert(s.pollWalk(2000) && s.trace().back().update==2); // no catch-up burst
    assert(!s.pollWalk(2000));
    s.disableWalkPacer();
    assert(!s.walkPacerEnabled() && !s.pollWalk(3000));

    using nfh84::peep::Status;
    assert(!s.submitPeep({"kit/binoculars","combine","bin"}));
    assert(s.openStage("level_peep")==OpenStage::opened);
    using nfh84::peep::RecipeSet;
    assert(s.peepRecipeSet()==RecipeSet::none);
    assert(s.submitPeep({"kit/binoculars","combine","bin"})->status==Status::rejected);
    assert(s.submitPeep({"kit/binoculars","combine","superglue"})->status==Status::rejected);
    assert(s.openStage("ready")==OpenStage::opened);
    assert(!s.submitPeep({"kit/binoculars","combine","bin"}));
    std::cout<<"Shared session command/trace: 9 deterministic walk updates, no false cross-room teleport\n";
}

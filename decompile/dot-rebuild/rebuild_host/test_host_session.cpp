#include "host_session.hpp"
#include <cassert>
#include <filesystem>
#include <iostream>

int main(int argc,char** argv){
    if(argc!=2) return 2;
    using namespace nfh::rebuild;
    HostSession host{std::filesystem::path(argv[1])};
    assert(host.catalog().sets.size()==2 && host.catalog().levels.size()==4);
    assert(!host.active()&&!host.observedRoom()&&!host.inspectRoom("right"));
    assert(host.openStage("absent")==OpenStage::not_in_catalog);
    assert(host.openStage("locked")==OpenStage::locked);
    assert(host.openStage("set_locked")==OpenStage::locked);
    assert(host.openStage("ready")==OpenStage::opened);
    assert(host.activeId()=="ready" && host.observedRoom()->name=="right");
    assert(host.active()->tricks.size()==1);
    assert(host.inspectRoom("left") && host.observedRoom()->name=="left");
    assert(!host.inspectRoom("nonexistent") && host.observedRoom()->name=="left");
    assert(host.openStage("broken")==OpenStage::invalid_resources && !host.lastError().empty());
    assert(host.activeId()=="ready" && host.observedRoom()->name=="left");
    std::cout<<"NFH84 host session: manifest, locked sets, original ZIP paths, observed room, failed-load rollback OK\n";
    return 0;
}

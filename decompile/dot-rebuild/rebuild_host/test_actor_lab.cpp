#include "actor_lab.hpp"
#include "host_session.hpp"
#include <cassert>
#include <iostream>

int main(int argc,char** argv){
    if(argc!=2) return 2;
    const auto path=std::filesystem::path(argv[1]);
    const auto game=nfh::bnd::Archive::open(path/"gamedata.bnd");
    nfh::rebuild::HostSession host{path};
    assert(host.openStage("ready")==nfh::rebuild::OpenStage::opened);
    const auto& layout=host.active()->layout;
    nfh::rebuild::ActorLab notFound(game,"ready",layout,"none");
    assert(notFound.availability()==nfh::rebuild::ActorBindStatus::no_placement);
    nfh::rebuild::ActorLab conflict(game,"conflict",layout,"woody");
    assert(conflict.availability()==nfh::rebuild::ActorBindStatus::ambiguous_definition);
    nfh::rebuild::ActorLab missing(game,"ready",layout,"neighbor");
    assert(missing.availability()==nfh::rebuild::ActorBindStatus::unknown_speeds);
    nfh::rebuild::ActorLab lab(game,"ready",layout,"woody");
    assert(lab.availability()==nfh::rebuild::ActorBindStatus::ready && lab.room()=="right");
    assert(!lab.click("left",{999,0}) && !lab.target());
    assert(lab.click("right",{999,900}));
    // This pack defines mg0..3 but no sn*; rejected sneak must leave the
    // normal destination and speed mode intact, not invent fallback speeds.
    assert(!lab.click("right",{5,0},nfh::rebuild::FloorPace::sneak));
    assert(lab.actor()->mode==nfh::b84::motion::MoveMode::normal);
    assert((lab.target()==nfh::b84::routing::Point{30,12}));
    using nfh::b84::motion::StepStatus;
    bool arrived=false;
    for(unsigned i=0;i<80;++i) {
        const auto step=lab.step();
        assert(step && step->status!=StepStatus::missing_speed);
        if(step->status==StepStatus::arrived){arrived=true;break;}
    }
    assert(arrived && !lab.target() && !lab.step());
    assert((lab.actor()->location.position==nfh::b84::routing::Point{30,12}));
    nfh::b84::motion::AuthoredApproach contact{"object","left",{},std::nullopt,{42,19}};
    assert(!lab.walkToContact(contact));
    contact.room="right";
    assert(lab.walkToContact(contact));
    assert(lab.target()==contact.contact && !lab.walkToContact(contact));
    for(unsigned i=0;i<80 && lab.target();++i)assert(lab.step());
    assert(!lab.target() && lab.actor()->location.position==contact.contact);
    std::cout<<"Archive to actor speed table to room-local clicked movement OK (synthetic BND)\n";
}

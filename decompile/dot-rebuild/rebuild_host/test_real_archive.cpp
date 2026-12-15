#include "host_session.hpp"
#include "actor_lab.hpp"
#include <algorithm>
#include <cassert>
#include <filesystem>
#include <iostream>

using namespace nfh::rebuild;
using namespace nfh84::config;

const Placement* placed(const Room& room,const std::string& id) {
    for(const auto& p:room.placements) if(p.name==id)return &p;
    return nullptr;
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    HostSession s{std::filesystem::path(argv[1])};
    const auto& catalog=s.catalog();
    assert(s.levelData().contains("level_peep/combine.xml"));
    assert(!s.levelData().contains("level_Peep/combine.xml"));
    const auto entries=s.levelData().names();
    assert(entries.size()==235 && std::is_sorted(entries.begin(),entries.end()));

    assert(catalog.sets.size()==4&&catalog.levels.size()==3);
    const auto peep=catalog.levels[0],sofa=catalog.levels[1],mail=catalog.levels[2];
    assert(peep.name=="level_peep"&&sofa.name=="level_sofa"&&mail.name=="level_mail");
    for(const auto& level:catalog.levels) {
        assert(level.time==3600 && level.minquota==50 && level.set=="set01");
    }
    assert(s.openStage(peep.name)==OpenStage::opened&&s.active()->layout.rooms.size()==8&&s.active()->tricks.size()==4);
    assert(s.observedRoom()&&s.observedRoom()->name=="room3");
    const auto woody=placed(*s.observedRoom(),"woody");
    assert(woody && woody->position && woody->position->x==364 && woody->position->y==375);
    assert(!woody->animation); // unresolved startup, never invent idle pose
    ActorLab beforeAnimation(s.levelData(),s.activeId(),s.active()->layout,"woody");
    assert(beforeAnimation.availability()==ActorBindStatus::no_pose);
    // Negative only: do not infer a spawn pose or accept an absent room.
    const std::optional<ObservedActorPose> invalid=ObservedActorPose{"anc",{364,375},"start"};
    ActorLab absentRoom(s.levelData(),s.activeId(),s.active()->layout,"woody",invalid);
    assert(absentRoom.availability()==ActorBindStatus::no_pose);

    assert(s.inspectRoom("room1"));
    const auto bin=placed(*s.observedRoom(),"kit/binoculars");
    assert(bin&&bin->position&&bin->position->x==837&&bin->position->y==-50);
    const auto& t=s.active()->tricks;
    const auto glued=std::find_if(t.begin(),t.end(),[](const auto& k){return k.name=="kit/binoculars_glue";});
    assert(glued!=t.end() && glued->quota[0]==30);
    assert(s.openStage(sofa.name)==OpenStage::opened&&s.active()->layout.rooms.size()==5&&s.active()->tricks.size()==6);
    assert(s.openStage("not_a_stage")==OpenStage::not_in_catalog&&s.activeId()==sofa.name);
    assert(s.openStage(mail.name)==OpenStage::opened&&s.active()->layout.rooms.size()==5&&s.active()->tricks.size()==7);
    std::cout<<"REAL_SHOWCASE_OK episodes=3 rooms=18 tricks=17 peep_spawn=room3 binoculars_room=room1\n";
    return 0;
}

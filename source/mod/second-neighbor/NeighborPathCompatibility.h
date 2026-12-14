#pragma once
#include "NeighborPathXml.h"

namespace NeighborPathCompatibility {
// The original Art/Fitness exports overwrote the interrupted activity with the
// alarm entry. Recognize that exported block, including inside an edited route,
// and repair its two transitions in memory. Never rewrite the author's file.
static unsigned repairAlarmReturn(NeighborPathXml::Config& config) {
    using K=NeighborPathXml::Kind;
    unsigned start=0;
    if(config.level==L"level_art")start=20;
    else if(config.level==L"level_fitness")start=21;
    else return 0;
    const std::wstring oldResume=std::to_wstring(start);
    const wchar_t* room=start==20?L"$stored_room":L"$noise_target";
    unsigned repaired=0;
    for(auto& actor:config.actors) {
        unsigned entry=~0u;
        bool noise=false,walk=false,pet=false;
        for(const auto& step:actor.steps) {
            if(step.kind==K::Label&&(step.entry!=~0u||step.boundary))entry=step.entry;
            if(entry==start&&step.kind==K::Activity&&step.name==L"noise")noise=true;
            if(entry==start&&step.kind==K::Walk&&step.room==room)walk=true;
            if(entry==start+1&&step.kind==K::SelectPet&&step.room==room&&step.variable==L"noise_pet")pet=true;
        }
        if(!noise||!walk||!pet)continue;
        entry=~0u;
        for(auto& step:actor.steps) {
            if(step.kind==K::Label&&(step.entry!=~0u||step.boundary))entry=step.entry;
            if((entry!=start&&entry!=start+1)||step.kind!=K::Goto||step.resume!=oldResume
                ||step.checkpoint!=L"$state"||!step.ifVariable.empty())continue;
            auto destination=actor.labels.find(step.label);
            if(destination==actor.labels.end()||actor.steps[destination->second].entry!=entry+1)continue;
            step.resume=L"$resume_state";++repaired;
        }
    }
    return repaired;
}
}

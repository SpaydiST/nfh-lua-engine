#include "frame_cadence.hpp"
#include "../rebuild_tick/world_tick.hpp"

#include <cassert>
#include <cstdint>
#include <iostream>

using nfh::rebuild::GraphicsCadence;
using nfh::b84::rebuild::tick::LogicPacer;

int main(){
    LogicPacer world{0};
    GraphicsCadence graphics{0};
    unsigned logic=0,visual=0,cameraOnly=0,worldOnly=0;
    for(std::uint32_t now=0;now<1600;){
        const auto step=world.advance_if_due(now,true);
        const auto draw=graphics.poll(now);
        if(step)++logic;
        if(draw){++visual; if(!step)++cameraOnly;}
        if(step&&!draw)++worldOnly;
        const auto delay=std::min(world.pending_ms(now),graphics.pending_ms(now));
        assert(delay>0 && delay<=8);
        now+=delay;
    }
    assert(logic==19 && visual==199 && worldOnly>0 && cameraOnly>0);
    GraphicsCadence delayed{100};
    assert(delayed.poll(107)==0 && delayed.pending_ms(107)==1);
    assert(delayed.poll(134)==32 && delayed.pending_ms(134)==6);
    assert(delayed.poll(215)==32 && delayed.pending_ms(215)==8);
    assert(delayed.poll(222)==0 && delayed.poll(223)==8);
    GraphicsCadence wrap{0xfffffffcu};
    assert(wrap.pending_ms(0)==4 && wrap.poll(4)==8);
    assert(wrap.poll(3)==0 && wrap.pending_ms(3)==8);
    LogicPacer strict{100};
    assert(strict.pending_ms(183)==1 && !strict.advance_if_due(183,true));
    assert(strict.pending_ms(184)==0 && strict.advance_if_due(184,true));
    assert(strict.advance_if_due(400,true) && strict.last_ms()==400);
    std::cout<<"CADENCE_OK "<<logic<<" logic steps, "<<visual<<" independent graphics wakes, cap and wrap\n";
}

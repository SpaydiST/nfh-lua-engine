#include "host_media.hpp"
// Optional benchmark of scene composition, not the physical Windows display.
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>

namespace d=nfh::b84::scene_render;
using namespace nfh::rebuild;
using namespace std::chrono;
int main(int argc,char** argv){
    assert(argc==2);
    RunSession run(argv[1],true);
    constexpr d::Extent view{800,512};
    std::vector<std::uint8_t> pixels(view.width*view.height*4);
    for(const auto* name:{"level_peep","level_sofa","level_mail"}){
        assert(run.openStage(name,true)==OpenStage::opened);
        auto media=HostMedia::bind(run,argv[1]);assert(media && media->hasHouseBackground());
        for(int i=0;i<56;++i)(void)run.advanceScene();
        const auto frame=run.sceneFrame();
        const auto up=media->synchronize(d::Alpha::straight);assert(up && *up);
        const auto* stage=run.data().active();assert(stage);
        const int span=stage->layout.size.x-view.width;assert(span>0);
        std::vector<double> cost;
        std::uint64_t hash=14695981039346656037ull;
        for(int i=0;i<201;++i){
            auto begin=steady_clock::now();
            std::fill(pixels.begin(),pixels.end(),24);
            auto drawn=media->draw({i==0,{-(i*16%(span+1)),0},view,
                 {pixels.data(),pixels.size(),0,view.width*4},{0,0,view.width,view.height}});
            if(i)cost.push_back(duration<double,std::milli>(steady_clock::now()-begin).count());
            assert(drawn && *drawn && run.sceneFrame()==frame);
            if(i){
                assert(drawn->cues.empty() && std::none_of(drawn->frames.begin(),drawn->frames.end(),
                    [](const auto& f){return f.progressed;}));
            }
            for(const auto p:pixels)hash=(hash^p)*1099511628211ull;
        }
        std::sort(cost.begin(),cost.end());
        std::cout<<name<<" 50%="<<cost[99]<<" ms 95%="<<cost[189]<<" ms worst="<<cost.back()
                 <<" ms fnv="<<std::hex<<hash<<std::dec<<std::endl;
    }
}

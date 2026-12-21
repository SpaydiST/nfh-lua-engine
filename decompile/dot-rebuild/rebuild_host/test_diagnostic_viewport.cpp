#include "diagnostic_viewport.hpp"
#include <cassert>
#include <limits>
#include <utility>
#include <iostream>

int main(){
    using nfh::rebuild::DiagnosticViewport;
    auto small=DiagnosticViewport::fit(370,206,640,440);
    assert(!small.map(354,196));
    for(auto bounds:{std::pair{980,590},std::pair{540,1100},std::pair{1600,450},
                     std::pair{std::numeric_limits<int>::max(),std::numeric_limits<int>::max()}}){
        auto v=DiagnosticViewport::fit(bounds.first,bounds.second,640,440);
        assert(v.right>v.left && v.bottom>v.top);
        assert(v.right<=bounds.first-16 && v.bottom<=bounds.second-10);
        assert(!v.map(v.right,v.top) && !v.map(v.left,v.bottom));
        assert(!v.map(v.left-1,v.top));
        auto first=v.map(v.left,v.top),last=v.map(v.right-1,v.bottom-1);
        assert(first && first->x==0 && first->y==0);
        assert(last && last->x>=0 && last->x<640 && last->y>=0 && last->y<440);
        auto mid=v.map(v.left+(v.right-v.left)/2,v.top+(v.bottom-v.top)/2);
        assert(mid && mid->x>=317 && mid->x<=320 && mid->y>=217 && mid->y<=220);
    }
    std::cout<<"Win32 diagnostic viewport projection OK\n";
}

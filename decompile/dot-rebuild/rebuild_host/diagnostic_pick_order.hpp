#pragma once
#include "peep_scene_records.hpp"
#include <algorithm>
#include <array>

namespace nfh::rebuild {
// Emulate FIFO within each of the five ordinary native graphics lists for
// records with proven Add/Remove lifetimes. Unknown records, including
// movable actors, retain developer snapshot slots. Their native relative
// position is not claimed, and a pointer tie involving one fails closed.
inline void orderRankedDrawRecords(std::vector<PeepSceneRecords::Record>& records) {
    std::array<std::vector<std::size_t>,5> slots;
    for(std::size_t i=0;i<records.size();++i){
        const auto& r=records[i];
        if(r.active && r.gfxOrder && r.layer && *r.layer>=0 && *r.layer<=4)
            slots[static_cast<std::size_t>(*r.layer)].push_back(i);
    }
    for(const auto& bucket:slots){
        if(bucket.size()<2)continue;
        using Record=PeepSceneRecords::Record;
        std::vector<Record> ordered;
        ordered.reserve(bucket.size());
        for(const auto index:bucket)ordered.push_back(std::move(records[index]));
        std::stable_sort(ordered.begin(),ordered.end(),[](const auto& a,const auto& b){return *a.gfxOrder<*b.gfxOrder;});
        for(std::size_t i=0;i<bucket.size();++i)records[bucket[i]]=std::move(ordered[i]);
    }
}
}

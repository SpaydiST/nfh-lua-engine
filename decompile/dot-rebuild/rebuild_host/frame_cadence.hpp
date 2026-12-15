#pragma once
#include <algorithm>
#include <cstdint>

namespace nfh::rebuild {
// GFXEngine.dll 0x10024a8f: independent wall-clock substeps, 8 ms,
// at most four per poll. Larger delays drop the backlog, not game ticks.
class GraphicsCadence {
public:
    explicit GraphicsCadence(std::uint32_t now) noexcept : stamp_(now) {}
    static constexpr std::uint32_t step_ms=8, max_steps=4;

    std::uint32_t poll(std::uint32_t now) noexcept {
        const auto delta=now-stamp_;
        // The native subtraction wraps and 'jl' compares the signed result.
        if((delta&0x80000000u) || delta<step_ms)return 0;
        const auto steps=delta/step_ms;
        if(steps>max_steps){
            stamp_=now;
            return max_steps*step_ms;
        }
        stamp_+=steps*step_ms;
        return steps*step_ms;
    }
    std::uint32_t pending_ms(std::uint32_t now) const noexcept {
        const auto delta=now-stamp_;
        if(delta&0x80000000u)return step_ms;
        return delta>=step_ms?0u:step_ms-delta;
    }
private:
    std::uint32_t stamp_;
};
}

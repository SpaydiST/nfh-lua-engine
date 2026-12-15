#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace nfh::b84::rebuild::tick {

// World +8c, vtable 4dc624. The initial state is NOT std::mt19937(seed).
// Keep this independent of music, UI and unrelated host RNG calls.
class WorldRandom {
public:
    explicit WorldRandom(std::uint32_t value=0x1105u) noexcept {seed(value);}
    void seed(std::uint32_t value) noexcept {
        // 419700: even zero is written unchanged.
        words_[0]=value;
        for(std::size_t i=1;i<words_.size();++i)words_[i]=69069u*words_[i-1];
        cursor_=words_.size();
    }
    std::uint32_t next() noexcept {
        if(cursor_==words_.size()){
            // 419765..419823, in place (the wrapping portion reads updated words).
            for(std::size_t i=0;i<words_.size();++i){
                const auto y=(words_[i]&0x80000000u)|(words_[(i+1)%624]&0x7fffffffu);
                words_[i]=words_[(i+397)%624]^(y>>1)^((y&1u)?0x9908b0dfu:0u);
            }
            cursor_=0;
        }
        auto y=words_[cursor_++];
        y^=y>>11;
        y^=(y&0xff3a58adu)<<7;
        y^=(y&0xffffdf8cu)<<15;
        return y^(y>>18);
    }
private:
    std::array<std::uint32_t,624> words_{};
    std::size_t cursor_=0;
};

} // namespace nfh::b84::rebuild::tick

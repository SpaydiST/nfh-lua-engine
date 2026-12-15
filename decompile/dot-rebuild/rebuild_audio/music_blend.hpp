#pragma once
#include "background_music.hpp"
#include <utility>

namespace nfh::b84::audio::detail {

// Validated interleaved PCM16 only (mixBed). A replacement plays the short
// bridge just once. The entire incoming recording still loops, starting at
// loopStart(), i.e. *after* the samples already heard in the bridge.
struct MusicBuffer {
    MusicBackend::Cue cue;
    bnd::Bytes bridge;
    std::size_t start=0;

    explicit MusicBuffer(MusicBackend::Cue&& input):cue(std::move(input)) {}
    std::size_t stride() const noexcept {return 2u*cue.pcm.channels;}
    std::size_t phase(std::uint64_t elapsed) const noexcept {
        return (start+elapsed%cue.pcm.frames)%cue.pcm.frames;
    }
    std::size_t loopStart() const noexcept {return phase(bridge.size()/stride())*stride();}
    int sample(std::uint64_t elapsed,unsigned channel) const noexcept {
        const bool fading=elapsed<bridge.size()/stride();
        const auto frame=fading?static_cast<std::size_t>(elapsed):phase(elapsed);
        const auto* p=(fading?bridge:cue.bytes).data()+frame*stride()+channel*2u;
        const int value=p[0]+256*p[1];
        return value<32768?value:value-65536;
    }
    // Follow the outgoing clock, not the simulation. The native -1 request
    // uses AIL_stream_ms_position. Match that in ms, using the WinMM cursor.
    bool follow(const MusicBuffer& old,std::uint64_t elapsed,std::uint32_t ms) {
        const auto& pcm=cue.pcm;
        if(!ms || ms>500u || pcm.channels!=old.cue.pcm.channels ||
           pcm.frames_per_second!=old.cue.pcm.frames_per_second)return false;
        const auto rate=pcm.frames_per_second;
        const auto count=static_cast<std::size_t>(std::uint64_t{rate}*ms/1000u);
        if(count<2)return false;
        const auto cursorMs=std::uint64_t{old.phase(elapsed)}*1000u/rate;
        start=static_cast<std::size_t>((cursorMs*rate/1000u)%pcm.frames);
        bridge.resize(count*stride());
        auto* out=bridge.data();
        for(std::size_t i=0;i<count;++i){
            const auto* in=cue.bytes.data()+phase(i)*stride();
            for(unsigned c=0;c<pcm.channels;++c,in+=2,out+=2){
                const int raw=in[0]+256*in[1];
                const int incoming=raw<32768?raw:raw-65536;
                const auto before=static_cast<std::int64_t>(count-1-i);
                const auto after=static_cast<std::int64_t>(i);
                const auto value=static_cast<std::uint16_t>(
                    (old.sample(elapsed+i,c)*before+incoming*after)/(before+after));
                out[0]=static_cast<std::uint8_t>(value);
                out[1]=static_cast<std::uint8_t>(value>>8);
            }
        }
        return true;
    }
};
}

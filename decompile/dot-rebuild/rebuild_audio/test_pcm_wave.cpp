#include "pcm_wave.hpp"
#include <cassert>
#include <stdexcept>
#include <vector>
#include <iostream>

using Bytes=std::vector<std::uint8_t>;
void le(Bytes& b,unsigned value,unsigned n){for(unsigned i=0;i<n;++i)b.push_back(static_cast<std::uint8_t>(value>>(i*8)));}
void tag(Bytes& b,const char* s){while(*s)b.push_back(static_cast<std::uint8_t>(*s++));}
Bytes wave(unsigned chans,unsigned bits,unsigned bytes){
    Bytes b;
    tag(b,"RIFF"); le(b,4+10+24+8+bytes+(bytes%2),4); tag(b,"WAVE");
    tag(b,"JUNK");le(b,1,4);b.push_back(1);b.push_back(0);
    tag(b,"fmt ");le(b,16,4);le(b,1,2);le(b,chans,2);le(b,22050,4);
    unsigned align=chans*(bits/8);
    le(b,22050*align,4);le(b,align,2);le(b,bits,2);
    tag(b,"data");le(b,bytes,4);b.resize(b.size()+bytes+(bytes%2),0);
    return b;
}
void rejected(Bytes b){
    bool bad=false;
    try{(void)nfh::b84::audio::inspect_pcm(b);}
    catch(const std::runtime_error&){bad=true;}
    assert(bad);
}
int main(){
    using nfh::b84::audio::inspect_pcm;
    const auto mono=inspect_pcm(wave(1,8,7));
    assert(mono.channels==1&&mono.bits==8&&mono.frames==7&&mono.sample_offset==54);
    const auto stereo=inspect_pcm(wave(2,16,16));
    assert(stereo.channels==2&&stereo.bits==16&&stereo.frames==4&&stereo.frames_per_second==22050);
    rejected(wave(2,16,7));
    auto damaged=wave(1,8,7); damaged.pop_back(); rejected(damaged);
    damaged=wave(2,16,16);damaged[30]=3;rejected(damaged);
    damaged=wave(2,16,16);damaged[38]=0;rejected(damaged);
    damaged=wave(2,16,16);damaged.push_back(0);rejected(damaged);
    std::cout<<"WAVE PCM format, padded RIFF chunks and malformed resource checks OK\n";
}

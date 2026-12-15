#include "pcm_wave.hpp"
#include <stdexcept>
#include <cstring>

namespace nfh::b84::audio {
namespace {
using Bytes=std::vector<std::uint8_t>;
void require(bool v,const char* why){if(!v)throw std::runtime_error(why);}
std::uint16_t u16(const Bytes& b,std::size_t p){
    require(p<=b.size()&&b.size()-p>=2,"truncated WAVE short");
    return static_cast<std::uint16_t>(b[p]|(b[p+1]<<8));
}
std::uint32_t u32(const Bytes& b,std::size_t p){
    return std::uint32_t{u16(b,p)}|(std::uint32_t{u16(b,p+2)}<<16);
}
bool id(const Bytes& b,std::size_t p,const char* t){
    return p<=b.size()&&b.size()-p>=4&&std::memcmp(b.data()+p,t,4)==0;
}
}
PcmInfo inspect_pcm(const std::vector<std::uint8_t>& b){
    require(id(b,0,"RIFF")&&id(b,8,"WAVE"),"not RIFF/WAVE");
    const auto len=u32(b,4);
    require(len>=4 && len<=b.size()-8,"invalid RIFF size");
    const std::size_t end=std::size_t{len}+8;
    require(end==b.size(),"trailing bytes in WAVE");
    PcmInfo out{};
    bool fmt=false, data=false;
    std::uint16_t align=0;
    for(std::size_t p=12;p<end;) {
        require(end-p>=8,"truncated chunk header");
        const auto n=u32(b,p+4);
        const std::size_t off=p+8;
        require(n<=end-off,"truncated chunk");
        const std::size_t remaining=end-off-n;
        require(!(n&1u)||remaining>0,"missing RIFF pad byte");
        if(id(b,p,"fmt ")) {
            require(!fmt&&n>=16,"invalid fmt chunk");
            require(u16(b,off)==1,"unsupported WAVE codec");
            out.channels=u16(b,off+2);
            out.frames_per_second=u32(b,off+4);
            align=u16(b,off+12);
            out.bits=u16(b,off+14);
            require((out.channels==1||out.channels==2)&&(out.bits==8||out.bits==16),"unsupported PCM layout");
            require(out.frames_per_second>=4000&&out.frames_per_second<=192000,"unsupported PCM rate");
            require(align==out.channels*(out.bits/8),"invalid PCM block alignment");
            require(out.frames_per_second*align==u32(b,off+8),"invalid PCM byte rate");
            fmt=true;
        } else if(id(b,p,"data")) {
            require(!data&&fmt,"expected one data chunk after fmt");
            out.sample_offset=off;
            out.sample_bytes=n;
            data=true;
        }
        p=off+n+(n&1u);
    }
    require(fmt&&data&&out.sample_bytes%align==0,"missing or partial PCM frames");
    out.frames=out.sample_bytes/align;
    return out;
}
}

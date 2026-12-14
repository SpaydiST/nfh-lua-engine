#pragma once
#include "BlendModes.h"
#include <cstdint>

namespace LayerPixels {
// The reusable layer buffer stores premultiplied ARGB, including accumulated alpha.
inline uint32_t over(uint32_t source,uint32_t dest,bool straight) {
    const unsigned a=source>>24;
    if(!a) return dest;
    if(a==255) return source;
    uint32_t out=(a+((dest>>24)*(255-a)+127)/255)<<24;
    for(unsigned s=0;s<24;s+=8) {
        unsigned c=(source>>s)&255;
        if(straight) c=(c*a+127)/255;
        c+=(((dest>>s)&255)*(255-a)+127)/255;
        out|=std::min(c,out>>24)<<s;
    }
    return out;
}
inline uint32_t straight(uint32_t pixel) {
    unsigned a=pixel>>24;
    if(!a || a==255) return pixel;
    uint32_t out=a<<24;
    for(unsigned s=0;s<24;s+=8)
        out|=std::min(255u,(((pixel>>s)&255)*255+a/2)/a)<<s;
    return out;
}
}

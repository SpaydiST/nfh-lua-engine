#include "video_pixels.hpp"
#include <cassert>
#include <cstdint>
#include <iostream>

using namespace nfh::b84::raster;
int main() {
    assert(blend_native_80386(0x80402010,0x00112233)==0x80483129);
    assert(blend_native_80386(0,0xff123456)==0x00123456);
    assert(blend_native_80386(0xffabcdef,0xffffffff)==0xffabcdef);
    for(std::uint32_t a=0;a<256;++a)
        for(std::uint32_t gray=0;gray<256;++gray) {
            const auto part=a*gray/256;
            const auto back=255-gray;
            const std::uint32_t src=(a<<24)|(part<<16)|(part<<8)|part;
            const auto target=(back<<16)|(gray<<8)|back;
            const auto r=part+((256-a)*back>>8);
            const auto g=part+((256-a)*gray>>8);
            assert(blend_native_80386(src,target)==((a<<24)|(r<<16)|(g<<8)|r));
        }
    const std::uint8_t sprite[]={0x10,0x20,0x40,0x80, 0x23,0x45,0x67,0xff};
    std::uint8_t target[]={0x33,0x22,0x11,0x00, 0x33,0x22,0x11,0x00, 0x44,0x44,0x44,0x44};
    assert(paint_alpha_native_80386({2,1},{0,0},{1,0,2,1},{sprite,8,0,8},{2,1},{target,12,0,12}));
    assert(target[0]==0x33&&target[1]==0x22&&target[2]==0x11&&target[3]==0);
    assert(target[4]==0x23&&target[5]==0x45&&target[6]==0x67&&target[7]==0xff&&target[8]==0x44);
    const auto old=target[0];
    assert(!paint_alpha_native_80386({2,1},{0,0},{0,0,2,1},{target,12,0,8},{2,1},{target,12,0,12}));
    assert(target[0]==old);
    std::cout<<"Native 80386 alpha word arithmetic: 65536 cases and clipped rows OK\n";
}

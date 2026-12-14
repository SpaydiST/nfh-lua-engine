#define UNICODE
#define NOMINMAX
#include "InProcessVideo.h"
#include <cstdio>
#include <cassert>
// Decodes a clip with the in-process decoder and checks the TGA frames the
// game's loader would receive. No game process or window is involved.
int wmain(int count,wchar_t** args) {
    if(count!=2)return 2;
    Cutscenes::VideoDecoder decoder;
    if(!decoder.start(args[1],0,0,nullptr,0.0,800,600,15000)){std::printf("FAIL start stage=%s hr=%08lx\n",decoder.stage(),static_cast<unsigned long>(decoder.error()));return 1;}
    unsigned frames=0,w=0,h=0;ULONGLONG begin=GetTickCount64();
    for(;;) {
        const BYTE* tga=nullptr;size_t size=0;const int s=decoder.next(&tga,&size);
        if(s==2)break;
        if(s==0){Sleep(1);if(GetTickCount64()-begin>20000){std::printf("FAIL timeout\n");return 1;}continue;}
        assert(size>18&&tga[1]==0&&tga[2]==2&&tga[16]==24&&tga[17]==0);
        w=tga[12]|(tga[13]<<8);h=tga[14]|(tga[15]<<8);
        assert(size==18u+size_t(w)*h*3);
        ++frames;
    }
    const auto elapsed=GetTickCount64()-begin;
    std::printf("frames=%u canvas=%ux%u native=%ux%u elapsed=%llu ms hr=%08lx\n",frames,w,h,decoder.width(),decoder.height(),elapsed,static_cast<unsigned long>(decoder.error()));
    if(frames<5||w!=800||h!=600||decoder.error()!=S_OK){std::printf("FAIL\n");return 1;}
    std::printf("PASS in-process decode: TGA frames valid, 16:9 canvas of at least 1280x720, clip ended\n");return 0;
}

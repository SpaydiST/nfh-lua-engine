#pragma once
#include <windows.h>
#include <algorithm>
#include <string>

namespace Cutscenes {
enum ExitCode : unsigned { Ended=0, Skipped=10, Unavailable=20, Failed=21, ParentClosed=22 };
inline bool skipKey(DWORD foreground,DWORD child,DWORD parent,SHORT state) {
    return (foreground==child||foreground==parent)&&(state&0x8000)!=0;
}
struct Placement {
    RECT destination{};
    float left=0,top=0,right=1,bottom=1;
    bool visible=false;
};
// The whole frame is scaled to the largest size that fits the window with
// its aspect ratio kept; the uncovered part of the window stays black.
inline Placement place(unsigned width,unsigned height,unsigned viewWidth,unsigned viewHeight) {
    Placement p;
    if(!width||!height||!viewWidth||!viewHeight||width>16384||height>16384||viewWidth>32768||viewHeight>32768)return p;
    unsigned long long w=viewWidth,h=static_cast<unsigned long long>(viewWidth)*height/width;
    if(h>viewHeight) {h=viewHeight;w=static_cast<unsigned long long>(viewHeight)*width/height;}
    w=std::max<unsigned long long>(1,w);h=std::max<unsigned long long>(1,h);
    const LONG x=static_cast<LONG>((viewWidth-w)/2),y=static_cast<LONG>((viewHeight-h)/2);
    p.destination={x,y,x+static_cast<LONG>(w),y+static_cast<LONG>(h)};
    p.visible=true;
    return p;
}
inline std::wstring quote(const std::wstring& value) {
    std::wstring out=L"\"";size_t slashes=0;
    for(wchar_t c:value) {
        if(c==L'\\') {++slashes;continue;}
        if(c==L'\"')out.append(slashes*2+1,L'\\');else out.append(slashes,L'\\');
        out+=c;slashes=0;
    }
    out.append(slashes*2,L'\\');return out+L'\"';
}
}

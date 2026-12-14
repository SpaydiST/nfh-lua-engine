#define UNICODE
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#include <cassert>
#include <cmath>
#include <iostream>
#include "VideoPolicy.h"
int main() {
    assert(Cutscenes::skipKey(2,2,1,static_cast<SHORT>(0x8000)));
    assert(Cutscenes::skipKey(1,2,1,static_cast<SHORT>(0x8000)));
    assert(!Cutscenes::skipKey(3,2,1,static_cast<SHORT>(0x8000)));
    assert(!Cutscenes::skipKey(2,2,1,1));
    auto p=Cutscenes::place(320,180,1280,720);
    assert(p.visible&&p.destination.left==0&&p.destination.top==0&&p.destination.right==1280&&p.destination.bottom==720);
    assert(p.left==0&&p.top==0&&p.right==1&&p.bottom==1);
    p=Cutscenes::place(1920,1080,1280,720);
    assert(p.visible&&p.destination.left==0&&p.destination.right==1280&&p.destination.bottom==720);
    p=Cutscenes::place(1920,1080,1920,1200);
    assert(p.destination.left==0&&p.destination.right==1920&&p.destination.top==60&&p.destination.bottom==1140);
    p=Cutscenes::place(640,480,1920,1080);
    assert(p.destination.left==240&&p.destination.right==1680&&p.destination.top==0&&p.destination.bottom==1080);
    assert(!Cutscenes::place(0,180,1280,720).visible);
    assert(!Cutscenes::place(320,180,0,720).visible);
    for(const std::wstring value:{L"",L"C:\\Игра с пробелами\\intro.mp4",L"C:\\x\\",L"quote\"test\\",L"a\\\\\"b"}) {
        const std::wstring command=L"test.exe "+Cutscenes::quote(value);int count=0;
        auto args=CommandLineToArgvW(command.c_str(),&count);assert(args&&count==2&&args[1]==value);LocalFree(args);
    }
    std::cout<<"PASS foreground-scoped Esc, aspect-fit scaling, black margins, invalid dimensions, Windows argument round trips\n";
}

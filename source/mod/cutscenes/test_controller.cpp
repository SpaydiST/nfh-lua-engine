#define CUTSCENES_TEST
#define MOD_STORAGE_TEST
#include "Cutscenes.cpp"
#include <thread>
#include <iostream>
#include <cassert>
using namespace Cutscenes;
static unsigned closes,timers;
static HANDLE exceptionalChild;
static void failAfterSpawn(HANDLE child,DWORD) {
    assert(DuplicateHandle(GetCurrentProcess(),child,GetCurrentProcess(),&exceptionalChild,SYNCHRONIZE,FALSE,0));
    throw std::bad_alloc();
}
static void stalledOpening(HANDLE child,DWORD threadId) {
    assert(DuplicateHandle(GetCurrentProcess(),child,GetCurrentProcess(),&exceptionalChild,SYNCHRONIZE|PROCESS_QUERY_LIMITED_INFORMATION,FALSE,0));
    HANDLE thread=OpenThread(THREAD_SUSPEND_RESUME,FALSE,threadId);assert(thread);
    assert(SuspendThread(thread)!=static_cast<DWORD>(-1));CloseHandle(thread);
    testForeground=GetProcessId(child);testKeyState=static_cast<SHORT>(0x8000);
}
static LRESULT CALLBACK parentProc(HWND window,UINT message,WPARAM w,LPARAM l) {
    if(message==WM_CLOSE) {++closes;return 0;}
    if(message==WM_TIMER) {++timers;return 0;}
    return DefWindowProcW(window,message,w,l);
}
int wmain(int count,wchar_t** args) {
    if(count!=3)return 2;
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    const std::wstring root=args[1],video=args[2];module=GetModuleHandleW(nullptr);
    ModStorage::testDocuments=root+L"\\Documents";
    beforeLevel(root.c_str(),L"level_no_intro");beforeLevel(root.c_str(),L"../bad");
    afterLevel(root.c_str(),L"level_no_outro");afterLevel(root.c_str(),L"../bad");
    assert(GetFileAttributesW((root+L"\\cache").c_str())==INVALID_FILE_ATTRIBUTES);
    const auto executable=playerPath(root+L"\\cache");assert(!executable.empty()&&HostGuard::exact(executable,PlayerDigest));
    WNDCLASSW cls{};cls.lpfnWndProc=&parentProc;cls.hInstance=module;cls.lpszClassName=L"CutscenesHiddenParent";
    assert(RegisterClassW(&cls));HWND window=CreateWindowExW(0,cls.lpszClassName,L"Hidden test",WS_OVERLAPPEDWINDOW,0,0,640,360,nullptr,nullptr,module,nullptr);
    assert(window);assert(!IsWindowVisible(window));
    const auto source=HostGuard::read(video);assert(!source.empty());
    const std::string bytes(reinterpret_cast<const char*>(source.data()),source.size());
    const auto outro=root+L"\\level_clip\\outro.mp4",intro=root+L"\\level_clip\\intro.mp4";
    assert(ModStorage::createOnce(outro,bytes));
    testWindow=window;testSkip=200;testLastVideo.clear();
    beforeLevel(root.c_str(),L"level_clip");
    assert(testLastVideo.empty()); // An outro alone never substitutes an intro.
    afterLevel(root.c_str(),L"level_clip");assert(testLastVideo==outro);
    const auto archive=root+L"\\media.bnd";
    assert(ModResources::ensure(archive,L"level_clip/intro.mp4",bytes));
    assert(ModResources::ensure(archive,L"level_clip/outro.mp4",bytes));
    beforeLevel(archive.c_str(),L"level_clip");assert(testLastVideo==archive);
    testSkip=0;
    afterLevel(archive.c_str(),L"level_clip");assert(testLastVideo==archive&&testLastExit==Ended);
    testSkip=200;
    assert(ModStorage::createOnce(intro,bytes));
    beforeLevel(root.c_str(),L"level_clip");assert(testLastVideo==intro);
    afterLevel(root.c_str(),L"level_clip");assert(testLastVideo==outro);
    assert(!playing&&GetWindowLongPtrW(window,GWLP_WNDPROC)==reinterpret_cast<LONG_PTR>(&parentProc));
    testWindow=nullptr;testSkip=0;
    SetTimer(window,1,20,nullptr);
    const auto started=GetTickCount64();runPlayer(executable,video,window,0);
    assert(GetTickCount64()-started<15000&&timers==0&&closes==0);
    assert(GetWindowLongPtrW(window,GWLP_WNDPROC)==reinterpret_cast<LONG_PTR>(&parentProc));
    KillTimer(window,1);
    testAfterSpawn=&failAfterSpawn;bool threw=false;
    try {runPlayer(executable,video,window,0);}catch(const std::bad_alloc&){threw=true;}
    testAfterSpawn=nullptr;
    assert(threw&&exceptionalChild&&WaitForSingleObject(exceptionalChild,0)==WAIT_OBJECT_0);
    CloseHandle(exceptionalChild);
    assert(GetWindowLongPtrW(window,GWLP_WNDPROC)==reinterpret_cast<LONG_PTR>(&parentProc));
    testAfterSpawn=&stalledOpening;const auto stalledAt=GetTickCount64();
    runPlayer(executable,video,window,0);
    testAfterSpawn=nullptr;testForeground=0;testKeyState=0;
    DWORD exit=0;
    assert(GetTickCount64()-stalledAt<4000&&WaitForSingleObject(exceptionalChild,0)==WAIT_OBJECT_0);
    assert(GetExitCodeProcess(exceptionalChild,&exit)&&exit==Skipped);CloseHandle(exceptionalChild);
    std::thread escape([&] {Sleep(250);PostMessageW(window,WM_KEYDOWN,VK_ESCAPE,0);});
    const auto skipStarted=GetTickCount64();runPlayer(executable,video,window,0);escape.join();
    assert(GetTickCount64()-skipStarted<4000&&closes==0);
    std::thread close([&] {Sleep(250);PostMessageW(window,WM_CLOSE,0,0);});
    runPlayer(executable,video,window,0);close.join();assert(closes==0);
    MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)) {TranslateMessage(&message);DispatchMessageW(&message);}
    assert(closes==1&&IsWindow(window));DestroyWindow(window);
    std::cout<<"PASS independent intro/outro selection, missing clips no cache, embedded helper hash/extraction, hidden owner, streamed IPC, EOF, exceptional child cleanup, Esc during stalled opening, deferred close, no game timers, WndProc restoration\n";
}

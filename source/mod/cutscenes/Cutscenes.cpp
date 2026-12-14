#define UNICODE
#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cmath>
#include <memory>
#include <string>
#include <vector>
#include "../host_guard.h"
#include "../ModResources.h"
#include "../ModLog.h"
#include "VideoPolicy.h"
#include "InProcessVideo.h"
#include "PlayerResource.h"

namespace Cutscenes {
static HMODULE module;
static bool soundSupported;
static thread_local bool playing;
#ifdef CUTSCENES_TEST
static unsigned testSkip;
static void(*testAfterSpawn)(HANDLE,DWORD);
static DWORD testForeground;
static SHORT testKeyState;
static HWND testWindow;
static std::wstring testLastVideo;
static DWORD testLastExit=Failed;
#endif
static void log(const char* text){ModLog::write("Cutscenes",text);}
template<class T> static T& field(void* object,size_t offset) {
    return *reinterpret_cast<T*>(static_cast<BYTE*>(object)+offset);
}
template<class T> static T method(void* object,size_t offset) {
    return reinterpret_cast<T>(field<void**>(object,0)[offset/4]);
}
struct Handle {
    HANDLE value=nullptr;
    Handle()=default;explicit Handle(HANDLE h):value(h){}
    Handle(const Handle&)=delete;Handle& operator=(const Handle&)=delete;
    ~Handle(){if(value&&value!=INVALID_HANDLE_VALUE)CloseHandle(value);}
};
struct FindWindow {HWND result=nullptr;DWORD process=GetCurrentProcessId();};
static BOOL CALLBACK findWindow(HWND window,LPARAM value) {
    auto& found=*reinterpret_cast<FindWindow*>(value);DWORD process=0;
    GetWindowThreadProcessId(window,&process);wchar_t name[32]{};GetClassNameW(window,name,_countof(name));
    if(process==found.process&&!wcscmp(name,L"GW")&&IsWindowVisible(window)&&!GetWindow(window,GW_OWNER)) {
        found.result=window;return FALSE;
    }
    return TRUE;
}
static HWND gameWindow() {
#ifdef CUTSCENES_TEST
    if(testWindow)return testWindow;
#endif
    FindWindow found;EnumWindows(&findWindow,reinterpret_cast<LPARAM>(&found));return found.result;
}
struct Pause {
    void* engine=nullptr;
    double volume=1;
    struct Saved {unsigned slot;void* handle;};
    std::vector<Saved> saved;
    static bool records(void* e,BYTE*& first,unsigned& count) {
        first=field<BYTE*>(e,0xc);const auto begin=reinterpret_cast<uintptr_t>(first),end=reinterpret_cast<uintptr_t>(field<BYTE*>(e,0x10));
        if(!begin||end<begin||(end-begin)%0x4c||(end-begin)/0x4c>256)return false;
        count=static_cast<unsigned>((end-begin)/0x4c);return true;
    }
    struct Lock {
        CRITICAL_SECTION* section;
        explicit Lock(void* e):section(field<CRITICAL_SECTION*>(e,0x58)){EnterCriticalSection(section);}
        ~Lock(){LeaveCriticalSection(section);}
    };
    Pause() {
        if(!soundSupported)return;
        auto image=reinterpret_cast<BYTE*>(GetModuleHandleW(L"SFXEngine.dll"));if(!image)return;
        void* value=field<void*>(image,0x184c8);if(!value||!field<BYTE>(value,0x54))return;
        Lock lock(value);if(field<unsigned>(value,0x84)>=0x7fffffff)return;
        const double selected=double(method<float(__thiscall*)(void*)>(value,0x40)(value))
            *double(method<float(__thiscall*)(void*)>(value,0x38)(value));
        volume=std::isfinite(selected)?std::clamp(selected,0.0,1.0):1.0;
        BYTE* first=nullptr;unsigned count=0;
        if(!records(value,first,count))return;
        saved.reserve(count);
        if(!field<unsigned>(value,0x84))for(unsigned i=0;i<count;++i) {
            BYTE* record=first+i*0x4c;
            if(field<void*>(record,4)&&field<BYTE>(record,0x3c)&&field<BYTE>(record,0x3d))saved.push_back({i,field<void*>(record,4)});
        }
        method<void(__thiscall*)(void*)>(value,0)(value);
        method<void(__thiscall*)(void*,bool)>(value,0x5c)(value,true);engine=value;
    }
    ~Pause() {
        if(!engine)return;
        {
            Lock lock(engine);method<void(__thiscall*)(void*,bool)>(engine,0x5c)(engine,false);
            BYTE* first=nullptr;unsigned count=0;
            if(!field<unsigned>(engine,0x84)&&records(engine,first,count))for(const auto& old:saved) {
                if(old.slot>=count)continue;BYTE* record=first+old.slot*0x4c;
                if(field<void*>(record,4)==old.handle&&field<BYTE>(record,0x3c)&&!field<BYTE>(record,0x3d)) {
                    field<BYTE>(record,0x3d)=1;
                    auto miles=GetModuleHandleW(L"mss32.dll");
                    auto pause=reinterpret_cast<void(__stdcall*)(void*,int)>(GetProcAddress(miles,"_AIL_pause_stream@8"));
                    if(pause)pause(old.handle,1);
                }
            }
        }
        method<void(__thiscall*)(void*)>(engine,4)(engine);
    }
};
static std::wstring playerPath(const std::wstring& root) {
    HRSRC info=FindResourceW(module,MAKEINTRESOURCEW(101),RT_RCDATA);if(!info)return {};
    const DWORD size=SizeofResource(module,info);auto data=LockResource(LoadResource(module,info));
    if(!data||!size||!HostGuard::hash(static_cast<const BYTE*>(data),size,PlayerDigest))return {};
    std::wstring hash;for(const char* p=PlayerDigest;*p;++p)hash+=static_cast<wchar_t>(*p);
    const std::wstring path=ModStorage::nativePath(root+L"\\Cutscenes\\"+hash+L"\\CutscenePlayer.exe");
    if(!ModStorage::createOnce(path,std::string(static_cast<const char*>(data),size))||!HostGuard::exact(path,PlayerDigest))return {};
    // Players of earlier mod builds sit in sibling hash folders; a running one stays.
    ModStorage::pruneChildren(ModStorage::directory(ModStorage::directory(path)),hash);
    return path;
}
struct Waiting {
    HWND window;WNDPROC original=nullptr;HANDLE child;DWORD childThread;
    bool close=false,escape=false,quit=false,isolated=false;int quitCode=0;
    static thread_local Waiting* active;
    static LRESULT CALLBACK procedure(HWND window,UINT message,WPARAM w,LPARAM l) {
        auto* self=active;if(!self)return DefWindowProcW(window,message,w,l);
        if(message==WM_CLOSE) {self->close=true;self->cancel();return 0;}
        if(message==WM_KEYDOWN&&w==VK_ESCAPE) {self->escape=true;self->cancel();return 0;}
        if(message==WM_PAINT) {PAINTSTRUCT paint{};BeginPaint(window,&paint);EndPaint(window,&paint);return 0;}
        if(message==WM_ERASEBKGND)return 1;
        if((message>=WM_KEYFIRST&&message<=WM_KEYLAST)||(message>=WM_MOUSEFIRST&&message<=WM_MOUSELAST)
            ||message==WM_TIMER||message==WM_COMMAND||message==WM_HOTKEY)return 0;
        // In-process playback runs inside the game's own message handler: forwarding
        // anything to it re-enters that handler (observed as a hang on Build 84).
        if(self->isolated)return DefWindowProcW(window,message,w,l);
        return CallWindowProcW(self->original,window,message,w,l);
    }
    static BOOL CALLBACK closePlayer(HWND window,LPARAM) {
        PostMessageW(window,WM_CLOSE,0,0);return TRUE;
    }
    void cancel() {EnumThreadWindows(childThread,&closePlayer,0);}
    Waiting(HWND w,HANDLE process,DWORD thread):window(w),child(process),childThread(thread) {
        active=this;SetLastError(0);isolated=(process==nullptr);
        original=reinterpret_cast<WNDPROC>(SetWindowLongPtrW(window,GWLP_WNDPROC,reinterpret_cast<LONG_PTR>(&procedure)));
        if(!original)active=nullptr;
    }
    ~Waiting() {
        if(original&&IsWindow(window)&&GetWindowLongPtrW(window,GWLP_WNDPROC)==reinterpret_cast<LONG_PTR>(&procedure))
            SetWindowLongPtrW(window,GWLP_WNDPROC,reinterpret_cast<LONG_PTR>(original));
        active=nullptr;
        if(close&&IsWindow(window))PostMessageW(window,WM_CLOSE,0,0);
        if(quit)PostQuitMessage(quitCode);
    }
    void messages() {
        MSG message{};
        if(isolated) {
            // Sent messages are answered by procedure() inside this call, which keeps the
            // window responsive; posted ones are only inspected, never dispatched.
            PeekMessageW(&message,nullptr,WM_NULL,WM_NULL,PM_NOREMOVE);
            while(PeekMessageW(&message,nullptr,WM_KEYFIRST,WM_KEYLAST,PM_REMOVE))
                if(message.message==WM_KEYDOWN&&message.wParam==VK_ESCAPE)escape=true;
            while(PeekMessageW(&message,nullptr,WM_MOUSEFIRST,WM_MOUSELAST,PM_REMOVE)){}
            while(PeekMessageW(&message,nullptr,WM_TIMER,WM_TIMER,PM_REMOVE)){}
            if(PeekMessageW(&message,nullptr,WM_QUIT,WM_QUIT,PM_REMOVE)) {quit=true;quitCode=static_cast<int>(message.wParam);}
            if(PeekMessageW(&message,nullptr,WM_CLOSE,WM_CLOSE,PM_REMOVE))close=true;
            return;
        }
        while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)) {
            if(message.message==WM_QUIT) {quit=true;quitCode=static_cast<int>(message.wParam);cancel();continue;}
            if((message.message>=WM_KEYFIRST&&message.message<=WM_KEYLAST)
                ||(message.message>=WM_MOUSEFIRST&&message.message<=WM_MOUSELAST)) {
                if(message.message==WM_KEYDOWN&&message.wParam==VK_ESCAPE) {escape=true;cancel();}
                continue;
            }
            if(message.message==WM_TIMER)continue;
            TranslateMessage(&message);DispatchMessageW(&message);
        }
    }
};
thread_local Waiting* Waiting::active;
// In-process playback: the clip is decoded on a worker thread and the game's
// own loading screen draws each frame (see CustomLoadingPlayVideo). All of the
// session's members are used on the game thread only, except the decoder.
struct Session {
    VideoDecoder decoder;
    std::unique_ptr<Pause> pause;
    std::unique_ptr<Waiting> waiting;
    HWND window=nullptr;
};
static std::unique_ptr<Session> session;
static void __cdecl endSession() {
    if(!session)return;
    log("In-process cutscene: ending session.");
    // The game thread must never wait for Media Foundation: hand the decoder
    // to a janitor thread, and release the window hook and audio pause now.
    auto* finished=session.release();
    finished->waiting.reset();
    log("In-process cutscene: window messages restored.");
    finished->pause.reset();
    log("In-process cutscene: audio restored.");
    HANDLE janitor=CreateThread(nullptr,0,[](void* value)->DWORD {
        auto* owned=static_cast<Session*>(value);
        const bool joined=owned->decoder.stop();
        char text[220]{};
        sprintf_s(text,"In-process cutscene ended: %u frames, native=%ux%u, canvas=%ux%u, stage=%s, HRESULT=%08lx.",owned->decoder.frames(),
            owned->decoder.width(),owned->decoder.height(),owned->decoder.canvasWidth(),owned->decoder.canvasHeight(),owned->decoder.stage(),static_cast<unsigned long>(owned->decoder.error()));
        log(text);
        if(joined)delete owned;
        else log("Video worker did not stop in time; its state is kept alive.");
        return 0;
    },finished,0,nullptr);
    if(janitor)CloseHandle(janitor);
    else log("Cannot start cleanup thread; decoder state is kept alive.");
}
static int __cdecl provideFrame(const BYTE** tga,size_t* size) {
    if(!session)return 2;
    Session& s=*session;
    if(!s.waiting) {
        s.waiting=std::make_unique<Waiting>(s.window,nullptr,0);
        if(!s.waiting->original) {log("In-process cutscene: cannot take over the game window messages; skipped.");return 2;}
    }
    s.waiting->messages();
    DWORD foreground=0;GetWindowThreadProcessId(GetForegroundWindow(),&foreground);
    if(skipKey(foreground,0,GetCurrentProcessId(),GetAsyncKeyState(VK_ESCAPE)))s.waiting->escape=true;
    if(s.waiting->close||s.waiting->escape||s.waiting->quit) {log("In-process cutscene skipped by the player.");return 2;}
    return s.decoder.next(tga,size);
}
static bool playInProcess(const ModResources::Video& source,HWND window) {
    using Play=BOOL(__cdecl*)(int(__cdecl*)(const BYTE**,size_t*),void(__cdecl*)());
    auto loading=GetModuleHandleW(L"CustomLoadingmod.dll");
    auto play=loading?reinterpret_cast<Play>(GetProcAddress(loading,"CustomLoadingPlayVideo")):nullptr;
    if(!play) {log("In-process playback unavailable (CustomLoadingmod.dll is older); using the helper.");return false;}
    // Media Foundation and Direct3D 11 are delay-loaded. A missing DLL (Windows N
    // without the Media Feature Pack) would raise a structured exception on the
    // worker thread and take the whole game down, so check from System32 first;
    // the loaded module is then the one the delay-load helper reuses.
    for(const wchar_t* dll:{L"mfplat.dll",L"d3d11.dll"})
        if(!LoadLibraryExW(dll,nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32)) {
            log("Media Foundation or Direct3D 11 is not installed; using the helper.");return false;
        }
    endSession();
    auto next=std::make_unique<Session>();next->window=window;
    next->pause=std::make_unique<Pause>();
    RECT view{};GetClientRect(window,&view);
    {char t[96]{};sprintf_s(t,"Game window client area: %ldx%ld.",view.right,view.bottom);log(t);}
    if(!next->decoder.start(source.path,source.offset,source.length,source.handle?source.handle->value:nullptr,next->pause->volume,view.right>0?unsigned(view.right):0,view.bottom>0?unsigned(view.bottom):0,8000)) {
        char text[160]{};
        sprintf_s(text,"In-process decoder not ready (stage=%s, HRESULT=%08lx); using the helper.",next->decoder.stage(),static_cast<unsigned long>(next->decoder.error()));
        log(text);
        if(!next->decoder.stop())next.release();
        return false;
    }
    session=std::move(next);
    if(!play(&provideFrame,&endSession)) {log("In-process playback refused by the loading screen; using the helper.");endSession();return false;}
    log("Playing per-level intro.mp4 inside the loading screen; Esc to skip.");
    return true;
}
static void runPlayer(const std::wstring& executable,const std::wstring& file,HWND window,double volume,uint64_t offset=0,uint64_t length=0,HANDLE sourceHandle=nullptr) {
#ifdef CUTSCENES_TEST
    testLastVideo=file;
#endif
    // Keep the verified image locked against replacement through CreateProcess.
    Handle image(CreateFileW(executable.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
    if(image.value==INVALID_HANDLE_VALUE||!HostGuard::exact(executable,PlayerDigest)) {log("Cannot lock verified video helper; ordinary loading.");return;}
    SECURITY_ATTRIBUTES security{sizeof(security),nullptr,TRUE};HANDLE read=nullptr,write=nullptr;
    if(!CreatePipe(&read,&write,&security,16384)) {log("Cannot create helper pipe; ordinary loading.");return;}
    Handle input(read),output(write);SetHandleInformation(read,HANDLE_FLAG_INHERIT,0);
    Handle nullInput(CreateFileW(L"NUL",GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,&security,OPEN_EXISTING,0,nullptr));
    if(nullInput.value==INVALID_HANDLE_VALUE)return;
    SIZE_T size=0;InitializeProcThreadAttributeList(nullptr,1,0,&size);
    std::vector<BYTE> attributes(size);auto list=reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attributes.data());
    if(!InitializeProcThreadAttributeList(list,1,0,&size))return;
    struct Delete {LPPROC_THREAD_ATTRIBUTE_LIST p;~Delete(){DeleteProcThreadAttributeList(p);}} owner{list};
    HANDLE allowed[]={write,nullInput.value,sourceHandle};
    if(!UpdateProcThreadAttribute(list,0,PROC_THREAD_ATTRIBUTE_HANDLE_LIST,allowed,(sourceHandle?3u:2u)*sizeof(HANDLE),nullptr,nullptr))return;
    const wchar_t* visibility=L"show";unsigned skip=0;
#ifdef CUTSCENES_TEST
    visibility=L"hidden";skip=testSkip;
#endif
    wchar_t number[96]{};swprintf_s(number,L" %llu %lu %.6f %ls %u v1",static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(window)),GetCurrentProcessId(),volume,visibility,skip);
    std::wstring command=quote(executable)+L" "+quote(file)+number;
    if(length)command+=L" "+std::to_wstring(offset)+L" "+std::to_wstring(length);
    if(length&&sourceHandle)command+=L" "+std::to_wstring(reinterpret_cast<uintptr_t>(sourceHandle));
    // The GUI helper decides when to show its window. SW_HIDE here would
    // override its first ShowWindow and delay DirectDraw deactivation.
    STARTUPINFOEXW startup{};startup.StartupInfo.cb=sizeof(startup);startup.StartupInfo.dwFlags=STARTF_USESTDHANDLES;
    startup.StartupInfo.hStdOutput=write;startup.StartupInfo.hStdError=write;
    startup.StartupInfo.hStdInput=nullInput.value;startup.lpAttributeList=list;PROCESS_INFORMATION child{};
    if(!CreateProcessW(executable.c_str(),command.data(),nullptr,nullptr,TRUE,EXTENDED_STARTUPINFO_PRESENT,
        nullptr,ModStorage::directory(executable).c_str(),&startup.StartupInfo,&child)) {
        log("Video helper could not start; ordinary loading.");return;
    }
    CloseHandle(write);output.value=nullptr;Handle process(child.hProcess),thread(child.hThread);
    struct Reap {
        HANDLE child;
        ~Reap() {
            if(WaitForSingleObject(child,0)==WAIT_TIMEOUT) {
                TerminateProcess(child,Failed);WaitForSingleObject(child,5000);
            }
        }
    } reap{child.hProcess};
    AllowSetForegroundWindow(child.dwProcessId);
    Waiting waiting(window,child.hProcess,child.dwThreadId);
    if(!waiting.original) {TerminateProcess(child.hProcess,Failed);WaitForSingleObject(child.hProcess,5000);return;}
#ifdef CUTSCENES_TEST
    if(testAfterSpawn)testAfterSpawn(child.hProcess,child.dwThreadId);
#endif
    bool ready=false,wasForeground=false;std::string pending;const ULONGLONG started=GetTickCount64();ULONGLONG cancelled=0;
    auto drain=[&]() {
        DWORD available=0;
        while(PeekNamedPipe(read,nullptr,0,nullptr,&available,nullptr)&&available) {
            char bytes[1024]{};DWORD got=0;if(!ReadFile(read,bytes,std::min<DWORD>(available,sizeof(bytes)),&got,nullptr)||!got)break;
            for(DWORD i=0;i<got;++i) {
                if(bytes[i]=='\n') {if(pending.compare(0,5,"READY")==0)ready=true;log(pending.c_str());pending.clear();}
                else if(pending.size()<4096)pending+=bytes[i];
            }
        }
    };
    while(WaitForSingleObject(child.hProcess,0)==WAIT_TIMEOUT) {
        drain();waiting.messages();const ULONGLONG now=GetTickCount64();
        DWORD foreground=0;GetWindowThreadProcessId(GetForegroundWindow(),&foreground);
        SHORT keys=GetAsyncKeyState(VK_ESCAPE);
#ifdef CUTSCENES_TEST
        if(testForeground) {foreground=testForeground;keys=testKeyState;}
#endif
        // The helper may own focus while its source/driver is opening and its
        // UI thread cannot yet pump Esc. Poll only while our windows own focus.
        if(skipKey(foreground,child.dwProcessId,GetCurrentProcessId(),keys)) {waiting.escape=true;waiting.cancel();}
        if(foreground==child.dwProcessId)wasForeground=true;
        else if(ready&&foreground!=GetCurrentProcessId())wasForeground=false;
        if(waiting.close||waiting.escape||waiting.quit) {
            if(!cancelled)cancelled=now;
            // Esc also works while a driver/source is still opening, before
            // the helper has a window. Only this owned helper is terminated.
            if(now-cancelled>500)TerminateProcess(child.hProcess,Skipped);
        }
        if((!ready&&now-started>30000)||now-started>6ull*60*60*1000) {
            log("Video helper timeout; continuing ordinary loading.");TerminateProcess(child.hProcess,Failed);
        }
        MsgWaitForMultipleObjectsEx(1,&child.hProcess,25,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
    }
    drain();DWORD result=Failed;GetExitCodeProcess(child.hProcess,&result);
#ifdef CUTSCENES_TEST
    testLastExit=result;
#endif
    char message[80]{};sprintf_s(message,"Video helper exited: %lu.",result);log(message);
    DWORD foregroundProcess=0;GetWindowThreadProcessId(GetForegroundWindow(),&foregroundProcess);
    if(IsWindow(window)&&(wasForeground||foregroundProcess==child.dwProcessId||foregroundProcess==GetCurrentProcessId())) {
        if(IsIconic(window))ShowWindow(window,SW_RESTORE);
        SetForegroundWindow(window);
    }
    // Consume a pending Escape release, without passing the skip to the menu.
    MSG key{};while(PeekMessageW(&key,window,WM_KEYFIRST,WM_KEYLAST,PM_REMOVE)){}
}
static volatile bool inProcessAllowed=true;
static void playLevel(const wchar_t* root,const wchar_t* level,bool outro) {
    if(playing||!root||!level||!ModStorage::levelName(level))return;
    try {
        const auto source=ModResources::video(root,std::wstring(level)+(outro?L"\\outro.mp4":L"\\intro.mp4"));
        if(source.path.empty())return;
        HWND window=gameWindow();if(!window) {log("No visible game window for cutscene; continuing game.");return;}
        struct Busy {Busy(){playing=true;}~Busy(){playing=false;}} busy;
        // The victory screen has no loading-screen draw to play in, so only
        // intros use the in-process path; outros still use the helper.
        // In-process playback (Media Foundation/D3D11 inside the game process) froze the
        // whole desktop on Build 84 mid-clip; use the separate helper window like outros.
        if(!outro&&inProcessAllowed&&playInProcess(source,window))return;
        ModStorage::removeLegacyCache(L"Cutscenes");
        const auto cache=ModStorage::cacheRoot();
        if(cache.empty()) {log("Cannot locate the local cache folder; ordinary loading.");return;}
        const auto executable=playerPath(cache);
        if(executable.empty()) {log("Cannot prepare verified video helper; ordinary loading.");return;}
        Pause pause;
        log(outro?"Playing per-level outro.mp4 after victory; original pixel size, Esc to skip."
            :"Playing per-level intro.mp4 before loading; original pixel size, Esc to skip.");
        runPlayer(executable,source.path,window,pause.volume,source.offset,source.length,source.handle?source.handle->value:nullptr);
    } catch(...) {log("Cutscene failed; continuing game.");}
}
static void __cdecl beforeLevel(const wchar_t* root,const wchar_t* level) {playLevel(root,level,false);}
static void __cdecl afterLevel(const wchar_t* root,const wchar_t* level) {playLevel(root,level,true);}
}

#ifndef CUTSCENES_TEST
extern "C" void __cdecl ModInit() {
    static LONG initialized;if(InterlockedCompareExchange(&initialized,1,0))return;
    if(HostGuard::exeBuild(HostGuard::path(nullptr))==HostGuard::Build::None) {Cutscenes::log("REFUSED: unsupported executable.");return;}
    HMODULE pinned;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,reinterpret_cast<LPCWSTR>(&ModInit),&pinned))return;
    Cutscenes::module=pinned;
    const auto sound=GetModuleHandleW(L"SFXEngine.dll");
    const auto soundPath=HostGuard::path(sound);
    Cutscenes::soundSupported=sound&&(HostGuard::exact(soundPath,"925439dad84b41527c20b72f947c207831f159eee9d9daa96d633def8d45a913")
        ||HostGuard::exact(soundPath,"c082057df38619863408690714eb79cadf640cde0a34b0e5125cf503b9b4f535")
        ||HostGuard::exact(soundPath,"4a47689372c54257cbea89636398ffb54389380c516f0f4da8cdd37d05a0ad8f"));
    using Register=BOOL(__cdecl*)(void(__cdecl*)(const wchar_t*,const wchar_t*));
    auto loading=GetModuleHandleW(L"CustomLoadingmod.dll");
    auto registerIntro=loading?reinterpret_cast<Register>(GetProcAddress(loading,"CustomLoadingRegisterIntro")):nullptr;
    if(!registerIntro||!registerIntro(&Cutscenes::beforeLevel)) {
        Cutscenes::log("Not active: update and enable the accompanying CustomLoadingmod.dll.");return;
    }
    auto registerOutro=loading?reinterpret_cast<Register>(GetProcAddress(loading,"CustomLoadingRegisterOutro")):nullptr;
    if(!registerOutro||!registerOutro(&Cutscenes::afterLevel)) {
        Cutscenes::log("Intro active; outro unavailable: update the accompanying CustomLoadingmod.dll.");return;
    }
    Cutscenes::log("Intro/outro callbacks registered; MP4 H.264/DXVA, native dimensions, Esc skip.");
}
BOOL APIENTRY DllMain(HMODULE,DWORD,LPVOID){return TRUE;}
#endif

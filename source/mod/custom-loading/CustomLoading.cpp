#define UNICODE
#define NOMINMAX
#include <windows.h>
#include <dbghelp.h>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdarg>
#include <string>
#include <vector>
#include <new>
#include <array>
#include <map>
#include <mutex>
#include <atomic>
#include "LoadingAssets.h"
#include "../host_guard.h"
#include "../ModLog.h"
#include "../second-neighbor/NativeHooks.h"

namespace CustomLoading {
template<class T> static T& field(void* object,size_t offset) {
    return *reinterpret_cast<T*>(static_cast<BYTE*>(object)+offset);
}
template<class T> static T method(void* object,size_t offset) {
    return reinterpret_cast<T>(field<void**>(object,0)[offset/4]);
}
static void retain(void* object) { if(object)method<void(__thiscall*)(void*)>(object,0)(object); }
static void release(void* object) { if(object)method<void(__thiscall*)(void*)>(object,4)(object); }
static void log(const char* text) { ModLog::write("CustomLoading",text); }
static void logf(const char* format,...) {
    if(!ModLog::enabled())return;
    char text[2048]{};va_list arguments;va_start(arguments,format);
    _vsnprintf_s(text,_countof(text),_TRUNCATE,format,arguments);va_end(arguments);
    log(text);
}
// Native layout per build (RVAs). Handlers are the SEH funclet RVAs in each prologue.
struct Profile {
    struct Entry { DWORD rva, handler; };
    Entry init, tick, destroy, request, saveRequest, savedConstructor, endEvent, draw;
    DWORD exitSlot, baseExitSlot, exitFunction;
    DWORD pause, music, fade, reset, status, volume, enable, start;
    const char* soundSha;
    unsigned screenWidth, screenHeight;
};
static const Profile profile78 = {
    {0x5b10,0x9ed1a},{0x7d20,0x9f3ba},{0x5860,0x9dc01},{0xeb20,0x9f868},{0xec20,0x9f840},{0x5570,0x9f4ac},{0x6f4c0,0x99e48},{0x2be20,0x5ef10},
    0xefb80,0xefbd4,0x5aa0,
    0x39a0,0x2bc0,0x3040,0x3570,0x3480,0x34f0,0x3d30,0x3f90,
    "c082057df38619863408690714eb79cadf640cde0a34b0e5125cf503b9b4f535",1280,720};
static const Profile profile84 = {
    {0x6970,0x9652a},{0x8c50,0x96bda},{0x66c0,0x95411},{0xf1c0,0x971c8},{0xf2c0,0x971a0},{0x63d0,0x96d4c},{0x78270,0x93b78},{0x2c240,0x56f90},
    0xe79a8,0xe79cc,0x6900,
    0x39e0,0x2c00,0x3080,0x35b0,0x34c0,0x3530,0x3d70,0x3fd0,
    "4a47689372c54257cbea89636398ffb54389380c516f0f4da8cdd37d05a0ad8f",800,512};
static const Profile* P=&profile78;
#include "LoadingAudio.h"
#include "LoadingMusic.h"
static std::wstring levelName(void* text) {
    if(!text)return {};
    retain(text);
    struct Owner { void* object;~Owner(){release(object);} } owner{text};
    struct Range { const wchar_t* first;const wchar_t* last; } range{};
    method<void(__thiscall*)(void*,Range*)>(text,0xc)(text,&range);
    struct View { void* object;~View(){method<void(__thiscall*)(void*)>(object,0x10)(object);} } view{text};
    const uintptr_t first=reinterpret_cast<uintptr_t>(range.first),last=reinterpret_cast<uintptr_t>(range.last);
    if(!first||last<first||(last-first)%2||(last-first)/2>120)return {};
    std::wstring name(range.first,(last-first)/2);
    return ModStorage::levelName(name)?name:std::wstring{};
}
struct Context {
    void* state=nullptr;
    uint64_t ticket=0;
    std::wstring level;
    Assets assets;
};
// The game's loading state and its window draw run on the application thread.
// Preparing at the level request also covers the draw before state creation.
static thread_local Context current;
static thread_local uint64_t serial;
static thread_local void* lastScreen;
static thread_local uint64_t lastTicket;
// Construct sound after its byte storage: thread-exit cleanup stops playback
// before Context frees the buffer that Miles is still reading.
static thread_local LoadingAudio audio;
static thread_local bool suppressLoadingDraw,saveConstruction;
using IntroCallback=void(__cdecl*)(const wchar_t*,const wchar_t*);
static std::atomic<IntroCallback> introCallback;
static std::atomic<IntroCallback> outroCallback;
static std::atomic<IntroCallback> defeatCallback;
static thread_local bool outroPlayed,defeatPlayed;
static thread_local std::wstring activeLevel;
static bool hooksInstalled;
// A cutscene that plays inside the game's own loading screen. The intro callback
// hands over a frame source; the first loading-screen draw then pulls frames
// from it and draws each through the engine's ordinary picture path.
using VideoProvider=int(__cdecl*)(const BYTE**,size_t*); // 1 frame, 0 wait, 2 finished
using VideoStop=void(__cdecl*)();
struct VideoSession { VideoProvider provider=nullptr;VideoStop stop=nullptr; };
static thread_local VideoSession video;
static thread_local bool inIntro;
static void stopVideo() {
    const VideoSession session=video;video=VideoSession{};
    if(session.stop)session.stop();
}
static bool beginVideo(VideoProvider provider,VideoStop stop) {
    if(!hooksInstalled||!inIntro||!provider||!stop||video.provider)return false;
    video=VideoSession{provider,stop};return true;
}
static bool registerIntro(IntroCallback value) {
    if(!hooksInstalled||!value)return false;
    IntroCallback expected=nullptr;
    return introCallback.compare_exchange_strong(expected,value)||expected==value;
}
static bool registerDefeat(IntroCallback value) {
    if(!hooksInstalled||!value)return false;
    IntroCallback expected=nullptr;
    return defeatCallback.compare_exchange_strong(expected,value)||expected==value;
}
static bool registerOutro(IntroCallback value) {
    if(!hooksInstalled||!value)return false;
    IntroCallback expected=nullptr;
    return outroCallback.compare_exchange_strong(expected,value)||expected==value;
}
using Pause=void(__thiscall*)(void*,bool);
using Music=bool(__thiscall*)(void*,const char*,unsigned,int);
static Pause pauseOriginal;
static Music musicOriginal;
static LevelMusic::Fade fadeOriginal;
static LevelMusic::Reset resetOriginal;
using MusicStatus=bool(__thiscall*)(void*,int);
static MusicStatus statusOriginal;
using SlotVolume=void(__thiscall*)(void*,int,float);
static SlotVolume volumeOriginal;
static bool __fastcall statusHook(void* engine,void*,int slot) {
    std::lock_guard<std::recursive_mutex> lock(LevelMusic::rebindMutex);return statusOriginal(engine,slot);
}
static void __fastcall volumeHook(void* engine,void*,int slot,float volume) {
    std::lock_guard<std::recursive_mutex> lock(LevelMusic::rebindMutex);volumeOriginal(engine,slot,volume);
}
static void __fastcall pauseHook(void* engine,void*,bool paused) {
    pauseOriginal(engine,paused);
    if(audio.engine==engine)audio.update();
}
static void reconcileMusic(void* engine) {
    if(audio.engine==engine)audio.update();
    else if(LoadingAudio::engineSlot&&*LoadingAudio::engineSlot==engine&&field<BYTE>(engine,0x54)) {
        LoadingAudio::Lock lock(engine);
        if(field<unsigned>(engine,0x84))LoadingAudio::pauseMusic(engine);
    }
}
static bool __fastcall musicHook(void* engine,void*,const char* path,unsigned slot,int loops) {
    const bool played=LevelMusic::play(musicOriginal,engine,path,slot,loops);
    reconcileMusic(engine);return played;
}
static int __fastcall fadeHook(void* engine,void*,const char* path,unsigned fadeOut,unsigned fadeIn,int position,int loops) {
    const int result=LevelMusic::fade(fadeOriginal,engine,path,fadeOut,fadeIn,position,loops);
    reconcileMusic(engine);return result;
}
static void __fastcall resetHook(void* engine,void*,void* fs,unsigned rate,unsigned option) {
    LevelMusic::reset(resetOriginal,engine,fs,rate,option);
}
static bool installPause(BYTE* sound) {
    auto slot=reinterpret_cast<void**>(sound+0x143f4);
    auto musicSlot=reinterpret_cast<void**>(sound+0x143b8);
    auto fadeSlot=reinterpret_cast<void**>(sound+0x143bc);
    auto resetSlot=reinterpret_cast<void**>(sound+0x143e4);
    auto statusSlot=reinterpret_cast<void**>(sound+0x143c4);
    auto volumeSlot=reinterpret_cast<void**>(sound+0x143dc);
    if(*slot!=sound+P->pause||*musicSlot!=sound+P->music||*fadeSlot!=sound+P->fade||*resetSlot!=sound+P->reset||*statusSlot!=sound+P->status||*volumeSlot!=sound+P->volume)return false;
    DWORD protection=0;
    if(!VirtualProtect(musicSlot,0x40,PAGE_READWRITE,&protection))return false;
    pauseOriginal=reinterpret_cast<Pause>(*slot);
    musicOriginal=reinterpret_cast<Music>(*musicSlot);
    fadeOriginal=reinterpret_cast<LevelMusic::Fade>(*fadeSlot);
    resetOriginal=reinterpret_cast<LevelMusic::Reset>(*resetSlot);
    statusOriginal=reinterpret_cast<MusicStatus>(*statusSlot);
    volumeOriginal=reinterpret_cast<SlotVolume>(*volumeSlot);
    InterlockedExchangePointer(slot,reinterpret_cast<void*>(&pauseHook));
    InterlockedExchangePointer(musicSlot,reinterpret_cast<void*>(&musicHook));
    InterlockedExchangePointer(fadeSlot,reinterpret_cast<void*>(&fadeHook));
    InterlockedExchangePointer(resetSlot,reinterpret_cast<void*>(&resetHook));
    InterlockedExchangePointer(statusSlot,reinterpret_cast<void*>(&statusHook));
    InterlockedExchangePointer(volumeSlot,reinterpret_cast<void*>(&volumeHook));
    DWORD ignored;VirtualProtect(musicSlot,0x40,protection,&ignored);return true;
}
#ifdef CUSTOM_LOADING_TEST
static std::wstring rootOverride;
#endif
static void finish(void* state) {
    if(current.state!=state)return;
    stopVideo();
    if(current.ticket)logf("Loading finished: thread=%lu state=%p loadingPause=%u.",GetCurrentThreadId(),state,unsigned(audio.ownsPause));
    audio.stop();
    current=Context{};
    suppressLoadingDraw=false;
}
static void notifyVictory() {
    if(outroPlayed||!ModStorage::levelName(activeLevel))return;
    const auto callback=outroCallback.load();if(!callback)return;
    try {
        outroPlayed=true; // Includes absent/invalid clips; reentry must not replay.
        auto root=ModResources::root();
#ifdef CUSTOM_LOADING_TEST
        if(!rootOverride.empty())root=rootOverride;
#endif
        callback(root.c_str(),activeLevel.c_str());
    } catch(...) {outroPlayed=true;log("Outro callback failed; continuing normal victory results.");}
}
static void notifyDefeat() {
    if(defeatPlayed||!ModStorage::levelName(activeLevel))return;
    const auto callback=defeatCallback.load();if(!callback)return;
    try {
        defeatPlayed=true;
        auto root=ModResources::root();
#ifdef CUSTOM_LOADING_TEST
        if(!rootOverride.empty())root=rootOverride;
#endif
        callback(root.c_str(),activeLevel.c_str());
    } catch(...) {defeatPlayed=true;log("Defeat callback failed; continuing normal results.");}
}
using EndEvent=bool(__thiscall*)(void*,void*);
static EndEvent endEventOriginal;
static bool __fastcall endEventHook(void* event,void*,void* visitor) {
    // Dedicated GameOver event, emitted after the actor's final animation.
    // +4 is won (world status 5); caught/time-over events leave it false.
    if(field<BYTE>(event,4))notifyVictory();
    else notifyDefeat();
    return endEventOriginal(event,visitor);
}
struct TransitionPause {
    void* engine=nullptr;
    std::vector<LoadingAudio::Paused> paused;
    explicit TransitionPause(bool guardNative=false) {
        if(!guardNative&&!audio.ownsPause)return;
        void* value=LoadingAudio::engineSlot?*LoadingAudio::engineSlot:nullptr;
        if(!value||!field<BYTE>(value,0x54))return;
        LoadingAudio::Lock lock(value);
        if(field<unsigned>(value,0x84)>=0x7fffffff)return;
        if(audio.engine==value&&audio.ownsPause)paused=std::move(audio.paused);
        else if(!field<unsigned>(value,0x84)) {
            BYTE* first=nullptr;unsigned count=0;
            if(LoadingAudio::records(value,first,count)) {
                paused.reserve(count);
                for(unsigned i=0;i<count;++i) {
                    BYTE* stream=first+i*0x4c;
                    if(field<void*>(stream,4)&&field<BYTE>(stream,0x3c)&&field<BYTE>(stream,0x3d))
                        paused.push_back({i,field<void*>(stream,4)});
                }
            }
        }
        retain(value);engine=value;
        method<void(__thiscall*)(void*,bool)>(engine,0x5c)(engine,true);
    }
    ~TransitionPause() {
        if(engine) {
            {
            LoadingAudio::Lock lock(engine);
            method<void(__thiscall*)(void*,bool)>(engine,0x5c)(engine,false);
            if(audio.engine==engine&&audio.ownsPause)audio.paused=std::move(paused);
            else if(!field<unsigned>(engine,0x84)) {
                BYTE* first=nullptr;unsigned count=0;
                if(LoadingAudio::records(engine,first,count))for(const auto& saved:paused) {
                    if(saved.index>=count)continue;
                    BYTE* stream=first+saved.index*0x4c;
                    if(field<void*>(stream,4)==saved.handle&&field<BYTE>(stream,0x3c)&&!field<BYTE>(stream,0x3d)) {
                        field<BYTE>(stream,0x3d)=1;LoadingAudio::api.pause(saved.handle,1);
                    }
                }
            }
            }
            release(engine);
        }
    }
};
static void prepare(void* state,const std::wstring& level) {
    outroPlayed=false;defeatPlayed=false;activeLevel.clear();stopVideo();
    // Keep native music paused across old-sample cleanup and file IO; the old
    // WAV stops immediately, and no previous music can resume in this gap.
    TransitionPause transition;
    finish(current.state);
    LevelMusic::stopLevel(LevelMusic::session.state);
    try {
        auto root=ModResources::root();
#ifdef CUSTOM_LOADING_TEST
        if(!rootOverride.empty())root=rootOverride;
#endif
        activeLevel=level; // Survives finish(): victory happens during gameplay.
        if(auto callback=introCallback.load()) {
            struct Hide {
                bool previous=suppressLoadingDraw;
                Hide(){suppressLoadingDraw=true;inIntro=true;}
                ~Hide(){suppressLoadingDraw=previous;inIntro=false;}
            } hide;
            try { callback(root.c_str(),level.c_str()); }
            catch(...) {log("Intro callback failed; continuing ordinary loading.");}
        }
        current.state=state;current.ticket=++serial;
        current.level=level;
        current.assets=loadAssets(root,current.level);
        LevelMusic::selectLevel(state,root,current.level);
        if(!current.assets.sound.empty()&&!audio.play(current.assets.sound))
            log("Cannot play custom loading.wav; keeping stock sound.");
        if(!current.assets.picture.empty()||!current.assets.sound.empty()) {
            std::string message="Level ";
            for(wchar_t c:current.level)message+=static_cast<char>(c);
            message+="; picture=";
            if(current.assets.picture.empty())message+="stock";
            else for(wchar_t c:current.assets.pictureName)message+=static_cast<char>(c);
            message+=current.assets.sound.empty()?"; sound=stock.":"; sound=loading.wav.";
            log(message.c_str());
        }
    } catch(const std::bad_alloc&) { audio.stop();current.assets=Assets{};log("Cannot allocate loading assets; using stock."); }
}
static void begin(void* state) { prepare(state,levelName(field<void*>(state,0x4c))); }
using Init=void(__stdcall*)(void*);
using Tick=bool(__thiscall*)(void*);
using Unary=void(__thiscall*)(void*);
static Init initOriginal;
static Tick tickOriginal;
static Unary exitOriginal,destroyOriginal,drawOriginal;
using SavedConstructor=void*(__stdcall*)(void*,void*,void*);
static SavedConstructor savedConstructorOriginal;
static void* requestOriginal;
static void* saveRequestOriginal;
static void invokeRequest(void* entry,void* app,void* argument) {
    __asm { mov edi,app
        push argument
        call entry }
}
static void __stdcall requestDispatch(void* app,void* level) {
    try { prepare(nullptr,levelName(level));invokeRequest(requestOriginal,app,level); }
    catch(...) { finish(current.state);LevelMusic::stopLevel(LevelMusic::session.state);throw; }
}
static __declspec(naked) void requestHook() {
    __asm { push dword ptr [esp+4]
        push edi
        call requestDispatch
        ret 4 }
}
static void hideUnknownLoad() {
    finish(current.state);LevelMusic::stopLevel(LevelMusic::session.state);
    suppressLoadingDraw=true;
}
static void __stdcall saveRequestDispatch(void* app,void* save) {
    TransitionPause transition(true);hideUnknownLoad();
    try { invokeRequest(saveRequestOriginal,app,save); }
    catch(...) { finish(current.state);LevelMusic::stopLevel(LevelMusic::session.state);throw; }
}
static __declspec(naked) void saveRequestHook() {
    __asm { push dword ptr [esp+4]
        push edi
        call saveRequestDispatch
        ret 4 }
}
static void* __stdcall savedConstructorHook(void* state,void* app,void* save) {
    TransitionPause transition(true);
    if(!suppressLoadingDraw)hideUnknownLoad();
    struct Flag { bool saved=saveConstruction;Flag(){saveConstruction=true;}~Flag(){saveConstruction=saved;} } flag;
    try {
        void* result=savedConstructorOriginal(state,app,save);
        // The native save constructor assigns 4C only AFTER its init call.
        begin(state);return result;
    } catch(...) { finish(current.state);LevelMusic::stopLevel(LevelMusic::session.state);throw; }
}
static void __stdcall initHook(void* state) {
    if(saveConstruction)current.state=state;
    else if(current.ticket&&!current.state&&current.level==levelName(field<void*>(state,0x4c))) {
        current.state=state;LevelMusic::session.state=state;
    } else if(!(current.ticket&&current.state==state))begin(state);
    try { initOriginal(state); }
    catch(...) { finish(state);throw; }
}
static bool __fastcall tickHook(void* state,void*) {
    // This method is shared by loading and ordinary gameplay (including WASD).
    // Native init marks 51; the resource-application tick clears it at 408090.
    // Flag 54 requests a restart whose init runs from within this same tick.
    if(!field<BYTE>(state,0x51)&&!field<BYTE>(state,0x54)) {
        finish(state);LevelMusic::traceState();return tickOriginal(state);
    }
    if(field<BYTE>(state,0x54))begin(state); // Before 4059B0's early reset/draw.
    else if(current.state!=state)begin(state);
    try {
        const bool result=tickOriginal(state);
        if(!field<BYTE>(state,0x51)&&!field<BYTE>(state,0x54))finish(state);
        return result;
    }
    catch(...) { finish(state);throw; }
}
// View lifetime does not define music lifetime. Keep the level's selection
// for native menu/device restoration, until the next level request replaces it.
static void __fastcall exitHook(void* state,void*) { finish(state);exitOriginal(state); }
static void __fastcall destroyHook(void* state,void*) { finish(state);destroyOriginal(state); }
struct ImageFileSystem {
    virtual void addRef(){++references;}
    virtual void dropRef(){if(!--references)delete this;}
    virtual unsigned unused8(){return 0;}
    virtual void** open(void** out,const char* path) {
        if(path&&!_stricmp(path,"loading.tga")) {
            if(auto* file=new(std::nothrow) MemoryFile(bytes)) { *out=file;return out; }
        }
        return method<void**(__thiscall*)(void*,void**,const char*)>(original,0xc)(original,out,path);
    }
    unsigned references=1;
    void* original;
    const std::vector<BYTE>& bytes;
    ImageFileSystem(void* source,const std::vector<BYTE>& value):original(source),bytes(value){retain(original);}
    ~ImageFileSystem(){release(original);}
};
static void clearPicture(void* screen) {
    void* image=field<void*>(screen,8);field<void*>(screen,8)=nullptr;release(image);
}
// Hang guard for in-process video: a frozen game thread in exclusive fullscreen
// locks the whole desktop, so a watcher thread logs where the game thread is
// stuck, writes a small minidump and ends the process after a stall.
static volatile LONG videoBeat;
static void describeAddress(DWORD address,char* out,size_t size) {
    HMODULE module=nullptr;wchar_t name[MAX_PATH]{};
    if(GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(static_cast<uintptr_t>(address)),&module)
        &&GetModuleFileNameW(module,name,MAX_PATH)) {
        const wchar_t* base=wcsrchr(name,L'\\');base=base?base+1:name;char narrow[64]{};
        for(unsigned i=0;base[i]&&i<63;++i)narrow[i]=static_cast<char>(base[i]);
        sprintf_s(out,size,"%s+0x%lx",narrow,static_cast<unsigned long>(address-reinterpret_cast<DWORD>(module)));
    } else sprintf_s(out,size,"0x%08lx",static_cast<unsigned long>(address));
}
struct VideoWatch {
    HANDLE gameThread=nullptr,watcher=nullptr;DWORD gameId=0;volatile LONG stop=0;
    static DWORD WINAPI run(void* value) {
        auto* self=static_cast<VideoWatch*>(value);LONG last=videoBeat;unsigned stalled=0;
        while(!self->stop) {
            Sleep(250);
            const LONG now=videoBeat;
            if(now!=last) {last=now;stalled=0;continue;}
            if(++stalled<12)continue; // 3 seconds without a heartbeat
            log("HANG GUARD: game thread stopped responding during the cutscene; capturing state.");
            if(SuspendThread(self->gameThread)!=static_cast<DWORD>(-1)) {
                CONTEXT context{};context.ContextFlags=CONTEXT_CONTROL|CONTEXT_INTEGER;
                if(GetThreadContext(self->gameThread,&context)) {
                    char text[200]{},where[120]{};describeAddress(context.Eip,where,sizeof(where));
                    sprintf_s(text,"HANG GUARD: eip=%s esp=%08lx ebp=%08lx.",where,context.Esp,context.Ebp);log(text);
                    std::string chain;auto* stack=reinterpret_cast<const DWORD*>(context.Esp);
                    for(unsigned i=0;i<512&&chain.size()<2400;++i) {
                        DWORD v=0;SIZE_T got=0;
                        if(!ReadProcessMemory(GetCurrentProcess(),stack+i,&v,4,&got)||got!=4)break;
                        MEMORY_BASIC_INFORMATION info{};
                        if(!VirtualQuery(reinterpret_cast<void*>(static_cast<uintptr_t>(v)),&info,sizeof(info))
                            ||!(info.Protect&(PAGE_EXECUTE|PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))
                            ||info.State!=MEM_COMMIT)continue;
                        char one[120]{};describeAddress(v,one,sizeof(one));chain+=one;chain+=" ";
                        if(chain.size()>=200&&chain.size()%200<20){log(("HANG GUARD stack: "+chain).c_str());chain.clear();}
                    }
                    if(!chain.empty())log(("HANG GUARD stack: "+chain).c_str());
                }
            }
            wchar_t temp[MAX_PATH]{};GetTempPathW(MAX_PATH,temp);
            const std::wstring dump=std::wstring(temp)+L"nfh_cutscene_hang.dmp";
            HANDLE file=CreateFileW(dump.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,0,nullptr);
            if(file!=INVALID_HANDLE_VALUE) {
                MiniDumpWriteDump(GetCurrentProcess(),GetCurrentProcessId(),file,MiniDumpNormal,nullptr,nullptr,nullptr);CloseHandle(file);
                log("HANG GUARD: minidump written to %TEMP%\\nfh_cutscene_hang.dmp.");
            }
            log("HANG GUARD: ending the frozen game process so the desktop is released.");
            TerminateProcess(GetCurrentProcess(),3);
        }
        return 0;
    }
    VideoWatch() {
        gameId=GetCurrentThreadId();videoBeat=0;
        DuplicateHandle(GetCurrentProcess(),GetCurrentThread(),GetCurrentProcess(),&gameThread,THREAD_SUSPEND_RESUME|THREAD_GET_CONTEXT|THREAD_QUERY_INFORMATION,FALSE,0);
        if(gameThread)watcher=CreateThread(nullptr,0,&VideoWatch::run,this,0,nullptr);
    }
    ~VideoWatch() {
        stop=1;if(watcher){WaitForSingleObject(watcher,2000);CloseHandle(watcher);}
        if(gameThread)CloseHandle(gameThread);
    }
};
// Runs on the game thread inside the first loading-screen draw: each frame the
// source supplies is a TGA served as "loading.tga" to one ordinary draw. The
// bar and caption elements are left out while the clip plays.
static void playVideo(void* screen) {
    const VideoSession session=video;
    VideoWatch watch;
    void*& filesystem=field<void*>(screen,0xc);
    void* const bar=field<void*>(screen,0x18);void* const caption=field<void*>(screen,0x20);
    field<void*>(screen,0x18)=nullptr;field<void*>(screen,0x20)=nullptr;
    // The proxy file system borrows this buffer. It outlives the call, so a proxy
    // the engine happened to keep can only ever read an emptied buffer.
    static thread_local std::vector<BYTE> frame;
    unsigned shown=0;const ULONGLONG begin=GetTickCount64();
    log("Cutscene video: playing inside the loading screen.");
    try {
        for(;;) {
            const BYTE* data=nullptr;size_t size=0;
            InterlockedIncrement(&videoBeat);
            const int status=session.provider(&data,&size);
            if(status==2)break;
            if(status!=1) { Sleep(1);continue; }
            if(!data||size<18||size>(64u<<20))break;
            if(shown<3||shown%50==0)logf("Cutscene video: frame %u received (%zu bytes).",shown,size);
            frame.assign(data,data+size);
            clearPicture(screen);
            auto* proxy=new(std::nothrow) ImageFileSystem(filesystem,frame);
            if(!proxy)break;
            void* const original=filesystem;filesystem=proxy;
            try { drawOriginal(screen); }
            catch(...) { filesystem=original;proxy->dropRef();throw; }
            filesystem=original;proxy->dropRef();++shown;InterlockedIncrement(&videoBeat);
            if(shown<=3)logf("Cutscene video: frame %u drawn.",shown);
        }
    } catch(...) { log("Cutscene video: draw failed; continuing ordinary loading."); }
    log("Cutscene video: loop ended; releasing picture.");
    clearPicture(screen);
    frame.clear();frame.shrink_to_fit();
    field<void*>(screen,0x18)=bar;field<void*>(screen,0x20)=caption;
    lastTicket=0;
    log("Cutscene video: stopping source.");
    stopVideo();
    logf("Cutscene video: finished, %u frames drawn in %llu ms.",shown,GetTickCount64()-begin);
}
static void __fastcall drawHook(void* screen,void*) {
    if(suppressLoadingDraw)return;
    if(video.provider&&screen)playVideo(screen);
    const bool active=current.ticket!=0;
    if(active)audio.update();
    const uint64_t ticket=active?current.ticket:0;
    if(screen!=lastScreen) { lastScreen=screen;lastTicket=0; }
    if(ticket!=lastTicket) { clearPicture(screen);lastTicket=ticket; }
    const auto& picture=current.assets.picture;
    if(!active||picture.empty()) { drawOriginal(screen);return; }
    void*& filesystem=field<void*>(screen,0xc);
    auto* proxy=new(std::nothrow) ImageFileSystem(filesystem,picture);
    if(!proxy) { drawOriginal(screen);return; }
    struct Restore {
        void*& slot;void* original;ImageFileSystem* proxy;
        ~Restore(){slot=original;proxy->dropRef();}
    } restore{filesystem,filesystem,proxy};
    filesystem=proxy;
    drawOriginal(screen);
}
static bool install(BYTE* game,BYTE* gfx) {
    auto exitSlot=reinterpret_cast<void**>(game+P->exitSlot);
    auto baseExitSlot=reinterpret_cast<void**>(game+P->baseExitSlot);
    if(*exitSlot!=game+P->exitFunction||*baseExitSlot!=game+P->exitFunction)return false;
    NativeHook entries[]={
        {game+P->init.rva,reinterpret_cast<void*>(&initHook),reinterpret_cast<DWORD>(game+P->init.handler)},
        {game+P->tick.rva,reinterpret_cast<void*>(&tickHook),reinterpret_cast<DWORD>(game+P->tick.handler)},
        {game+P->destroy.rva,reinterpret_cast<void*>(&destroyHook),reinterpret_cast<DWORD>(game+P->destroy.handler)},
        {gfx+P->draw.rva,reinterpret_cast<void*>(&drawHook),reinterpret_cast<DWORD>(gfx+P->draw.handler),nullptr,0,6},
        {game+P->request.rva,reinterpret_cast<void*>(&requestHook),reinterpret_cast<DWORD>(game+P->request.handler)},
        {game+P->saveRequest.rva,reinterpret_cast<void*>(&saveRequestHook),reinterpret_cast<DWORD>(game+P->saveRequest.handler)},
        {game+P->savedConstructor.rva,reinterpret_cast<void*>(&savedConstructorHook),reinterpret_cast<DWORD>(game+P->savedConstructor.handler)},
        {game+P->endEvent.rva,reinterpret_cast<void*>(&endEventHook),reinterpret_cast<DWORD>(game+P->endEvent.handler)}
    };
    NativeHooks hooks;
    if(!hooks.prepare(entries,_countof(entries))) { hooks.discard();return false; }
    initOriginal=reinterpret_cast<Init>(entries[0].original);
    tickOriginal=reinterpret_cast<Tick>(entries[1].original);
    destroyOriginal=reinterpret_cast<Unary>(entries[2].original);
    drawOriginal=reinterpret_cast<Unary>(entries[3].original);
    requestOriginal=entries[4].original;
    saveRequestOriginal=entries[5].original;
    savedConstructorOriginal=reinterpret_cast<SavedConstructor>(entries[6].original);
    endEventOriginal=reinterpret_cast<EndEvent>(entries[7].original);
    DWORD protection=0;
    if(!VirtualProtect(exitSlot,0x58,PAGE_READWRITE,&protection)) { hooks.discard();return false; }
    const bool ready=hooks.install();
    if(ready) {
        exitOriginal=reinterpret_cast<Unary>(*exitSlot);
        InterlockedExchangePointer(exitSlot,reinterpret_cast<void*>(&exitHook));
        InterlockedExchangePointer(baseExitSlot,reinterpret_cast<void*>(&exitHook));
    } else hooks.discard();
    DWORD ignored;VirtualProtect(exitSlot,0x58,protection,&ignored);
    hooksInstalled=ready;return ready;
}
}
namespace CustomLoading {
// Installs every hook of this module. Used by ModInit and by the script engine, which embeds it.
static bool startup() {
    static LONG started;
    if(InterlockedCompareExchange(&started,1,0))return false;
    HMODULE gfx=GetModuleHandleW(L"GFXEngine.dll");
    const HostGuard::Build build=HostGuard::exeBuild(HostGuard::path(nullptr));
    if(build==HostGuard::Build::None||HostGuard::engineBuild(gfx,build)!=build) {
        log("REFUSED: unsupported executable or graphics engine.");return false;
    }
    P=build==HostGuard::Build::B84?&profile84:&profile78;
    if(!install(reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr)),reinterpret_cast<BYTE*>(gfx))) {
        log("REFUSED: loading hooks differ or could not be installed.");return false;
    }
    HMODULE sound=GetModuleHandleW(L"SFXEngine.dll");
    if(!LoadingAudio::configure(sound)||!installPause(reinterpret_cast<BYTE*>(sound))) {
        LoadingAudio::engineSlot=nullptr;
        log("Sound engine is unsupported; custom pictures remain available.");
    } else if(!LevelMusic::configure(reinterpret_cast<BYTE*>(sound)))
        log("Music stream hook is unavailable; using stock gameplay music.");
    log("Per-level loading, music and victory cutscene hooks installed; music diagnostics revision 4.");
    return true;
}
}
#if !defined(CUSTOM_LOADING_TEST)&&!defined(CUSTOM_LOADING_EMBED)
extern "C" BOOL __cdecl CustomLoadingRegisterIntro(CustomLoading::IntroCallback callback) {
    return CustomLoading::registerIntro(callback)?TRUE:FALSE;
}
extern "C" BOOL __cdecl CustomLoadingRegisterOutro(CustomLoading::IntroCallback callback) {
    return CustomLoading::registerOutro(callback)?TRUE:FALSE;
}
extern "C" BOOL __cdecl CustomLoadingPlayVideo(CustomLoading::VideoProvider provider,CustomLoading::VideoStop stop) {
    return CustomLoading::beginVideo(provider,stop)?TRUE:FALSE;
}
extern "C" void __cdecl ModInit() {
    HMODULE pinned;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&ModInit),&pinned))return;
    CustomLoading::startup();
}
BOOL APIENTRY DllMain(HMODULE,DWORD,LPVOID){return TRUE;}
#endif

#pragma once
// Included inside CustomLoading after LoadingAudio and the native helpers.
// Keep the game's filenames, stream slots, volume, timing and tempo changes.
// Only Miles' file contents are replaced, through a private WAV stream name.
namespace LevelMusic {
using Bytes=std::shared_ptr<const std::vector<BYTE>>;
using OpenStream=void*(__stdcall*)(void*,const char*,int);
static OpenStream openOriginal;
static BYTE* soundImage;
static std::mutex filesMutex;
static uint64_t fileSerial;
static std::map<std::string,Bytes> pendingFiles;
// Serialize level retirement with complete device rebuilds, including the
// native assignment of handles after openHook returns. Fade workers never
// take this mutex, so shutdown can join them without holding the engine CS.
static std::recursive_mutex lifetimeMutex;
// Fade workers must never wait for the engine CS: native fade/reset can join
// them while holding it. This separate gate protects only handle replacement
// and their otherwise unlocked status/volume accessors.
static std::recursive_mutex rebindMutex;
struct FileSystem {
    virtual void addRef(){InterlockedIncrement(&references);}
    virtual void dropRef(){if(!InterlockedDecrement(&references))delete this;}
    virtual void** stream(void** out,const char* path) {
        Bytes bytes;
        if(path) {
            std::lock_guard<std::mutex> lock(filesMutex);
            const auto found=pendingFiles.find(path);
            if(found!=pendingFiles.end())bytes=found->second;
        }
        if(bytes) {
            *out=new(std::nothrow) MemoryFile(std::move(bytes));return out;
        }
        return method<void**(__thiscall*)(void*,void**,const char*)>(original,8)(original,out,path);
    }
    virtual void** graphics(void** out,const char* path){return forward(out,path,0xc);}
    virtual void** sound(void** out,const char* path){return forward(out,path,0x10);}
    virtual void** xml(void** out,const char* path){return forward(out,path,0x14);}
    volatile LONG references=1;
    void* original;
    explicit FileSystem(void* value):original(value){retain(original);}
    ~FileSystem(){release(original);}
    void** forward(void** out,const char* path,size_t slot) {
        return method<void**(__thiscall*)(void*,void**,const char*)>(original,slot)(original,out,path);
    }
};
static bool attachFiles(void* engine) {
    void*& fs=field<void*>(engine,0x48);if(!fs)return false;
    static const void* table=[](){FileSystem sample(nullptr);return field<void*>(&sample,0);}();
    if(field<void*>(fs,0)==table)return true;
    auto* proxy=new(std::nothrow) FileSystem(fs);if(!proxy)return false;
    void* old=fs;fs=proxy;release(old);return true;
}
static std::string track(const char* path) {
    if(!path)return {};
    std::string name;
    for(size_t i=0;path[i];++i) {
        if(i>=80)return {};
        char c=path[i];if(c=='\\')c='/';if(c>='A'&&c<='Z')c+=32;name+=c;
    }
    if(name.compare(0,12,"music/ingame"))return {};
    const auto dot=name.rfind('.');
    if(dot==name.npos||(name.substr(dot)!=".mp3"&&name.substr(dot)!=".wav"))return {};
    name=name.substr(6,dot-6);
    size_t i=6;
    if(i==name.size()||name[i]<'0'||name[i]>'9')return {};
    while(i<name.size()&&name[i]>='0'&&name[i]<='9')++i;
    if(i<name.size()&&name.substr(i)!="_normal"&&name.substr(i)!="_fast"&&name.substr(i)!="_slow")return {};
    return name;
}
struct LevelFiles {
    std::wstring folder;
    std::mutex cacheMutex;
    std::atomic<bool> customOpened{false};
    struct Cached { std::weak_ptr<const std::vector<BYTE>> bytes;bool missing=false; };
    std::map<std::string,Cached> cache;
    explicit LevelFiles(std::wstring value):folder(std::move(value)){}
    Bytes file(const std::string& name) {
        const auto found=cache.find(name);
        if(found!=cache.end()) {
            if(found->second.missing)return {};
            if(auto bytes=found->second.bytes.lock())return bytes;
        }
        std::wstring wide;for(char c:name)wide+=static_cast<wchar_t>(c);
        auto bytes=readAsset(folder+L"\\"+wide+L".wav");
        Bytes result;
        BYTE info[128]{};
        if(validWav(bytes)&&LoadingAudio::api.waveInfo&&LoadingAudio::api.waveInfo(bytes.data(),info))
            result=std::make_shared<const std::vector<BYTE>>(std::move(bytes));
        logf("Music candidate: %s.wav result=%s bytes=%zu.",name.c_str(),
            result?"PCM accepted":bytes.empty()?"absent/empty/unreadable or over 64 MiB":"invalid/unsupported WAV",result?result->size():bytes.size());
        cache.insert_or_assign(name,Cached{result,!result});return result;
    }
    Bytes select(const std::string& name) {
        std::lock_guard<std::mutex> lock(cacheMutex);
        if(folder.empty())return {};
        if(auto bytes=file(name))return bytes;
        const auto underscore=name.find('_');
        if(underscore!=name.npos)if(auto bytes=file(name.substr(0,underscore)))return bytes;
        return file("ingame");
    }
};
// Device reset and menu restoration can reopen a CStream on a sound worker,
// after the original play/fade scope has returned. Publish the level's files
// independently of the requesting thread and retain them through each open.
static std::shared_ptr<LevelFiles> selectedFiles;
struct Session {
    void* state=nullptr;
    void* engine=nullptr;
    uint64_t generation=0;
    struct Slot { uint64_t generation=0;bool custom=false; };
    std::array<Slot,256> slots{};
    Bytes select(const std::string& name) {
        auto files=std::atomic_load(&selectedFiles);return files?files->select(name):Bytes{};
    }
};
static thread_local Session session;
static thread_local uint64_t generation;
struct Request {
    const char* path;
    Bytes bytes;
    bool attempted=false,custom=false;
};
static thread_local Request* request;
struct Scope {
    Request* saved=request;
    explicit Scope(Request& value){request=&value;}
    ~Scope(){request=saved;}
};
static void* __stdcall openHook(void* driver,const char* path,int memory) {
    if(!path)return openOriginal(driver,path,memory);
    Request* active=request&&request->path&&!strcmp(request->path,path)?request:nullptr;
    if(active)active->attempted=true;
    try {
        void* engine=LoadingAudio::engineSlot?*LoadingAudio::engineSlot:nullptr;
        if(!engine)return openOriginal(driver,path,memory);
        LoadingAudio::Lock engineLock(engine);
        auto files=std::atomic_load(&selectedFiles);
        Bytes bytes=active?active->bytes:Bytes{};
        if(!active&&files) {const auto name=track(path);if(!name.empty())bytes=files->select(name);}
        if(!bytes) {
            void* stream=openOriginal(driver,path,memory);
            if(!_strnicmp(path,"music/",6))logf("Music open: thread=%lu path=%s source=stock handle=%p pause=%u ready=%u.",
                GetCurrentThreadId(),path,stream,field<unsigned>(engine,0x84),unsigned(field<BYTE>(engine,0x54)));
            return stream;
        }
        // Native device reset temporarily clears 54 while reopening valid
        // CStreams. Its initialized filesystem/mutex still have to be used.
        if(!attachFiles(engine))return openOriginal(driver,path,memory);
        std::string name;
        {
            std::lock_guard<std::mutex> lock(filesMutex);
            name="__modloader_ingame_"+std::to_string(++fileSerial)+".wav";
            pendingFiles.emplace(name,std::move(bytes));
        }
        struct Remove {
            const std::string& name;
            ~Remove(){std::lock_guard<std::mutex> lock(filesMutex);pendingFiles.erase(name);}
        } remove{name};
        if(void* stream=openOriginal(driver,name.c_str(),memory)) {
            if(active)active->custom=true;
            if(files)files->customOpened=true;
            logf("Music open: thread=%lu path=%s source=level WAV handle=%p request=%u pause=%u ready=%u.",
                GetCurrentThreadId(),path,stream,unsigned(active!=nullptr),field<unsigned>(engine,0x84),unsigned(field<BYTE>(engine,0x54)));
            return stream;
        }
        const auto error=reinterpret_cast<const char*(__stdcall*)()>(GetProcAddress(GetModuleHandleW(L"mss32.dll"),"_AIL_last_error@0"));
        logf("Music WAV open failed: thread=%lu path=%s Miles=%s; using stock.",GetCurrentThreadId(),path,error?error():"unknown");
    } catch(const std::bad_alloc&) { log("Cannot allocate custom music stream; using the original track."); }
    return openOriginal(driver,path,memory);
}
static void selectLevel(void* state,const std::wstring& root,const std::wstring& level) {
    std::lock_guard<std::recursive_mutex> lock(lifetimeMutex);
    // Existing stream Files own their bytes independently of this cache.
    session.state=state;session.generation=++generation;
    auto files=ModStorage::levelName(level)&&!root.empty()?std::make_shared<LevelFiles>(root+L"\\"+level):nullptr;
    if(ModLog::enabled()) {
        char folder[1600]{};
        const wchar_t* path=files?files->folder.c_str():L"<no valid level>";
        if(!WideCharToMultiByte(CP_UTF8,0,path,-1,folder,_countof(folder),nullptr,nullptr))strcpy_s(folder,"<path too long>");
        logf("Music selection: thread=%lu state=%p generation=%llu folder=%s.",GetCurrentThreadId(),state,session.generation,folder);
    }
    void* engine=LoadingAudio::engineSlot?*LoadingAudio::engineSlot:nullptr;
    if(!engine) {std::atomic_store(&selectedFiles,std::move(files));return;}
    LoadingAudio::Lock engineLock(engine);
    auto previousFiles=std::atomic_exchange(&selectedFiles,files);
    if(!files||!openOriginal||!soundImage||!field<BYTE>(engine,0x54))return;
    BYTE* first=nullptr;unsigned count=0;if(!LoadingAudio::records(engine,first,count))return;
    if(session.engine!=engine) {session.engine=engine;session.slots={};}
    for(unsigned i=0;i<count;++i) {
        BYTE* record=first+i*0x4c;
        // A jingle can disable pending background streams. Its callback must
        // retain control of when those streams become enabled and start.
        if(!field<BYTE>(record,0x3c))continue;
        const unsigned size=field<unsigned>(record,0x1c);if(!size||size>80)continue;
        const char* text=field<unsigned>(record,0x20)<16?reinterpret_cast<char*>(record+0xc):field<char*>(record,0xc);
        if(!text)continue;
        const std::string path(text,size),name=track(path.c_str());if(name.empty())continue;
        auto bytes=files->select(name);
        if(!bytes&&!(previousFiles&&previousFiles->customOpened))continue;
        if(!attachFiles(engine))continue;
        std::lock_guard<std::recursive_mutex> rebind(rebindMutex);
        // Saved-state construction starts music before it supplies the level
        // name. Rebind that already-open stock stream when the name is known;
        // waiting for another play request would leave native dedup in place.
        const bool paused=field<BYTE>(record,0x3d)||field<unsigned>(engine,0x84);
        const bool playing=field<BYTE>(record,0x3e)||!field<void*>(record,4);
        void* callback=field<void*>(record,0x44);
        Request value{path.c_str(),std::move(bytes)};Scope scope(value);
        auto enable=reinterpret_cast<void(__thiscall*)(void*,bool)>(soundImage+P->enable);
        enable(record,false);
        const int position=field<int>(record,0x40);
        enable(record,true);
        if(void* handle=field<void*>(record,4)) {
            if(playing) {
                void* start=soundImage+P->start;
                __asm { mov esi,record
                    call start }
                // Miles start resets the cursor. Seek after it, including for
                // real streams (the lightweight output fixture does not).
                reinterpret_cast<void(__stdcall*)(void*,int)>(*reinterpret_cast<void**>(soundImage+0x13178))(handle,position);
            }
            if(callback)reinterpret_cast<void*(__stdcall*)(void*,void*)>(*reinterpret_cast<void**>(soundImage+0x1319c))(handle,callback);
            if(paused) {field<BYTE>(record,0x3d)=1;LoadingAudio::api.pause(handle,1);}
        }
        session.engine=engine;session.slots[i]={session.generation,value.custom};
        logf("Music rebound after level selection: slot=%u path=%s custom=%u paused=%u.",i,path.c_str(),unsigned(value.custom),unsigned(paused));
    }
}
using Play=bool(__thiscall*)(void*,const char*,unsigned,int);
static bool play(Play original,void* engine,const char* path,unsigned slot,int loops) {
    std::lock_guard<std::recursive_mutex> lifetime(lifetimeMutex);
    if(!openOriginal||!field<BYTE>(engine,0x54))return original(engine,path,slot,loops);
    if(session.engine!=engine) { session.engine=engine;session.slots={}; }
    std::string name;
    try { name=track(path); }
    catch(const std::bad_alloc&) { return original(engine,path,slot,loops); }
    if(name.empty()||slot>=session.slots.size()) {
        if(slot<session.slots.size())session.slots[slot]={};
        return original(engine,path,slot,loops);
    }
    Bytes bytes;
    try { bytes=session.select(name); }
    catch(const std::bad_alloc&) { log("Cannot allocate ingame WAV; using the original track."); }
    LoadingAudio::Lock lock(engine);
    auto& old=session.slots[slot];
    if(old.generation!=session.generation&&(bytes||old.custom)) {
        method<void(__thiscall*)(void*,int)>(engine,0x30)(engine,static_cast<int>(slot));
        old={};
    }
    if(bytes&&!attachFiles(engine))bytes.reset();
    Request value{path,std::move(bytes)};Scope scope(value);
    const bool result=original(engine,path,slot,loops);
    old={session.generation,value.attempted?value.custom:old.custom};
    logf("Music play: thread=%lu path=%s slot=%u loops=%d result=%u openCalled=%u custom=%u pause=%u.",
        GetCurrentThreadId(),path,slot,loops,unsigned(result),unsigned(value.attempted),unsigned(old.custom),field<unsigned>(engine,0x84));
    return result;
}
using Fade=int(__thiscall*)(void*,const char*,unsigned,unsigned,int,int);
static int fade(Fade original,void* engine,const char* path,unsigned fadeOut,unsigned fadeIn,int position,int loops) {
    std::lock_guard<std::recursive_mutex> lifetime(lifetimeMutex);
    if(!openOriginal||!field<BYTE>(engine,0x54))return original(engine,path,fadeOut,fadeIn,position,loops);
    if(session.engine!=engine) { session.engine=engine;session.slots={}; }
    Bytes bytes;std::string name;
    try { name=track(path);if(!name.empty())bytes=session.select(name); }
    catch(const std::bad_alloc&) { log("Cannot allocate crossfade WAV; using the original track."); }
    LoadingAudio::Lock lock(engine);
    if(bytes&&!attachFiles(engine))bytes.reset();
    Request value{path,std::move(bytes)};Scope scope(value);
    // Native crossfades choose their own destination slot and can open a
    // CStream directly, bypassing playMusic. Keep this scope around both paths.
    const int result=original(engine,path,fadeOut,fadeIn,position,loops);
    logf("Music fade: thread=%lu path=%s slot=%d seek=%d loops=%d openCalled=%u custom=%u pause=%u.",
        GetCurrentThreadId(),path?path:"<null>",result,position,loops,unsigned(value.attempted),unsigned(value.custom),field<unsigned>(engine,0x84));
    if(result>=0&&static_cast<unsigned>(result)<session.slots.size()) {
        auto& slot=session.slots[static_cast<unsigned>(result)];
        slot={session.generation,value.attempted?value.custom:!name.empty()&&slot.custom};
    }
    return result;
}
using Reset=void(__thiscall*)(void*,void*,unsigned,unsigned);
static void reset(Reset original,void* engine,void* fs,unsigned rate,unsigned option) {
    std::lock_guard<std::recursive_mutex> lock(lifetimeMutex);
    original(engine,fs,rate,option);
}
static void stopLevel(void* state) {
    std::lock_guard<std::recursive_mutex> lifetime(lifetimeMutex);
    if(session.state!=state)return;
    logf("Music retirement: thread=%lu state=%p generation=%llu.",GetCurrentThreadId(),state,session.generation);
    void* engine=LoadingAudio::engineSlot?*LoadingAudio::engineSlot:nullptr;
    if(engine) {
        LoadingAudio::Lock lock(engine);
        auto files=std::atomic_exchange(&selectedFiles,std::shared_ptr<LevelFiles>{});session.state=nullptr;
        BYTE* first=nullptr;unsigned count=0;
        if(files&&files->customOpened&&LoadingAudio::records(engine,first,count))for(unsigned i=0;i<count;++i) {
            BYTE* record=first+i*0x4c;const auto size=field<unsigned>(record,0x1c);
            if(!size||size>80)continue;
            const char* path=field<unsigned>(record,0x20)<16?reinterpret_cast<char*>(record+0xc):field<char*>(record,0xc);
            try {
                if(path&&!track(std::string(path,size).c_str()).empty())
                    method<void(__thiscall*)(void*,int)>(engine,0x30)(engine,static_cast<int>(i));
            } catch(const std::bad_alloc&) {log("Cannot inspect music filename during level change.");}
        }
        session.slots={};
    } else {std::atomic_store(&selectedFiles,std::shared_ptr<LevelFiles>{});session.state=nullptr;session.slots={};}
}
static void traceState() {
    if(!ModLog::enabled())return;
    static thread_local DWORD previous;
    const DWORD now=GetTickCount();if(now-previous<3000)return;previous=now;
    std::lock_guard<std::recursive_mutex> lifetime(lifetimeMutex);
    void* engine=LoadingAudio::engineSlot?*LoadingAudio::engineSlot:nullptr;
    if(!engine)return;
    LoadingAudio::Lock lock(engine);
    BYTE* first=nullptr;unsigned count=0;
    if(!LoadingAudio::records(engine,first,count))return;
    logf("Music state: thread=%lu pause=%u ready=%u master=%.3f.",GetCurrentThreadId(),
        field<unsigned>(engine,0x84),unsigned(field<BYTE>(engine,0x54)),double(field<float>(engine,0x50)));
    for(unsigned i=0;i<count;++i) {
        BYTE* record=first+i*0x4c;
        const unsigned size=field<unsigned>(record,0x1c);if(!size||size>80)continue;
        const char* path=field<unsigned>(record,0x20)<16?reinterpret_cast<char*>(record+0xc):field<char*>(record,0xc);
        logf("Music slot: index=%u handle=%p volume=%.3f enabled=%u paused=%u loops=%d path=%.*s.",
            i,field<void*>(record,4),double(field<float>(record,0x24)),unsigned(field<BYTE>(record,0x3c)),
            unsigned(field<BYTE>(record,0x3d)),field<int>(record,0x30),static_cast<int>(size),path?path:"<null>");
    }
}
static bool configure(BYTE* sound) {
    HMODULE miles=GetModuleHandleW(L"mss32.dll");
    auto expected=miles?reinterpret_cast<OpenStream>(GetProcAddress(miles,"_AIL_open_stream@12")):nullptr;
    auto slot=reinterpret_cast<void**>(sound+0x13170);
    if(!expected||*slot!=reinterpret_cast<void*>(expected))return false;
    DWORD protection=0;
    if(!VirtualProtect(slot,4,PAGE_READWRITE,&protection))return false;
    openOriginal=expected;
    soundImage=sound;
    InterlockedExchangePointer(slot,reinterpret_cast<void*>(&openHook));
    DWORD ignored;VirtualProtect(slot,4,protection,&ignored);return true;
}
}

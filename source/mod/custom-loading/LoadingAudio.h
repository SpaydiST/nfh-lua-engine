#pragma once
// Included after the native ref/field helpers in CustomLoading.cpp.
// Use a separate Miles sample on the game's existing digital driver. It does
// not consume a native music slot or change the global Miles file callbacks.
struct LoadingAudio {
    using Allocate=void*(__stdcall*)(void*);
    using File=int(__stdcall*)(void*,const void*,int);
    using Unary=void(__stdcall*)(void*);
    using Loop=void(__stdcall*)(void*,int);
    using Volume=void(__stdcall*)(void*,float,float);
    using Pause=void(__stdcall*)(void*,int);
    using WaveInfo=int(__stdcall*)(const void*,void*);
    struct Api {
        Allocate allocate=nullptr;File file=nullptr;Unary start=nullptr,end=nullptr,release=nullptr,halt=nullptr,resume=nullptr;
        Loop loop=nullptr;Volume volume=nullptr;Pause pause=nullptr;WaveInfo waveInfo=nullptr;
    };
    struct Paused { unsigned index;void* handle; };
    static inline Api api;
    static inline void** engineSlot;
    void* engine=nullptr;
    void* sample=nullptr;
    bool ownsPause=false;
    bool started=false,halted=false;
    std::vector<Paused> paused;
    LoadingAudio()=default;
    LoadingAudio(const LoadingAudio&)=delete;
    LoadingAudio& operator=(const LoadingAudio&)=delete;
    ~LoadingAudio(){stop();}
    struct Lock {
        CRITICAL_SECTION* section;
        explicit Lock(void* engine):section(field<CRITICAL_SECTION*>(engine,0x58)){EnterCriticalSection(section);}
        ~Lock(){LeaveCriticalSection(section);}
    };
    static bool records(void* engine,BYTE*& first,unsigned& count) {
        first=field<BYTE*>(engine,0xc);BYTE* last=field<BYTE*>(engine,0x10);
        const auto begin=reinterpret_cast<uintptr_t>(first),end=reinterpret_cast<uintptr_t>(last);
        if(!begin||end<begin||(end-begin)%0x4c||(end-begin)/0x4c>256)return false;
        count=static_cast<unsigned>((end-begin)/0x4c);return true;
    }
    static bool configure(HMODULE module) {
        if(!module)return false;
        const auto bytes=HostGuard::read(HostGuard::path(module));
        if(bytes.empty()||!(HostGuard::hash(bytes.data(),static_cast<DWORD>(bytes.size()),
                "925439dad84b41527c20b72f947c207831f159eee9d9daa96d633def8d45a913")
            ||HostGuard::hash(bytes.data(),static_cast<DWORD>(bytes.size()),
                "c082057df38619863408690714eb79cadf640cde0a34b0e5125cf503b9b4f535")
            ||HostGuard::hash(bytes.data(),static_cast<DWORD>(bytes.size()),P->soundSha)))return false;
        HMODULE miles=GetModuleHandleW(L"mss32.dll");if(!miles)return false;
        Api found;
        found.allocate=reinterpret_cast<Allocate>(GetProcAddress(miles,"_AIL_allocate_sample_handle@4"));
        found.file=reinterpret_cast<File>(GetProcAddress(miles,"_AIL_set_sample_file@12"));
        found.start=reinterpret_cast<Unary>(GetProcAddress(miles,"_AIL_start_sample@4"));
        found.end=reinterpret_cast<Unary>(GetProcAddress(miles,"_AIL_end_sample@4"));
        found.release=reinterpret_cast<Unary>(GetProcAddress(miles,"_AIL_release_sample_handle@4"));
        found.halt=reinterpret_cast<Unary>(GetProcAddress(miles,"_AIL_stop_sample@4"));
        found.resume=reinterpret_cast<Unary>(GetProcAddress(miles,"_AIL_resume_sample@4"));
        found.loop=reinterpret_cast<Loop>(GetProcAddress(miles,"_AIL_set_sample_loop_count@8"));
        found.volume=reinterpret_cast<Volume>(GetProcAddress(miles,"_AIL_set_sample_volume_levels@12"));
        found.pause=reinterpret_cast<Pause>(GetProcAddress(miles,"_AIL_pause_stream@8"));
        found.waveInfo=reinterpret_cast<WaveInfo>(GetProcAddress(miles,"_AIL_WAV_info@8"));
        if(!found.allocate||!found.file||!found.start||!found.end||!found.release||!found.halt||!found.resume
            ||!found.loop||!found.volume||!found.pause||!found.waveInfo)return false;
        api=found;engineSlot=reinterpret_cast<void**>(reinterpret_cast<BYTE*>(module)+0x184c8);
        return true;
    }
    bool play(const std::vector<BYTE>& bytes,int loops=0) {
        stop();
        if(bytes.empty()||!engineSlot||!*engineSlot||!field<BYTE>(*engineSlot,0x54))return false;
        BYTE info[128]{};if(!api.waveInfo(bytes.data(),info))return false;
        void* selected=*engineSlot;
        retain(selected);engine=selected;
        const bool ready=[&]() {
        Lock lock(engine);BYTE* first=nullptr;unsigned count=0;
        if(!records(engine,first,count)||field<unsigned>(engine,0x84)>=0x7fffffff)return false;
        // Reserve before pausing any track so allocation failure leaves music untouched.
        paused.reserve(count);
        void* driver=nullptr;
        for(unsigned i=0;i<count&&!driver;++i)driver=field<void*>(first+i*0x4c,0x38);
        if(!driver)return false;
        sample=api.allocate(driver);if(!sample)return false;
        if(!api.file(sample,bytes.data(),0)) { api.release(sample);sample=nullptr;return false; }
        const float volume=method<float(__thiscall*)(void*)>(engine,0x40)(engine);
        api.volume(sample,volume,volume);api.loop(sample,loops);
        if(!field<unsigned>(engine,0x84))for(unsigned i=0;i<count;++i) {
            BYTE* stream=first+i*0x4c;
            if(field<void*>(stream,4)&&field<BYTE>(stream,0x3c)&&field<BYTE>(stream,0x3d))
                paused.push_back({i,field<void*>(stream,4)});
        }
        // Acquire an ordinary native pause. Its counter and reconciliation
        // cover both music streams and the game's sound-effect sample array.
        method<void(__thiscall*)(void*,bool)>(engine,0x5c)(engine,true);ownsPause=true;
        update();return true;
        }();
        if(!ready)stop();
        return ready;
    }
    void update() {
        if(!engine||!sample||!ownsPause)return;
        Lock lock(engine);
        if(field<unsigned>(engine,0x84)>1) {
            if(started&&!halted) { api.halt(sample);halted=true; }
        } else if(!started) { api.start(sample);started=true; }
        else if(halted) { api.resume(sample);halted=false; }
        pauseMusic(engine);
    }
    static void pauseMusic(void* engine) {
        BYTE* first=nullptr;unsigned count=0;
        if(records(engine,first,count))for(unsigned i=0;i<count;++i) {
            BYTE* stream=first+i*0x4c;
            if(field<void*>(stream,4)&&field<BYTE>(stream,0x3c)&&!field<BYTE>(stream,0x3d)) {
                field<BYTE>(stream,0x3d)=1;api.pause(field<void*>(stream,4),1);
            }
        }
    }
    void stop() {
        if(!engine)return;
        {
            Lock lock(engine);
            if(sample) { api.end(sample);api.release(sample);sample=nullptr; }
            started=halted=false;
            const bool restorePauses=ownsPause;
            if(ownsPause) {
                ownsPause=false;
                method<void(__thiscall*)(void*,bool)>(engine,0x5c)(engine,false);
            }
            BYTE* first=nullptr;unsigned count=0;
            if(restorePauses&&records(engine,first,count))for(const auto& saved:paused) {
                if(saved.index>=count)continue;
                BYTE* stream=first+saved.index*0x4c;
                if(!field<unsigned>(engine,0x84)&&field<void*>(stream,4)==saved.handle
                    &&field<BYTE>(stream,0x3c)&&!field<BYTE>(stream,0x3d)) {
                    field<BYTE>(stream,0x3d)=1;api.pause(saved.handle,1);
                }
            }
            paused.clear();
        }
        void* owner=engine;engine=nullptr;CustomLoading::release(owner);
    }
};

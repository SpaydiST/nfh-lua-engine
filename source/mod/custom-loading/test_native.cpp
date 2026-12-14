#define CUSTOM_LOADING_TEST
#include "CustomLoading.cpp"
#include <iostream>
#include <thread>
#include <future>
using namespace CustomLoading;
static unsigned checks,created,deleted,draws,stockOpens;
static const char* stage="startup";
static void check(bool value,const char* message) {
    ++checks;if(!value){std::cerr<<"FAIL ["<<stage<<"]: "<<message<<"\n";ExitProcess(1);}
}
static LONG WINAPI fault(EXCEPTION_POINTERS* value) {
    if(value->ExceptionRecord->ExceptionCode==0xe06d7363)return EXCEPTION_CONTINUE_SEARCH;
    if(value->ExceptionRecord->ExceptionCode==EXCEPTION_ACCESS_VIOLATION&&value->ContextRecord->Eip==0x528166) {
        value->ContextRecord->Edi-=0x1000;return EXCEPTION_CONTINUE_EXECUTION;
    }
    std::cerr<<"FAULT "<<std::hex<<value->ExceptionRecord->ExceptionCode<<" at "
        <<value->ExceptionRecord->ExceptionAddress<<" stage="<<stage
        <<" eax="<<value->ContextRecord->Eax<<" esi="<<value->ContextRecord->Esi<<" edi="<<value->ContextRecord->Edi<<"\n";
    auto* stack=reinterpret_cast<DWORD*>(value->ContextRecord->Esp);
    for(unsigned i=0;i<24;++i)std::cerr<<std::hex<<stack[i]<<" ";std::cerr<<"\n";ExitProcess(90);
}
static void* __cdecl allocate(size_t size){return calloc(1,size?size:1);}
static void __cdecl freeNative(void* pointer){free(pointer);}
static void jump(BYTE* source,void* target) {
    source[0]=0xe9;*reinterpret_cast<int32_t*>(source+1)=static_cast<int32_t>(static_cast<BYTE*>(target)-source-5);
}
static BYTE* mapGame(const wchar_t* path) {
    check(HostGuard::exe(path),"supported EXE disk guard");auto bytes=HostGuard::read(path);
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes.data());
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
    auto* image=static_cast<BYTE*>(VirtualAlloc(reinterpret_cast<void*>(0x400000),nt->OptionalHeader.SizeOfImage,
        MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    if(!image)ExitProcess(8); // ASLR collision, caller can retry this one outcome.
    memcpy(image,bytes.data(),nt->OptionalHeader.SizeOfHeaders);
    const auto* section=IMAGE_FIRST_SECTION(nt);
    for(unsigned i=0;i<nt->FileHeader.NumberOfSections;++i)
        memcpy(image+section[i].VirtualAddress,bytes.data()+section[i].PointerToRawData,section[i].SizeOfRawData);
    auto* imports=reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(image+nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);
    for(;imports->Name;++imports) {
        if(_stricmp(reinterpret_cast<char*>(image+imports->Name),"kernel32.dll"))continue;
        auto* names=reinterpret_cast<IMAGE_THUNK_DATA32*>(image+(imports->OriginalFirstThunk?imports->OriginalFirstThunk:imports->FirstThunk));
        auto* addresses=reinterpret_cast<IMAGE_THUNK_DATA32*>(image+imports->FirstThunk);
        for(;names->u1.AddressOfData;++names,++addresses) {
            const char* name=(names->u1.Ordinal&IMAGE_ORDINAL_FLAG32)?reinterpret_cast<const char*>(names->u1.Ordinal&0xffff)
                :reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(image+names->u1.AddressOfData)->Name;
            addresses->u1.Function=reinterpret_cast<DWORD>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),name));
        }
    }
    jump(image+0x86fd0,reinterpret_cast<void*>(&allocate));jump(image+0x87074,reinterpret_cast<void*>(&allocate));
    jump(image+0x87214,reinterpret_cast<void*>(&freeNative));jump(image+0x879ad,reinterpret_cast<void*>(&freeNative));
    return image;
}
static std::vector<BYTE> tga(BYTE red,bool rle=false,unsigned depth=24) {
    std::vector<BYTE> bytes(18);bytes[2]=rle?10:2;bytes[12]=2;bytes[14]=2;
    bytes[16]=static_cast<BYTE>(depth);bytes[17]=depth==32?8:0;
    if(rle)bytes.push_back(0x83);
    for(unsigned i=0;i<(rle?1u:4u);++i) {
        bytes.insert(bytes.end(),{0,0,red});if(depth==32)bytes.push_back(255);
    }
    return bytes;
}
static void put(const std::wstring& path,const std::vector<BYTE>& bytes) {
    check(ModStorage::ensureDirectory(ModStorage::directory(path)),"fixture directories");
    HANDLE file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,0,nullptr);DWORD written=0;
    check(file!=INVALID_HANDLE_VALUE,"fixture file open");
    check(WriteFile(file,bytes.data(),static_cast<DWORD>(bytes.size()),&written,nullptr)&&written==bytes.size(),"fixture write");
    CloseHandle(file);
}
struct StockFileSystem {
    virtual void addRef(){++references;}
    virtual void dropRef(){--references;}
    virtual unsigned unused8(){return 0;}
    virtual void** open(void** out,const char* path) {
        check(!_stricmp(path,"loading.tga"),"stock name preserved");++stockOpens;
        *out=new MemoryFile(bytes);return out;
    }
    unsigned references=1;
    std::vector<BYTE> bytes=tga(22);
};
struct Image {
    virtual void addRef(){++references;}
    virtual void dropRef(){if(!--references)delete this;}
    virtual unsigned unused8(){return 0;}
    virtual void draw(){++draws;}
    unsigned references=1;
    Image(){++created;}
    ~Image(){++deleted;}
};
struct Video {
    virtual void addRef(){}
    virtual void dropRef(){}
    virtual unsigned unused8(){return 0;}
    virtual void** create(void** out,void* metadata) {
        check(field<void*>(metadata,4)!=nullptr,"native TGA decoder produced bitmap");
        *out=new Image;return out;
    }
    virtual void unused10(){} virtual void unused14(){} virtual void unused18(){} virtual void unused1c(){}
    virtual void unused20(){} virtual void unused24(){} virtual void unused28(){} virtual void unused2c(){}
    virtual void unused30(){} virtual void unused34(){}
    virtual void beginFrame(const POINT*){}
    virtual void endFrame(){}
};
static void* screenToDraw;
static BYTE* mappedGame;
static void* replacementStream;
static bool completeLoading;
static unsigned ordinaryTicks;
static unsigned introCalls;
static bool throwIntro;
static unsigned outroCalls,resultVisits,expectedOutrosAtResult;
static bool throwOutro,reenterOutro,resultStarted,resultReturn;
static std::wstring lastOutro;
static void* expectedEndEvent;
static void __cdecl fixtureOutro(const wchar_t* root,const wchar_t* level) {
    check(root==rootOverride&&ModStorage::levelName(level),"outro receives the active gameplay level after loading context is retired");
    check(!resultStarted,"outro runs before native result event delivery");
    ++outroCalls;lastOutro=level;
    if(reenterOutro)notifyVictory();
    if(throwOutro)throw 456;
}
static bool __fastcall fixtureResultVisitor(void*,void*,void* event) {
    check(event==expectedEndEvent&&field<unsigned>(event,8)==1234&&field<unsigned>(event,0xc)==67
        &&field<unsigned>(event,0x10)==8,"actual native visitor preserves event pointer and outcome statistics");
    check(outroCalls==expectedOutrosAtResult,"outro delivery count and ordering before native results");
    ++resultVisits;resultStarted=true;return resultReturn;
}
static void __cdecl fixtureIntro(const wchar_t* root,const wchar_t* level) {
    check(root==rootOverride&&!std::wstring(level).empty(),"intro receives executable-relative root and native level name");
    check(!current.ticket&&!audio.engine&&suppressLoadingDraw,"intro runs before loading assets, audio and first loading draw");
    ++introCalls;if(throwIntro)throw 123;
}
static void __cdecl otherIntro(const wchar_t*,const wchar_t*){}
static void fixtureMusicWhilePaused();
static void __stdcall fixtureInit(void* state) { field<BYTE>(state,0x51)=1;drawHook(screenToDraw,nullptr); }
static void __stdcall fixtureRequest(void* state,void* level) {
    check(current.ticket&&current.state==nullptr&&current.level==levelName(level),
        "new level assets selected before handler's first draw and old state exit");
    reinterpret_cast<Unary>(*reinterpret_cast<void**>(mappedGame+0xefb80))(state);
    drawHook(screenToDraw,nullptr); // Native 40EB00, before state construction.
    check(current.ticket&&current.state==nullptr,"old state exit preserves upcoming level's assets");
    release(field<void*>(state,0x4c));retain(level);field<void*>(state,0x4c)=level;
    reinterpret_cast<Init>(mappedGame+0x5b10)(state);
}
static __declspec(naked) void fixtureRequestBridge() {
    __asm { push dword ptr [esp+4]
        push edi
        call fixtureRequest
        ret 4 }
}
static void* savePayload=reinterpret_cast<void*>(0x4253);
static void* __stdcall fixtureSavedConstructor(void* state,void* app,void* save) {
    check(app==state&&save==savePayload&&saveConstruction,"saved constructor arguments and scope preserved");
    release(field<void*>(state,0x4c));field<void*>(state,0x4c)=nullptr;
    const auto before=draws;
    reinterpret_cast<Init>(mappedGame+0x5b10)(state);
    check(draws==before&&suppressLoadingDraw,"save init cannot draw stale assets before native level name is assigned");
    reinterpret_cast<void**(__cdecl*)(void**,const wchar_t*)>(mappedGame+0x12db0)(&field<void*>(state,0x4c),L"level_b");
    return state;
}
static void __stdcall fixtureSaveRequest(void* state,void* save) {
    check(save==savePayload&&suppressLoadingDraw&&!audio.engine,"unknown save suppresses previous WAV and loading frame");
    const auto before=draws;
    drawHook(screenToDraw,nullptr);check(draws==before,"early save draw is deferred until level is known");
    fixtureMusicWhilePaused();
    check(reinterpret_cast<SavedConstructor>(mappedGame+0x5570)(state,state,save)==state,"saved constructor return ABI preserved");
    check(!suppressLoadingDraw&&current.level==L"level_b","saved level selects its own assets after native name assignment");
    drawHook(screenToDraw,nullptr);check(draws==before+1,"first visible save loading frame uses selected level");
}
static __declspec(naked) void fixtureSaveBridge() {
    __asm { push dword ptr [esp+4]
        push edi
        call fixtureSaveRequest
        ret 4 }
}
static bool __fastcall fixtureTick(void* state,void*) {
    if(field<BYTE>(state,0x54)) {
        check(current.ticket&&current.state==state,"restart assets selected before first reset/draw");
        drawHook(screenToDraw,nullptr);
        field<BYTE>(state,0x54)=0;
        reinterpret_cast<Init>(mappedGame+0x5b10)(state);
    }
    if(field<BYTE>(state,0x51)) { drawHook(screenToDraw,nullptr);if(completeLoading)field<BYTE>(state,0x51)=0; }
    else ++ordinaryTicks;
    return false;
}
static void __fastcall fixtureExit(void*,void*){}
static bool __fastcall fixtureMusic(void*,void*,const char* path,unsigned slot,int loops) {
    check(!strcmp(path,"music/jingle_levelstart.mp3")&&slot==0&&loops==1,"native music hook preserves call arguments");
    field<BYTE>(replacementStream,0x3d)=0;return false;
}
static unsigned soundStarts,soundEnds,soundReleases,pauseCalls,resumeCalls;
static unsigned customHalts,customResumes,legacyStops,legacyResumes,legacyStatus=4;
static BYTE* nativeSound;
static const void* playingBytes;
static void* expectedPauseHandle;
static bool failAllocate,failFile;
static bool musicOutputActive;
static void setOutputPause(void*,bool);
static void* __stdcall sampleAllocate(void* driver) { check(driver==reinterpret_cast<void*>(0x1234),"uses game's existing Miles driver");return failAllocate?nullptr:reinterpret_cast<void*>(0x5678); }
static int __stdcall sampleFile(void*,const void* bytes,int block) {
    check(block==0&&!memcmp(bytes,"RIFF",4),"Miles gets the custom WAV buffer");playingBytes=bytes;return failFile?0:1;
}
static void __stdcall sampleStart(void*){++soundStarts;}
static void __stdcall sampleEnd(void*){++soundEnds;check(!memcmp(playingBytes,"RIFF",4),"WAV bytes remain alive until playback stops");}
static void __stdcall sampleRelease(void*){++soundReleases;playingBytes=nullptr;}
static void __stdcall sampleHalt(void*){++customHalts;}
static void __stdcall sampleResume(void*){++customResumes;}
static unsigned __stdcall effectStatus(void*){return legacyStatus;}
static void __stdcall effectStop(void*){legacyStatus=8;++legacyStops;}
static void __stdcall effectResume(void*){legacyStatus=4;++legacyResumes;}
static void __stdcall sampleLoop(void*,int count){check(count==0,"custom audio loops only during loading");}
static void __stdcall sampleVolume(void*,float left,float right){check(left==0.4f&&right==0.4f,"custom audio honors native music volume");}
static void __stdcall streamPause(void* handle,int pause){
    if(musicOutputActive)setOutputPause(handle,pause!=0);
    if(expectedPauseHandle)check(handle==expectedPauseHandle,"native pause helper confirms the stream record handle offset");
    if(pause)++pauseCalls;else ++resumeCalls;
}
static void fixtureMusicWhilePaused() {
    auto originalMusic=musicOriginal;musicOriginal=reinterpret_cast<Music>(&fixtureMusic);
    reinterpret_cast<Music>(*reinterpret_cast<void**>(nativeSound+0x143b8))(
        *LoadingAudio::engineSlot,"music/jingle_levelstart.mp3",0,1);
    musicOriginal=originalMusic;
    check(field<BYTE>(replacementStream,0x3d)==1,"save pause bridge also silences music opened before level is known");
}
static void nativePause(void* target,void* stream) {
    __asm { push esi
        mov esi,stream
        mov cl,1
        call target
        pop esi }
}
struct SoundEngine {
    virtual void addRef(){++references;}
    virtual void dropRef(){--references;}
    virtual void unused8(){} virtual void unusedC(){} virtual void unused10(){} virtual void unused14(){}
    virtual void unused18(){} virtual void unused1c(){}
    virtual bool playMusic(const char* path,unsigned slot,int loops) {
        return reinterpret_cast<Music>(*reinterpret_cast<void**>(nativeSound+0x143b8))(this,path,slot,loops);
    }
    virtual void unused24(){}
    virtual void unused28(){}
    virtual bool ready(unsigned slot){return reinterpret_cast<bool(__thiscall*)(void*,unsigned)>(nativeSound+0x3480)(this,slot);}
    virtual void stopMusic(int slot){reinterpret_cast<void(__thiscall*)(void*,int)>(nativeSound+0x21c0)(this,slot);}
    virtual void unused34(){}
    virtual void unused38(){} virtual void unused3c(){}
    virtual float volume(){return 0.4f;}
    virtual void setMusicVolume(int slot,float value){reinterpret_cast<void(__thiscall*)(void*,int,float)>(nativeSound+0x34f0)(this,slot,value);}
    virtual float musicVolume(unsigned slot){return reinterpret_cast<float(__thiscall*)(void*,unsigned)>(nativeSound+0x3540)(this,slot);}
    virtual void unused4c(){} virtual void unused50(){}
    virtual void unused54(){} virtual void unused58(){}
    virtual void pause(bool value){reinterpret_cast<Pause>(*reinterpret_cast<void**>(nativeSound+0x143f4))(this,value);}
    virtual bool paused(){return field<unsigned>(this,0x84)!=0;}
    unsigned references=1;BYTE data[0x90]{};
};
static std::vector<BYTE> wav() {
    std::vector<BYTE> bytes(48);memcpy(bytes.data(),"RIFF",4);bytes[4]=40;memcpy(bytes.data()+8,"WAVEfmt ",8);
    bytes[16]=16;bytes[20]=1;bytes[22]=1;bytes[24]=0x44;bytes[25]=0xac;
    bytes[28]=0x88;bytes[29]=0x58;bytes[30]=1;bytes[32]=2;bytes[34]=16;
    memcpy(bytes.data()+36,"data",4);bytes[40]=4;return bytes;
}
// The real stream manager and File callbacks run; only Miles audio output is replaced.
struct MusicFiles {
    virtual void addRef(){++references;}
    virtual void dropRef(){--references;}
    virtual void** open(void** out,const char* path) {
        check(path&&strstr(path,"music/")==path,"non-private music file delegates to original FS");
        ++opens;*out=new MemoryFile(bytes);return out;
    }
    unsigned references=1,opens=0;
    std::vector<BYTE> bytes=wav();
};
struct OutputStream { unsigned file=0,marker=0;int loops=0,position=0;float volume=0;bool started=false;void* callback=nullptr;bool paused=false; };
static void setOutputPause(void* handle,bool pause){static_cast<OutputStream*>(handle)->paused=pause;}
static unsigned musicOpens,musicCloses;
static bool rejectCustomStream;
static unsigned readMusic(unsigned file,void* out,unsigned count) {
    return reinterpret_cast<unsigned(__stdcall*)(unsigned,void*,unsigned)>(nativeSound+0x14e0)(file,out,count);
}
static unsigned seekMusic(unsigned file,int offset,unsigned origin) {
    return reinterpret_cast<unsigned(__stdcall*)(unsigned,int,unsigned)>(nativeSound+0x1590)(file,offset,origin);
}
static void* __stdcall openMusic(void* driver,const char* path,int memory) {
    check(driver==reinterpret_cast<void*>(0x1234)&&memory==0,"real CStream preserves Miles driver and open flags");
    if(rejectCustomStream&&strstr(path,"__modloader_ingame_")==path)return nullptr;
    unsigned file=0;
    check(reinterpret_cast<int(__stdcall*)(const char*,unsigned*)>(nativeSound+0x1320)(path,&file)&&file,
        "actual native Miles open callback owns a File from proxy");
    check(seekMusic(file,0,2)==48&&seekMusic(file,4,2)==44,"actual native end-relative seek uses File length minus Miles offset");
    BYTE tail[4]{};check(readMusic(file,tail,4)==4,"actual native read callback consumes WAV bytes");
    check(seekMusic(file,0,0)==0,"actual native seek callback rewinds");
    ++musicOpens;return new OutputStream{file,tail[0]};
}
static void __stdcall closeMusic(void* handle) {
    auto* stream=static_cast<OutputStream*>(handle);
    reinterpret_cast<void(__stdcall*)(unsigned)>(nativeSound+0x1440)(stream->file);
    delete stream;++musicCloses;
}
static void __stdcall loopMusic(void* handle,int loops){static_cast<OutputStream*>(handle)->loops=loops;}
static void __stdcall startMusic(void* handle){static_cast<OutputStream*>(handle)->started=true;}
static unsigned __stdcall statusMusic(void* handle){auto* value=static_cast<OutputStream*>(handle);return value->started?(value->paused?8u:4u):2u;}
static void __stdcall volumeMusic(void* handle,float left,float right) {
    check(left==right,"native music volume preserves stereo balance");static_cast<OutputStream*>(handle)->volume=left;
}
static void __stdcall setPositionMusic(void* handle,int position){static_cast<OutputStream*>(handle)->position=position;}
static void __stdcall positionMusic(void* handle,int* total,int* currentPosition) {
    if(total)*total=1000;if(currentPosition)*currentPosition=static_cast<OutputStream*>(handle)->position;
}
static void* __stdcall callbackMusic(void* handle,void* callback) {
    auto* stream=static_cast<OutputStream*>(handle);void* old=stream->callback;stream->callback=callback;return old;
}
static void __stdcall milesNoOutput(){}
static HANDLE WINAPI noWorker(LPSECURITY_ATTRIBUTES,SIZE_T,LPTHREAD_START_ROUTINE,LPVOID,DWORD,LPDWORD) { return nullptr; }
static DWORD fakeClock;
static DWORD WINAPI advanceClock(){return fakeClock+=50;}
static void WINAPI noSleep(DWORD){}
static void runFadeWorkers() {
    // Run the unmodified native fade bodies without an audio device, real
    // threads or wall-clock sleeps; their volume/stop/paused queries are real.
    reinterpret_cast<DWORD(WINAPI*)(void*)>(nativeSound+0x18a0)(nullptr);
    reinterpret_cast<DWORD(WINAPI*)(void*)>(nativeSound+0x1670)(nullptr);
}
static std::promise<void>* resetOpened;
static std::promise<void>* resetRelease;
static void* resetRecord;
static void __fastcall fixtureReset(void* engine,void*,void* fs,unsigned rate,unsigned option) {
    check(engine==*LoadingAudio::engineSlot&&fs&&rate==44100&&option==0,"reset wrapper preserves all three native arguments");
    void* handle=reinterpret_cast<LevelMusic::OpenStream>(*reinterpret_cast<void**>(nativeSound+0x13170))(
        reinterpret_cast<void*>(0x1234),"music/ingame1_fast.mp3",0);
    resetOpened->set_value();resetRelease->get_future().wait();
    // Exactly the native ordering: CStream stores the handle after Miles open
    // returns. Main-thread level retirement must wait for this assignment.
    field<void*>(resetRecord,4)=handle;
}
static void setNativePosition(void* record,int position) {
    void* entry=nativeSound+0x4160;
    __asm { mov eax,record
        mov ecx,position
        call entry }
}
static std::string recordName(void* record) {
    return field<unsigned>(record,0x20)<16?static_cast<char*>(record)+0xc:field<char*>(record,0xc);
}
int wmain(int count,wchar_t** args) {
    if(count!=3)return 2;SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);AddVectoredExceptionHandler(1,&fault);
    BYTE* game=mapGame(args[1]);mappedGame=game;
    const auto bin=ModStorage::directory(args[1]);SetDllDirectoryW(bin.c_str());
    HMODULE gfxModule=LoadLibraryW((bin+L"\\GFXEngine.dll").c_str());
    check(HostGuard::engine(gfxModule),"supported graphics disk guard");
    auto* gfx=reinterpret_cast<BYTE*>(gfxModule);
    check(install(game,gfx),"all actual native prologues and state exit slot patched");
    HMODULE sfx=LoadLibraryW((bin+L"\\SFXEngine.dll").c_str());
    check(LoadingAudio::configure(sfx),"supported SFX profile and actual Miles exports");
    nativeSound=reinterpret_cast<BYTE*>(sfx);
    check(installPause(nativeSound),"actual native application pause slot hooked");
    const auto nativeWaveInfo=LoadingAudio::api.waveInfo;
    auto sound=wav();BYTE waveInfo[128]{};
    check(nativeWaveInfo(sound.data(),waveInfo)!=0,"actual Miles WAV parser accepts PCM fixture without opening audio");
    LoadingAudio::api={&sampleAllocate,&sampleFile,&sampleStart,&sampleEnd,&sampleRelease,&sampleHalt,&sampleResume,
        &sampleLoop,&sampleVolume,&streamPause,nativeWaveInfo};
    SoundEngine soundEngine;void* soundPointer=&soundEngine;LoadingAudio::engineSlot=&soundPointer;
    CRITICAL_SECTION soundLock;InitializeCriticalSection(&soundLock);
    BYTE records[3*0x4c]{};
    field<void*>(&soundEngine,0xc)=records;field<void*>(&soundEngine,0x10)=records+sizeof(records);
    field<BYTE>(&soundEngine,0x54)=1;field<void*>(&soundEngine,0x58)=&soundLock;
    void* effectHandle=reinterpret_cast<void*>(0x789a);
    field<void*>(&soundEngine,0x1c)=&effectHandle;field<void*>(&soundEngine,0x20)=&effectHandle+1;
    for(unsigned i=0;i<3;++i) {
        field<void*>(records+i*0x4c,4)=reinterpret_cast<void*>(0x1000+i);
        field<void*>(records+i*0x4c,0x38)=reinterpret_cast<void*>(0x1234);
        field<BYTE>(records+i*0x4c,0x3c)=1;
    }
    field<BYTE>(records+0x4c,0x3d)=1; // Already paused by the game: mod must leave it paused.
    std::vector<std::pair<void**,void*>> imports;
    auto intercept=[&](unsigned rva,void* callback) {
        auto slot=reinterpret_cast<void**>(nativeSound+rva);DWORD protection=0,ignored=0;
        check(VirtualProtect(slot,4,PAGE_READWRITE,&protection)!=FALSE,"fixture intercepts audio output without playing sound");
        imports.push_back({slot,*slot});*slot=callback;VirtualProtect(slot,4,protection,&ignored);
    };
    intercept(0x131b0,reinterpret_cast<void*>(&streamPause));
    intercept(0x13128,reinterpret_cast<void*>(&effectStatus));
    intercept(0x1313c,reinterpret_cast<void*>(&effectResume));
    intercept(0x13148,reinterpret_cast<void*>(&effectStop));
    expectedPauseHandle=field<void*>(records,4);
    nativePause(reinterpret_cast<BYTE*>(sfx)+0x3e90,records);
    check(field<BYTE>(records,0x3d)==1&&pauseCalls==1,"actual native helper sets the same record pause field");
    expectedPauseHandle=nullptr;pauseCalls=0;field<BYTE>(records,0x3d)=0;
    initOriginal=&fixtureInit;tickOriginal=reinterpret_cast<Tick>(&fixtureTick);
    requestOriginal=reinterpret_cast<void*>(&fixtureRequestBridge);
    exitOriginal=reinterpret_cast<Unary>(&fixtureExit);destroyOriginal=reinterpret_cast<Unary>(&fixtureExit);
    rootOverride=args[2];
    check(registerIntro(&fixtureIntro)&&registerIntro(&fixtureIntro)&&!registerIntro(&otherIntro),
        "intro registration is idempotent and refuses a conflicting callback");
    check(registerOutro(&fixtureOutro)&&registerOutro(&fixtureOutro)&&!registerOutro(&otherIntro)&&!registerOutro(nullptr),
        "outro registration is idempotent and refuses conflicting or null callbacks");
    DeleteFileW((rootOverride+L"\\level_b\\loading.wav").c_str());
    StockFileSystem filesystem;Video stockVideo;BYTE screen[0x30]{};screenToDraw=screen;
    auto stock=readAsset(rootOverride+L"\\stock.tga");
    if(!stock.empty()) { check(validTga(stock),"actual archive's RLE loading.tga passes validation");filesystem.bytes=std::move(stock); }
    field<void*>(screen,4)=&stockVideo;field<void*>(screen,0xc)=&filesystem;
    auto nativeDraw=reinterpret_cast<Unary>(gfx+0x2be20);
    stage="first native draw";
    nativeDraw(screen);check(stockOpens==1&&created==1,"menu uses native stock picture");
    auto red=tga(200,true),blue=tga(12,false,32);
    check(validTga(red)&&validTga(blue)&&validWav(sound),"stock-compatible TGA and PCM WAV accepted");
    auto broken=red;broken[18]=0xff;check(!validTga(broken),"oversized RLE packet refused");
    broken=blue;broken.pop_back();check(!validTga(broken),"truncated TGA refused");
    broken=sound;broken[20]=3;check(!validWav(broken),"non-PCM WAV refused");
    broken=sound;broken[40]=255;check(!validWav(broken),"truncated WAV chunk refused");
    MemoryFile memory(red);BYTE prefix[16]{};check(memory.read(prefix,16)==16,"format probe read");
    memory.seek(-16,1);check(memory.tell()==0,"native signed relative rewind");
    memory.seek(0,2);check(memory.read(prefix,1)==0,"read at EOF bounded");
    put(rootOverride+L"\\level_a\\lodaing.tga",red);put(rootOverride+L"\\level_a\\loading.tga",blue);
    put(rootOverride+L"\\level_a\\loading.wav",sound);put(rootOverride+L"\\level_b\\loading.tga",blue);
    auto assets=loadAssets(rootOverride,L"level_a");
    check(assets.picture==red&&assets.sound==sound&&assets.pictureName==L"lodaing.tga","user spelling wins; sound independent");
    const auto bundle=rootOverride+L"\\assets.bnd";
    check(ModResources::ensure(bundle,L"level_a/lodaing.tga",std::string(red.begin(),red.end()))
        &&ModResources::ensure(bundle,L"level_a/loading.wav",std::string(sound.begin(),sound.end())),"stored per-level resources added to ZIP");
    const auto archived=loadAssets(bundle,L"level_a");
    check(archived.picture==red&&archived.sound==sound,"archive TGA and WAV follow the same native asset path");
    check(loadAssets(rootOverride,L"../level_a").picture.empty(),"level traversal refused");
    BYTE state[0x60]{};
    auto outcome=[&](bool won,bool returned,unsigned expected) {
        BYTE event[0x18]{};field<void*>(event,0)=game+0xecd4c;
        field<BYTE>(event,4)=won?1:0;field<BYTE>(event,5)=won?0:1;
        field<unsigned>(event,8)=1234;field<unsigned>(event,0xc)=67;field<unsigned>(event,0x10)=8;
        void* methods[0xf4/4]{};methods[0xf0/4]=reinterpret_cast<void*>(&fixtureResultVisitor);
        void** visitor=methods;expectedEndEvent=event;expectedOutrosAtResult=expected;
        resultStarted=false;resultReturn=returned;const auto visits=resultVisits;
        const bool actual=reinterpret_cast<EndEvent>(game+0x6f4c0)(event,&visitor);
        check(actual==returned&&resultVisits==visits+1,"guarded native outcome accept preserves thiscall, visitor and bool result");
    };
    outcome(true,false,0);
    check(!outroPlayed&&outroCalls==0,"an outcome without an active level does not play a stale outro");
    auto start=[&](const wchar_t* name) {
        stage="native level name and init hook";
        void* level=nullptr;
        reinterpret_cast<void**(__cdecl*)(void**,const wchar_t*)>(game+0x12db0)(&level,name);
        const unsigned before=introCalls;
        invokeRequest(game+0xeb20,state,level);release(level);
        check(introCalls==before+1,"one intro per level request, without duplicate constructor callback");
        check(field<void*>(screen,0xc)==&filesystem&&filesystem.references==1,"temporary FS wrapper restored and balanced");
    };
    start(L"level_a");check(stockOpens==1&&created==2,"first level replaces cached menu picture via native decoder");
    check(soundStarts==1&&pauseCalls>=2&&resumeCalls==0&&legacyStops==1,
        "custom sound starts once; native pause covers music and sound effects");
    auto nativePaused=reinterpret_cast<bool(__thiscall*)(void*)>(reinterpret_cast<BYTE*>(sfx)+0x3aa0);
    check(nativePaused(&soundEngine),"native pause query sees the mod's owned pause");
    auto first=field<void*>(screen,8);
    check(!reinterpret_cast<Tick>(game+0x7d20)(state),"native tick return ABI preserved");
    check(field<void*>(screen,8)==first&&created==2,"repeated ticks retain one decoded image");
    check(soundStarts==1,"loading tick does not restart sound");
    replacementStream=records+2*0x4c;
    auto savedMusic=musicOriginal;musicOriginal=reinterpret_cast<Music>(&fixtureMusic);
    check(!reinterpret_cast<Music>(*reinterpret_cast<void**>(nativeSound+0x143b8))(
        &soundEngine,"music/jingle_levelstart.mp3",0,1)&&field<BYTE>(replacementStream,0x3d)==1,
        "new native music is paused by the hook immediately; result ABI preserved");
    musicOriginal=savedMusic;
    field<void*>(records+2*0x4c,4)=reinterpret_cast<void*>(0x9999); // Native track replaced meanwhile.
    start(L"level_b");check(created==3&&stockOpens==1,"other level replaces custom picture");
    check(soundEnds==1&&soundReleases==1&&resumeCalls>=2&&legacyResumes==1&&field<BYTE>(records+0x4c,0x3d)==1,
        "sound stops; native sound effects resume and individual music pause is restored");
    check(!nativePaused(&soundEngine),"native pause counter restored after loading");
    throwIntro=true;start(L"level_missing");throwIntro=false;
    check(stockOpens==2&&created==4,"failed intro callback preserves ordinary stock loading");
    start(L"level_a");check(created==5,"same level reload rereads assets");
    put(rootOverride+L"\\level_a\\lodaing.tga",{1,2,3});
    start(L"level_a");check(current.assets.picture==blue,"corrupt primary spelling falls back to valid alias");
    const auto beforeHalts=customHalts;
    soundEngine.pause(true); // Game takes a focus-loss pause during loading.
    check(customHalts==beforeHalts+1,"native focus-loss immediately halts custom loading audio");
    const unsigned beforeResume=resumeCalls;
    put(rootOverride+L"\\level_a\\loading.tga",{1,2,3});
    start(L"level_a");check(current.assets.picture.empty()&&!current.assets.sound.empty(),"bad pictures keep custom sound and stock image");
    check(resumeCalls==beforeResume&&field<unsigned>(&soundEngine,0x84)==2,
        "focus-loss pause survives reload and native music is not resumed");
    const unsigned beforeStart=soundStarts;
    soundEngine.pause(false); // Game releases its pause; loading still owns one.
    check(nativePaused(&soundEngine),"focus resume cannot clear the mod's loading pause");
    check(soundStarts==beforeStart+1,"custom WAV starts after pre-existing native focus pause is released");
    reinterpret_cast<Unary>(*reinterpret_cast<void**>(game+0xefb80))(state);
    check(!current.state,"actual exit vtable clears loading context");
    check(soundEnds==soundStarts&&soundReleases==soundStarts&&soundEngine.references==1,"all custom audio handles and engine refs released");
    check(!nativePaused(&soundEngine),"last loading exit releases only its own pause");
    check(legacyStatus==4&&legacyStops==legacyResumes,"native sound effects are restored after all loading/focus pauses");
    // Global pause already exists at begin, then the game releases it before loading ends.
    soundEngine.pause(true);
    put(rootOverride+L"\\level_a\\loading.tga",blue);
    start(L"level_a");
    soundEngine.pause(false);
    reinterpret_cast<Unary>(*reinterpret_cast<void**>(game+0xefb80))(state);
    check(!nativePaused(&soundEngine)&&field<BYTE>(records,0x3d)==0&&field<BYTE>(records+2*0x4c,0x3d)==0
        &&legacyStatus==4,"pre-existing global pause released during loading cannot leave music or effects stuck");
    start(L"level_a");completeLoading=true;
    reinterpret_cast<Tick>(game+0x7d20)(state);
    check(!current.state&&!audio.engine&&!nativePaused(&soundEngine),"loading flag clear stops WAV before ordinary gameplay");
    const auto startedAtEnd=soundStarts;
    const unsigned introsBeforeTicks=introCalls;
    for(unsigned i=0;i<5;++i)reinterpret_cast<Tick>(game+0x7d20)(state);
    check(introCalls==introsBeforeTicks,"ordinary gameplay ticks do not replay intro");
    check(ordinaryTicks==5&&soundStarts==startedAtEnd&&!current.state,"gameplay/WASD ticks never restart loading WAV");
    check(outroCalls==0,"loading, manual exits and ordinary gameplay never start an outro");
    outcome(false,true,0);
    check(!outroPlayed,"failure results do not consume the victory outro");
    reenterOutro=true;outcome(true,false,1);reenterOutro=false;
    check(outroPlayed&&lastOutro==L"level_a","victory resolves retained level and suppresses callback reentry");
    outcome(true,true,1);
    check(outroCalls==1,"a second visitor for the same win never replays the outro");
    const unsigned introsBeforeRestart=introCalls;field<BYTE>(state,0x54)=1;
    reinterpret_cast<Tick>(game+0x7d20)(state);
    check(introCalls==introsBeforeRestart+1,"restart plays intro once before native reset and draw");
    check(soundStarts==startedAtEnd+1&&!current.state&&!audio.engine,
        "native deferred restart starts WAV once, then stops when loading completes");
    check(!outroPlayed&&outroCalls==1,"restart resets once-per-playthrough outro without playing it");
    throwOutro=true;outcome(true,true,2);throwOutro=false;
    check(outroPlayed,"failing outro still continues native results and consumes that attempt");
    outcome(true,false,2);
    LoadingAudio failed;
    const auto beforePauses=pauseCalls;
    field<BYTE>(records+0x4c,0x3d)=1;
    failAllocate=true;
    check(!failed.play(sound)&&soundEngine.references==1&&!failed.engine&&pauseCalls==beforePauses,
        "sample allocation failure immediately releases engine and leaves native pauses unchanged");
    failAllocate=false;failFile=true;
    check(!failed.play(sound)&&soundEngine.references==1&&!failed.engine&&pauseCalls==beforePauses,
        "sample file failure immediately releases engine and leaves native pauses unchanged");
    failFile=false;field<BYTE>(records+0x4c,0x3d)=0;failed.stop();
    check(field<BYTE>(records+0x4c,0x3d)==0&&!nativePaused(&soundEngine),"failed custom sound never reapplies an obsolete pause");
    nativeDraw(screen);check(stockOpens==4,"menu after custom level uses stock");
    stage="save handler and constructor";
    completeLoading=false;
    auto savedSound=sound;savedSound[44]=66;
    put(rootOverride+L"\\level_b\\loading.wav",savedSound);
    start(L"level_a");
    const auto startsBeforeSave=soundStarts,endsBeforeSave=soundEnds;
    saveRequestOriginal=reinterpret_cast<void*>(&fixtureSaveBridge);savedConstructorOriginal=&fixtureSavedConstructor;
    const unsigned introsBeforeSave=introCalls;invokeRequest(game+0xec20,state,savePayload);
    check(introCalls==introsBeforeSave+1,"save waits for resolved level name, then plays intro once");
    check(soundStarts==startsBeforeSave+1&&soundEnds==endsBeforeSave+1&&current.assets.sound==savedSound
        &&static_cast<const BYTE*>(playingBytes)[44]==66,
        "save transition stops previous WAV and starts selected one exactly once");
    completeLoading=true;reinterpret_cast<Tick>(game+0x7d20)(state);
    check(!audio.engine&&!nativePaused(&soundEngine)&&soundEngine.references==1,"save pause bridges and WAV release all references");
    check(!outroPlayed,"saved-level selection resets the victory latch");
    outcome(false,false,2);outcome(true,true,3);
    check(lastOutro==L"level_b","victory after loading a save uses that save's level");
    stage="native per-level gameplay music";
    check(LevelMusic::configure(nativeSound),"actual Miles stream IAT guarded and hooked");
    auto nativeOpen=LevelMusic::openOriginal;LevelMusic::openOriginal=&openMusic;
    intercept(0x13130,reinterpret_cast<void*>(&closeMusic));
    intercept(0x1315c,reinterpret_cast<void*>(&loopMusic));
    intercept(0x13198,reinterpret_cast<void*>(&volumeMusic));
    intercept(0x131a8,reinterpret_cast<void*>(&startMusic));
    intercept(0x13180,reinterpret_cast<void*>(&statusMusic));
    intercept(0x13178,reinterpret_cast<void*>(&setPositionMusic));
    intercept(0x13150,reinterpret_cast<void*>(&positionMusic));
    intercept(0x1319c,reinterpret_cast<void*>(&callbackMusic));
    intercept(0x1314c,reinterpret_cast<void*>(&milesNoOutput));
    intercept(0x13124,reinterpret_cast<void*>(&milesNoOutput));
    intercept(0x1318c,reinterpret_cast<void*>(&milesNoOutput));
    intercept(0x13020,reinterpret_cast<void*>(&noWorker));
    intercept(0x1300c,reinterpret_cast<void*>(&advanceClock));
    intercept(0x13014,reinterpret_cast<void*>(&noSleep));
    void*& nativeEngine=field<void*>(nativeSound,0x184c8);void* previousEngine=nativeEngine;nativeEngine=&soundEngine;
    MusicFiles musicFiles;retain(&musicFiles);field<void*>(&soundEngine,0x48)=&musicFiles;
    musicOutputActive=true;
    memset(records,0,sizeof(records));
    for(unsigned i=0;i<3;++i) {
        field<unsigned>(records+i*0x4c,0x20)=15;field<unsigned>(records+i*0x4c,0x34)=i;
        field<void*>(records+i*0x4c,0x38)=reinterpret_cast<void*>(0x1234);field<BYTE>(records+i*0x4c,0x3c)=1;
    }
    auto song=[&](const wchar_t* name,BYTE marker) {auto bytes=sound;bytes[44]=marker;put(rootOverride+L"\\level_music\\"+name,bytes);};
    song(L"ingame.wav",7);song(L"ingame1.wav",8);song(L"ingame1_fast.wav",9);
    put(rootOverride+L"\\level_music\\ingame2_fast.wav",{1,2,3});
    auto bytesB=sound;bytesB[44]=55;put(rootOverride+L"\\level_music_b\\ingame.wav",bytesB);
    check(LevelMusic::track("MUSIC\\INGAME1_FAST.MP3")=="ingame1_fast"
        &&LevelMusic::track("music/ingame9_slow.wav")=="ingame9_slow"
        &&LevelMusic::track("music/jingle_levelstart.mp3").empty()
        &&LevelMusic::track("music/ingame1_fast/../../bad.mp3").empty(),"only native ingame filenames can select level WAVs");
    LevelMusic::selectLevel(state,rootOverride,L"level_music");
    auto playTrack=[&](const char* path,unsigned marker,unsigned slot=0,bool alreadyRebound=false) {
        const auto stops=legacyStops;
        const bool played=reinterpret_cast<Music>(*reinterpret_cast<void**>(nativeSound+0x143b8))(&soundEngine,path,slot,3);
        check(played!=alreadyRebound,alreadyRebound?"native dedup retains track already rebound during level selection":
            "real native music manager starts stream through hooked Miles IAT");
        void* record=records+slot*0x4c;auto* output=field<OutputStream*>(record,4);
        if(output&&!(output->marker==marker&&output->loops==3&&output->volume==0.4f&&output->started))
            std::cerr<<"track="<<path<<" marker="<<output->marker<<" loops="<<output->loops<<" volume="<<output->volume<<" started="<<output->started<<" expected="<<marker<<"\n";
        check(output&&output->marker==marker&&output->loops==3&&output->volume==0.4f&&output->started,
            "selected WAV keeps native stream looping, volume and start behavior");
        check(recordName(record)==path,"native stream filename remains original for timing and tempo logic");
        check(legacyStops==stops&&!nativePaused(&soundEngine),"gameplay music never pauses gameplay sound effects");
        check(LevelMusic::pendingFiles.empty(),"private stream registry releases request entry after synchronous open");
        return output;
    };
    auto* firstOutput=playTrack("music/ingame1_fast.mp3",9);
    setNativePosition(records,321);
    void* callback=reinterpret_cast<void*>(0x5432);
    reinterpret_cast<void*(__fastcall*)(void*,void*)>(nativeSound+0x41e0)(records,callback);
    check(reinterpret_cast<int(__thiscall*)(void*)>(nativeSound+0x4190)(records)==321
        &&firstOutput->position==321&&firstOutput->callback==callback&&field<void*>(records,0x44)==callback,
        "real native position and callback helpers operate on same overridden HSTREAM");
    const auto opensBeforeRepeat=musicOpens;
    reinterpret_cast<Music>(*reinterpret_cast<void**>(nativeSound+0x143b8))(&soundEngine,"music/ingame1_fast.mp3",0,3);
    check(musicOpens==opensBeforeRepeat&&firstOutput->position==321&&firstOutput->callback==callback,
        "native same-filename dedup preserves track position and callback");
    playTrack("music/ingame1_normal.mp3",8);
    auto* genericOutput=playTrack("music/ingame2_fast.mp3",7);
    auto levelFiles=std::atomic_load(&LevelMusic::selectedFiles);
    auto weakSong=levelFiles->cache.at("ingame").bytes;
    levelFiles->cache.clear();
    BYTE savedTail[4]{};seekMusic(genericOutput->file,44,0);
    check(!weakSong.expired()&&readMusic(genericOutput->file,savedTail,4)==4&&savedTail[0]==7,
        "native File owns WAV bytes beyond session cache and open request lifetime");
    LevelMusic::selectLevel(state,rootOverride,L"level_music_missing");
    playTrack("music/ingame2_fast.mp3",0,0,true);
    check(weakSong.expired()&&!LevelMusic::session.slots[0].custom,"same stock filename on level without WAV restores original and frees old bytes");
    LevelMusic::selectLevel(state,rootOverride,L"level_music_b");
    playTrack("music/ingame2_fast.mp3",55,0,true);
    check(LevelMusic::session.slots[0].custom,"same stock filename on new custom level reopens its own WAV");
    playTrack("music/jingle_levelstart.mp3",0,1);
    auto* untouchedJingle=field<OutputStream*>(records+0x4c,4);
    LevelMusic::stopLevel(state);
    check(!field<void*>(records,4)&&field<void*>(records+0x4c,4)==untouchedJingle,
        "level cleanup stops only overridden ingame streams and preserves native jingle");
    soundEngine.stopMusic(-1);
    LevelMusic::selectLevel(state,rootOverride,L"level_music");rejectCustomStream=true;
    playTrack("music/ingame1_fast.mp3",0);rejectCustomStream=false;
    check(!LevelMusic::session.slots[0].custom,"Miles custom-open failure falls back to original native track");
    LevelMusic::stopLevel(state);soundEngine.stopMusic(-1);
    stage="real native crossfade";
    LevelMusic::selectLevel(state,rootOverride,L"level_music");
    const auto stopsBeforeFade=legacyStops;
    auto crossfade=[&](const char* path,int position) {
        return reinterpret_cast<LevelMusic::Fade>(*reinterpret_cast<void**>(nativeSound+0x143bc))(
            &soundEngine,path,250,500,position,4);
    };
    stage="crossfade empty";
    check(crossfade("music/ingame1_normal.mp3",100)==0,"empty crossfade delegates to hooked playMusic with same return slot");
    auto* normalOutput=field<OutputStream*>(records,4);setNativePosition(records,777);
    check(normalOutput&&normalOutput->marker==8,"first crossfade selects per-level group override");
    stage="crossfade one playing";
    check(crossfade("music/ingame1_fast.mp3",-1)==1,"one-track native crossfade selects other slot");
    auto* fastOutput=field<OutputStream*>(records+0x4c,4);
    // StopWoody's shipped SFX binary reads loops from a different stack offset;
    // this mod leaves that pre-existing code intact. Check its record forwarding.
    check(fastOutput&&fastOutput->marker==9&&fastOutput->loops==field<int>(records+0x4c,0x30)&&fastOutput->position==777
        &&recordName(records+0x4c)=="music/ingame1_fast.mp3"&&LevelMusic::session.slots[1].custom,
        "direct CStream crossfade uses exact WAV, inherited timing and tracks custom slot ownership");
    check(legacyStops==stopsBeforeFade&&!nativePaused(&soundEngine),"crossfades preserve gameplay sound effects");
    runFadeWorkers();
    check(!field<void*>(records,4)&&field<OutputStream*>(records+0x4c,4)==fastOutput&&fastOutput->volume==0.4f,
        "actual native fade workers raise new custom music volume and close old stream");
    soundEngine.pause(true);
    check(crossfade("music/ingame2_slow.mp3",222)==0,"crossfade retains native destination under global pause");
    auto* slowOutput=field<OutputStream*>(records,4);
    check(slowOutput&&slowOutput->marker==7&&slowOutput->position==0
        &&field<BYTE>(records,0x3d)&&field<BYTE>(records+0x4c,0x3d),
        "both direct-open crossfade streams are reconciled with held native focus/loading pause");
    soundEngine.pause(false);LevelMusic::stopLevel(state);
    check(!field<void*>(records,4)&&!field<void*>(records+0x4c,4),"level exit closes both overridden crossfade slots");
    LevelMusic::selectLevel(state,rootOverride,L"level_music_missing");
    check(crossfade("music/ingame1_normal.mp3",-1)==0,"stock music starts without per-level WAVs");
    check(crossfade("music/ingame1_fast.mp3",-1)==1,"stock music tempo change chooses next native stream");
    {
        TransitionPause transition;
        check(!transition.engine&&!nativePaused(&soundEngine),"no loading WAV means no extra native transition pause");
        runFadeWorkers();
    }
    auto* stockOutput=field<OutputStream*>(records+0x4c,4);
    check(stockOutput&&stockOutput->marker==0&&stockOutput->volume==0.4f&&!stockOutput->paused,
        "stock music stays audible after unmodified native fade workers complete");
    soundEngine.stopMusic(-1);LevelMusic::stopLevel(state);musicOutputActive=false;
    stage="menu and background device reopen";musicOutputActive=true;
    stage="saved construction starts stock before level selection";
    LevelMusic::selectLevel(state,rootOverride,L"level_music_missing");
    auto* beforeSelection=playTrack("music/ingame1_normal.mp3",0);
    beforeSelection->position=321;
    reinterpret_cast<void*(__fastcall*)(void*,void*)>(nativeSound+0x41e0)(records,callback);
    soundEngine.pause(true);
    const auto heldPause=field<unsigned>(&soundEngine,0x84);
    LevelMusic::selectLevel(state,rootOverride,L"level_music");
    auto* rebound=field<OutputStream*>(records,4);
    check(rebound&&rebound->marker==8&&rebound->position==321&&rebound->loops==3&&rebound->volume==0.4f
        &&rebound->callback==callback&&rebound->paused&&field<BYTE>(records,0x3d)
        &&field<unsigned>(&soundEngine,0x84)==heldPause,
        "late level selection reopens stock as WAV preserving position, volume, loops, callback and native pause");
    const auto reboundOpens=musicOpens;
    reinterpret_cast<Music>(*reinterpret_cast<void**>(nativeSound+0x143b8))(&soundEngine,"music/ingame1_normal.mp3",0,3);
    check(musicOpens==reboundOpens&&field<OutputStream*>(records,4)==rebound,"same-name native dedup retains late-selected WAV");
    soundEngine.pause(false);LevelMusic::stopLevel(state);
    stage="menu and background device reopen";
    LevelMusic::selectLevel(state,rootOverride,L"level_music");
    playTrack("music/ingame1_fast.mp3",9);
    auto menuFiles=std::atomic_load(&LevelMusic::selectedFiles);
    reinterpret_cast<Unary>(*reinterpret_cast<void**>(game+0xefb80))(state);
    check(std::atomic_load(&LevelMusic::selectedFiles)==menuFiles,
        "destroying the level view for menu preserves level music selection");
    soundEngine.stopMusic(-1);
    std::thread reopen([&] {
        check(LevelMusic::request==nullptr,"background CStream reopen has no originating TLS request");
        check(musicOriginal(&soundEngine,"music/ingame1_fast.mp3",0,3),"native background device reopen starts track");
    });reopen.join();
    auto* reopened=field<OutputStream*>(records,4);
    check(reopened&&reopened->marker==9&&recordName(records)=="music/ingame1_fast.mp3",
        "background device/menu restoration reopens per-level WAV without a play/fade scope");
    field<BYTE>(&soundEngine,0x54)=0;
    void* resetStream=nullptr;
    std::thread deviceReset([&] {
        resetStream=reinterpret_cast<LevelMusic::OpenStream>(*reinterpret_cast<void**>(nativeSound+0x13170))(
            reinterpret_cast<void*>(0x1234),"music/ingame1_fast.mp3",0);
    });deviceReset.join();field<BYTE>(&soundEngine,0x54)=1;
    check(resetStream&&static_cast<OutputStream*>(resetStream)->marker==9,
        "device reset reopens custom WAV even while native ready flag 54 is temporarily clear");
    closeMusic(resetStream);
    LevelMusic::stopLevel(state);
    check(!field<void*>(records,4)&&!std::atomic_load(&LevelMusic::selectedFiles),
        "next level cleanup also closes WAV opened by a background thread");
    playTrack("music/ingame1_fast.mp3",0);
    soundEngine.stopMusic(-1);musicOutputActive=false;
    stage="overlapping reset and next-level retirement";musicOutputActive=true;
    LevelMusic::selectLevel(state,rootOverride,L"level_music");
    playTrack("music/ingame1_fast.mp3",9);
    closeMusic(field<void*>(records,4));field<void*>(records,4)=nullptr;
    LevelMusic::session.engine=nullptr; // Deferred-only opens need cleanup too.
    std::promise<void> openedSignal,releaseSignal,retireSignal;
    auto openedFuture=openedSignal.get_future();auto retireFuture=retireSignal.get_future();
    resetOpened=&openedSignal;resetRelease=&releaseSignal;resetRecord=records;
    const auto actualReset=resetOriginal;resetOriginal=reinterpret_cast<LevelMusic::Reset>(&fixtureReset);
    std::thread resetting([&] {
        reinterpret_cast<LevelMusic::Reset>(*reinterpret_cast<void**>(nativeSound+0x143e4))(
            &soundEngine,&musicFiles,44100,0);
    });openedFuture.wait();
    const bool gotLifetime=LevelMusic::lifetimeMutex.try_lock();
    if(gotLifetime)LevelMusic::lifetimeMutex.unlock();
    check(!gotLifetime,"native reset retains level lifetime until after returned handle assignment");
    std::thread releaseReset([&] {retireFuture.wait();releaseSignal.set_value();});
    retireSignal.set_value();LevelMusic::stopLevel(state);
    resetting.join();releaseReset.join();resetOriginal=actualReset;
    check(!field<void*>(records,4)&&!std::atomic_load(&LevelMusic::selectedFiles),
        "concurrent retirement waits for native reset then closes its newly assigned WAV");
    LevelMusic::selectLevel(state,rootOverride,L"level_music_b");
    playTrack("music/ingame1_fast.mp3",55);
    LevelMusic::stopLevel(state);musicOutputActive=false;
    check(musicOpens==musicCloses&&soundEngine.references==1,"all real native Files and mocked streams released once");
    release(field<void*>(&soundEngine,0x48));field<void*>(&soundEngine,0x48)=nullptr;
    check(musicFiles.references==1,"persistent music FS proxy releases original FS owner");
    nativeEngine=previousEngine;LevelMusic::openOriginal=nativeOpen;
    release(field<void*>(state,0x4c));clearPicture(screen);
    check(created==deleted,"all screen images released once");
    for(auto& entry:imports) { DWORD protection=0,ignored=0;
        VirtualProtect(entry.first,4,PAGE_READWRITE,&protection);*entry.first=entry.second;
        VirtualProtect(entry.first,4,protection,&ignored);
    }
    DeleteCriticalSection(&soundLock);
    std::cout<<"PASS "<<checks<<" checks; images "<<created<<"/"<<deleted<<"; native draws "<<draws<<"\n";
    return 0;
}

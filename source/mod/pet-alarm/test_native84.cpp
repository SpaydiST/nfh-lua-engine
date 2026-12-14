#define PET_ALARM_TEST
#include "PetAlarmFix.cpp"
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace PetAlarm;

static BYTE* mappedImage;
static SIZE_T mappedImageSize;
static int checks;
static int motionCalls;
static int actionCalls;
static int reactionCalls;
static int moveFactoryCalls;
static void* capturedSource;
static void* capturedActor;
static void* capturedAction;
static void* capturedMotion;
static void* lookupName;
static int fixtureAllocations;
static int fixtureFrees;

static void require(bool ok,const char* message) {
    if(!ok) { std::cerr<<"FAIL: "<<message<<"\n"; std::exit(1); }
}
static const char* lastMsg="start";
static void check(bool ok,const char* message) {
    ++checks; lastMsg=message;
    require(ok,message);
}

static void* __cdecl fixtureAllocate(size_t size) {
    void* p=std::calloc(1,size?size:1);
    if(p) ++fixtureAllocations;
    return p;
}
static void __cdecl fixtureFree(void* p) {
    if(p) ++fixtureFrees;
    std::free(p);
}

static void jump(BYTE* at,void* destination) {
    at[0]=0xe9;
    *reinterpret_cast<int32_t*>(at+1)=static_cast<int32_t>(
        reinterpret_cast<BYTE*>(destination)-at-5);
    FlushInstructionCache(GetCurrentProcess(),at,5);
}

static BYTE* mapGame(const wchar_t* path) {
    auto bytes=HostGuard::read(path);
    check(!bytes.empty(),"read supported game executable");
    check(HostGuard::exeBuild(path)==HostGuard::Build::B84,"Build 84 host profile accepted"); GameBuild::select84(true);
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes.data());
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
    check(nt->FileHeader.Machine==IMAGE_FILE_MACHINE_I386,"native game is an x86 PE image");
    check(nt->OptionalHeader.Magic==IMAGE_NT_OPTIONAL_HDR32_MAGIC,"native game uses PE32 headers");
    check(nt->OptionalHeader.ImageBase==0x400000,"preferred game image base is 0x400000");
    mappedImageSize=nt->OptionalHeader.SizeOfImage;
    auto* rawImage=static_cast<BYTE*>(VirtualAlloc(reinterpret_cast<void*>(0x400000),
        nt->OptionalHeader.SizeOfImage,MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    bool preferred=rawImage==reinterpret_cast<BYTE*>(0x400000);
    if(!preferred) { std::cerr<<"no preferred base\n"; std::exit(8); }
    if(false) rawImage=static_cast<BYTE*>(VirtualAlloc(nullptr,nt->OptionalHeader.SizeOfImage,
        MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    check(rawImage!=nullptr,"raw PE image allocation");
    std::memcpy(rawImage,bytes.data(),nt->OptionalHeader.SizeOfHeaders);
    auto* sections=IMAGE_FIRST_SECTION(nt);
    for(unsigned i=0;i<nt->FileHeader.NumberOfSections;i++) {
        check(sections[i].VirtualAddress+sections[i].SizeOfRawData<=nt->OptionalHeader.SizeOfImage,
              "PE section fits mapped image");
        std::memcpy(rawImage+sections[i].VirtualAddress,
                    bytes.data()+sections[i].PointerToRawData,sections[i].SizeOfRawData);
    }
    if(!preferred) {
        constexpr DWORD relocRva=0x1e6000,relocSize=0x1c2b0;
        DWORD delta=static_cast<DWORD>(reinterpret_cast<uintptr_t>(rawImage))-0x400000;
        check(relocRva+relocSize<=nt->OptionalHeader.SizeOfImage,
              "retained relocation table lies within the mapped image");
        for(DWORD offset=0;offset<relocSize;) {
            auto* block=reinterpret_cast<IMAGE_BASE_RELOCATION*>(rawImage+relocRva+offset);
            if(!block->SizeOfBlock) break;
            require(block->SizeOfBlock>=sizeof(*block)&&offset+block->SizeOfBlock<=relocSize,
                    "valid retained relocation block");
            auto* entries=reinterpret_cast<WORD*>(block+1);
            DWORD count=(block->SizeOfBlock-sizeof(*block))/sizeof(WORD);
            for(DWORD i=0;i<count;i++) {
                WORD type=entries[i]>>12;
                if(type==IMAGE_REL_BASED_HIGHLOW) {
                    DWORD target=block->VirtualAddress+(entries[i]&0x0fff);
                    require(target+sizeof(DWORD)<=nt->OptionalHeader.SizeOfImage,
                            "relocation target lies within mapped image");
                    *reinterpret_cast<DWORD*>(rawImage+target)+=delta;
                } else {
                    require(type==IMAGE_REL_BASED_ABSOLUTE,"supported relocation kind");
                }
            }
            offset+=block->SizeOfBlock;
        }
    }
    // The executable entry point and imports are deliberately never run. The
    // only native heap operations exercised by this fixture use this paired CRT.
    jump(rawImage+0x7f740,reinterpret_cast<void*>(&fixtureAllocate));
    jump(rawImage+0x7f7e4,reinterpret_cast<void*>(&fixtureAllocate));
    jump(rawImage+0x7f984,reinterpret_cast<void*>(&fixtureFree));
    jump(rawImage+0x802eb,reinterpret_cast<void*>(&fixtureFree));
    return rawImage;
}

struct TestRef {
    void** vtable;
    int references;
};
static void __fastcall refAdd(void* self,void*) {
    ++static_cast<TestRef*>(self)->references;
}
static void __fastcall refDrop(void* self,void*) {
    --static_cast<TestRef*>(self)->references;
    check(static_cast<TestRef*>(self)->references>=0,"fixture smart reference never underflows");
}
static void* refTable[]={reinterpret_cast<void*>(&refAdd),reinterpret_cast<void*>(&refDrop)};
static TestRef contextRef{refTable,1};
static TestRef sourceActorRef{refTable,1};
static TestRef objectRef{refTable,1};
static TestRef canonicalSourceRef{refTable,1};
static void* fixtureActor;
static void* fixtureDogName;

static void** __fastcall fixtureContext(void* self,void*,void** output) {
    if(self==fixtureActor) {
        *output=&contextRef;
    } else if(self==&objectRef) {
        *output=&canonicalSourceRef;
    } else {
        *output=nullptr;
    }
    if(*output) PetAlarm::retain(*output);
    return output;
}
static void** __fastcall fixtureLookup(void* self,void*,void** output,void* name) {
    lookupName=name;
    *output=(self==&contextRef&&name==fixtureDogName)?&sourceActorRef:nullptr;
    if(*output) PetAlarm::retain(*output);
    return output;
}
static void** __fastcall fixtureObject(void* self,void*,void** output) {
    *output=(self==&sourceActorRef)?&objectRef:nullptr;
    if(*output) PetAlarm::retain(*output);
    return output;
}

struct FixtureMoveJob {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references) delete this; }
    virtual bool run(void*,void*) { return phase!=0; }
    virtual void** interrupt(void** output,void*,void*) { *output=nullptr; return output; }
    virtual void trigger(void*,void*,void*,void*,unsigned) {}
    virtual bool accepts(void*,void*,void*,void*,unsigned) { return false; }
    BYTE interruptible=1;
    BYTE padding[3]{};
    unsigned priority=1;
    unsigned references=1;
    unsigned phase=0;
    void* source;
    explicit FixtureMoveJob(void* value):source(value) { PetAlarm::retain(source); }
    ~FixtureMoveJob() { PetAlarm::release(source); }
};
static_assert(sizeof(FixtureMoveJob)==24,"fixture job uses the native six-slot prefix");
static FixtureMoveJob* capturedMoveJob;

static void** __cdecl fixtureMove(void** output,void* source,void* actor,bool) {
    ++moveFactoryCalls;
    capturedSource=source;
    capturedActor=actor;
    auto* job=new(std::nothrow) FixtureMoveJob(source);
    capturedMoveJob=job;
    *output=job;
    return output;
}
static void __fastcall fixtureAction(void* actor,void*,void* action,unsigned,unsigned) {
    ++actionCalls;
    capturedActor=actor;
    capturedAction=action;
}
static void __fastcall fixtureMotion(void* actor,void*,void* motion,bool) {
    ++motionCalls;
    capturedActor=actor;
    capturedMotion=motion;
}
static void __cdecl fixtureReaction(void* actor,void* control,void* source) {
    ++reactionCalls;
    capturedActor=actor;
    capturedSource=source;
    PetAlarm::field<unsigned>(control,0x38)=0; // native FUN_00471940 clears this flag
}

static void patchNative(DWORD va,void* replacement) {
    jump(mappedImage+GameBuild::va(va)-0x400000,replacement);
}
static void installFixtureHelpers() {
    patchNative(0x4616c0,reinterpret_cast<void*>(&fixtureContext));
    patchNative(0x433030,reinterpret_cast<void*>(&fixtureLookup));
    patchNative(0x470e10,reinterpret_cast<void*>(&fixtureObject));
    patchNative(0x46d6d0,reinterpret_cast<void*>(&fixtureMove));
    patchNative(0x419180,reinterpret_cast<void*>(&fixtureAction));
    patchNative(0x471940,reinterpret_cast<void*>(&fixtureReaction));
}

struct ActorStorage {
    void* vtable[9]{};
    BYTE bytes[0x40]{};
};
static ActorStorage actorStorage;
static void* actor() {
    std::memset(&actorStorage,0,sizeof actorStorage);
    actorStorage.vtable[8]=reinterpret_cast<void*>(&fixtureMotion);
    *reinterpret_cast<void**>(&actorStorage)=actorStorage.vtable;
    fixtureActor=&actorStorage;
    return fixtureActor;
}

struct QueueStorage {
    BYTE control[0x80]{};
    BYTE queue[0x20]{};
    void* sentinel[3]{};
};
static void initQueue(QueueStorage& storage) {
    std::memset(&storage,0,sizeof storage);
    storage.sentinel[0]=storage.sentinel;
    storage.sentinel[1]=storage.sentinel;
    *reinterpret_cast<void**>(storage.queue+8)=storage.sentinel;
    *reinterpret_cast<DWORD*>(storage.queue+0xc)=0;
    *reinterpret_cast<void**>(storage.control+0x18)=storage.queue;
}
static DWORD queueCount(const QueueStorage& storage) {
    return *reinterpret_cast<const DWORD*>(storage.queue+0xc);
}
static void clearQueue(QueueStorage& storage) {
    auto remove=native<void(__thiscall*)(void*)>(0x4701c0);
    for(unsigned i=0;i<8&&queueCount(storage);i++) remove(storage.queue);
    check(queueCount(storage)==0,"native intrusive queue empties cleanly");
}
static void* findAlarmJob(QueueStorage& storage) {
    AlarmJob marker(nullptr);
    void* alarmTable=*reinterpret_cast<void**>(&marker);
    void* sentinel=*reinterpret_cast<void**>(storage.queue+8);
    for(void* node=*reinterpret_cast<void**>(sentinel);node!=sentinel;node=*reinterpret_cast<void**>(node)) {
        void* job=*reinterpret_cast<void**>(static_cast<BYTE*>(node)+8);
        if(job&&*static_cast<void**>(job)==alarmTable) return job;
    }
    return nullptr;
}

static void* nativeString(const wchar_t* value) {
    void* result=nullptr;
    native<void*(__cdecl*)(void**,const wchar_t*)>(0x412db0)(&result,value);
    return result;
}
static void releaseNativeString(void*& value) {
    if(value) { PetAlarm::release(value); value=nullptr; }
}

static constexpr DWORD seasonTwoThreeCallbacks[]={
    0x43b660,0x43b840,0x43e6c0,0x43eb50,0x444080,0x443c60,
    0x4468c0,0x446aa0,0x44f850,0x44fa30,0x4411f0,0x4413d0,
    0x4499f0,0x449bd0,0x44d1f0,0x44d170,0x452e70,0x452be0
};
struct CallbackSnapshot { DWORD* address; DWORD value; };
static std::vector<CallbackSnapshot> snapshotSeasonTwoThree() {
    std::vector<CallbackSnapshot> saved;
    for(DWORD va=0x80000;va+4<=mappedImageSize;va+=4) {
        DWORD value=*reinterpret_cast<DWORD*>(mappedImage+va);
        for(DWORD callback:seasonTwoThreeCallbacks) {
            DWORD relocated=static_cast<DWORD>(reinterpret_cast<uintptr_t>(
                mappedImage+GameBuild::va(callback)-0x400000));
            if(value==relocated) { saved.push_back({reinterpret_cast<DWORD*>(mappedImage+va),value}); break; }
        }
    }
    check(saved.size()>=18,"find compiled Season 2 and 3 callback references in mapped PE");
    return saved;
}

static void testProfile(const Profile& p,void* alarm,void* unknown,void* dogName,
                        void* directSource,bool directForm,bool interruptScenario) {
    BYTE script[0x60]{};
    *reinterpret_cast<void**>(script)=mappedImage+GameBuild::va(p.table)-0x400000;
    *reinterpret_cast<DWORD*>(script+stateOf(&p))=0x13572468;
    *reinterpret_cast<DWORD*>(script+stateOf(&p)+4)=0x24681357;
    *reinterpret_cast<DWORD*>(script+stateOf(&p)+8)=0xdeadbeef;
    const DWORD alarmResume=p.table==0x4ea414?0xdeadbeef:0x24681357;
    BYTE beforeScript[sizeof script]; std::memcpy(beforeScript,script,sizeof script);
    QueueStorage storage; initQueue(storage);
    void* gameActor=actor();
    void* eventSource=directForm?directSource:dogName;
    unsigned flags=directForm?0x100:0;

    auto originalFilter=native<Filter>(p.filter);
    auto originalTrigger=native<Trigger>(p.trigger);
    bool baselineAccepted=originalFilter(script,gameActor,storage.control,alarm,eventSource,flags);
    originalTrigger(script,gameActor,storage.control,alarm,eventSource,flags);
    check(baselineAccepted,"native Season 1 filter admits an alarm event");
    check(queueCount(storage)==0,"unmodified Season 1 handler ignores alarm without queueing work");
    check(*reinterpret_cast<DWORD*>(script+stateOf(&p))==0x24681357,
          "native Season 1 handler advances its normal route checkpoint");
    check(*reinterpret_cast<DWORD*>(script+stateOf(&p)+8)==0xdeadbeef,
          "native Season 1 handler preserves neighboring state");

    // Restore the checkpoint before exercising the installed hooks.
    std::memcpy(script,beforeScript,sizeof script);
    auto* callbackTable=reinterpret_cast<void**>(mappedImage+GameBuild::va(p.table)-0x400000);
    auto installedFilter=reinterpret_cast<Filter>(callbackTable[5]);
    auto installedTrigger=reinterpret_cast<Trigger>(callbackTable[4]);
    bool accepted=installedFilter(script,gameActor,storage.control,alarm,eventSource,flags);
    check(accepted,"installed filter preserves native acceptance for first alarm");
    installedTrigger(script,gameActor,storage.control,alarm,eventSource,flags);
    check(queueCount(storage)==1,"Season 1 alarm hook queues one native job");
    check(*reinterpret_cast<DWORD*>(script+stateOf(&p))==alarmResume,
          "alarm hook uses the route's return point after leaving its room");
    check(*reinterpret_cast<DWORD*>(script+stateOf(&p)+8)==0xdeadbeef,
          "alarm hook preserves counters and auxiliary script state");
    check(canonicalSourceRef.references==2,"queued alarm owns exactly one source reference");
    check(contextRef.references==1&&sourceActorRef.references==1&&objectRef.references==1,
          "source name normalization releases temporary native references");
    if(!directForm) check(lookupName==dogName,"name-form alarm resolves the triggering pet actor");

    auto* job=static_cast<AlarmJob*>(findAlarmJob(storage));
    check(job!=nullptr,"native queue contains the mod alarm job");
    check(job&&job->interruptible==1&&job->priority==2,"alarm job uses native interruptible priority prefix");
    check(!installedFilter(script,gameActor,storage.control,alarm,eventSource,flags),
          "duplicate alarm is rejected while the alarm job is queued");
    installedTrigger(script,gameActor,storage.control,alarm,eventSource,flags);
    check(queueCount(storage)==1,"duplicate alarm does not add another job");

    motionCalls=actionCalls=reactionCalls=moveFactoryCalls=0;
    capturedSource=capturedActor=capturedAction=capturedMotion=nullptr;
    auto scheduler=native<void(__thiscall*)(void*,void*)>(0x42f2d0);
    scheduler(storage.control,gameActor);
    check(job->phase==1&&queueCount(storage)==2,"approach queues one native movement job");
    check(moveFactoryCalls==1&&capturedSource==directSource,
          "native GoToObject job factory receives the resolved pet source");
    check(actionCalls==1&&capturedActor==gameActor,"approach clears the neighbor action");
    check(motionCalls==1,"approach applies the native run motion");
    check(*reinterpret_cast<DWORD*>(storage.control+0x38)==2,"approach sets native alarm movement state");
    check(*reinterpret_cast<DWORD*>(script+stateOf(&p))==alarmResume,
          "route checkpoint remains stable while the neighbor approaches");
    check(!installedFilter(script,gameActor,storage.control,alarm,eventSource,flags),
          "duplicate alarm remains suppressed during approach");

    if(interruptScenario) {
        void* output=reinterpret_cast<void*>(1);
        job->interrupt(&output,gameActor,storage.control);
        check(output==nullptr,"interrupted alarm job clears its completion output");
        check(*reinterpret_cast<DWORD*>(storage.control+0x38)==0,
              "interruption restores the native movement control flag");
        check(motionCalls==2&&capturedMotion==nullptr,
              "interruption sends the native stop-motion command");
        check(canonicalSourceRef.references==3,
              "interrupted alarm and movement jobs retain their source until queue cleanup");
        clearQueue(storage);
        check(canonicalSourceRef.references==1,"interruption cleanup balances both source references");
        check(*reinterpret_cast<DWORD*>(script+stateOf(&p))==alarmResume,
              "interrupted alarm returns to the same script checkpoint");
        return;
    }

    check(capturedMoveJob!=nullptr,"approach retained its native movement job for scheduler completion");
    capturedMoveJob->phase=1;
    scheduler(storage.control,gameActor);
    check(job->phase==2&&reactionCalls==1,"pet alarm reaction is dispatched exactly once");
    check(capturedActor==gameActor&&capturedSource==directSource,
          "reaction receives the neighbor and resolved pet source");
    check(*reinterpret_cast<DWORD*>(storage.control+0x38)==0,"reaction clears movement state");
    check(*reinterpret_cast<DWORD*>(script+stateOf(&p))==alarmResume,
          "reaction leaves the Season 1 route checkpoint intact");
    scheduler(storage.control,gameActor);
    check(queueCount(storage)==0,"native scheduler removes completed alarm and movement jobs");
    check(reactionCalls==1,"completed alarm does not replay the pet reaction");
    clearQueue(storage);
    check(canonicalSourceRef.references==1,"completion cleanup balances the alarm and movement references");
    check(contextRef.references==1&&sourceActorRef.references==1&&objectRef.references==1,
          "completion cleanup balances source lookup references");

    // An unrelated trigger must retain the existing native filter and handler behavior.
    QueueStorage noiseStorage; initQueue(noiseStorage);
    BYTE noiseScript[0x60]{};
    *reinterpret_cast<void**>(noiseScript)=mappedImage+GameBuild::va(p.table)-0x400000;
    *reinterpret_cast<DWORD*>(noiseScript+stateOf(&p))=0x11112222;
    *reinterpret_cast<DWORD*>(noiseScript+stateOf(&p)+4)=0x33334444;
    bool nativeNoise=originalFilter(noiseScript,gameActor,noiseStorage.control,unknown,
                                    directSource,0x100);
    DWORD nativeStart=*reinterpret_cast<DWORD*>(noiseScript+stateOf(&p));
    originalTrigger(noiseScript,gameActor,noiseStorage.control,unknown,directSource,0x100);
    DWORD nativeCheckpoint=*reinterpret_cast<DWORD*>(noiseScript+stateOf(&p));
    check(queueCount(noiseStorage)==0,"native nonalarm trigger retains its original no-op behavior");
    check(nativeCheckpoint==0x33334444,
          "native nonalarm trigger advances the route checkpoint to the next state");
    *reinterpret_cast<DWORD*>(noiseScript+stateOf(&p))=nativeStart;
    check(installedFilter(noiseScript,gameActor,noiseStorage.control,unknown,
                          directSource,0x100)==nativeNoise,
          "nonalarm filter result matches the native implementation");
    installedTrigger(noiseScript,gameActor,noiseStorage.control,unknown,directSource,0x100);
    check(queueCount(noiseStorage)==0,"nonalarm event is forwarded without scheduling alarm work");
    check(*reinterpret_cast<DWORD*>(noiseScript+stateOf(&p))==nativeCheckpoint,
          "nonalarm handler preserves its native checkpoint behavior");
}

struct DispatchProbe {
    virtual void addRef() { ++references; }
    virtual void dropRef() {
        check(references>0,"native dispatcher reference never underflows");
        --references;
    }
    virtual bool run(void*,void*) { return complete; }
    virtual void** interrupt(void** output,void*,void*) {
        ++interruptCalls;
        *output=nullptr;
        return output;
    }
    virtual void trigger(void*,void*,void*,void*,unsigned) { ++triggerCalls; }
    virtual bool accepts(void*,void*,void*,void*,unsigned) { ++acceptCalls; return true; }
    BYTE interruptible=1;
    BYTE padding[3]{};
    unsigned priority=2;
    unsigned references=1;
    unsigned interruptCalls=0;
    unsigned triggerCalls=0;
    unsigned acceptCalls=0;
    bool complete=false;
};
static_assert(sizeof(DispatchProbe)==32,"dispatcher probe preserves the native six-slot job prefix");

static void testNativeDispatcher(void* alarm,void* source,void* gameActor) {
    QueueStorage storage; initQueue(storage);
    DispatchProbe probe;
    probe.priority=3; // Lower priority than the alarm (2) and movement (1) jobs.
    native<void(__thiscall*)(void*,void*,void*,bool)>(0x42f250)(
        storage.control,&probe,gameActor,false);
    probe.dropRef(); // Transfer the initial reference to the native queue.
    auto* table=reinterpret_cast<void**>(mappedImage+GameBuild::va(profiles[0].table)-0x400000);
    BYTE state[0x60]{};
    *reinterpret_cast<void**>(state)=table;
    *reinterpret_cast<DWORD*>(state+stateOf(&profiles[0]))=0x11112222;
    *reinterpret_cast<DWORD*>(state+stateOf(&profiles[0])+4)=0x33334444;
    auto installedTrigger=reinterpret_cast<Trigger>(table[4]);
    installedTrigger(state,gameActor,storage.control,alarm,source,0x100);
    check(queueCount(storage)==2,"dispatcher fixture queues the alarm below its accepting probe");
    auto scheduler=native<void(__thiscall*)(void*,void*)>(0x42f2d0);
    scheduler(storage.control,gameActor);
    auto* alarmJob=static_cast<AlarmJob*>(findAlarmJob(storage));
    check(alarmJob&&alarmJob->phase==1,"native scheduler advances the alarm to phase one");
    check(queueCount(storage)==3,"approach adds the movement job above the alarm and probe");
    check(*reinterpret_cast<DWORD*>(storage.control+0x38)==2,
          "phase one sets the alarm movement flag before dispatch");
    auto dispatch=native<bool(__thiscall*)(void*,void*,void*,void*,unsigned)>(0x432320);
    check(dispatch(storage.control,gameActor,nullptr,source,0x100),
          "native trigger dispatcher accepts an interruptible job event");
    check(probe.acceptCalls==1,"native trigger dispatcher calls the job acceptance slot");
    check(probe.interruptCalls==0,"native trigger dispatcher leaves the accepting probe queued");
    check(probe.triggerCalls==1,"native trigger dispatcher invokes the job trigger slot");
    check(queueCount(storage)==1,"native trigger dispatcher removes the movement and alarm jobs");
    check(*reinterpret_cast<DWORD*>(storage.control+0x38)==0,
          "native dispatcher interruption restores the movement flag");
    check(canonicalSourceRef.references==1,
          "native dispatcher balances movement and alarm source references");
    check(*reinterpret_cast<DWORD*>(state+stateOf(&profiles[0]))==0x33334444,
          "interrupted Season 1 alarm keeps its script route checkpoint");
    probe.complete=true;
    scheduler(storage.control,gameActor);
    check(queueCount(storage)==0&&probe.references==0,
          "native scheduler cleans up the accepting fixture job after dispatch");
}

static void runImage(const wchar_t* path,const wchar_t*) {
    mappedImage=mapGame(path);
    image=mappedImage;
    installFixtureHelpers();

    void* alarm=nativeString(L"alarm");
    void* unknown=nativeString(L"fixture_unrelated_event");
    void* dogName=nativeString(L"dog");
    check(alarm&&unknown&&dogName,"native engine string constructor works without process startup");
    *native<void**>(0x524488)=alarm;
    *native<void**>(0x521bac)=dogName;
    // These lazily initialized event names are null in a raw image because its
    // CRT entry point is intentionally not called. Null comparisons are valid.
    for(DWORD va:{0x524988,0x524998,0x5249a4,0x5249ac,0x5249b8,0x5249c4})
        *native<void**>(va)=nullptr;
    fixtureDogName=dogName;
    contextRef.references=sourceActorRef.references=objectRef.references=canonicalSourceRef.references=1;
    void* directSource=&canonicalSourceRef;
    auto s23=snapshotSeasonTwoThree();

    const Profile* damaged=&profiles[3];
    auto* damagedSlots=reinterpret_cast<void**>(mappedImage+GameBuild::va(damaged->table)-0x400000);
    void* saved=damagedSlots[5];
    damagedSlots[5]=reinterpret_cast<void*>(0x12345678);
    BYTE* originalSlots[6][2]{};
    for(size_t i=0;i<_countof(profiles);i++) {
        auto* table=reinterpret_cast<void**>(mappedImage+GameBuild::va(profiles[i].table)-0x400000);
        originalSlots[i][0]=reinterpret_cast<BYTE*>(table[4]);
        originalSlots[i][1]=reinterpret_cast<BYTE*>(table[5]);
    }
    check(!install(mappedImage),"installer rejects one altered Season 1 callback table");
    for(size_t i=0;i<_countof(profiles);i++) {
        auto* table=reinterpret_cast<void**>(mappedImage+GameBuild::va(profiles[i].table)-0x400000);
        check(table[4]==originalSlots[i][0]&&table[5]==originalSlots[i][1],
              "failed installation leaves all callback tables untouched");
    }
    damagedSlots[5]=saved;
    check(install(mappedImage),"install all six Season 1 alarm hook pairs");
    for(const auto& p:profiles) {
        auto* table=reinterpret_cast<void**>(mappedImage+GameBuild::va(p.table)-0x400000);
        check(table[4]==reinterpret_cast<void*>(&triggerHook)&&
              table[5]==reinterpret_cast<void*>(&filterHook),
              "each Season 1 trigger and filter slot points to the installed hooks");
    }
    check(!install(mappedImage),"installer rejects an already hooked callback table");
    for(const auto& item:s23)
        check(*item.address==item.value,"Season 2 and 3 callback table references stay unchanged");

    for(size_t i=0;i<_countof(profiles);i++) {
        for(unsigned form=0;form<2;form++) {
            bool interrupt=(i==0&&form==0);
            testProfile(profiles[i],alarm,unknown,dogName,directSource,form!=0,interrupt);
        }
    }
    testNativeDispatcher(alarm,directSource,actor());

    *native<void**>(0x524488)=nullptr;
    releaseNativeString(alarm);
    releaseNativeString(unknown);
    releaseNativeString(dogName);
    check(canonicalSourceRef.references==1&&contextRef.references==1&&
          sourceActorRef.references==1&&objectRef.references==1,
          "all fixture smart references balance at image teardown");
    check(fixtureAllocations==fixtureFrees,"native allocator/free patches balance allocations");
    std::wcout<<L"Mapped "<<path<<L" at 0x"<<std::hex
              <<reinterpret_cast<uintptr_t>(mappedImage)<<std::dec<<L".\n";
    std::wcout<<L"PASS: "<<path<<L"; "<<checks
              <<L" cumulative behavioral checks; six Season 1 tables, both source forms, native queue, interruption and completion.\n";
    PetAlarm::image=nullptr; GameBuild::select84(false);
    VirtualFree(mappedImage,0,MEM_RELEASE);
    mappedImage=nullptr;
    mappedImageSize=0;
}


static void runInvestigate(const wchar_t* path,const wchar_t* xmlPath) {
    if(!VirtualAlloc(reinterpret_cast<void*>(0x400000),0x350000,MEM_RESERVE,PAGE_NOACCESS)) std::exit(8);
    mappedImage=mapGame(path);
    image=mappedImage;
    HMODULE xml=LoadLibraryW(xmlPath);
    check(xml!=nullptr,"load Build 84 Loader.dll without game startup");
    check(HostGuard::loaderMatches(xml,HostGuard::Build::B84),"Build 84 Loader.dll hash accepted");
    const bool ok=installInvestigate(mappedImage,reinterpret_cast<BYTE*>(xml));
    if(!ok) std::cerr<<"investigate failure step: "<<investigateFailure<<std::endl;
    check(ok,"investigate hooks install on Build 84 (six prologues, SEH handlers and Season 2/3 tables validated)");
    check(investigateReady,"investigate runtime ready");
    for(auto& h:investigateHooks) check(h.entry[0]==0xe9,"hook entry detoured");
    std::cerr<<"investigate hooks installed on Build 84"<<std::endl;
    PetAlarm::image=nullptr; GameBuild::select84(false);
}
int wmain(int argc,wchar_t** argv) {
    if(!VirtualAlloc(reinterpret_cast<void*>(0x400000),0x350000,MEM_RESERVE,PAGE_NOACCESS))return 8;
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    AddVectoredExceptionHandler(1,[](EXCEPTION_POINTERS* p)->LONG {
        if(p->ExceptionRecord->ExceptionCode==0xe06d7363) return EXCEPTION_CONTINUE_SEARCH;
        std::cerr<<"Exception 0x"<<std::hex<<p->ExceptionRecord->ExceptionCode<<" at 0x"
                 <<p->ExceptionRecord->ExceptionAddress;
        uintptr_t address=reinterpret_cast<uintptr_t>(p->ExceptionRecord->ExceptionAddress);
        uintptr_t begin=reinterpret_cast<uintptr_t>(mappedImage);
        if(mappedImage&&address>=begin&&address<begin+mappedImageSize)
            std::cerr<<" (game RVA 0x"<<std::hex<<(address-begin)<<std::dec<<")";
        std::cerr<<"\n";
        ExitProcess(1);
    });
    if(argc<2) {
        std::cerr<<"Usage: test_native.exe <StopWoody game.exe> [JoWooD game.exe ...]\n";
        return 2;
    }
    runImage(argv[1],nullptr);
    if(argc>2) { runInvestigate(argv[1],argv[2]); }
    std::wcout<<L"PASS: "<<checks<<L" total native regression checks.\n";
    return 0;
}

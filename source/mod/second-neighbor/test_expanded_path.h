#pragma once

static void expandedPathCountNative(const std::vector<PathXml::Step>& steps,unsigned& count) {
    for(const auto& step:steps) {
        if(step.kind==PathXml::Kind::Native)++count;
        expandedPathCountNative(step.children,count);
    }
}

static bool expandedPathReadable(const void* pointer,size_t bytes) {
    if(!pointer||!bytes)return false;
    MEMORY_BASIC_INFORMATION info{};
    if(VirtualQuery(pointer,&info,sizeof(info))!=sizeof(info)||info.State!=MEM_COMMIT
        ||(info.Protect&(PAGE_GUARD|PAGE_NOACCESS)))return false;
    uintptr_t begin=reinterpret_cast<uintptr_t>(pointer);
    uintptr_t region=reinterpret_cast<uintptr_t>(info.BaseAddress);
    uintptr_t offset=begin-region;
    return begin>=region&&offset<=info.RegionSize&&bytes<=info.RegionSize-offset;
}

static bool expandedPathString(void* object,std::wstring& out) {
    if(!expandedPathReadable(object,12))return false;
    const wchar_t* begin=field<const wchar_t*>(object,4);
    const wchar_t* end=field<const wchar_t*>(object,8);
    uintptr_t first=reinterpret_cast<uintptr_t>(begin),last=reinterpret_cast<uintptr_t>(end);
    if(!begin||last<first||(last-first)%sizeof(wchar_t)||(last-first)/sizeof(wchar_t)>128
        ||!expandedPathReadable(begin,last-first))return false;
    for(const wchar_t* p=begin;p!=end;++p)if(*p<32)return false;
    out.assign(begin,end);return !out.empty();
}

static std::wstring expandedPathJobString(void* job,unsigned offset) {
    std::wstring out;
    void* value=field<void*>(job,offset);
    return expandedPathString(value,out)?out:L"";
}

static DWORD expandedPathAddress(const void* pointer) {
    uintptr_t value=reinterpret_cast<uintptr_t>(pointer);
    uintptr_t base=reinterpret_cast<uintptr_t>(image);
    return value>=base&&value<base+0x350000
        ?static_cast<DWORD>(value-base+0x400000):static_cast<DWORD>(value);
}

static DWORD expandedPathRun(void* job) { return expandedPathAddress(method<void*>(job,8)); }

// The parser/runner tests must not execute child jobs. Some native action
// constructors require a fully-running game world, so replace only those
// factories in the raw-mapped image with small refcounted test descriptors.
// Native Sequence/Append and the production path interpreter remain intact.
enum ExpandedFakeKind : DWORD { ExpandedFakeUse=1,ExpandedFakeApproach,ExpandedFakeEnter,
    ExpandedFakeRemove,ExpandedFakeReplace,ExpandedFakePlace,ExpandedFakeObjectState,
    ExpandedFakeActivity,ExpandedFakeSpeed,ExpandedFakeEvent,ExpandedFakeReact };
struct ExpandedFakeVtable { void* addRef;void* dropRef;void* run; };
struct ExpandedFakeObject {
    ExpandedFakeVtable* vtable;
    LONG references;
    DWORD reserved;
    void* primary;
    void* secondary;
    DWORD flags;
    DWORD kind;
    void* extra;
    DWORD scalar;
};
static_assert(offsetof(ExpandedFakeObject,primary)==0xc,"fake job strings use native offsets");
static unsigned expandedFakeLive;
static ExpandedFakeVtable expandedFakeTables[12];
static void __fastcall expandedFakeAddRef(void* object,void*) {
    auto* fake=static_cast<ExpandedFakeObject*>(object);check(fake->references>0,"fake native child remains live");++fake->references;
}
static void __fastcall expandedFakeDropRef(void* object,void*) {
    auto* fake=static_cast<ExpandedFakeObject*>(object);
    check(fake->references>0,"fake native child refcount does not underflow");
    if(--fake->references==0) {
        if(fake->kind!=ExpandedFakePlace&&fake->kind!=ExpandedFakeReplace)release(fake->primary);
        release(fake->secondary);release(fake->extra);delete fake;--expandedFakeLive;
    }
}
static ExpandedFakeObject* expandedFakeCreate(void* primary,void* secondary,ExpandedFakeKind kind,
    DWORD run=0x46aa40,DWORD flags=0,DWORD scalar=0) {
    (void)run; // The test vtable assigns one stable native Run RVA per descriptor kind.
    auto* fake=new ExpandedFakeObject{};
    fake->vtable=&expandedFakeTables[kind];fake->references=1;
    fake->primary=primary;fake->secondary=secondary;fake->kind=kind;fake->flags=flags;fake->scalar=scalar;
    retain(primary);retain(secondary);++expandedFakeLive;return fake;
}
static void expandedFakeInitTables() {
    for(auto& table:expandedFakeTables) { table.addRef=reinterpret_cast<void*>(&expandedFakeAddRef);table.dropRef=reinterpret_cast<void*>(&expandedFakeDropRef);table.run=native<void*>(0x46aa40); }
    expandedFakeTables[ExpandedFakeUse].run=native<void*>(0x46aa40);
    expandedFakeTables[ExpandedFakeApproach].run=native<void*>(0x4347f0);
}
static void** __cdecl expandedFakeUse(void** out,void* target,void* action,bool option,bool repeat) {
    *out=expandedFakeCreate(target,action,ExpandedFakeUse,0x46aa40,(option?1u:0u)|(repeat?2u:0u));return out;
}
static void** __cdecl expandedFakeApproach(void** out,void* target,bool enter) {
    *out=expandedFakeCreate(target,nullptr,ExpandedFakeApproach,0x4347f0,enter?1u:0u);return out;
}
static void** __cdecl expandedFakeEnter(void** out,void* target,void* alternative) {
    *out=expandedFakeCreate(target,alternative,ExpandedFakeEnter);return out;
}
static void** __cdecl expandedFakeApproachSequence(void** out,void* target,void* children,bool interruptible) {
    auto* fake=expandedFakeCreate(target,children,ExpandedFakeApproach,0x4347f0,interruptible?1u:0u);
    *out=fake;return out;
}
static void** __fastcall expandedFakeRemove(void** out,void*,void** target) {
    *out=expandedFakeCreate(target?*target:nullptr,nullptr,ExpandedFakeRemove);return out;
}
static void** __fastcall expandedFakeReplace(void** out,void*,void** from,void** to) {
    (void)from; // Native Replace stores its activation flags at +0x0c.
    *out=expandedFakeCreate(nullptr,to?*to:nullptr,ExpandedFakeReplace);return out;
}
static void** __fastcall expandedFakePlace(void** out,void*,void** object,void** room) {
    (void)object; // The placement functor's first native slot is opaque to this test.
    *out=expandedFakeCreate(nullptr,room?*room:nullptr,ExpandedFakePlace);return out;
}
static void** __fastcall expandedFakeObjectState(void** out,void*,void** object,void** value) {
    (void)object; // Native ObjectState's first opaque argument is not a string ref.
    *out=expandedFakeCreate(nullptr,value?*value:nullptr,ExpandedFakeObjectState);return out;
}
static void** __fastcall expandedFakeActivity(void** out,void*,void** name) {
    *out=expandedFakeCreate(name?*name:nullptr,nullptr,ExpandedFakeActivity);return out;
}
static void** __fastcall expandedFakeSpeed(void** out,void*,unsigned* speed) {
    *out=expandedFakeCreate(nullptr,nullptr,ExpandedFakeSpeed,0x46aa40,0,speed?*speed:0);return out;
}
static void** __cdecl expandedFakeEvent(void** out,void* event) {
    *out=expandedFakeCreate(nullptr,nullptr,ExpandedFakeEvent,0x46aa40,0,reinterpret_cast<DWORD>(event));return out;
}
static void** __cdecl expandedFakeWrap(void** out,void* functor) {
    auto* source=static_cast<ExpandedFakeObject*>(functor);
    auto kind=static_cast<ExpandedFakeKind>(source->kind);
    void* primary=(kind==ExpandedFakePlace||kind==ExpandedFakeReplace)?nullptr:source->primary;
    auto* fake=expandedFakeCreate(primary,source->secondary,kind,0x46aa40,source->flags,source->scalar);
    fake->extra=source->extra;retain(fake->extra);*out=fake;return out;
}
static void** __cdecl expandedFakeReact(void** out,void* target,unsigned anger,unsigned mode) {
    *out=expandedFakeCreate(target,nullptr,ExpandedFakeReact,0x46aa40,anger,mode);return out;
}
static void** __cdecl expandedFakeReactAction(void** out,void* target,unsigned anger,unsigned mode,void* action,void* source) {
    auto* fake=expandedFakeCreate(target,action,ExpandedFakeReact,0x46aa40,anger,mode);
    fake->extra=source;retain(source);*out=fake;return out;
}
static void** __cdecl expandedFakeReactSequence(void** out,void* target,unsigned anger,unsigned mode,void* sequence) {
    auto* fake=expandedFakeCreate(target,nullptr,ExpandedFakeReact,0x46aa40,anger,mode);
    fake->extra=sequence;if(sequence)retain(sequence);*out=fake;return out;
}
struct ExpandedFakePatch {
    struct Entry { DWORD va;void* replacement;BYTE original[5]; };
    Entry entries[16];size_t count=0;
    void add(DWORD va,void* replacement) {
        auto& entry=entries[count++];entry.va=va;entry.replacement=replacement;
        memcpy(entry.original,native<BYTE*>(va),sizeof(entry.original));jump(native<BYTE*>(va),replacement);
    }
    ExpandedFakePatch() {
        expandedFakeInitTables();
        add(0x46f1b0,reinterpret_cast<void*>(&expandedFakeUse));
        add(0x434cc0,reinterpret_cast<void*>(&expandedFakeApproach));
        add(0x434d50,reinterpret_cast<void*>(&expandedFakeApproachSequence));
        add(0x46b030,reinterpret_cast<void*>(&expandedFakeEnter));
        add(0x43be40,reinterpret_cast<void*>(&expandedFakeRemove));
        add(0x43bda0,reinterpret_cast<void*>(&expandedFakeReplace));
        add(0x43bed0,reinterpret_cast<void*>(&expandedFakePlace));
        add(0x441750,reinterpret_cast<void*>(&expandedFakeObjectState));
        add(0x44bba0,reinterpret_cast<void*>(&expandedFakeActivity));
        add(0x4498e0,reinterpret_cast<void*>(&expandedFakeSpeed));
        add(0x473a20,reinterpret_cast<void*>(&expandedFakeWrap));
        add(0x473aa0,reinterpret_cast<void*>(&expandedFakeEvent));
        add(0x473670,reinterpret_cast<void*>(&expandedFakeReact));
        add(0x473700,reinterpret_cast<void*>(&expandedFakeReactAction));
        add(0x473790,reinterpret_cast<void*>(&expandedFakeReactSequence));
        add(0x452d30,reinterpret_cast<void*>(&expandedFakeObjectState));
    }
    ~ExpandedFakePatch() { while(count) { auto& entry=entries[--count];memcpy(native<BYTE*>(entry.va),entry.original,sizeof(entry.original)); } }
};

static DWORD expandedPathFakeKind(void* job) {
    return expandedPathReadable(job,sizeof(ExpandedFakeObject))?field<DWORD>(job,0x18):0;
}

static std::vector<void*> expandedPathSequenceChildren(void* job) {
    std::vector<void*> out;
    if(!job||method<void*>(job,8)!=native<void*>(0x46d780))return out;
    void* sentinel=field<void*>(job,0x10);
    if(!expandedPathReadable(sentinel,4))return out;
    void* node=field<void*>(sentinel,0);
    for(unsigned i=0;node&&node!=sentinel&&i<64;++i) {
        if(!expandedPathReadable(node,12))return {};
        out.push_back(field<void*>(node,8));node=field<void*>(node,0);
    }
    return out;
}

static void* expandedPathObserveActor;
static bool expandedPathPublishedAtQueue;
static std::vector<void*> expandedPathPublishedChildren;

static void testExpandedPathTemplates() {
    stage="expanded stock path parse and zero native blocks";
    check(_countof(routines)==16,"native harness exposes all 16 stock routines");
    for(size_t route=0;route<_countof(routines);++route) {
        PathXml::Config config;std::string error;
        bool parsed=NeighborPathJson::parse(jsonPathTemplate(routines[route].level),routines[route].level,config,error);
        if(!parsed)std::cerr<<"expanded path parse "<<PathXml::utf8(routines[route].level)<<": "<<error<<"\n";
        check(parsed,"production stock template parses for every stock route");
        if(!parsed)continue;
        check(config.actors[0].present&&config.actors[0].expanded,
            "every stock neighbor template selects the production expanded runner");
        check(validateNativeSteps(config,error),"production stock template validates against its native route");
        unsigned nativeBlocks=0;
        for(const auto& actor:config.actors)expandedPathCountNative(actor.steps,nativeBlocks);
        if(nativeBlocks)std::cerr<<"expanded path native blocks "<<PathXml::utf8(routines[route].level)
            <<" count="<<nativeBlocks<<"\n";
        check(nativeBlocks==0,"production expanded templates contain zero native blocks");
    }
}

struct ExpandedPathFixture {
    Ref level,firstName,secondName,first,second,messages,roomName,room;
    PianoWorld world;
    InvestigationEvents events;

    ExpandedPathFixture() {
        native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
        firstName.value=makeString(L"neighbor");secondName.value=makeString(L"neighbor2");
        first.value=makeActor(level.value,firstName.value);second.value=makeActor(level.value,secondName.value);
        field<void*>(&world,4)=level.value;field<unsigned>(&world,0x38)=~0u;
        field<void*>(&world,0x10)=&events;field<unsigned>(&world,0x84)=2;
        field<void*>(&world,0x30)=native<void*(__cdecl*)()>(0x42f620)();
        reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x93d0)(&messages.value);
        field<void*>(&world,8)=messages.value;
        loadInvestigationObjects(&world);

        roomName.value=makeString(L"kit");POINT low{0,420},high{800,420};
        native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(
            &room.value,&roomName.value,&low,&high);
        auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(
            static_cast<BYTE*>(level.value)+0x10,&roomName.value);
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&room.value);

        struct Spec { const wchar_t* name;const char* actions; };
        static const Spec specs[]={
            {L"lir/score","enter;play_piano_normally;play_piano_noangry;look_angry;play_piano_offkey"},
            {L"lir/scoresmeared","play_piano_offkey;repair;clean"},
            {L"kit/football","fly_into_kitchen;inv;kick"},
            {L"kit/bowlingball","kick"},{L"kit/window","shout;throw_bowling"},
            {L"anc/flower","sniff"},{L"anc/deadflower","sniff"},{L"anc/stinkflower","sniff"},
            {L"toi/toilet",""},{L"toi/toiletstuffed","repair;clean"},
            {L"anc/phone",""},{L"anc/phoneringing","phone"},
            {L"kit/lease-a","useA"},{L"kit/lease-b","useB"},
            {L"lir/sofa","sit"},{L"lir/sofa_fartbag","surprise"}
        };
        std::string xml="<?xml version='1.0'?>";
        for(const auto& spec:specs) {
            const int hotspotY=!wcscmp(spec.name,L"lir/sofa")?410:420;
            const bool sofa=!wcscmp(spec.name,L"lir/sofa")||!wcscmp(spec.name,L"lir/sofa_fartbag");
            xml+="<object name='"+PathXml::utf8(spec.name)+"' gfx='fixture'>"
                "<hotspot name='neighbor' offset='600/"+std::to_string(hotspotY)+"'/>"
                "<hotspot name='neighbor_out' offset='600/"+std::to_string(hotspotY)+"'/>";
            xml+=sofa
                ?"<action name='enter' actor='neighbor' actoranim='inv' objanim='neighbor_enter' objnextanim='neighbor_sit' time='2' noise='0'/>"
                :"<action name='enter' actor='neighbor' actoranim='ms0' time='0' noise='0'/>";
            std::stringstream actions(spec.actions);std::string action;
            while(std::getline(actions,action,';'))if(!action.empty())xml+="<action name='"+action
                +"' actor='neighbor' actoranim='ms0' time='0' noise='0'/>";
            xml+="</object>";
        }
        applyInvestigationXml(&world,xml.c_str());
        for(const auto& spec:specs) {
            Ref key,object;key.value=makeString(spec.name);
            native<Lookup>(0x433030)(level.value,&object.value,key.value);
            if(!object.value)continue;
            retain(room.value);field<void*>(object.value,0x1c)=room.value;
            field<unsigned>(object.value,0x14)|=0x20;
            field<LONG>(object.value,0x28)=600;field<LONG>(object.value,0x2c)=420;
        }
        native<void(__thiscall*)(void*,void*)>(0x41af70)(&world,first.value);
        native<void(__thiscall*)(void*,void*)>(0x41af70)(&world,second.value);
        field<LONG>(first.value,0x28)=100;field<LONG>(first.value,0x2c)=420;
        field<LONG>(second.value,0x28)=700;field<LONG>(second.value,0x2c)=420;
    }
    ~ExpandedPathFixture() {
        clearJobs(first.value);clearJobs(second.value);
        void* head=field<void*>(&world,0x30);
        for(void* node=field<void*>(head,0);node!=head;) {
            void* next=field<void*>(node,0);
            release(field<void*>(node,8));freeNative(node);node=next;
        }
        freeNative(head);
        check(world.references==1,"expanded fixture releases native world references");
    }
};

static void expandedPathConfigure(ExpandedPathFixture& fixture,const wchar_t* level,
    Ref& levelName,const std::string* custom=nullptr,bool nsc=false) {
    pathStore.clear();levelName.value=makeString(level);field<void*>(&fixture.world,0x6c)=levelName.value;
    pathStore.world=&fixture.world;pathStore.level=fixture.level.value;
    std::string error;bool parsed=custom?(nsc?NeighborPathNsc::parse(*custom,level,pathStore.config,error):PathXml::parse(*custom,level,pathStore.config,error)):NeighborPathJson::parse(jsonPathTemplate(level),level,pathStore.config,error);
    if(!parsed)std::cerr<<"expanded path config "<<PathXml::utf8(level)<<": "<<error<<"\n";
    check(parsed,"expanded runner fixture parses with the production schedule compiler");
    if(parsed)check(validateNativeSteps(pathStore.config,error),"expanded runner fixture validates against its route");
}

static void testExpandedJsonInitialization() {
    stage="fresh neighbor2 carriers honor JSON start on every profile";
    NativeStrings strings;ExpandedPathFixture fixture;
    for(size_t route=0;route<_countof(routines);++route) {
        pathStore.clear();clearJobs(fixture.second.value);
        Ref levelName;levelName.value=makeString(routines[route].level);
        field<void*>(&fixture.world,0x6c)=levelName.value;
        pathStore.world=&fixture.world;pathStore.level=fixture.level.value;
        const std::string json=R"JSON({"version":1,"actors":[{"actor":"neighbor2","start":"reverse","paths":[{"name":"original","state":0,"steps":[{"do":"wait","time":4}]},{"name":"reverse","state":77,"steps":[{"do":"wait","time":9}]}]}]})JSON";
        std::string error;
        check(NeighborPathJson::parse(json,routines[route].level,pathStore.config,error),
            "custom reverse start parses for each native carrier");
        initialize(&fixture.world,fixture.second.value);
        void* schedule=nullptr;
        for(void* job:jobs(fixture.second.value))if(method<void*>(job,8)==native<void*>(routes[route].run))schedule=job;
        check(schedule!=nullptr,"JSON initialization retains the real stock carrier");
        if(!schedule)continue;
        check(field<unsigned>(schedule,routes[route].state)==0
            &&field<unsigned>(schedule,routes[route].checkpoint)==0,
            "fresh JSON carrier is zero rather than a native phase offset");
        runExpandedPath(route,schedule,&fixture.world,fixture.second.value,1);
        check(pathStore.actors[1].remaining==9&&field<unsigned>(schedule,routes[route].state)==77,
            "the production interpreter runs JSON start rather than entry zero or native start");
        auto before=jobs(fixture.second.value);
        initialize(&fixture.world,fixture.second.value);
        check(jobs(fixture.second.value)==before&&field<unsigned>(schedule,routes[route].state)==77,
            "existing JSON queues keep their current continuation on repeated placement");
    }
    pathStore.clear();clearJobs(fixture.second.value);
}

static void expandedPathSetActive(ExpandedPathFixture& fixture,const wchar_t* name,bool active) {
    Ref key,object;key.value=makeString(name);
    native<Lookup>(0x433030)(fixture.level.value,&object.value,key.value);
    check(object.value!=nullptr,"native expanded path fixture object resolves");
    if(object.value) {
        unsigned flags=field<unsigned>(object.value,0x14);
        field<unsigned>(object.value,0x14)=active?flags|0x20:flags&~0x20u;
    }
}

static void expandedPathNativeCase(ExpandedPathFixture& fixture,Queue enqueue,const wchar_t* level,
    size_t route,int who,unsigned start,unsigned checkpoint,unsigned resumeInput,unsigned anger,
    unsigned expectedState,unsigned expectedCheckpoint,unsigned expectedResume,const char* label,
    bool expectNoJobs=false) {
    void* actor=who?fixture.second.value:fixture.first.value;
    clearJobs(fixture.first.value);clearJobs(fixture.second.value);
    if(!capturedJobs.empty())finishCaptured();
    Ref levelName;expandedPathConfigure(fixture,level,levelName);
    Ref job;native<Input>(routines[route].factory)(&job.value,&fixture.world,0);
    check(job.value!=nullptr,"expanded state sample gets the real native route job");
    if(!job.value)return;
    field<unsigned>(job.value,routes[route].state)=start;
    field<unsigned>(job.value,routes[route].checkpoint)=checkpoint;
    field<unsigned>(job.value,routes[route].state+8)=resumeInput;
    field<BYTE>(job.value,0x18)=static_cast<BYTE>(anger);
    enqueue(actor,job.value,&fixture.world,false);
    bool finished=runExpandedPath(route,job.value,&fixture.world,actor,who);
    unsigned state=field<unsigned>(job.value,routes[route].state);
    unsigned checkpointOut=field<unsigned>(job.value,routes[route].checkpoint);
    unsigned resumeOut=field<unsigned>(job.value,routes[route].state+8);
    std::cout<<"TRACE expanded "<<label<<" finished="<<finished<<" state="<<state
        <<" checkpoint="<<checkpointOut<<" resume="<<resumeOut
        <<" expected="<<expectedState<<"/"<<expectedCheckpoint<<"/"<<expectedResume
        <<" queued="<<capturedJobs.size()<<"\n";
    check(state==expectedState,"expanded stock case publishes the exact native state");
    check(checkpointOut==expectedCheckpoint,"expanded stock case publishes the exact checkpoint");
    check(resumeOut==expectedResume,"expanded stock case publishes the exact resume field");
    if(expectNoJobs)check(capturedJobs.empty(),"expanded idle tutorial state queues no jobs");
    finishCaptured();pathStore.clear();clearJobs(fixture.first.value);clearJobs(fixture.second.value);
}

static void testExpandedPathExitFields() {
    stage="expanded stock native checkpoint and resume fields";
    NativeStrings strings;ExpandedPathFixture fixture;Queue enqueue=queueOriginal;
    ExpandedFakePatch fakeFactories;
    queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    expandedPathNativeCase(fixture,enqueue,L"level_piano",2,0,4,4,99,0,5,4,20,"piano.s4.normal");
    expandedPathNativeCase(fixture,enqueue,L"level_piano",2,0,4,4,99,1,6,4,1,"piano.s4.angry");
    expandedPathNativeCase(fixture,enqueue,L"level_piano",2,0,15,15,99,0,16,15,16,"piano.s15");
    expandedPathNativeCase(fixture,enqueue,L"level_piano",2,0,16,16,99,0,1,1,1,"piano.s16.normal",true);
    expandedPathNativeCase(fixture,enqueue,L"level_piano",2,0,17,17,0,0,18,17,0,"piano.s17");
    expandedPathNativeCase(fixture,enqueue,L"level_piano",2,0,18,18,0,0,19,19,0,"piano.s18");
    expandedPathNativeCase(fixture,enqueue,L"level_piano",2,0,17,17,99,0,18,17,99,"piano.s17.resume-preserved");
    expandedPathNativeCase(fixture,enqueue,L"level_piano",2,0,18,18,99,0,19,19,99,"piano.s18.resume-preserved");
    expandedPathNativeCase(fixture,enqueue,L"level_piano",2,0,19,19,20,0,20,20,20,"piano.s19.resume20",true);
    expandedPathSetActive(fixture,L"toi/toilet",true);
    expandedPathSetActive(fixture,L"toi/toiletstuffed",false);
    expandedPathNativeCase(fixture,enqueue,L"level_piano",2,1,16,16,99,0,6,6,1,"piano.neighbor2.s16",true);
    expandedPathNativeCase(fixture,enqueue,L"tutorial_2",14,0,0,0,0,0,0,0,0,"tutorial2.s0",true);
    expandedPathNativeCase(fixture,enqueue,L"tutorial_3",15,0,0,0,0,0,0,0,0,"tutorial3.s0",true);
    pathStore.clear();queueOriginal=enqueue;
}

static void testExpandedReverseBathContinuation() {
    stage="reverse bath continuation uses actor inventory across interpreter resets";
    NativeStrings strings;ExpandedPathFixture fixture;ExpandedFakePatch fakeFactories;
    Queue enqueue=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    Ref levelName;expandedPathConfigure(fixture,L"level_bath",levelName);
    const auto config=pathStore.config;
    Ref marker;marker.value=makeString(L"neighbor2_bath_candy_pending");
    auto count=[&](void* actor) { return native<unsigned(__thiscall*)(void*,void*)>(0x4305b0)(actor,marker.value); };
    Ref object;pathLookup(object,&fixture.world,L"neighbor2_bath_candy_pending");
    check(!object.value,"private continuation item needs no level object or graphic");
    const unsigned messagesBefore=field<unsigned>(fixture.messages.value,0xc);
    PathXml::Step item;item.kind=PathXml::Kind::Inventory;item.actor=L"self";
    item.object=L"neighbor2_bath_candy_pending";
    auto change=[&](LONG delta) {
        item.value=std::to_wstring(delta);
        runPathInstruction(item,pathStore.actors[1],nullptr,&fixture.world,fixture.second.value,1,3);
    };
    PathXml::Step read;read.kind=PathXml::Kind::Test;read.type=L"inventory";
    read.actor=L"self";read.object=item.object;read.variable=L"marker_read";
    change(1);change(2);change(-1);
    programTest(read,pathStore.actors[1],&fixture.world,fixture.second.value);
    check(count(fixture.second.value)==2&&pathStore.actors[1].variables.at(L"marker_read")==L"2",
        "native unknown inventory keys add, subtract and read their actual count");
    change(-1000000);
    programTest(read,pathStore.actors[1],&fixture.world,fixture.second.value);
    check(count(fixture.second.value)==0&&count(fixture.first.value)==0
        &&pathStore.actors[1].variables.at(L"marker_read")==L"0",
        "private marker clamps at zero and never changes the first neighbor inventory");
    check(field<unsigned>(fixture.messages.value,0xc)==messagesBefore,
        "private inventory reads and writes emit no graphic, sound or UI messages");

    Ref job;native<Input>(routines[3].factory)(&job.value,&fixture.world,0);
    enqueue(fixture.second.value,job.value,&fixture.world,false);
    auto bind=[&](unsigned entry) {
        finishCaptured();pathStore.clear();pathStore.world=&fixture.world;pathStore.level=fixture.level.value;
        pathStore.config=config;
        field<unsigned>(job.value,routes[3].state)=entry;
        field<unsigned>(job.value,routes[3].checkpoint)=entry;
    };
    auto runUntil=[&](unsigned destination) {
        for(unsigned i=0;i<64;++i) {
            runExpandedPath(3,job.value,&fixture.world,fixture.second.value,1);
            if(field<unsigned>(job.value,routes[3].state)==destination)return true;
            finishCaptured();
        }
        return false;
    };
    for(unsigned replay=0;replay<2;++replay) {
        bind(3);check(runUntil(4)&&count(fixture.second.value)==1,
            "replaying the candy approach sets an idempotent actor-owned continuation");
    }
    expandedPathSetActive(fixture,L"toi/toilet",true);
    expandedPathSetActive(fixture,L"toi/toiletstuffed",false);
    bind(18);check(runUntil(1)&&count(fixture.second.value)==1,
        "normal toilet recovery retains candy origin after interpreter rebind");
    bind(20);check(runUntil(1)&&count(fixture.second.value)==1,
        "stuffed toilet recovery retains candy origin through queued repair and rebind");
    bind(2);runExpandedPath(3,job.value,&fixture.world,fixture.second.value,1);
    check(count(fixture.second.value)==0,"photo album body consumes origin after approach commits");
    for(unsigned entry:{18u,20u}) {
        bind(entry);check(runUntil(5)&&count(fixture.second.value)==0,
            "shower recovery resumes milk when no candy continuation is pending");
    }
    change(1);bind(6);runExpandedPath(3,job.value,&fixture.world,fixture.second.value,1);
    check(count(fixture.second.value)==0,"milk body consumes a completed recovery continuation");
    change(1);bind(7);runExpandedPath(3,job.value,&fixture.world,fixture.second.value,1);
    check(count(fixture.second.value)==0,"a new bath cycle resets the private continuation");
    finishCaptured();pathStore.clear();clearJobs(fixture.first.value);clearJobs(fixture.second.value);
    queueOriginal=enqueue;
    check(expandedFakeLive==0,"reverse bath regression releases all fake child descriptors");
}

static void __fastcall expandedPathLeaseCapture(void* actor,void*,void* job,void* world,bool immediate) {
    if(actor==expandedPathObserveActor) {
        const auto& state=pathStore.actors[0];
        auto has=[&](const std::wstring& name) {
            return std::find(state.caseLocks.begin(),state.caseLocks.end(),name)!=state.caseLocks.end();
        };
        expandedPathPublishedAtQueue=state.caseLease&&has(L"anc/flower")&&has(L"kit/lease-b")
            &&state.caseLocks.size()==2;
        expandedPathPublishedChildren=expandedPathSequenceChildren(job);
    }
    captureQueue(actor,nullptr,job,world,immediate);
}

static void testExpandedPathCaseLeaseScenario(const wchar_t* peerObject,const wchar_t* ownerNextObject) {
    ExpandedPathFixture fixture;Queue enqueue=queueOriginal;
    clearJobs(fixture.first.value);clearJobs(fixture.second.value);
    if(!capturedJobs.empty())finishCaptured();

    std::string xml="<neighbor_path version='2' level='level_mail'>"
        "<actor name='neighbor' loop='true'><label name='s0' entry='0'/>"
        "<use object='anc/deadflower' action='sniff'/><remove object='anc/flower'/>"
        "<approach object='kit/lease-b' enter='false'/><use object='kit/lease-b' action='useB'/>"
        "<set variable='next_label' value='s1'/><goto label='$next_label' checkpoint='1' resume='1'/>"
        "<label name='s1' entry='1'/><use object='"+PathXml::utf8(ownerNextObject)+"' action='useA'/>"
        "<set variable='loop_label' value='s0'/><goto label='$loop_label' checkpoint='0' resume='0'/>"
        "</actor><actor name='neighbor2' loop='true'><label name='s0' entry='0'/>"
        "<approach object='"+PathXml::utf8(peerObject)+"' enter='false'/>"
        "<use object='"+PathXml::utf8(peerObject)+"' action='useB'/>"
        "<set variable='next_label' value='s1'/><goto label='$next_label' checkpoint='1' resume='1'/>"
        "<label name='s1' entry='1'/><use object='"+PathXml::utf8(peerObject)+"' action='useA'/>"
        "<goto label='s0' checkpoint='0' resume='0'/></actor></neighbor_path>";

    Ref levelName;expandedPathConfigure(fixture,L"level_mail",levelName,&xml);
    for(int who=0;who<2;++who)check(pathStore.config.actors[who].expanded,
        "lease scenario uses both actors in the expanded runner");
    queueOriginal=reinterpret_cast<Queue>(&expandedPathLeaseCapture);
    expandedPathPublishedAtQueue=false;expandedPathPublishedChildren.clear();
    expandedPathObserveActor=fixture.first.value;
    Ref ownerJob;native<Input>(routines[12].factory)(&ownerJob.value,&fixture.world,0);
    field<unsigned>(ownerJob.value,routes[12].state)=0;field<unsigned>(ownerJob.value,routes[12].checkpoint)=0;
    enqueue(fixture.first.value,ownerJob.value,&fixture.world,false);
    runExpandedPath(12,ownerJob.value,&fixture.world,fixture.first.value,0);
    check(field<unsigned>(ownerJob.value,routes[12].state)==1&&pathStore.actors[0].expectedEntry==1,
        "dynamic goto resolves the exact text label s1 and publishes entry 1");
    check(expandedPathPublishedAtQueue,
        "complete entry lock set is published before the first expanded batch is queued");
    check(capturedJobs.size()==1&&expandedPathPublishedChildren.size()==4,
        "uses A, removes A, approaches B, uses B are one four-child native sequence");
    if(expandedPathPublishedChildren.size()==4) {
        auto& children=expandedPathPublishedChildren;
        check(expandedPathRun(children[0])==0x46aa40
            &&expandedPathJobString(children[0],0xc)==L"anc/deadflower"
            &&expandedPathJobString(children[0],0x10)==L"sniff",
            "first batched child is use of the alias object A");
        check(expandedPathFakeKind(children[1])==ExpandedFakeRemove
            &&expandedPathJobString(children[1],0xc)==L"anc/flower",
            "second batched child removes the canonical alias of object A");
        check(expandedPathRun(children[2])==0x4347f0
            &&expandedPathJobString(children[2],0xc)==L"kit/lease-b",
            "third batched child is approach to object B");
        check(expandedPathRun(children[3])==0x46aa40
            &&expandedPathJobString(children[3],0xc)==L"kit/lease-b"
            &&expandedPathJobString(children[3],0x10)==L"useB",
            "fourth batched child is use of object B");
        std::cout<<"TRACE lease child runs=";
        for(void* child:children)std::cout<<"0x"<<std::hex<<expandedPathRun(child)<<" ";
        std::cout<<std::dec<<"\n";
    }
    check(std::find(pathStore.actors[0].caseLocks.begin(),pathStore.actors[0].caseLocks.end(),L"anc/flower")
        !=pathStore.actors[0].caseLocks.end()&&programSame(L"anc/deadflower",L"anc/flower"),
        "alias and canonical object names reserve the same case-lease key");

    Ref peerJob;native<Input>(routines[12].factory)(&peerJob.value,&fixture.world,0);
    field<unsigned>(peerJob.value,routes[12].state)=0;field<unsigned>(peerJob.value,routes[12].checkpoint)=0;
    enqueue(fixture.second.value,peerJob.value,&fixture.world,false);
    size_t beforePeer=capturedJobs.size();runExpandedPath(12,peerJob.value,&fixture.world,fixture.second.value,1);
    Ref requested;requested.value=makeString(peerObject);
    check(capturedJobs.size()==beforePeer+1&&pathStore.actors[1].caseLease&&!claims[1].active,
        "published case intent lets a peer queue its approach before interaction");
    interactionClaim(&fixture.world,fixture.first.value,requested.value,false);
    check(claims[0].active&&interactionBusy(&fixture.world,fixture.second.value,requested.value),
        "first native interaction activates every dependent object and alias in the case");
    interactionClaim(&fixture.world,fixture.second.value,requested.value,true);
    check(pathStore.actors[1].waiting==programKey(peerObject)&&!claims[1].active,
        "peer waits at interaction without activating its case locks");
    finishCaptured();expandedPathObserveActor=nullptr;
    runExpandedPath(12,ownerJob.value,&fixture.world,fixture.first.value,0);
    check(!claims[0].active&&!interactionBusy(&fixture.world,fixture.second.value,requested.value)
        &&!capturedJobs.empty(),
        "completed owner batch frees interaction while its next approach can already be queued");
    interactionClaim(&fixture.world,fixture.second.value,requested.value,false);
    check(claims[1].active&&!claims[1].waiting
        &&interactionBusy(&fixture.world,fixture.first.value,requested.value),
        "waiting peer takes the freed case at its actual interaction");
    clearJobs(fixture.second.value);cleanClaim(&fixture.world,fixture.second.value);
    check(!interactionBusy(&fixture.world,fixture.first.value,requested.value),
        "cancelled peer cannot keep a case lease active");
    finishCaptured();pathStore.clear();clearJobs(fixture.first.value);clearJobs(fixture.second.value);
    queueOriginal=enqueue;
}

static void testExpandedPathCaseLeases() {
    stage="expanded whole-case object lease and actor handoff";
    NativeStrings strings;ExpandedFakePatch fakeFactories;
    testExpandedPathCaseLeaseScenario(L"anc/flower",L"anc/deadflower");
    testExpandedPathCaseLeaseScenario(L"kit/lease-b",L"kit/lease-b");
    testExpandedPathCaseLeaseScenario(L"anc/deadflower",L"anc/flower");
    check(expandedFakeLive==0,"all fake native child refs release after expanded tests");
}

static void testExpandedPathInterruptedPublishedEntry() {
    stage="expanded interruption resumes the published native entry";
    NativeStrings strings;ExpandedFakePatch fakeFactories;ExpandedPathFixture fixture;
    Queue enqueue=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    clearJobs(fixture.first.value);if(!capturedJobs.empty())finishCaptured();
    std::string xml="<neighbor_path version='2' level='level_piano'>"
        "<actor name='neighbor' loop='true'><label name='s0' entry='0'/>"
        "<add variable='side_effect_count' value='1'/>"
        "<use object='kit/lease-a' action='useA'/>"
        "<goto label='s1' checkpoint='1' resume='1'/>"
        "<label name='s1' entry='1'/><goto label='s2' checkpoint='2' resume='2'/>"
        "<label name='s2' entry='2'/><goto label='s2' checkpoint='2' resume='2'/>"
        "</actor></neighbor_path>";
    Ref levelName;expandedPathConfigure(fixture,L"level_piano",levelName,&xml);
    Ref job;native<Input>(routines[2].factory)(&job.value,&fixture.world,0);
    field<unsigned>(job.value,routes[2].state)=0;field<unsigned>(job.value,routes[2].checkpoint)=0;
    field<unsigned>(job.value,routes[2].state+8)=0;
    enqueue(fixture.first.value,job.value,&fixture.world,false);
    runExpandedPath(2,job.value,&fixture.world,fixture.first.value,0);
    auto& state=pathStore.actors[0];
    check(state.phase==30&&field<unsigned>(job.value,routes[2].state)==1
        &&field<unsigned>(job.value,routes[2].checkpoint)==1
        &&field<unsigned>(job.value,routes[2].state+8)==1,
        "captured batch publishes destination state, checkpoint and resume before child completion");
    check(state.batchEntry==0&&state.expectedEntry==1
        &&state.cursor==pathStore.config.actors[0].labels.at(L"s1"),
        "published entry 1 still carries entry 0 batch-start metadata before interruption");
    auto mutation=state.variables.find(L"side_effect_count");
    check(mutation!=state.variables.end()&&mutation->second==L"1",
        "synchronous side effect executes once before queued child cancellation");
    void* cancelled=state.child;finishCaptured();
    pathInterrupted(&fixture.world,fixture.first.value,cancelled);
    check(field<unsigned>(job.value,routes[2].state)==1
        &&field<unsigned>(job.value,routes[2].checkpoint)==1
        &&field<unsigned>(job.value,routes[2].state+8)==1&&state.expectedEntry==~0u,
        "interruption preserves native state/checkpoint/resume and defers label rebinding");
    runExpandedPath(2,job.value,&fixture.world,fixture.first.value,0);
    mutation=state.variables.find(L"side_effect_count");
    check(mutation!=state.variables.end()&&mutation->second==L"1",
        "resume after interruption does not repeat the completed synchronous side effect");
    check(field<unsigned>(job.value,routes[2].state)==2&&field<unsigned>(job.value,routes[2].checkpoint)==2
        &&state.expectedEntry==2,
        "resumed destination advances from entry 1 instead of replaying entry 0");
    finishCaptured();pathStore.clear();clearJobs(fixture.first.value);queueOriginal=enqueue;
    check(expandedFakeLive==0,"interruption regression releases its fake job descriptors");
}

static void testExpandedPathWaitStartsAfterBatch() {
    stage="expanded wait duration starts after preceding batch completion";
    NativeStrings strings;ExpandedFakePatch fakeFactories;ExpandedPathFixture fixture;
    Queue enqueue=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    clearJobs(fixture.first.value);if(!capturedJobs.empty())finishCaptured();
    std::string xml="<neighbor_path version='2' level='level_piano'>"
        "<actor name='neighbor' loop='true'><label name='s0' entry='0'/>"
        "<use object='kit/lease-a' action='useA'/><wait time='5'/>"
        "<goto label='s1' checkpoint='1' resume='1'/><label name='s1' entry='1'/>"
        "<goto label='s1' checkpoint='1' resume='1'/></actor></neighbor_path>";
    Ref levelName;expandedPathConfigure(fixture,L"level_piano",levelName,&xml);
    Ref job;native<Input>(routines[2].factory)(&job.value,&fixture.world,0);
    field<unsigned>(job.value,routes[2].state)=0;field<unsigned>(job.value,routes[2].checkpoint)=0;
    field<unsigned>(job.value,routes[2].state+8)=0;
    enqueue(fixture.first.value,job.value,&fixture.world,false);
    runExpandedPath(2,job.value,&fixture.world,fixture.first.value,0);
    check(pathStore.actors[0].phase==30&&capturedJobs.size()==1,
        "use batch is queued before the authored wait starts");
    field<unsigned>(&fixture.world,0x58)=100;finishCaptured();
    runExpandedPath(2,job.value,&fixture.world,fixture.first.value,0);
    check(pathStore.actors[0].phase==11&&pathStore.actors[0].remaining==5
        &&pathStore.actors[0].lastTick==100,
        "five-tick wait starts at batch completion, not at its earlier queue time");
    for(unsigned tick=101;tick<=105;++tick) {
        field<unsigned>(&fixture.world,0x58)=tick;
        runExpandedPath(2,job.value,&fixture.world,fixture.first.value,0);
    }
    check(pathStore.actors[0].remaining==0,
        "wait counts five post-completion world ticks even after a 100-tick batch delay");
    runExpandedPath(2,job.value,&fixture.world,fixture.first.value,0);
    check(field<unsigned>(job.value,routes[2].state)==1
        &&field<unsigned>(job.value,routes[2].checkpoint)==1,
        "path proceeds to the next event after the full wait duration");
    finishCaptured();pathStore.clear();clearJobs(fixture.first.value);queueOriginal=enqueue;
    check(expandedFakeLive==0,"wait timing regression releases its fake job descriptors");
}

static void testExpandedPathObjectMoveWaitsForArrival() {
    stage="expanded object move completes before its location test";
    NativeStrings strings;ExpandedFakePatch fakeFactories;ExpandedPathFixture fixture;
    Queue enqueue=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    clearJobs(fixture.first.value);if(!capturedJobs.empty())finishCaptured();
    Ref levelName;levelName.value=makeString(L"level_piano");
    field<void*>(&fixture.world,0x6c)=levelName.value;
    pathStore.clear();pathStore.world=&fixture.world;pathStore.level=fixture.level.value;
    const std::string json=R"JSON({"version":1,"level":"level_piano","actors":[{
        "actor":"neighbor","start":"go_to_object","loop":false,"paths":[{
        "name":"go_to_object","state":0,"steps":[
            {"do":"move","object":"kit/lease-a"},
            {"if":{"test":"at-object","object":"kit/lease-a"},
             "then":[{"do":"use","object":"kit/lease-a","action":"useA"}]}
        ],"next":null}]}]})JSON";
    std::string error;
    check(NeighborPathJson::parse(json,L"level_piano",pathStore.config,error),
        "object-only movement and arrival condition compile as a JSON schedule");
    check(validateNativeSteps(pathStore.config,error),
        "object-only movement passes native route validation");
    Ref job;native<Input>(routines[2].factory)(&job.value,&fixture.world,0);
    field<unsigned>(job.value,routes[2].state)=0;
    enqueue(fixture.first.value,job.value,&fixture.world,false);
    runExpandedPath(2,job.value,&fixture.world,fixture.first.value,0);
    auto& state=pathStore.actors[0];
    check(state.phase==30&&capturedJobs.size()==1
        &&expandedPathFakeKind(capturedJobs[0])==ExpandedFakeApproach
        &&expandedPathJobString(capturedJobs[0],0xc)==L"kit/lease-a",
        "move to an object delegates cross-room routing to the native approach job");
    bool testedEarly=false;
    for(const auto& variable:state.variables)if(variable.first.rfind(L"__json_",0)==0)testedEarly=true;
    check(!testedEarly,
        "arrival condition is not evaluated while movement is still queued");
    finishCaptured();
    Ref targetName,target;targetName.value=makeString(L"kit/lease-a");
    native<Lookup>(0x433030)(fixture.level.value,&target.value,targetName.value);
    POINT destination{};
    native<POINT*(__thiscall*)(void*,POINT*,void*)>(0x430030)(target.value,&destination,fixture.firstName.value);
    field<LONG>(fixture.first.value,0x28)=destination.x;
    field<LONG>(fixture.first.value,0x2c)=destination.y;
    if(field<void*>(fixture.first.value,0x1c)!=fixture.room.value) {
        release(field<void*>(fixture.first.value,0x1c));
        retain(fixture.room.value);field<void*>(fixture.first.value,0x1c)=fixture.room.value;
    }
    runExpandedPath(2,job.value,&fixture.world,fixture.first.value,0);
    check(capturedJobs.size()==1&&expandedPathFakeKind(capturedJobs[0])==ExpandedFakeUse
        &&expandedPathJobString(capturedJobs[0],0xc)==L"kit/lease-a",
        "the following object action is queued only after arrival is observed");
    finishCaptured();pathStore.clear();clearJobs(fixture.first.value);queueOriginal=enqueue;
    check(expandedFakeLive==0,"object-move regression releases its fake job descriptors");
}

static void testExpandedPathMoveAfterReplacement() {
    stage="expanded object move retains an inactive replacement target";
    NativeStrings strings;ExpandedFakePatch fakeFactories;ExpandedPathFixture fixture;
    Queue enqueue=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    clearJobs(fixture.first.value);if(!capturedJobs.empty())finishCaptured();
    Ref levelName;levelName.value=makeString(L"level_piano");
    field<void*>(&fixture.world,0x6c)=levelName.value;
    pathStore.clear();pathStore.world=&fixture.world;pathStore.level=fixture.level.value;
    expandedPathSetActive(fixture,L"kit/lease-b",false);
    const std::string json=R"JSON({"version":1,"level":"level_piano","actors":[{
        "actor":"neighbor","start":"change_then_move","loop":false,"paths":[{
        "name":"change_then_move","state":0,"steps":[
            {"do":"replace","from":"kit/lease-a","to":"kit/lease-b"},
            {"do":"move","object":"kit/lease-b"},
            {"do":"use","object":"kit/lease-b","action":"useB"}
        ],"next":null}]}]})JSON";
    std::string error;
    check(NeighborPathJson::parse(json,L"level_piano",pathStore.config,error),
        "replacement followed by object movement compiles as a JSON schedule");
    check(validateNativeSteps(pathStore.config,error),
        "replacement followed by object movement passes native route validation");
    Ref job;native<Input>(routines[2].factory)(&job.value,&fixture.world,0);
    field<unsigned>(job.value,routes[2].state)=0;
    enqueue(fixture.first.value,job.value,&fixture.world,false);
    runExpandedPath(2,job.value,&fixture.world,fixture.first.value,0);
    check(capturedJobs.size()==1,"replacement, move and use are queued in order");
    if(capturedJobs.size()==1) {
        auto children=expandedPathSequenceChildren(capturedJobs[0]);
        check(children.size()==3&&expandedPathFakeKind(children[0])==ExpandedFakeReplace
            &&expandedPathFakeKind(children[1])==ExpandedFakeApproach
            &&expandedPathJobString(children[1],0xc)==L"kit/lease-b"
            &&expandedPathFakeKind(children[2])==ExpandedFakeUse,
            "inactive replacement target retains native approach before its action");
    }
    finishCaptured();pathStore.clear();clearJobs(fixture.first.value);queueOriginal=enqueue;
    check(expandedFakeLive==0,"replacement move regression releases its fake job descriptors");
}

static void testExpandedPathBatchIdentity() {
    stage="expanded singleton native interruptibility";
    Ref name;name.value=makeString(L"kit/lease-a");
    Queue saved=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    for(unsigned kind=0;kind<2;++kind) {
        Ref child;
        if(kind)native<void**(__cdecl*)(void**,bool)>(0x46d9c0)(&child.value,true);
        else native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&child.value,name.value,true);
        check(child.value&&field<BYTE>(child.value,4)==1,"real native singleton is interruptible");
        PathActorState state;state.collecting=true;
        programQueue(state,nullptr,nullptr,child.value);
        check(state.batch.value==child.value&&!state.batchSequence,"single native job retains its identity during collection");
        check(programFlush(state,nullptr,nullptr),"single native job flushes to the actor queue");
        check(capturedJobs.size()==1&&capturedJobs[0]==child.value&&field<BYTE>(capturedJobs[0],4)==1,
            "single approach or explicit sequence keeps its native cancellation flag");
        check(!state.batch.value&&!state.batchSequence,"flush releases collection ownership");
        finishCaptured();
    }
    Ref first,second;
    native<void**(__cdecl*)(void**,bool)>(0x46d9c0)(&first.value,true);
    native<void**(__cdecl*)(void**,bool)>(0x46d9c0)(&second.value,true);
    PathActorState state;state.collecting=true;
    programQueue(state,nullptr,nullptr,first.value);programQueue(state,nullptr,nullptr,second.value);
    auto children=expandedPathSequenceChildren(state.batch.value);
    check(state.batchSequence&&field<BYTE>(state.batch.value,4)==0&&children.size()==2
        &&children[0]==first.value&&children[1]==second.value,"multiple native jobs preserve order in one noninterruptible batch");
    check(programFlush(state,nullptr,nullptr),"multiple native jobs flush as one batch");
    finishCaptured();queueOriginal=saved;
}

static void testExpandedPeepVariantApproach() {
    stage="peep prank enters the active sofa only after physical arrival";
    NativeStrings strings;ExpandedFakePatch fakeFactories;ExpandedPathFixture fixture;
    Queue enqueue=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    for(unsigned scenario=0;scenario<3;++scenario) {
        bool prank=scenario==1,swapDuringWalk=scenario==2;
        clearJobs(fixture.first.value);clearJobs(fixture.second.value);
        if(!capturedJobs.empty())finishCaptured();
        field<unsigned>(&fixture.world,0x58)=0;
        Ref levelName;expandedPathConfigure(fixture,L"level_peep",levelName);
        expandedPathSetActive(fixture,L"lir/sofa",!prank);
        expandedPathSetActive(fixture,L"lir/sofa_fartbag",prank);
        Ref job;native<Input>(routines[0].factory)(&job.value,&fixture.world,0);
        field<unsigned>(job.value,routes[0].state)=0;
        enqueue(fixture.first.value,job.value,&fixture.world,false);
        runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
        check(capturedJobs.size()==1&&expandedPathFakeKind(capturedJobs[0])==ExpandedFakeApproach,
            "peep queues a native approach before entering either sofa variant");
        if(capturedJobs.size()==1) {
            const auto* expected=prank?L"lir/sofa_fartbag":L"lir/sofa";
            check(expandedPathJobString(capturedJobs[0],0xc)==expected,
                "approach targets the currently placed sofa variant");
            check(field<void*>(capturedJobs[0],0x10)==nullptr,
                "enter is not nested inside an approach that can finish before arrival");
        }
        if(scenario==0) {
            Ref peerJob;native<Input>(routines[0].factory)(&peerJob.value,&fixture.world,0);
            field<unsigned>(peerJob.value,routes[0].state)=0;
            enqueue(fixture.second.value,peerJob.value,&fixture.world,false);
            size_t beforePeer=capturedJobs.size();
            runExpandedPath(0,peerJob.value,&fixture.world,fixture.second.value,1);
            check(pathStore.actors[0].caseLease&&pathStore.actors[1].waiting.empty()
                &&capturedJobs.size()==beforePeer+1&&!claims[0].active&&!claims[1].active,
                "neighbor2 can approach the sofa before its interaction check");
        }
        finishCaptured();
        runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
        check(capturedJobs.empty()&&pathStore.actors[0].phase==24,
            "premature approach completion cannot enter or show the sofa occupant");
        for(unsigned tick=1;tick<48;++tick) {
            field<unsigned>(&fixture.world,0x58)=tick;
            runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
        }
        check(capturedJobs.empty(),"unfinished movement is not requeued every frame");
        field<unsigned>(&fixture.world,0x58)=48;
        runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
        check(capturedJobs.size()==1&&expandedPathFakeKind(capturedJobs[0])==ExpandedFakeApproach,
            "an approach that ended off-hotspot retries instead of stranding the route");
        finishCaptured();
        if(swapDuringWalk) {
            POINT walkTo{600,420};Ref pendingWalk;
            native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(
                &pendingWalk.value,fixture.roomName.value,&walkTo);
            enqueue(fixture.first.value,pendingWalk.value,&fixture.world,false);
            check(programWalking(fixture.first.value),"real queued GoTo is recognized as unfinished movement");
            expandedPathSetActive(fixture,L"lir/sofa",false);
            expandedPathSetActive(fixture,L"lir/sofa_fartbag",true);
            runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
            check(capturedJobs.empty()&&pathStore.actors[0].phase==24,
                "a variant switch waits for the original walk instead of stacking routes");
            field<LONG>(fixture.first.value,0x28)=600;
            runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
            check(capturedJobs.empty(),"an actor at the hotspot waits for its queued walk before entering");
            field<LONG>(fixture.first.value,0x28)=100;
            clearJobs(fixture.first.value);
            enqueue(fixture.first.value,job.value,&fixture.world,false);
            runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
            check(capturedJobs.size()==1&&expandedPathFakeKind(capturedJobs[0])==ExpandedFakeApproach
                &&expandedPathJobString(capturedJobs[0],0xc)==L"lir/sofa_fartbag",
                "after the original walk ends, a prank redirects the approach before any enter action");
            finishCaptured();
        }
        Ref targetName,target;targetName.value=makeString((prank||swapDuringWalk)?L"lir/sofa_fartbag":L"lir/sofa");
        native<Lookup>(0x433030)(fixture.level.value,&target.value,targetName.value);
        POINT destination{};
        native<POINT*(__thiscall*)(void*,POINT*,void*)>(0x430030)(target.value,&destination,fixture.firstName.value);
        field<LONG>(fixture.first.value,0x28)=destination.x;
        field<LONG>(fixture.first.value,0x2c)=destination.y;
        if(field<void*>(fixture.first.value,0x1c)!=fixture.room.value) {
            release(field<void*>(fixture.first.value,0x1c));
            retain(fixture.room.value);field<void*>(fixture.first.value,0x1c)=fixture.room.value;
        }
        runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
        check(capturedJobs.size()==1&&expandedPathFakeKind(capturedJobs[0])==ExpandedFakeEnter
            &&expandedPathJobString(capturedJobs[0],0xc)==L"lir/sofa"
            &&expandedPathJobString(capturedJobs[0],0x10)==L"lir/sofa_fartbag",
            "after arrival, native Enter retains both sofa alternatives");
        finishCaptured();pathStore.clear();clearJobs(fixture.first.value);
        field<LONG>(fixture.first.value,0x28)=100;field<LONG>(fixture.first.value,0x2c)=420;
    }
    queueOriginal=enqueue;
    check(expandedFakeLive==0,"peep variant jobs release their fake descriptors");
}

static void testExpandedPeepResumeBeforeUse(bool withPause=false) {
    stage=withPause?"peep edited pause cannot start sofa prank at door"
        :"peep resumed sofa action must wait for physical arrival";
    NativeStrings strings;ExpandedFakePatch fakeFactories;ExpandedPathFixture fixture;Ref levelName;
    Queue enqueue=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    expandedPathConfigure(fixture,L"level_peep",levelName);
    if(withPause) {
        auto& program=pathStore.config.actors[0];
        auto stateTwo=std::find_if(program.steps.begin(),program.steps.end(),[](const auto& step) {
            return step.kind==PathXml::Kind::Label&&step.entry==2;
        });
        check(stateTwo!=program.steps.end(),"stock peep has a resumable sofa state");
        size_t insert=static_cast<size_t>(stateTwo-program.steps.begin())+1;
        PathXml::Step wait;wait.kind=PathXml::Kind::Wait;wait.time=2;
        program.steps.insert(program.steps.begin()+insert,std::move(wait));
        for(auto& label:program.labels)if(label.second>=insert)++label.second;
    }
    retain(fixture.room.value);field<void*>(fixture.first.value,0x1c)=fixture.room.value;
    expandedPathSetActive(fixture,L"lir/sofa",false);
    expandedPathSetActive(fixture,L"lir/sofa_fartbag",true);
    Ref job;native<Input>(routines[0].factory)(&job.value,&fixture.world,0);
    field<unsigned>(job.value,routes[0].state)=2;
    field<unsigned>(job.value,routes[0].checkpoint)=2;
    field<LONG>(job.value,0xc)=9000;
    enqueue(fixture.first.value,job.value,&fixture.world,false);
    bool usedBeforeArrival=false,approaching=false;unsigned earlyPrankEvents=0;
    for(unsigned update=0;update<4&&!approaching;++update) {
        field<unsigned>(&fixture.world,0x58)=update;
        runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
        for(void* queued:capturedJobs) {
            auto children=expandedPathSequenceChildren(queued);
            if(children.empty())children.push_back(queued);
            for(void* child:children) {
                usedBeforeArrival|=expandedPathFakeKind(child)==ExpandedFakeUse;
                approaching|=expandedPathFakeKind(child)==ExpandedFakeApproach;
                earlyPrankEvents+=expandedPathFakeKind(child)==ExpandedFakeEvent;
            }
        }
        finishCaptured();
    }
    check(!usedBeforeArrival&&approaching&&earlyPrankEvents==0,
        "resuming the sofa state approaches before any action or prank-start event");
    Ref fartbag;pathLookup(fartbag,&fixture.world,L"lir/sofa_fartbag");
    POINT hotspot{};native<POINT*(__thiscall*)(void*,POINT*,void*)>(0x430030)(
        fartbag.value,&hotspot,fixture.firstName.value);
    field<LONG>(fixture.first.value,0x28)=hotspot.x;
    field<LONG>(fixture.first.value,0x2c)=hotspot.y;
    field<unsigned>(&fixture.world,0x58)=10;
    runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
    check(capturedJobs.size()==1&&expandedPathFakeKind(capturedJobs[0])==ExpandedFakeEnter,
        "resumed sofa route enters the variant only after reaching its hotspot");
    finishCaptured();
    bool useAfterEnter=false;unsigned prankEventsAfterEnter=0;
    for(unsigned update=0;update<8&&!useAfterEnter;++update) {
        field<unsigned>(&fixture.world,0x58)=20+update;
        runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
        for(void* queued:capturedJobs) {
            auto children=expandedPathSequenceChildren(queued);
            if(children.empty())children.push_back(queued);
            for(void* child:children) {
                useAfterEnter|=expandedPathFakeKind(child)==ExpandedFakeUse;
                prankEventsAfterEnter+=expandedPathFakeKind(child)==ExpandedFakeEvent;
            }
        }
        finishCaptured();
    }
    check(useAfterEnter&&prankEventsAfterEnter==1,
        "resumed sofa route runs its authored action and prank-start exactly once after Enter");
    queueOriginal=enqueue;pathStore.clear();clearJobs(fixture.first.value);
    check(expandedFakeLive==0,"resumed peep action releases its fake descriptors");
}

static void testExpandedPeepAuthoredApproachUse() {
    stage="peep edited approach then use preserves authored movement";
    NativeStrings strings;ExpandedFakePatch fakeFactories;ExpandedPathFixture fixture;Ref levelName;
    const std::string xml="<neighbor_path version='2' level='level_peep'>"
        "<actor name='neighbor' loop='true'><label name='s0' entry='0'/>"
        "<approach object='lir/sofa_fartbag' enter='false'/>"
        "<use object='lir/sofa_fartbag' action='surprise'/>"
        "<goto label='s0' checkpoint='0'/></actor></neighbor_path>";
    Queue enqueue=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    expandedPathConfigure(fixture,L"level_peep",levelName,&xml);
    retain(fixture.room.value);field<void*>(fixture.first.value,0x1c)=fixture.room.value;
    expandedPathSetActive(fixture,L"lir/sofa",false);
    expandedPathSetActive(fixture,L"lir/sofa_fartbag",true);
    Ref job;native<Input>(routines[0].factory)(&job.value,&fixture.world,0);
    field<unsigned>(job.value,routes[0].state)=0;
    enqueue(fixture.first.value,job.value,&fixture.world,false);
    runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
    check(capturedJobs.size()==1&&expandedPathFakeKind(capturedJobs[0])==ExpandedFakeApproach,
        "an edited Approach is queued before the following sofa Use");
    finishCaptured();
    Ref fartbag;pathLookup(fartbag,&fixture.world,L"lir/sofa_fartbag");
    POINT hotspot{};native<POINT*(__thiscall*)(void*,POINT*,void*)>(0x430030)(
        fartbag.value,&hotspot,fixture.firstName.value);
    field<LONG>(fixture.first.value,0x28)=hotspot.x;
    field<LONG>(fixture.first.value,0x2c)=hotspot.y;
    runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
    check(capturedJobs.size()==1&&expandedPathFakeKind(capturedJobs[0])==ExpandedFakeUse,
        "an edited sofa Use remains available after its own Approach completes");
    finishCaptured();queueOriginal=enqueue;pathStore.clear();clearJobs(fixture.first.value);
    check(expandedFakeLive==0,"edited peep movement releases its fake descriptors");
}

static void testExpandedPeepEditedStateTwo() {
    stage="peep edited state two keeps its own destination";
    NativeStrings strings;ExpandedFakePatch fakeFactories;ExpandedPathFixture fixture;Ref levelName;
    const std::string xml="<neighbor_path version='2' level='level_peep'>"
        "<actor name='neighbor' loop='true'><label name='s1' entry='1'/>"
        "<approach object='lir/sofa' enter='true'>"
        "<enter object='lir/sofa' alternative='lir/sofa_fartbag'/></approach>"
        "<goto label='s2' checkpoint='1'/><label name='s2' entry='2'/>"
        "<approach object='kit/lease-a' enter='false'/>"
        "<use object='kit/lease-a' action='useA'/>"
        "<goto label='s2' checkpoint='2'/></actor></neighbor_path>";
    Queue enqueue=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    expandedPathConfigure(fixture,L"level_peep",levelName,&xml);
    Ref job;native<Input>(routines[0].factory)(&job.value,&fixture.world,0);
    field<unsigned>(job.value,routes[0].state)=2;
    field<LONG>(job.value,0xc)=9000;
    enqueue(fixture.first.value,job.value,&fixture.world,false);
    bool ownApproach=false,sofaApproach=false;
    for(unsigned update=0;update<4&&!ownApproach;++update) {
        runExpandedPath(0,job.value,&fixture.world,fixture.first.value,0);
        for(void* queued:capturedJobs) {
            auto children=expandedPathSequenceChildren(queued);
            if(children.empty())children.push_back(queued);
            for(void* child:children)if(expandedPathFakeKind(child)==ExpandedFakeApproach) {
                std::wstring target=expandedPathJobString(child,0xc);
                ownApproach|=target==L"kit/lease-a";
                sofaApproach|=target==L"lir/sofa"||target==L"lir/sofa_fartbag";
            }
        }
        finishCaptured();
    }
    check(ownApproach&&!sofaApproach,
        "edited state two approaches its own object before any stock sofa recovery");
    queueOriginal=enqueue;pathStore.clear();clearJobs(fixture.first.value);
    check(expandedFakeLive==0,"edited state two releases its fake descriptors");
}

static void testExpandedPeepNativeApproach(const std::string* custom=nullptr,bool nsc=false) {
    stage=custom?"peep prank native approach and enter ordering (Re:Neighbour routine.nsc)":"peep prank native approach and enter ordering";
    NativeStrings strings;ExpandedPathFixture fixture;Ref levelName;
    expandedPathConfigure(fixture,L"level_peep",levelName,custom,nsc);
    for(void* actor:{fixture.first.value,fixture.second.value}) {
        retain(fixture.room.value);field<void*>(actor,0x1c)=fixture.room.value;
        field<unsigned>(actor,0x14)|=0x20;
    }
    expandedPathSetActive(fixture,L"lir/sofa",true);
    expandedPathSetActive(fixture,L"lir/sofa_fartbag",false);
    for(const wchar_t* name:{L"lir/sofa",L"lir/sofa_fartbag"}) {
        Ref target;pathLookup(target,&fixture.world,name);
        field<LONG>(target.value,0x28)=0;field<LONG>(target.value,0x2c)=0;
    }
    ensurePathCarrier(&fixture.world,fixture.first.value);
    check(hasNativeRoutine(fixture.first.value),"real peep route carrier is queued");
    bool sawApproach=false,sawEnter=false;
    for(unsigned tick=1;tick<200;++tick) {
        field<unsigned>(&fixture.world,0x58)=tick;
        if(tick==6) {
            expandedPathSetActive(fixture,L"lir/sofa",false);
            expandedPathSetActive(fixture,L"lir/sofa_fartbag",true);
        }
        native<void(__thiscall*)(void*)>(0x41b000)(&fixture.world);
        sawApproach|=pathStore.actors[0].phase==24;
        void* used=field<void*>(fixture.first.value,0x30);
        if(used) {
            sawEnter=true;
            check(pathString(used)==L"lir/sofa_fartbag",
                "real peep Enter selects the active prank replacement");
            check(field<LONG>(fixture.first.value,0x28)==600
                &&field<LONG>(fixture.first.value,0x2c)==420,
                "real peep Enter cannot seat the actor before reaching the sofa hotspot");
            break;
        }
    }
    if(!(sawApproach&&sawEnter))std::cerr<<"peep native approach="<<sawApproach
        <<" enter="<<sawEnter
        <<" x="<<field<LONG>(fixture.first.value,0x28)<<" y="<<field<LONG>(fixture.first.value,0x2c)
        <<" phase="<<pathStore.actors[0].phase<<" cursor="<<pathStore.actors[0].cursor
        <<" jobs="<<jobs(fixture.first.value).size()<<"\n";
    check(sawApproach&&sawEnter,
        "real peep route walks to the replacement sofa and enters after the prank");
    clearJobs(fixture.first.value);pathStore.clear();
}

static void testExpandedPeepNativeDoorApproach() {
    stage="peep prank native kit to lir approach";
    NativeStrings strings;ExpandedPathFixture fixture;Ref levelName,lirName,lir,kitDoorName,lirDoorName,kitDoor,lirDoor;
    expandedPathConfigure(fixture,L"level_peep",levelName);
    // This partial world contains the sofa and doors, not the binoculars/TV
    // activity which neighbor2 now starts with. Keep the observing peer idle.
    PathXml::Config idle;std::string error;
    check(NeighborPathJson::parse("{\"version\":1,\"actors\":[{\"actor\":\"neighbor2\",\"paths\":[{\"name\":\"idle\",\"steps\":[{\"do\":\"wait\",\"time\":1000000}]}]}]}",
        L"level_peep",idle,error),"door fixture has an explicit idle peer");
    pathStore.config.actors[1]=std::move(idle.actors[1]);
    lirName.value=makeString(L"lir");POINT low{0,420},high{800,420};
    native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(
        &lir.value,&lirName.value,&low,&high);
    auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(
        static_cast<BYTE*>(fixture.level.value)+0x10,&lirName.value);
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&lir.value);
    kitDoorName.value=makeString(L"kit/lir");lirDoorName.value=makeString(L"lir/kit");
    kitDoor.value=makeActor(fixture.level.value,kitDoorName.value);
    lirDoor.value=makeActor(fixture.level.value,lirDoorName.value);
    auto place=[&](void* object,void* room,LONG x) {
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(object,0x1c),&room);
        field<unsigned>(object,0x14)|=0x20;
        field<LONG>(object,0x28)=x;field<LONG>(object,0x2c)=420;
    };
    place(fixture.first.value,fixture.room.value,100);
    place(fixture.second.value,lir.value,300);
    place(kitDoor.value,fixture.room.value,400);place(lirDoor.value,lir.value,550);
    native<void(__thiscall*)(void*,void*,void*,void*,int)>(0x435f30)(
        fixture.room.value,lirName.value,kitDoorName.value,lirDoorName.value,1000);
    native<void(__thiscall*)(void*,void*,void*,void*,int)>(0x435f30)(
        lir.value,fixture.roomName.value,lirDoorName.value,kitDoorName.value,1000);
    for(const wchar_t* name:{L"lir/sofa",L"lir/sofa_fartbag"}) {
        Ref target;pathLookup(target,&fixture.world,name);
        place(target.value,lir.value,0);
        field<LONG>(target.value,0x2c)=0;
    }
    expandedPathSetActive(fixture,L"lir/sofa",true);
    expandedPathSetActive(fixture,L"lir/sofa_fartbag",false);
    ensurePathCarrier(&fixture.world,fixture.first.value);
    ensurePathCarrier(&fixture.world,fixture.second.value);
    Ref sofa,fartbag;pathLookup(sofa,&fixture.world,L"lir/sofa");
    pathLookup(fartbag,&fixture.world,L"lir/sofa_fartbag");
    bool entered=false,sawLir=false;
    for(unsigned tick=1;tick<250;++tick) {
        field<unsigned>(&fixture.world,0x58)=tick;
        if(tick==10) { expandedPathSetActive(fixture,L"lir/sofa",false);expandedPathSetActive(fixture,L"lir/sofa_fartbag",true); }
        native<void(__thiscall*)(void*)>(0x41b000)(&fixture.world);
        sawLir|=field<void*>(fixture.first.value,0x1c)==lir.value;
        bool seating=pianoAnimation(sofa.value)==L"neighbor_enter"
            ||pianoAnimation(sofa.value)==L"neighbor_sit"
            ||pianoAnimation(fartbag.value)==L"neighbor_enter"
            ||pianoAnimation(fartbag.value)==L"neighbor_sit";
        check(!seating||(field<void*>(fixture.first.value,0x1c)==lir.value
            &&field<LONG>(fixture.first.value,0x28)==600
            &&field<LONG>(fixture.first.value,0x2c)==420),
            "sofa occupant graphic does not appear before the owner arrives");
        check(!field<void*>(fixture.second.value,0x30),
            "neighbor2 does not show a seated sofa occupant while the first neighbor approaches");
        void* used=field<void*>(fixture.first.value,0x30);
        if(used) {
            entered=true;
            check(field<void*>(fixture.first.value,0x1c)==lir.value
                &&field<LONG>(fixture.first.value,0x28)==600
                &&field<LONG>(fixture.first.value,0x2c)==420,
                "native peep actor reaches the other room before sofa Enter");
            check(pathString(used)==L"lir/sofa_fartbag","cross-room Enter selects the prank variant");
            break;
        }
    }
    if(!entered)std::cerr<<"peep door x="<<field<LONG>(fixture.first.value,0x28)
        <<" y="<<field<LONG>(fixture.first.value,0x2c)
        <<" room="<<PathXml::utf8(pathString(field<void*>(field<void*>(fixture.first.value,0x1c),4)))
        <<" phase="<<pathStore.actors[0].phase<<" jobs="<<jobs(fixture.first.value).size()<<"\n";
    check(sawLir&&entered,"native peep crosses kit to lir and reaches the replacement sofa");
    clearJobs(fixture.first.value);clearJobs(fixture.second.value);pathStore.clear();
}

static void testExpandedCarrierSurvivesInterrupt() {
    stage="carrier removed by a high-priority interrupt is restored";
    NativeStrings strings;ExpandedPathFixture fixture;Ref levelName;
    expandedPathConfigure(fixture,L"level_peep",levelName);
    for(void* actor:{fixture.first.value,fixture.second.value}) {
        retain(fixture.room.value);field<void*>(actor,0x1c)=fixture.room.value;
        field<unsigned>(actor,0x14)|=0x20;
    }
    expandedPathSetActive(fixture,L"lir/sofa",true);
    expandedPathSetActive(fixture,L"lir/sofa_fartbag",false);
    ensurePathCarrier(&fixture.world,fixture.first.value);
    check(hasNativeRoutine(fixture.first.value),"carrier queued before interrupt");
    unsigned tick=1;
    for(;tick<40;++tick) {
        field<unsigned>(&fixture.world,0x58)=tick;
        native<void(__thiscall*)(void*)>(0x41b000)(&fixture.world);
    }
    const size_t cursor=pathStore.actors[0].cursor;
    for(unsigned priority:{2u,3u,5u,9u,99u}) {
        native<Interrupt>(0x431cc0)(fixture.first.value,&fixture.world,nullptr,priority);
        if(!hasNativeRoutine(fixture.first.value))std::cerr<<"carrier dropped by interrupt priority "<<priority<<std::endl;
        check(hasNativeRoutine(fixture.first.value),"routine carrier is present after interrupt");
        check(pathStore.actors[0].cursor>=cursor,"interrupt does not rewind the authored path");
        for(unsigned i=0;i<20;++i) {
            field<unsigned>(&fixture.world,0x58)=++tick;
            native<void(__thiscall*)(void*)>(0x41b000)(&fixture.world);
        }
        check(hasNativeRoutine(fixture.first.value),"carrier remains after resuming");
    }
    // Direct loss of the carrier (queue emptied by a stock handler) must also recover.
    const size_t before=pathStore.actors[0].cursor;
    clearJobs(fixture.first.value);
    pathInterrupted(&fixture.world,fixture.first.value,nullptr);
    check(hasNativeRoutine(fixture.first.value),"missing carrier is re-queued after interruption");
    check(pathStore.actors[0].cursor==before,"re-queued carrier keeps the authored cursor");
    for(unsigned i=0;i<30;++i) {
        field<unsigned>(&fixture.world,0x58)=++tick;
        native<void(__thiscall*)(void*)>(0x41b000)(&fixture.world);
    }
    check(pathStore.actors[0].job&&queued(fixture.first.value,pathStore.actors[0].job),
        "interpreter is bound to the re-queued carrier");
    clearJobs(fixture.first.value);pathStore.clear();
}

static void testExpandedNeighborPaths() {
    testExpandedPathTemplates();
    testExpandedJsonInitialization();
    testExpandedPathExitFields();
    testExpandedReverseBathContinuation();
    testExpandedPathCaseLeases();
    testExpandedPathInterruptedPublishedEntry();
    testExpandedPathWaitStartsAfterBatch();
    testExpandedPathObjectMoveWaitsForArrival();
    testExpandedPathMoveAfterReplacement();
    testExpandedPathBatchIdentity();
    testExpandedPeepVariantApproach();
    testExpandedPeepResumeBeforeUse();
    testExpandedPeepResumeBeforeUse(true);
    testExpandedPeepAuthoredApproachUse();
    testExpandedPeepEditedStateTwo();
    testExpandedPeepNativeApproach();
    {
        // The same real-game scenario driven by the Re:Neighbour level_peep routine.
        std::string nsc,error;PathXml::Config parsed;
        const bool compiled=PathXml::read(L"nsc-fixtures\\level_peep.nsc",nsc,error)&&NeighborPathNsc::parse(nsc,L"level_peep",parsed,error);
        check(compiled,"Re:Neighbour level_peep routine compiles for the native peep scenario");
        if(compiled)testExpandedPeepNativeApproach(&nsc,true);
    }
    testExpandedPeepNativeDoorApproach();
    testExpandedCarrierSurvivesInterrupt();
}

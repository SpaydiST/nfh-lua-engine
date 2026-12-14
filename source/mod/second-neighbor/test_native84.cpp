#define SECOND_NEIGHBOR_TEST
#define MOD_STORAGE_TEST
#include "SecondNeighbor.cpp"
#define PET_ALARM_TEST
#include "../pet-alarm/PetAlarmFix.cpp"
#include <cstdlib>
#include <iostream>
#include <algorithm>
#include <filesystem>
template<class T> static T& worldMode(void* w,size_t) { static T dummy; if(GameBuild::worldHasMode()) return *reinterpret_cast<T*>(static_cast<BYTE*>(w)+0x38); dummy=T(); return dummy; }
using namespace SecondNeighbor;
#include "TestLegacyXml.h"
// Inspect the native planner only for the danger fixture's fro-shortcut proof.
// This is not a movement reservation and is never part of the production DLL.
static bool movementRooms(void* job,void* actor,bool travel,std::vector<std::wstring>& rooms) {
    void* room=field<void*>(actor,0x1c);if(!room)return false;
    rooms.push_back(pathString(field<void*>(room,4)));
    if(!travel)return true;
    void* head=field<void*>(job,0x20);unsigned count=field<unsigned>(job,0x24);
    if(!head||count>20000)return false;
    void* previous=head;void* node=field<void*>(head,0);
    for(unsigned i=0;i<count;++i) {
        if(!node||node==head||field<void*>(node,4)!=previous||!field<void*>(node,8))return false;
        std::wstring name=pathString(field<void*>(node,8));if(name.empty())return false;
        if(std::find(rooms.begin(),rooms.end(),name)==rooms.end())rooms.push_back(std::move(name));
        previous=node;node=field<void*>(node,0);
    }
    return node==head&&field<void*>(head,4)==previous;
}
static int checks,allocations,frees;
static const char* stage="start";
static const char* lastPrintedStage=nullptr;
static void check(bool ok,const char* message) {
    if(stage!=lastPrintedStage) { lastPrintedStage=stage; std::cerr<<"STAGE: "<<stage<<std::endl; }
    ++checks;
    if(!ok) { std::cerr<<"FAIL: "<<message<<"; stage="<<stage<<"\n"; ExitProcess(1); }
}
static LONG WINAPI fault(EXCEPTION_POINTERS* e) {
    if(e->ExceptionRecord->ExceptionCode==0xe06d7363)return EXCEPTION_CONTINUE_SEARCH;
    // The raw mapping is not a Windows loader module, so its legacy SEH table
    // is not registered. Mirror ONLY the native 52827c import-probe handler:
    // decrement CONTEXT.Edi by one page and retry its guarded MZ-header read.
    if(image&&e->ExceptionRecord->ExceptionCode==EXCEPTION_ACCESS_VIOLATION
        &&e->ContextRecord->Eip==reinterpret_cast<DWORD>(image)+0x128166) {
        e->ContextRecord->Edi-=0x1000; return EXCEPTION_CONTINUE_EXECUTION;
    }
    std::cerr<<"FAULT "<<std::hex<<e->ExceptionRecord->ExceptionCode<<" at "
        <<e->ExceptionRecord->ExceptionAddress<<" EIP="<<e->ContextRecord->Eip<<" stage="<<stage
        <<" eax="<<e->ContextRecord->Eax<<" ecx="<<e->ContextRecord->Ecx<<" edx="<<e->ContextRecord->Edx<<"\n";
    auto* stack=reinterpret_cast<DWORD*>(e->ContextRecord->Esp);
    for(int i=0;i<80;++i)std::cerr<<std::hex<<stack[i]<<" "; std::cerr<<"\n";
    return EXCEPTION_CONTINUE_SEARCH;
}
static void* __cdecl allocate(size_t size) { void* p=calloc(1,size?size:1); if(p)++allocations; return p; }
static void __cdecl freeNative(void* p) { if(p)++frees; free(p); }
static void jump(BYTE* at,void* to) {
    at[0]=0xe9; *reinterpret_cast<int32_t*>(at+1)=static_cast<int32_t>(static_cast<BYTE*>(to)-at-5);
}
static BYTE* mapGame(const wchar_t* path) {
    auto bytes=HostGuard::read(path); check(HostGuard::exeBuild(path)==HostGuard::Build::B84,"Build 84 host profile accepted"); GameBuild::select84(true);
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes.data());
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
    auto* base=static_cast<BYTE*>(VirtualAlloc(reinterpret_cast<void*>(0x400000),nt->OptionalHeader.SizeOfImage,
        MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    check(base!=nullptr,"raw PE allocation, entry point never run");
    memcpy(base,bytes.data(),nt->OptionalHeader.SizeOfHeaders);
    auto* sections=IMAGE_FIRST_SECTION(nt);
    for(unsigned i=0;i<nt->FileHeader.NumberOfSections;++i)
        memcpy(base+sections[i].VirtualAddress,bytes.data()+sections[i].PointerToRawData,sections[i].SizeOfRawData);
    // The native arithmetic interpreter locates Kernel32 through an existing
    // import. Bind only that system module; never load the game or mod imports.
    auto* imports=reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base+nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);
    for(;imports->Name;++imports) {
        if(_stricmp(reinterpret_cast<char*>(base+imports->Name),"kernel32.dll"))continue;
        auto* names=reinterpret_cast<IMAGE_THUNK_DATA32*>(base+(imports->OriginalFirstThunk?imports->OriginalFirstThunk:imports->FirstThunk));
        auto* addresses=reinterpret_cast<IMAGE_THUNK_DATA32*>(base+imports->FirstThunk);
        for(;names->u1.AddressOfData;++names,++addresses) {
            const char* name=(names->u1.Ordinal&IMAGE_ORDINAL_FLAG32)?reinterpret_cast<const char*>(names->u1.Ordinal&0xffff)
                :reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base+names->u1.AddressOfData)->Name;
            addresses->u1.Function=reinterpret_cast<DWORD>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),name));
        }
    }
    jump(base+0x7f740,reinterpret_cast<void*>(&allocate));
    jump(base+0x7f7e4,reinterpret_cast<void*>(&allocate));
    jump(base+0x7f984,reinterpret_cast<void*>(&freeNative));
    jump(base+0x802eb,reinterpret_cast<void*>(&freeNative));
    return base;
}
static void* makeString(const wchar_t* text) {
    void* out=nullptr; native<void**(__cdecl*)(void**,const wchar_t*)>(0x412db0)(&out,text); return out;
}
// Initialize only the literal NativeString constants needed by native routines.
// Never execute the EXE's CRT startup, global constructors or entry point.
struct NativeStrings {
    std::vector<std::pair<void**,void*>> values;
    NativeStrings() {
        auto* dosHeader=reinterpret_cast<IMAGE_DOS_HEADER*>(image);auto* ntHeader=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+dosHeader->e_lfanew);
        for(DWORD rva=0x1000;rva+15<ntHeader->OptionalHeader.SizeOfCode+0x1000;++rva) {
            BYTE* p=image+rva;
            if(p[0]!=0x68||p[5]!=0x68||p[10]!=0xe8
                ||p+15+*reinterpret_cast<int32_t*>(p+11)!=image+0x13f70)continue;
            DWORD literal=*reinterpret_cast<DWORD*>(p+1),destination=*reinterpret_cast<DWORD*>(p+6);
            if(literal<0x4d0000||literal>=0x520000||destination<0x500000||destination>=0x530000)
                check(false,"native literal initializer must stay inside mapped data");
            void** slot=reinterpret_cast<void**>(image+destination-0x400000);
            void* value=makeString(reinterpret_cast<const wchar_t*>(image+literal-0x400000));
            values.emplace_back(slot,value); *slot=value;
        }
        check(values.size()>4000,"all stock literal strings initialized without executing startup");
    }
    ~NativeStrings() { for(auto& value:values) { *value.first=nullptr; release(value.second); } }
};
struct World {
    virtual void addRef() { ++references; }
    virtual void dropRef() { --references; check(references>=1,"native behavior balances world refs"); }
    BYTE data[0x98]{};
    unsigned references=1;
};
static_assert(sizeof(World)==0xa0,"world prefix fixture");
static void* makeActor(void* level,void* name) {
    void* actor=nullptr; unsigned flag=0;
    native<void*(__thiscall*)(void**,void**,unsigned*)>(0x42d9d0)(&actor,&name,&flag);
    check(actor&&field<void*>(actor,0)==native<void*>(0x4e6e6c),"fresh real CoreActor factory");
    native<void(__thiscall*)(void*,void*)>(0x433b90)(level,actor);
    return actor;
}
static void clearJobs(void* actor) {
    while(hasJobs(actor))native<void(__thiscall*)(void*)>(0x4701c0)(field<void*>(actor,0x18));
}
static std::vector<void*> jobs(void* actor) {
    std::vector<void*> out;
    void* head=field<void*>(field<void*>(actor,0x18),8);
    for(void* n=field<void*>(head,0);n!=head;n=field<void*>(n,0))out.push_back(field<void*>(n,8));
    return out;
}
static std::vector<void*> capturedJobs;
static bool objectFlag=true;
static bool __cdecl fixtureObjectFlag(void*,void*) { return objectFlag; }
static void __fastcall captureQueue(void*,void*,void* job,void*,bool) {
    retain(job); capturedJobs.push_back(job);
}
static void finishCaptured() { for(void* job:capturedJobs)release(job); capturedJobs.clear(); }
static void testMailSteps() {
    stage="native route and mutual exclusion";
    NativeStrings strings;
    Ref level,first,second,secondName,messages;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    first.value=makeActor(level.value,*native<void**>(0x521b70));
    secondName.value=makeString(L"neighbor2"); second.value=makeActor(level.value,secondName.value);
    World world; field<void*>(&world,4)=level.value; worldMode<unsigned>(&world,0x38)=~0u;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);
    field<void*>(&world,8)=messages.value;
    Queue saved=queueOriginal; queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    BYTE trapBytes[7]; memcpy(trapBytes,native<BYTE*>(0x471290),7);
    jump(native<BYTE*>(0x471290),reinterpret_cast<void*>(&fixtureObjectFlag));
    auto makeRoutine=[&](Ref& job,void* actor,unsigned state) {
        native<Input>(0x449820)(&job.value,&world,0);
        field<unsigned>(job.value,0x10)=state; field<unsigned>(job.value,0x14)=state;
        saved(actor,job.value,&world,false);
    };
    auto run=[&](Ref& job,void* actor,unsigned expected) {
        check(!method<RoutineRun>(job.value,8)(job.value,&world,actor),"native repeating routine remains scheduled");
        check(field<unsigned>(job.value,0x10)==expected,"real native step follows expected visit order");
    };
    auto reset=[&]() { finishCaptured(); clearJobs(first.value); clearJobs(second.value); claims[0]={}; claims[1]={}; };
    Ref forward,reverse;
    makeRoutine(forward,first.value,1); makeRoutine(reverse,second.value,5);
    for(unsigned expected:{2u,3u,4u,5u,6u,1u}) { run(forward,first.value,expected); check(capturedJobs.size()==1,"forward step queues exactly its native child"); finishCaptured(); }
    claims[0]={};
    for(unsigned expected:{6u,1u,2u,3u,4u,5u}) { run(reverse,second.value,expected); check(capturedJobs.size()==1,"reverse phase retains the native candle/cake dependency chain"); finishCaptured(); }
    reset();
    objectFlag=false;
    Ref trapped; makeRoutine(trapped,second.value,5);
    for(unsigned expected:{6u,7u,8u,1u}) { run(trapped,second.value,expected); finishCaptured(); }
    reset(); objectFlag=true;
    // Both routes may queue their approach; only an actual interaction owns it.
    Ref a,b,candle; candle.value=makeString(L"kit/candlebox");
    makeRoutine(a,first.value,1); makeRoutine(b,second.value,1);
    run(a,first.value,2); finishCaptured();
    run(b,second.value,2);
    check(capturedJobs.size()==1&&!claims[0].active&&!claims[1].active,
        "route intent cannot block another actor's approach");finishCaptured();
    interactionClaim(&world,first.value,candle.value,false);
    check(claims[0].active&&interactionBusy(&world,second.value,candle.value),
        "arriving native interaction activates the route lock");
    interactionClaim(&world,second.value,candle.value,true);
    check(claims[1].waiting&&!claims[1].active,"arriving peer records its wait without taking ownership");
    run(a,first.value,3);finishCaptured();
    check(claims[0].active&&claims[0].leaving&&interactionBusy(&world,second.value,candle.value),
        "final queued leave keeps the active scene lock until parent resumes");
    run(a,first.value,4);finishCaptured();
    check(!interactionBusy(&world,second.value,candle.value),"next activity releases the completed object");
    interactionClaim(&world,second.value,candle.value,false);
    check(claims[1].active&&!claims[1].waiting,"waiting actor can acquire the freed object");
    clearJobs(second.value);cleanClaim(&world,second.value);
    check(!claims[1].job,"cancelled anchor clears its object lease");
    claims[1]={reinterpret_cast<void*>(1),reinterpret_cast<void*>(2),reinterpret_cast<void*>(3),L"kit/cake"};
    cleanPeer(&world,0);check(!claims[1].job,"different world clears peer without dereferencing old pointers");
    resetClaim(*native<void**>(0x521b70));check(!claims[0].job,"actor setup invalidates its own old lease");
    reset();
    // A peer waiting at the same object must not hold the owner at its old
    // position before the owner's next native Approach is even constructed.
    Ref repeated,peer;makeRoutine(repeated,first.value,1);makeRoutine(peer,second.value,1);
    claims[0]={&world,first.value,repeated.value,L"kit/candlebox"};
    claims[0].origin=1;claims[0].leaving=true;claims[0].active=true;
    claims[1]={&world,second.value,peer.value,L"kit/candlebox",L"kit/candlebox"};
    run(repeated,first.value,2);
    check(capturedJobs.size()==1,"same-object handoff never delays construction of the next native approach");
    reset();
    memcpy(native<BYTE*>(0x471290),trapBytes,7);
    queueOriginal=saved;
}
struct ProbeJob {
    virtual void addRef() { ++references; }
    virtual void dropRef() { --references; }
    virtual bool run(void* world,void* actor) {
        ++runs; seenActor=actor; seenWorld=world;
        Ref found;
        native<Lookup>(0x433030)(field<void*>(world,4),&found.value,*native<void**>(0x521b70));
        check(found.value&&named(field<void*>(found.value,4),L"neighbor"),"explicit first-neighbor lookup from external job preserved");
        check(context.actor==(named(field<void*>(actor,4),L"neighbor2")?actor:nullptr),"native callback has the correct TLS actor scope");
        return false;
    }
    virtual void** interrupt(void** out,void* world,void* actor) { ++interrupts; run(world,actor); *out=nullptr; return out; }
    virtual void trigger(void* world,void* actor,void*,void*,unsigned) { ++triggers; run(world,actor); }
    virtual bool accepts(void* world,void* actor,void*,void*,unsigned) { ++filters; run(world,actor); return true; }
    BYTE interruptible=1,padding[3]{};
    unsigned priority=2,references=1;
    int runs=0,interrupts=0,triggers=0,filters=0;
    void* seenActor=nullptr;
    void* seenWorld=nullptr;
};
static void testLeaseInterrupts() {
    stage="native cancellation lease lifetime";
    Ref level,name,first;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    name.value=makeString(L"neighbor"); first.value=makeActor(level.value,name.value);
    *native<void**>(0x521b70)=name.value;
    World world; field<void*>(&world,4)=level.value;
    ProbeJob anchor,prefix; anchor.priority=1; prefix.priority=3;
    native<Queue>(0x42f250)(first.value,&anchor,&world,false);
    claims[0]={&world,first.value,&anchor,L"kit/cake"};
    anchor.interruptible=0;
    native<Interrupt>(0x431cc0)(first.value,&world,nullptr,1);
    check(queued(first.value,&anchor)&&claims[0].owned&&anchor.interrupts==0,"refused native interrupt retains object lease");
    anchor.interruptible=1;
    native<Queue>(0x42f250)(first.value,&prefix,&world,false);
    native<Interrupt>(0x431cc0)(first.value,&world,nullptr,2);
    check(!queued(first.value,&prefix)&&queued(first.value,&anchor)&&claims[0].owned,"partial native cancellation retains surviving owner's lease");
    check(prefix.interrupts==1&&anchor.interrupts==0,"partial cancellation invokes only removed prefix");
    native<Interrupt>(0x431cc0)(first.value,&world,nullptr,0);
    check(!hasJobs(first.value)&&!claims[0].job,"forced native cancellation releases removed owner's lease");
    check(anchor.interrupts==1&&anchor.references==1&&prefix.references==1,"cancelled native queue balances job references");
    *native<void**>(0x521b70)=nullptr;
}
struct File {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    virtual unsigned seek(int offset,unsigned origin) {
        long long target=origin==1?static_cast<long long>(position)+offset:origin==2?static_cast<long long>(bytes.size())+offset:offset;
        if(target<0)target=0; if(static_cast<size_t>(target)>bytes.size())target=static_cast<long long>(bytes.size());
        position=static_cast<size_t>(target); return 0;
    }
    virtual unsigned unusedC() { return 0; }
    virtual unsigned unused10() { return 0; }
    virtual unsigned unused14() { return 0; }
    virtual unsigned read(void* out,unsigned count) {
        unsigned n=static_cast<unsigned>((bytes.size()-position)<count?bytes.size()-position:count);
        if(n>shortRead)n=shortRead;
        memcpy(out,bytes.data()+position,n); position+=n; return n;
    }
    unsigned references=1,shortRead=4096;
    std::string bytes;
    size_t position=0;
    explicit File(std::string text):bytes(std::move(text)) {}
};
static void testFile(std::string source,Kind kind,bool changed,unsigned chunk=4096) {
    File file(source); file.shortRead=chunk;
    auto* proxy=new XmlFile(&file,kind);
    std::string output; char buffer[17];
    for(unsigned n=proxy->read(buffer,sizeof(buffer));n;n=proxy->read(buffer,sizeof(buffer)))output.append(buffer,n);
    check(changed?(output.find("neighbor2")!=output.npos):output==source,"XML replay/alias content");
    check(file.position==file.bytes.size(),"source consumed exactly once");
    proxy->dropRef(); check(file.references==1,"XML source ownership balanced");
}
struct FileSystem {
    virtual void addRef() { ++references; }
    virtual void dropRef() { --references; }
    virtual unsigned unused8() { return 0; }
    virtual unsigned unusedC() { return 0; }
    virtual unsigned unused10() { return 0; }
    virtual void** open(void** out,const char*) { *out=new File(text); return out; }
    unsigned references=1;
    std::string text;
};
struct Screen {
    virtual void addRef() { ++references; }
    virtual void dropRef() { --references; }
    virtual void begin() {}
    virtual void end() {}
    virtual void advance(unsigned) {}
    virtual void finish() {}
    unsigned references=1;
};
static std::wstring stringText(void* p) {
    return {field<const wchar_t*>(p,4),field<const wchar_t*>(p,8)};
}
static std::vector<std::wstring> definitions;
static std::vector<std::pair<std::wstring,std::wstring>> graphicLinks;
static Lookup tracedLookup;
static std::vector<std::pair<void*,void*>> lookups;
static void** __fastcall traceLookup(void* level,void*,void** out,void* name) {
    void** result=tracedLookup(level,out,name);
    lookups.emplace_back(name,*out); return result;
}
static bool __fastcall ignoreMessage(void*,void*,void*) { return true; }
static bool __fastcall actorMessage(void* receiver,void*,void* message) {
    definitions.push_back(stringText(field<void*>(message,4)));
    return native<bool(__thiscall*)(void*,void*)>(0x42daf0)(receiver,message);
}
static bool __fastcall graphicMessage(void*,void*,void* message) {
    graphicLinks.emplace_back(stringText(field<void*>(message,4)),stringText(field<void*>(message,8)));
    return true;
}
static void testLoaderXml() {
    stage="actual Loader XML parse";
    FileSystem fs; Screen screen;
    fs.text="<?xml version=\"1.0\"?>\r\n<actor name='neighbor' gfx='neighbor' hotspot='460/425'><speed name='mg0' speed='3' start='0' noise='0'/></actor>"
        "<object name='fixture' gfx='house'><action name='put_plaster' actor='neighbor' actor='woody' time='1' noise='0'/></object>";
    Ref gameLoader,list,level;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    World world; field<void*>(&world,4)=level.value;
    reinterpret_cast<void**(__cdecl*)(void**,void*,void*)>(loader+0x5680)(&gameLoader.value,&fs,&screen);
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&list.value);
    check(gameLoader.value&&list.value,"real Loader and MsgList constructors");
    reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4f70)(gameLoader.value,list.value,"generic\\objects.xml");
    void* table[128]; for(auto& p:table)p=reinterpret_cast<void*>(&ignoreMessage);
    table[0x15c/4]=reinterpret_cast<void*>(&actorMessage);
    table[0x190/4]=reinterpret_cast<void*>(&graphicMessage);
    BYTE receiver[0x18]{}; field<void*>(receiver,0)=table; field<void*>(receiver,0x14)=&world;
    void* head=field<void*>(list.value,8);
    unsigned count=0; std::vector<std::wstring> actionActors;
    for(void* n=field<void*>(head,0);n!=head;n=field<void*>(n,0)) {
        void* msg=field<void*>(n,8);
        if(field<void*>(msg,0)==loader+0x27564)actionActors.push_back(stringText(field<void*>(msg,8)));
        method<bool(__thiscall*)(void*,void*)>(msg,8)(msg,receiver); ++count;
    }
    check(count>0&&definitions==std::vector<std::wstring>{L"neighbor",L"neighbor2",L"fixture"},"actual XML decoder/parser emits two actor definitions and test object");
    check(graphicLinks==std::vector<std::pair<std::wstring,std::wstring>>{{L"neighbor",L"neighbor"},{L"neighbor2",L"neighbor2"},{L"fixture",L"house"}},"actual native messages bind actors to distinct graphic keys");
    Ref firstName,secondName,first,second;
    firstName.value=makeString(L"neighbor"); secondName.value=makeString(L"neighbor2");
    native<Lookup>(0x433030)(level.value,&first.value,firstName.value);
    native<Lookup>(0x433030)(level.value,&second.value,secondName.value);
    check(first.value&&second.value&&first.value!=second.value,"real SAX messages create distinct real CoreActors");
    check(!hasJobs(first.value)&&!hasJobs(second.value)&&!field<void*>(second.value,0x30),"templates alone do not place or schedule neighbor2");
    check(actionActors==std::vector<std::wstring>{L"neighbor",L"neighbor2",L"neighbor",L"neighbor2"},
        "private destruction actions coexist with the first legacy duplicate actor attribute and aliases");
    release(field<void*>(receiver,8)); field<void*>(receiver,8)=nullptr;
    release(list.value); list.value=nullptr; release(gameLoader.value); gameLoader.value=nullptr;
    check(fs.references==1&&screen.references==1,"real XML Loader balances external refs");
}
static void testActors() {
    stage="actor creation";
    Ref level,firstName,secondName,woodyName,roomName,room,levelName;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    firstName.value=makeString(L"neighbor"); secondName.value=makeString(L"neighbor2"); woodyName.value=makeString(L"woody");
    *native<void**>(0x521b70)=firstName.value; *native<void**>(0x521bac)=woodyName.value;
    roomName.value=makeString(L"kit"); levelName.value=makeString(L"level_mail");
    POINT a{0,420},b{800,420};
    native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(&room.value,&roomName.value,&a,&b);
    auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(static_cast<BYTE*>(level.value)+0x10,&roomName.value);
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&room.value);
    World world; field<void*>(&world,4)=level.value; field<void*>(&world,GameBuild::world(0x6c))=levelName.value;
    field<void*>(&world,0x30)=native<void*(__cdecl*)()>(0x42f620)();
    Ref first,second;
    first.value=makeActor(level.value,firstName.value); second.value=makeActor(level.value,secondName.value);
    check(field<void*>(first.value,0x18)!=field<void*>(second.value,0x18),"separate native job queues");
    for(size_t offset:{0x44u,0x50u,0x5cu,0x68u})
        check(field<void*>(first.value,offset)!=field<void*>(second.value,offset),"separate actor map sentinels");
    Ref found;
    native<Lookup>(0x433030)(level.value,&found.value,firstName.value);
    check(found.value==first.value,"first neighbor lookup preserved outside callback"); release(found.value); found.value=nullptr;
    native<Setup>(0x41b310)(&world,secondName.value,roomName.value,false);
    check(!hasJobs(second.value)&&field<unsigned>(&world,0x34)==0,"disabled XML placement adds no active actor or routine");
    stage="initial schedule"; native<Setup>(0x41b310)(&world,secondName.value,roomName.value,true);
    auto secondJobs=jobs(second.value);
    check(secondJobs.size()==2,"explicit neighbor2 receives routine and behavior");
    check(field<void*>(secondJobs[0],0)==native<void*>(0x4e8b94)||field<void*>(secondJobs[1],0)==native<void*>(0x4e8b94),"actual mail routine vtable retained");
    check(!hasJobs(first.value),"initializing neighbor2 does not queue jobs on first neighbor");
    initialize(&world,second.value); check(jobs(second.value)==secondJobs,"reinitialization preserves queue and counter state");
    stage="real canonical self lookup";
    *native<void**>(0x524500)=roomName.value;
    check(!native<bool(__stdcall*)(void*)>(0x4433f0)(&world),"actual stock room predicate sees unplaced first neighbor outside second scope");
    { Scope scope(&world,second.value);
      check(native<bool(__stdcall*)(void*)>(0x4433f0)(&world),"actual stock canonical self call resolves placed neighbor2 inside its scope");
    }
    *native<void**>(0x524500)=nullptr;
    stage="real mail routine tick";
    clearJobs(second.value);
    Ref mail,icon,target,messages;
    mail.value=nullptr; native<Input>(0x449820)(&mail.value,&world,0);
    icon.value=makeString(L"mail"); target.value=makeString(L"anc/mailbox");
    *native<void**>(0x522544)=icon.value; *native<void**>(0x522554)=target.value;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);
    field<void*>(&world,8)=messages.value;
    native<Queue>(0x42f250)(second.value,mail.value,&world,false);
    native<Update>(0x42f2d0)(second.value,&world);
    check(field<unsigned>(mail.value,0x10)==2,"actual stock mail routine advances its own checkpoint");
    auto tickJobs=jobs(second.value);
    check(tickJobs.size()==2,"actual stock routine queues a native action on neighbor2");
    check(!hasJobs(first.value),"actual stock routine leaves first neighbor queue unchanged");
    void* messageHead=field<void*>(messages.value,8);
    check(field<void*>(messageHead,0)!=messageHead,"actual stock routine emits its native graphic/UI message");
    clearJobs(second.value); field<void*>(&world,8)=nullptr;
    *native<void**>(0x522544)=nullptr; *native<void**>(0x522554)=nullptr;
    stage="real alarm source lookup";
    tracedLookup=lookupOriginal; lookupOriginal=reinterpret_cast<Lookup>(&traceLookup);
    { Scope scope(&world,second.value);
      native<bool(__cdecl*)(void*,void*,void*,unsigned)>(0x45c570)(level.value,secondName.value,firstName.value,0);
    }
    lookupOriginal=tracedLookup;
    check(lookups.size()==2&&lookups[0].second==second.value&&lookups[1].second==first.value,
        "real native alarm filter preserves neighbor2 target and first neighbor source");
    { Scope scope(&world,second.value); PetAlarm::Ref source;
      PetAlarm::resolveSource(source,&world,firstName.value,0);
      check(!source.value,"production PetAlarm source conversion keeps unplaced first neighbor, not placed second");
      PetAlarm::resolveSource(source,&world,secondName.value,0);
      check(named(source.value,L"kit"),"production PetAlarm source conversion explicitly resolves placed neighbor2");
    }
    for(DWORD caller:{0x417ee2u,0x42b6a0u,0x43bb70u,0x43bcb5u,0x43ecb4u,0x4414f4u,0x443445u,0x445ed7u,0x446223u,0x46ffb4u})
        check(selfLookup(reinterpret_cast<uintptr_t>(image)+GameBuild::va(caller)-0x400000),"verified stock canonical self lookup admitted");
    for(DWORD caller:{0x45c615u,0x44d278u,0x44f8cdu,0x452eebu,0x449a76u})
        check(!selfLookup(reinterpret_cast<uintptr_t>(image)+GameBuild::va(caller)-0x400000),"native dynamic alarm source is not a canonical self lookup");
    check(!selfLookup(reinterpret_cast<uintptr_t>(&traceLookup)),"external mod lookups cannot redirect first neighbor sources");
    for(size_t i=0;i<_countof(routines);++i) {
        const auto& routine=routines[i];
        stage="factory loop";
        clearJobs(second.value);
        Ref name; name.value=makeString(routine.level); field<void*>(&world,GameBuild::world(0x6c))=name.value;
        initialize(&world,second.value);
        auto current=jobs(second.value);
        check(current.size()==2,"all stock factory entries create two native jobs");
        Ref independent;
        native<Input>(routine.factory)(&independent.value,&world,0);
        bool matching=false;
        for(void* job:current)if(job!=independent.value&&field<void*>(job,0)==field<void*>(independent.value,0)) {
            matching=true;
            if(routes[i].run) {
                check(method<void*>(job,8)==native<void*>(routes[i].run),"route profile belongs to correct native factory");
                check(routeState(job,i)==routes[i].start
                    &&routeCheckpoint(job,i)==routes[i].start,"second neighbor begins at the configured dependency-safe activity");
            }
        }
        check(matching,"fresh routine instance with native vtable");
        clearJobs(second.value);
    }
    field<void*>(&world,GameBuild::world(0x6c))=levelName.value;
    ProbeJob firstJob,secondJob;
    stage="callback probes";
    native<Queue>(0x42f250)(first.value,&firstJob,&world,true);
    native<Queue>(0x42f250)(second.value,&secondJob,&world,true);
    check(firstJob.runs==1&&secondJob.runs==1,"immediate native jobs use their own actor context");
    native<Update>(0x42f2d0)(first.value,&world); native<Update>(0x42f2d0)(second.value,&world);
    check(firstJob.runs==2&&secondJob.runs==2,"native update scopes both independent queues");
    native<Trigger>(0x432320)(second.value,&world,nullptr,nullptr,0);
    check(secondJob.filters==1&&secondJob.triggers==1&&firstJob.triggers==0,"native trigger/filter context stays on neighbor2");
    native<Interrupt>(0x431cc0)(second.value,&world,nullptr,0);
    check(secondJob.interrupts==1&&firstJob.interrupts==0,"native interruption context stays on neighbor2");
    clearJobs(first.value); clearJobs(second.value);
    stage="cleanup";
    check(firstJob.references==1&&secondJob.references==1,"probe job refs balanced");
    native<Lookup>(0x433030)(level.value,&found.value,firstName.value);
    check(found.value==first.value&&!context.actor,"TLS restored after all callbacks");
    void* head=field<void*>(&world,0x30);
    for(void* n=field<void*>(head,0);n!=head;) {
        void* next=field<void*>(n,0); release(field<void*>(n,8)); freeNative(n); n=next;
    }
    freeNative(head); check(world.references==1,"native behavior world reference released");
    *native<void**>(0x521b70)=nullptr; *native<void**>(0x521bac)=nullptr;
}
#include "t84_test_piano.h"
#include "t84_test_investigate.h"
#include "t84_test_danger.h"
#include "t84_test_nearest_alarm.h"
#include "t84_test_animal_alarm.h"
#include "t84_test_neighbor_path.h"
#include "t84_test_expanded_path.h"
#include "t84_test_object_waiting.h"
#include "t84_test_script_plan.h"
struct RouteFixture {
    ExpandedPathFixture base;
    Ref names[2],rooms[2],doorNames[4],doors[4];
    RouteFixture() {
        const wchar_t* roomNames[]={L"lir",L"anc"};
        for(unsigned i=0;i<2;++i) {
            names[i].value=makeString(roomNames[i]);POINT low{0,420},high{800,420};
            native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(
                &rooms[i].value,&names[i].value,&low,&high);
            auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(
                static_cast<BYTE*>(base.level.value)+0x10,&names[i].value);
            native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&rooms[i].value);
        }
        const wchar_t* doorText[]={L"lir/anc",L"anc/lir",L"anc/kit",L"kit/anc"};
        std::string xml="<?xml version='1.0'?>";
        for(unsigned i=0;i<4;++i) {
            doorNames[i].value=makeString(doorText[i]);
            xml+="<door name='"+PathXml::utf8(doorText[i])+"' gfx='doorleft'>"
                "<hotspot name='neighbor' offset='0/0'/><hotspot name='neighbor_out' offset='10/0'/>"
                "<stdaction name='goto'/>"
                "<action name='enter' actor='neighbor' actoranim='inv' objanim='neighbor_enter' time='3' noise='0'/>"
                "<action name='leave' actor='neighbor' actoranim='inv' actornextanim='ms1' objanim='neighbor_leave' time='4' noise='0'/>"
                "<flag name='doorleft'/></door>";
        }
        // Actual level_bath object names and actor hotspots, with bounded
        // action durations so the fixture does not need sprite graphics.
        xml+="<object name='lir/book' gfx='book'><hotspot name='neighbor' offset='380/420'/>"
            "<hotspot name='neighbor_out' offset='380/420'/>"
            "<action name='enter' actor='neighbor' actoranim='ms0' time='0' noise='0'/>"
            "<action name='leave' actor='neighbor' actoranim='ms0' time='1' noise='0'/>"
            "<action name='read_book' actor='neighbor' actoranim='read_book' actornextanim='ms0' time='30' noise='0'/></object>"
            "<object name='kit/milkbottle' gfx='milk'><hotspot name='neighbor' offset='560/390'/>"
            "<hotspot name='neighbor_out' offset='560/390'/>"
            "<action name='enter' actor='neighbor' actoranim='ms0' time='0' noise='0'/>"
            "<action name='leave' actor='neighbor' actoranim='ms0' time='1' noise='0'/>"
            "<action name='make_pudding' actor='neighbor' actoranim='make_pudding' actornextanim='ms0' time='200' noise='0'/></object>";
        applyInvestigationXml(&base.world,xml.c_str());
        for(unsigned i=0;i<4;++i) {
            lookupOriginal(base.level.value,&doors[i].value,doorNames[i].value);
            check(doors[i].value!=nullptr,"native route fixture loads door definitions");
            place(doors[i].value,room(i==0?0:i==3?2:1),i%2?100:700);
        }
        for(unsigned i=0;i<4;++i) {
            const unsigned from=i==0?0:i==3?2:1,to=i==0||i==3?1:i==1?0:2;
            native<void(__thiscall*)(void*,void*,void*,void*,int)>(0x435f30)(room(from),
                roomName(to),doorNames[i].value,doorNames[i^1].value,1000);
        }
        for(const auto& object:std::vector<std::pair<const wchar_t*,unsigned>>{{L"lir/book",0},{L"kit/milkbottle",2}}) {
            Ref name,value;name.value=makeString(object.first);
            lookupOriginal(base.level.value,&value.value,name.value);
            check(value.value!=nullptr,"native route fixture loads bath objects");
            place(value.value,room(object.second),0);field<LONG>(value.value,0x2c)=0;
        }
    }
    void* room(unsigned i) { return i==2?base.room.value:rooms[i].value; }
    void* roomName(unsigned i) { return i==2?base.roomName.value:names[i].value; }
    void place(void* object,void* where,int x) {
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(object,0x1c),&where);
        POINT point{x,420};native<void(__thiscall*)(void*,const POINT*)>(0x42ec10)(object,&point);
        field<unsigned>(object,0x14)|=0x20;
    }
    void tick(bool secondFirst=false) {
        ++field<unsigned>(&base.world,GameBuild::world(0x58));
        native<Update>(0x42f2d0)(secondFirst?base.second.value:base.first.value,&base.world);
        native<Update>(0x42f2d0)(secondFirst?base.first.value:base.second.value,&base.world);
    }
    void reset() {
        clearJobs(base.first.value);clearJobs(base.second.value);pathStore.clear();
        claims[0]={};claims[1]={};
    }
    ~RouteFixture() { reset(); }
};
static void testNativeIndependentRoutes() {
    NativeStrings strings;RouteFixture fixture;
    auto& base=fixture.base;
    for(bool secondFirst:{false,true}) {
        stage="complete native opposite three-room routes";
        fixture.reset();fixture.place(base.first.value,fixture.room(0),100);
        fixture.place(base.second.value,fixture.room(2),700);
        Ref firstRoute,secondRoute;POINT firstGoal{600,420},secondGoal{200,420};
        native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(&firstRoute.value,fixture.roomName(2),&firstGoal);
        native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(&secondRoute.value,fixture.roomName(0),&secondGoal);
        queueOriginal(base.first.value,firstRoute.value,&base.world,false);
        queueOriginal(base.second.value,secondRoute.value,&base.world,false);
        for(unsigned tick=0;tick<10;++tick)fixture.tick(secondFirst);
        check(field<LONG>(base.first.value,0x28)>100&&field<LONG>(base.second.value,0x28)<700,
            "opposite native approaches both leave their previous positions immediately");
        for(unsigned tick=0;tick<1500&&(hasJobs(base.first.value)||hasJobs(base.second.value));++tick)
            fixture.tick(secondFirst);
        check(!hasJobs(base.first.value)&&!hasJobs(base.second.value),
            "opposite native routes finish without a mod-owned movement queue in either tick order");
        check(field<void*>(base.first.value,0x1c)==fixture.room(2)&&field<LONG>(base.first.value,0x28)==600
            &&field<void*>(base.second.value,0x1c)==fixture.room(0)&&field<LONG>(base.second.value,0x28)==200,
            "both native routes complete all doors and their independent final walks");
    }
    stage="room-only native GoTo has no phantom final walk";
    fixture.reset();fixture.place(base.first.value,fixture.room(0),100);
    Ref roomOnly;native<void**(__cdecl*)(void**,void*)>(0x46ca70)(&roomOnly.value,fixture.roomName(1));
    queueOriginal(base.first.value,roomOnly.value,&base.world,false);fixture.tick();
    check(field<BYTE>(roomOnly.value,0x14)!=0,"native room-only GoTo retains its auto-position mode");
    for(unsigned tick=0;tick<500&&hasJobs(base.first.value);++tick)fixture.tick();
    check(!hasJobs(base.first.value)&&field<void*>(base.first.value,0x1c)==fixture.room(1)
        &&field<LONG>(base.first.value,0x28)==110&&field<LONG>(base.first.value,0x2c)==420,
        "room-only native route finishes at the actor-specific destination out hotspot");
    stage="bath JSON book action independent from a distant milk action";
    fixture.reset();fixture.place(base.first.value,fixture.room(0),500);
    fixture.place(base.second.value,fixture.room(0),800);
    Ref levelName;levelName.value=makeString(L"level_bath");field<void*>(&base.world,GameBuild::world(0x6c))=levelName.value;
    pathStore.world=&base.world;pathStore.level=base.level.value;pathStore.loaded=true;
    const std::string json=R"JSON({"version":1,"level":"level_bath","actors":[
      {"actor":"neighbor","loop":false,"paths":[{"name":"book","steps":[
        {"do":"visit","object":"lir/book","actions":["read_book"]}],"next":null}]},
      {"actor":"neighbor2","loop":false,"paths":[{"name":"milk","steps":[
        {"do":"visit","object":"kit/milkbottle","actions":["make_pudding"]}],"next":null}]}]})JSON";
    std::string error;
    check(NeighborPathJson::parse(json,L"level_bath",pathStore.config,error)
        &&validateNativeSteps(pathStore.config,error),"independent bath activities use the public JSON frontend");
    ensurePathCarrier(&base.world,base.second.value);
    for(unsigned tick=0;tick<40&&!programWalking(base.second.value);++tick)fixture.tick();
    check(programWalking(base.second.value),"milk neighbor starts the real native route before the book neighbor");
    ensurePathCarrier(&base.world,base.first.value);
    unsigned bookStarted=0,milkStarted=0;
    for(unsigned tick=1;tick<=1200&&(hasJobs(base.first.value)||hasJobs(base.second.value));++tick) {
        fixture.tick();
        if(!bookStarted&&pianoAnimation(base.first.value)==L"read_book")bookStarted=tick;
        if(!milkStarted&&pianoAnimation(base.second.value)==L"make_pudding")milkStarted=tick;
    }
    check(bookStarted&&milkStarted&&bookStarted<milkStarted,
        "book action starts before the other neighbor reaches milk, rather than waiting for his action");
    check(!hasJobs(base.first.value)&&!hasJobs(base.second.value),"independent bath JSON activities both finish");
    stage="four-room native routes with initially disjoint reservations";
    fixture.reset();
    Ref farName,farRoom,inName,outName,inDoor,outDoor;
    farName.value=makeString(L"bas");POINT low{0,420},high{800,420};
    native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(
        &farRoom.value,&farName.value,&low,&high);
    auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(
        static_cast<BYTE*>(base.level.value)+0x10,&farName.value);
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&farRoom.value);
    applyInvestigationXml(&base.world,"<?xml version='1.0'?>"
        "<door name='kit/bas' gfx='doorleft'><hotspot name='neighbor' offset='0/0'/>"
        "<hotspot name='neighbor_out' offset='10/0'/><stdaction name='goto'/>"
        "<action name='enter' actor='neighbor' actoranim='inv' time='3' noise='0'/>"
        "<action name='leave' actor='neighbor' actoranim='inv' actornextanim='ms1' time='4' noise='0'/></door>"
        "<door name='bas/kit' gfx='doorleft'><hotspot name='neighbor' offset='0/0'/>"
        "<hotspot name='neighbor_out' offset='10/0'/><stdaction name='goto'/>"
        "<action name='enter' actor='neighbor' actoranim='inv' time='3' noise='0'/>"
        "<action name='leave' actor='neighbor' actoranim='inv' actornextanim='ms1' time='4' noise='0'/></door>");
    inName.value=makeString(L"kit/bas");outName.value=makeString(L"bas/kit");
    lookupOriginal(base.level.value,&inDoor.value,inName.value);lookupOriginal(base.level.value,&outDoor.value,outName.value);
    fixture.place(inDoor.value,fixture.room(2),700);fixture.place(outDoor.value,farRoom.value,100);
    native<void(__thiscall*)(void*,void*,void*,void*,int)>(0x435f30)(fixture.room(2),farName.value,inName.value,outName.value,1000);
    native<void(__thiscall*)(void*,void*,void*,void*,int)>(0x435f30)(farRoom.value,fixture.roomName(2),outName.value,inName.value,1000);
    for(bool secondFirst:{false,true}) {
        fixture.reset();fixture.place(base.first.value,fixture.room(0),100);
        fixture.place(base.second.value,farRoom.value,700);
        Ref firstRoute,secondRoute;POINT firstGoal{600,420},secondGoal{200,420};
        native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(&firstRoute.value,farName.value,&firstGoal);
        native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(&secondRoute.value,fixture.roomName(0),&secondGoal);
        queueOriginal(base.first.value,firstRoute.value,&base.world,false);
        queueOriginal(base.second.value,secondRoute.value,&base.world,false);
        for(unsigned tick=0;tick<10;++tick)fixture.tick(secondFirst);
        check(field<LONG>(base.first.value,0x28)>100&&field<LONG>(base.second.value,0x28)<700,
            "distant native approaches both start without movement reservations");
        for(unsigned tick=0;tick<2000&&(hasJobs(base.first.value)||hasJobs(base.second.value));++tick)
            fixture.tick(secondFirst);
        check(!hasJobs(base.first.value)&&!hasJobs(base.second.value),
            "four-room native routes complete without holding each other at previous positions");
        check(field<void*>(base.first.value,0x1c)==farRoom.value&&field<LONG>(base.first.value,0x28)==600
            &&field<void*>(base.second.value,0x1c)==fixture.room(0)&&field<LONG>(base.second.value,0x28)==200,
            "four-room routes reach both final native waypoints in either tick order");
    }
    stage="multiple authored door links to the same room";
    fixture.reset();fixture.place(base.first.value,fixture.room(0),100);
    Ref alternateIn,alternateOut,alternateDoorIn,alternateDoorOut;
    alternateIn.value=makeString(L"lir/alternate");alternateOut.value=makeString(L"anc/alternate");
    alternateDoorIn.value=makeActor(base.level.value,alternateIn.value);
    alternateDoorOut.value=makeActor(base.level.value,alternateOut.value);
    fixture.place(alternateDoorIn.value,fixture.room(0),300);fixture.place(alternateDoorOut.value,fixture.room(1),500);
    native<void(__thiscall*)(void*,void*,void*,void*,int)>(0x435f30)(fixture.room(0),fixture.roomName(1),
        alternateIn.value,alternateOut.value,1000);
    Ref chosen,route;
    native<void**(__thiscall*)(void*,void**,void*)>(0x435c30)(fixture.room(0),&chosen.value,fixture.roomName(1));
    check(chosen.value&&named(field<void*>(chosen.value,8),L"lir/anc"),
        "native door lookup chooses the first authored link to a neighbor room");
    POINT goal{600,420};native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(
        &route.value,fixture.roomName(1),&goal);
    check(native<bool(__thiscall*)(void*,void*,void*)>(0x46cd50)(route.value,base.level.value,base.first.value),
        "native planner accepts multiple authored doors to one neighbor room");
    queueOriginal(base.first.value,route.value,&base.world,false);
    for(unsigned tick=0;tick<500&&hasJobs(base.first.value);++tick)fixture.tick();
    check(!hasJobs(base.first.value)&&field<void*>(base.first.value,0x1c)==fixture.room(1)
        &&field<LONG>(base.first.value,0x28)==600,"native traversal chooses its authored door without a mod movement gate");
}
#include "t84_test_actor_resources.h"
#include "t84_test_script_sprites.h"
int wmain(int argc,wchar_t** argv) {
    if(argc==4&&!wcscmp(argv[1],L"--dll-exports")) {
        HMODULE second=LoadLibraryW(argv[2]),pet=LoadLibraryW(argv[3]);
        check(second&&pet,"both release DLLs load without ModInit or game launch");
        auto xml=reinterpret_cast<unsigned(__cdecl*)()>(GetProcAddress(second,"SecondNeighborXmlStage"));
        auto caught=reinterpret_cast<unsigned(__cdecl*)(void*)>(GetProcAddress(pet,"PetAlarmCaptureNeighbor"));
        check(xml&&caught&&GetProcAddress(second,"ModInit")&&GetProcAddress(pet,"ModInit"),"paired C exports have their documented undecorated names");
        check(xml()==0&&caught(nullptr)==0,"inactive DLL exports preserve cdecl stack and report no active state");
        FreeLibrary(pet);FreeLibrary(second);std::cout<<"PASS paired release DLL exports\n";return 0;
    }
    if(argc==3&&!wcscmp(argv[1],L"--prepare-json-templates")) {
        if(!pathDirectory(argv[2]))return 2;
        for(const auto& routine:routines) {
            auto file=preparePathFile(argv[2],routine.level);
            if(file.empty())return 1;
            std::cout<<PathXml::utf8(file)<<"\n";
        }
        std::cout<<"PASS prepared 16 level schedules; authored files preserved\n";return 0;
    }
    if(!VirtualAlloc(reinterpret_cast<void*>(0x400000),0x350000,MEM_RESERVE,PAGE_NOACCESS)) {
        std::cerr<<"RETRY: preferred raw mapping 0x400000 unavailable; Windows error "<<GetLastError()<<"\n"; return 8;
    }
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    AddVectoredExceptionHandler(1,&fault);
    if(argc!=3)return 2;
    BYTE* game=mapGame(argv[1]);
    stage="XML file probes";
    HMODULE xml=LoadLibraryW(argv[2]); check(xml!=nullptr,"load XML library only, no game entry point");
    std::wstring gfxPath(argv[2]);gfxPath.resize(gfxPath.find_last_of(L"/\\")+1);gfxPath+=L"GFXEngine.dll";
    HMODULE gfx=LoadLibraryW(gfxPath.c_str());check(HostGuard::engineBuild(gfx,HostGuard::Build::B84)==HostGuard::Build::B84,"Build 84 graphics engine profile accepted");
    // Production load order: ModLoader loads PetAlarmFix before SecondNeighbor.
    check(PetAlarm::install(game),"production Season 1 PetAlarm hooks installed first");
    check(PetAlarm::installInvestigate(game,reinterpret_cast<BYTE*>(xml)),"investigate filesystem and world hooks installed first");
    check(install(game,reinterpret_cast<BYTE*>(xml),reinterpret_cast<BYTE*>(gfx)),"all second-neighbor hooks install over PetAlarm hooks");
    check(resourceKind("generic\\objects.xml")==Kind::Objects,"object file discriminator");
    check(resourceKind("level_test\\trigger.xml")==Kind::Triggers,"trigger file discriminator");
    check(resourceKind("generic/anims.xml")==Kind::Animations,"animation file discriminator");
    check(resourceKind("generic/gfxdata.xml")==Kind::Graphics,"graphics file discriminator");
    check(resourceKind("level_test/level.xml")==Kind::Other,"level placement XML untouched");
    testFile("<actor name='neighbor' gfx='neighbor'/>",Kind::Objects,true,3);
    testFile("<actor name='neighbor'",Kind::Objects,false);
    testFile("<actor name='neighbor'/>",Kind::Other,false);
    testFile(std::string(16*1024*1024+5,'x'),Kind::Objects,false);
    try { testLoaderXml(); } catch(...) { std::cerr<<"FAIL: actual XML parser threw\n"; return 1; }
    testArchiveResources();
    testImageFallback(reinterpret_cast<BYTE*>(gfx));
    ScriptBorrow::dataOverride=ModStorage::dataRoot(argv[1]);
    testScriptSprites();
    ScriptBorrow::dataOverride.clear();
    testMissingArchiveImage(argv[1]);
    testIndependentGraphics(argv[2]);
    testActors();
    testObjectWaiting();
    testScriptPlan();
    testMailSteps();
    testLeaseInterrupts();
    testNativeIndependentRoutes();
    testPianoAlarm();
    testPianoAlarm(true);
    try { testInvestigate(); } catch(const std::exception& e) { std::cerr<<"INVESTIGATE EXCEPTION: "<<e.what()<<std::endl;return 19; } catch(...) { std::cerr<<"INVESTIGATE UNKNOWN EXCEPTION"<<std::endl;return 20; }
    testDanger();
    testNearestAlarm();
    /* the Build 84 art and fitness scripts query object flags through the asserting lookup for objects the animal-alarm fixture does not load. */ BYTE dbgBytes[7]; memcpy(dbgBytes,native<BYTE*>(0x471290),7); jump(native<BYTE*>(0x471290),reinterpret_cast<void*>(&fixtureObjectFlag));
    try { testAnimalAlarms(); memcpy(native<BYTE*>(0x471290),dbgBytes,7); } catch(const std::exception& e) { std::cerr<<"EXCEPTION: "<<e.what()<<" stage="<<stage<<std::endl; return 97; } catch(...) { std::cerr<<"UNKNOWN EXCEPTION stage="<<stage<<std::endl; return 96; }
    testPathXml();
    testPathNativeCycle();
    testThirdActorPath();
    testPathLoading();
    testNscLoading();
    testCustomPath();
    testCustomPath(true);
    testExpandedNeighborPaths();
    check(allocations==frees,"all native fixture allocations freed");
    std::cout<<"PASS "<<checks<<" native checks; allocations="<<allocations<<" frees="<<frees<<"\n";
    return 0;
}

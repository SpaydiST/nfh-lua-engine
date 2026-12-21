#ifndef UNICODE
#define UNICODE
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <new>
#include <mutex>
#include <string>
#include <vector>
#include "../host_guard.h"
#include "../GameBuild.h"
#include "../ModLog.h"
#include "../ModResources.h"
#include "XmlAliases.h"
#include "ReactRules.h"
#include <chrono>
#include <random>
#include "NativeHooks.h"
#include "NeighborPathXml.h"
#include "NeighborPathJson.h"
#include "NeighborPathNsc.h"
#include "../pet-alarm/InvestigateXml.h"
#include "../pet-alarm/StuckActions.h"
#ifdef SECOND_NEIGHBOR_TEST
namespace PetAlarm { static unsigned captureNeighbor(void*); }
#endif

#include "ModOverlay.h"
namespace SecondNeighbor {
static BYTE* image;
static BYTE* loader;
static LONG started;
static bool xmlReady;
static std::mutex pixelSourceMutex;
static std::string pixelSource="neighbor";
template<class T> static T& field(void* p,size_t offset) {
    return *reinterpret_cast<T*>(static_cast<BYTE*>(p)+offset);
}
template<class T> static T native(DWORD va) { return reinterpret_cast<T>(image+GameBuild::va(va)-0x400000); }
template<class T> static T method(void* p,size_t offset) { return field<T>(*static_cast<void**>(p),offset); }
static void retain(void* p) { if(p)method<void(__thiscall*)(void*)>(p,0)(p); }
static void release(void* p) { if(p)method<void(__thiscall*)(void*)>(p,4)(p); }
struct Ref {
    void* value=nullptr;
    Ref()=default;
    Ref(const Ref&)=delete;
    Ref& operator=(const Ref&)=delete;
    ~Ref() { release(value); }
};
static bool named(void* name,const wchar_t* wanted) {
    if(!name)return false;
    const wchar_t* begin=field<const wchar_t*>(name,4);
    const wchar_t* end=field<const wchar_t*>(name,8);
    size_t length=wcslen(wanted);
    return begin&&end>=begin&&static_cast<size_t>(end-begin)==length&&!wmemcmp(begin,wanted,length);
}
// Actors that are copies of "neighbor": neighbor2 and the ones scripts declare (actor.define).
static std::mutex cloneMutex;
static std::vector<std::wstring> scriptClones;
static bool isClone(void* name) {
    if(named(name,L"neighbor2"))return true;
    std::lock_guard<std::mutex> lock(cloneMutex);
    for(const auto& c:scriptClones)if(named(name,c.c_str()))return true;
    return false;
}
// Length of the clone name that starts an image path ("guard/x.tga" -> 5), else 0.
static size_t cloneImageLength(const std::wstring& path) {
    const size_t slash=path.find_first_of(L"/\\");
    if(slash==std::wstring::npos||!slash)return 0;
    const std::wstring head=path.substr(0,slash);
    if(!_wcsicmp(head.c_str(),L"neighbor2"))return slash;
    std::lock_guard<std::mutex> lock(cloneMutex);
    for(const auto& c:scriptClones)if(!_wcsicmp(head.c_str(),c.c_str()))return slash;
    return 0;
}
struct Context { void* world=nullptr; void* actor=nullptr; };
static thread_local Context context;
struct Scope {
    Context previous=context;
    Scope(void* world,void* actor) {
        context=(actor&&isClone(field<void*>(actor,4)))?Context{world,actor}:Context{};
    }
    ~Scope() { context=previous; }
};
using Lookup=void**(__thiscall*)(void*,void**,void*);
using Setup=void(__thiscall*)(void*,void*,void*,bool);
using Update=void(__thiscall*)(void*,void*);
using Queue=void(__thiscall*)(void*,void*,void*,bool);
using Interrupt=void(__thiscall*)(void*,void*,void*,unsigned);
using Trigger=bool(__thiscall*)(void*,void*,void*,void*,unsigned);
using Input=void**(__cdecl*)(void**,void*,unsigned);
using Kind=SecondNeighborXml::Kind;
using LoaderConstructor=void*(__stdcall*)(void*,void*,void*);
using ImageLoad=void(__thiscall*)(void*,void*,void*,unsigned,void*,void*);
static Lookup lookupOriginal;
static Setup setupOriginal;
static Update updateOriginal;
static Queue queueOriginal;
static Interrupt interruptOriginal;
static Trigger triggerOriginal;
static LoaderConstructor loaderConstructorOriginal;
static ImageLoad imageLoadOriginal;
static bool runConfiguredRoute(size_t,void*,void*,void*);
static void loadNeighborPath(void*,bool);
static void resetConfiguredPath(void*);
static void* ensurePathCarrier(void*,void*);
static void* pathPendingChild(void*,void*);
static void pathInterrupted(void*,void*,void*);
static void pathReleaseForCapture(void*,void*,void*);
static void tracePeepActor(void*,void*);
static void traceStall(void*,void*);
static void tracePeepEnter(void*,void*,void*);
static void prepareCaptureAction(void*,void*,void*,uintptr_t);
#include "RoutineRouting.h"
#include "ScriptBridge.h"
namespace ScriptActors {
static void* updating;
static void actorUpdated(void*,void*);
static bool queueVeto(void*,void*,void*,bool);
static bool interruptVeto(void*,void*);
static bool actionVeto(void*,void*,void*);
static void forgetAsked(void*);
static bool triggerVeto(void*,void*,void*,void*);
static void reset(void*);
struct Live;
}
static void scriptTick(void*,unsigned);
static void scriptSetup(void*,void*,bool);

static bool selfLookup(uintptr_t caller) {
    // Only these stock callsites ask for their own canonical neighbor. Other
    // lookups include explicit event sources, XML targets and calls from mods.
    // Those must keep resolving the real first neighbor, even in our scope.
    uintptr_t va=GameBuild::back(static_cast<DWORD>(caller-reinterpret_cast<uintptr_t>(image)+0x400000));
    switch(va) {
    case 0x417ee2: case 0x42b6a0: case 0x43bb70: case 0x43bcb5:
    case 0x43ecb4: case 0x4414f4: case 0x443445: case 0x445ed7:
    case 0x446223: case 0x46ffb4: return true;
    default: return false;
    }
}
static unsigned caughtNeighbor(void* level,uintptr_t caller) {
    uintptr_t va=GameBuild::back(static_cast<DWORD>(caller-reinterpret_cast<uintptr_t>(image)+0x400000));
    if(va!=0x42b6a0&&va!=0x46ffb4)return 0;
#ifdef SECOND_NEIGHBOR_TEST
    return PetAlarm::captureNeighbor(level);
#else
    HMODULE pet=GetModuleHandleW(L"PetAlarmFixmod.dll");
    auto selected=pet?reinterpret_cast<unsigned(__cdecl*)(void*)>(GetProcAddress(pet,"PetAlarmCaptureNeighbor")):nullptr;
    return selected?selected(level):0;
#endif
}
static void** __fastcall lookupHook(void* level,void*,void** output,void* name) {
    const uintptr_t caller=reinterpret_cast<uintptr_t>(_ReturnAddress());
    Ref capturedName;
    const unsigned caught=named(name,L"neighbor")?caughtNeighbor(level,caller):0;
    if(caught==2) {
        native<void**(__cdecl*)(void**,const wchar_t*)>(0x412db0)(&capturedName.value,L"neighbor2");
        name=capturedName.value;
    } else if(!caught&&context.actor&&context.world&&level==field<void*>(context.world,4)
        &&named(name,L"neighbor")&&selfLookup(caller))
        name=field<void*>(context.actor,4);
    return lookupOriginal(level,output,name);
}
static void __fastcall updateHook(void* actor,void*,void* world) {
    Scope scope(world,actor); cleanClaim(world,actor);
    { void* outer=ScriptActors::updating;ScriptActors::updating=actor;
      updateOriginal(actor,world);ScriptActors::updating=outer; }
    cleanClaim(world,actor);
    tracePeepActor(world,actor);traceStall(world,actor);
    ScriptActors::actorUpdated(world,actor);
    scriptTick(world,field<unsigned>(world,GameBuild::world(0x58)));
}
static void __fastcall queueHook(void* actor,void*,void* job,void* world,bool immediate) {
    ScriptActors::forgetAsked(job);      // a job at a reused address is a new job
    if(ScriptActors::queueVeto(world,actor,job,immediate))return;
    Scope scope(world,actor); tracePeepEnter(world,actor,job);
    prepareCaptureAction(world,actor,job,reinterpret_cast<uintptr_t>(_ReturnAddress()));
    pathReleaseForCapture(world,actor,job);
    queueOriginal(actor,job,world,immediate);
}
static void __fastcall interruptHook(void* actor,void*,void* world,void* job,unsigned priority) {
    if(ScriptActors::interruptVeto(world,actor))return;
    Scope scope(world,actor);void* child=pathPendingChild(world,actor);
    interruptOriginal(actor,world,job,priority);pathInterrupted(world,actor,child);
    cleanClaim(world,actor);
}
static bool __fastcall triggerHook(void* actor,void*,void* world,void* behavior,void* source,unsigned flags) {
    if(ScriptActors::triggerVeto(world,actor,behavior,source))return false;
    Scope scope(world,actor); return triggerOriginal(actor,world,behavior,source,flags);
}
struct Routine { const wchar_t* level; DWORD factory; };
// Exact DAT_521b70 branch of 41b310. Tutorial 1 has no neighbor schedule.
static constexpr Routine routines[]={
    {L"level_peep",0x45b0a0},{L"level_sofa",0x459dc0},{L"level_piano",0x457ce0},
    {L"level_bath",0x456a90},{L"level_pig",0x455ca0},{L"level_laundry",0x441060},
    {L"level_hunter",0x452a50},{L"level_fitness",0x44f620},{L"level_pie",0x44cec0},
    {L"level_barbecue",0x44b9f0},{L"level_DIY",0x43e490},{L"level_art",0x4431e0},
    {L"level_mail",0x449820},{L"level_suntan",0x4487b0},
    {L"tutorial_2",0x445590},{L"tutorial_3",0x4444b0}
};
#include "NeighborPath.h"
#include "ActorResources.h"
#include "ObjectWaiting.h"
#include "CaptureActions.h"
#include "ScriptActors.h"
static void scriptTick(void* world,unsigned clock) {
    if(!ScriptBridge::levelStart)return;
    ScriptActors::Live live(world);
    ScriptBridge::update(world,clock);
}
static void scriptSetup(void* world,void* actorName,void* roomName,bool enabled) {
    if(!ScriptBridge::levelStart)return;
    ScriptActors::Live live(world);
    ScriptBridge::actorSetup(actorName,roomName,enabled);
}
static void tracePeepEnter(void* world,void* actor,void* job) {
    if(!world||!actor||!job||!ModLog::enabled()
        ||!named(field<void*>(world,GameBuild::world(0x6c)),L"level_peep")
        ||method<void*>(job,8)!=native<void*>(0x46aa40))return;
    std::wstring primary=pathString(field<void*>(job,0xc));
    std::wstring alternative=pathString(field<void*>(job,0x10));
    if(primary!=L"lir/sofa"&&primary!=L"lir/sofa_fartbag"
        &&alternative!=L"lir/sofa"&&alternative!=L"lir/sofa_fartbag")return;
    void* room=field<void*>(actor,0x1c);
    std::string actorName=PathXml::utf8(pathString(field<void*>(actor,4)));
    char line[384]{};
    std::snprintf(line,sizeof(line),"PEEP_QUEUE_ENTER tick=%u actor=%s ptr=%p room=%s x=%ld y=%ld primary=%s alternative=%s\r\n",
        field<unsigned>(world,GameBuild::world(0x58)),actorName.c_str(),actor,
        room?PathXml::utf8(pathString(field<void*>(room,4))).c_str():"-",
        field<LONG>(actor,0x28),field<LONG>(actor,0x2c),
        PathXml::utf8(primary).c_str(),PathXml::utf8(alternative).c_str());
    ModLog::write("NeighborPath",line);
}
static void tracePeepActor(void* world,void* actor) {
    if(!world||!actor||!named(field<void*>(world,GameBuild::world(0x6c)),L"level_peep")||!ModLog::enabled())return;
    int who=neighborIndex(field<void*>(actor,4));if(who<0)return;
    struct Snapshot { bool seen=false;void* room=nullptr;void* used=nullptr;LONG x=0,y=0;unsigned tick=0; };
    static Snapshot snapshots[actorSlotCount];static void* traceWorld=nullptr;
    if(traceWorld!=world) { for(auto& s:snapshots)s={};traceWorld=world; }
    void* room=field<void*>(actor,0x1c),*used=field<void*>(actor,0x30);
    LONG x=field<LONG>(actor,0x28),y=field<LONG>(actor,0x2c);
    unsigned tick=field<unsigned>(world,GameBuild::world(0x58));
    auto& previous=snapshots[who];
    LONG dx=x>previous.x?x-previous.x:previous.x-x;
    LONG dy=y>previous.y?y-previous.y:previous.y-y;
    if(previous.seen&&previous.room==room&&previous.used==used&&dx<40&&dy<25
        &&tick-previous.tick<8)return;
    previous={true,room,used,x,y,tick};
    std::string queue;
    void* head=field<void*>(field<void*>(actor,0x18),8);unsigned count=0;
    for(void* node=field<void*>(head,0);node!=head&&count<8;node=field<void*>(node,0),++count) {
        void* job=field<void*>(node,8);uintptr_t run=reinterpret_cast<uintptr_t>(method<void*>(job,8));
        uintptr_t base=reinterpret_cast<uintptr_t>(image);
        char code[24]{};std::snprintf(code,sizeof(code),"%s%06X",count?",":"",
            static_cast<unsigned>(run>=base?run-base+0x400000:run));queue+=code;
    }
    auto& state=pathStore.actors[who];
    std::string roomName=room?PathXml::utf8(pathString(field<void*>(room,4))):"-";
    std::string usedName=used?PathXml::utf8(pathString(used)):"-";
    std::string target=state.target.value?PathXml::utf8(pathString(field<void*>(state.target.value,4))):"-";
    auto animation=[&](void* object) {
        Ref name;
        if(object)native<void**(__thiscall*)(void*,void**)>(0x42f590)(object,&name.value);
        return name.value?PathXml::utf8(pathString(name.value)):std::string("-");
    };
    Ref sofa,fartbag;pathLookup(sofa,world,L"lir/sofa");pathLookup(fartbag,world,L"lir/sofa_fartbag");
    const std::string actorAnim=animation(actor),sofaAnim=animation(sofa.value),fartbagAnim=animation(fartbag.value);
    char line[768]{};
    std::snprintf(line,sizeof(line),"PEEP_TRACE tick=%u actor=%s ptr=%p room=%s x=%ld y=%ld anim=%s used=%s cursor=%zu phase=%u target=%s lease=%u sofa=%u/%s fartbag=%u/%s queue=%s\r\n",
        tick,actorLabel(who),actor,roomName.c_str(),x,y,actorAnim.c_str(),
        usedName.c_str(),state.cursor,state.phase,target.c_str(),state.caseLease?1u:0u,
        pathLive(world,sofa.value)?1u:0u,sofaAnim.c_str(),
        pathLive(world,fartbag.value)?1u:0u,fartbagAnim.c_str(),queue.c_str());
    ModLog::write("NeighborPath",line);
}
// Diagnostic for a neighbor that stops following its path: the routine carrier
// vanished from the queue (for example after an investigate/repair job) and
// nothing re-queued it. One line per episode, with the interpreter's position.
static void traceStall(void* world,void* actor) {
    if(!world||!actor||!ModLog::enabled())return;
    const int who=neighborIndex(field<void*>(actor,4));if(who<0)return;
    if(pathStore.world!=world||!pathStore.config.actors[who].present||pathStore.config.actors[who].steps.empty())return;
    struct Episode { void* world=nullptr;unsigned since=0;bool logged=false; };
    static Episode episodes[actorSlotCount];
    Episode& e=episodes[who];
    const unsigned tick=field<unsigned>(world,GameBuild::world(0x58));
    if(e.world!=world) { e=Episode{};e.world=world; }
    if(hasNativeRoutine(actor)) {
        if(e.logged)ModLog::write("NeighborPath",(std::string("STALL_END actor=")+actorLabel(who)+": routine carrier is back.\r\n").c_str());
        e.since=0;e.logged=false;return;
    }
    if(!e.since)e.since=tick?tick:1;
    if(e.logged||tick-e.since<24)return;
    e.logged=true;
    std::string queue;
    void* head=field<void*>(field<void*>(actor,0x18),8);unsigned count=0;
    for(void* node=field<void*>(head,0);node!=head&&count<8;node=field<void*>(node,0),++count) {
        void* job=field<void*>(node,8);const uintptr_t run=reinterpret_cast<uintptr_t>(method<void*>(job,8));
        const uintptr_t base=reinterpret_cast<uintptr_t>(image);
        char code[24]{};std::snprintf(code,sizeof(code),"%s%06X",count?",":"",static_cast<unsigned>(run>=base?run-base+0x400000:run));queue+=code;
    }
    void* room=field<void*>(actor,0x1c);auto& state=pathStore.actors[who];
    char line[640]{};
    std::snprintf(line,sizeof(line),"STALL tick=%u since=%u level=%s actor=%s room=%s x=%ld y=%ld used=%s cursor=%zu phase=%u carrier=missing queue=%s\r\n",
        tick,e.since,PathXml::utf8(pathString(field<void*>(world,GameBuild::world(0x6c)))).c_str(),actorLabel(who),
        room?PathXml::utf8(pathString(field<void*>(room,4))).c_str():"-",field<LONG>(actor,0x28),field<LONG>(actor,0x2c),
        field<void*>(actor,0x30)?PathXml::utf8(pathString(field<void*>(actor,0x30))).c_str():"-",state.cursor,state.phase,queue.c_str());
    ModLog::write("NeighborPath",line);
}
static bool hasJobs(void* actor) {
    void* jobs=field<void*>(actor,0x18);
    void* sentinel=field<void*>(jobs,8);
    return field<void*>(sentinel,0)!=sentinel;
}
static void initialize(void* world,void* actor) {
    if(hasJobs(actor))return; // Repeated placement and restored queues keep their state.
    Scope scope(world,actor);
    Ref schedule,behavior;
    const bool primary=named(field<void*>(actor,4),L"neighbor2");
    for(size_t i=0;primary&&i<_countof(routines);++i)if(named(field<void*>(world,GameBuild::world(0x6c)),routines[i].level)) {
        native<Input>(routines[i].factory)(&schedule.value,world,0);
        if(schedule.value&&routes[i].run) {
            const auto& program=pathStore.config.actors[1];
            const bool jsonStart=pathStore.world==world&&pathStore.level==field<void*>(world,4)
                &&program.present&&program.expanded&&!program.start.empty();
            // A fresh JSON carrier must reach actor.start. Nonzero states are
            // reserved for native event/save continuations in the interpreter.
            const unsigned start=jsonStart?0:routes[i].start;
            setRouteState(schedule.value,i,start);
            setRouteCheckpoint(schedule.value,i,start);
        }
        break;
    }
    native<Input>(0x45c260)(&behavior.value,world,0);
    if(schedule.value)native<Queue>(0x42f250)(actor,schedule.value,world,false);
    if(behavior.value)native<Queue>(0x42f250)(actor,behavior.value,world,false);
    ModLog::write("SecondNeighbor",schedule.value
        ? "neighbor2: separate native routine and behavior initialized.\r\n"
        : "neighbor2: native behavior initialized; this level has no stock routine.\r\n");
}
static void __fastcall setupHook(void* world,void*,void* actorName,void* roomName,bool enabled) {
    // Normal setup places/registers the actor. Only our explicit XML name gets
    // the extra jobs; canonical setup side effects run once for the first neighbor.
    std::wstring newLevel;
    const bool fresh=ScriptBridge::setup(world,field<void*>(world,4),field<void*>(world,GameBuild::world(0x6c)),actorName,enabled,
        field<unsigned>(world,GameBuild::world(0x58)),newLevel);
    if(fresh) {
        // The old engine LevelEnd may run inside a native callback. It
        // must never modify the new world; its Lua cleanup still runs.
        ScriptActors::NoWorld noWorld;
        if(ScriptBridge::levelEnd)ScriptBridge::levelEnd();
        ScriptActors::reset(world);
    }
    // The path file may give routes to other actors too; whoever sets up first loads it.
    const bool aNeighbor=named(actorName,L"neighbor")||isClone(actorName);
    if(enabled&&(aNeighbor||!pathStore.loaded||pathStore.world!=world||pathStore.level!=field<void*>(world,4)))
        loadNeighborPath(world,named(actorName,L"neighbor"));
    resetConfiguredPath(actorName);
    resetClaim(actorName); setupOriginal(world,actorName,roomName,enabled);
    if(fresh) {
        // The first native placement is complete and the world is valid.
        // Individual actors still become commandable after their update.
        if(ScriptBridge::levelEnd) {
            ScriptActors::Live live(world);
            ScriptBridge::levelStart(world,newLevel.c_str());
        } else {
            // Compatibility with a separate legacy script DLL: its
            // level_start also dispatches the old level_end itself.
            ScriptActors::NoWorld noWorld;
            ScriptBridge::levelStart(world,newLevel.c_str());
        }
    }
    scriptSetup(world,actorName,roomName,enabled);
    if(!enabled||(neighborIndex(actorName)<0&&!isClone(actorName)))return;
    Ref actor;
    lookupOriginal(field<void*>(world,4),&actor.value,actorName);
    if(actor.value) {
        if(isClone(actorName))initialize(world,actor.value);
        if(neighborIndex(actorName)>=0)ensurePathCarrier(world,actor.value);
    }
}

template<class C> static void readPixelSource(const std::basic_string<C>& xml) {
    std::vector<SecondNeighborXml::Node> nodes;
    if(!SecondNeighborXml::parse(xml,nodes))return;
    for(const auto& node:nodes) {
        if(!SecondNeighborXml::tag(xml,node,"actor")||!SecondNeighborXml::has(xml,node,"name","neighbor2"))continue;
        const auto* value=SecondNeighborXml::attr(xml,node,"gfxdata");
        if(!value||value->value==value->valueEnd)continue;
        std::string folder;
        for(size_t i=value->value;i<value->valueEnd;++i) {
            const C c=xml[i];
            if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-'))return;
            folder.push_back(static_cast<char>(c));
        }
        if(folder.size()>64)return;
        std::lock_guard<std::mutex> lock(pixelSourceMutex);
        pixelSource=std::move(folder);
    }
}
#include "ScriptFlags.h"
#include "ScriptXmlActions.h"
#include "ScriptXmlInfo.h"
#include "ScriptSprites.h"
#include "ScriptBorrow.h"
#include "ScriptDoors.h"
// Objects borrowed from other levels (object.borrow), copied into one file of the level being read.
template<class C> static void scriptBorrows(std::basic_string<C>& text,const std::wstring& folder,const std::wstring& records,ScriptSprites::File file) {
    const auto borrows=ScriptBorrow::parse(records);
    if(borrows.empty())return;
    const auto target=file==ScriptSprites::File::Objects?ScriptBorrow::File::Objects:file==ScriptSprites::File::Graphics?ScriptBorrow::File::Graphics
        :file==ScriptSprites::File::Animations?ScriptBorrow::File::Animations:ScriptBorrow::File::Level;
    std::vector<std::string> report;
    auto injected=ScriptBorrow::inject(text,borrows,target,report);
    if(injected.valid)text=std::move(injected.text);
    else report.push_back("borrowed objects: the file could not be read; nothing added");
    for(const auto& line:report)ModLog::write("SecondNeighbor",(line+" ("+ScriptXmlActions::narrow(folder)+")\r\n").c_str());
}
// Doors between rooms declared by scripts (door.define), written into objects.xml and level.xml.
template<class C> static void scriptDoors(std::basic_string<C>& text,const std::wstring& folder,const std::wstring& records,ScriptSprites::File file) {
    if(file!=ScriptSprites::File::Objects&&file!=ScriptSprites::File::Level)return;
    const auto doors=ScriptDoors::parse(records);
    if(doors.empty())return;
    std::vector<std::string> report;
    auto injected=ScriptDoors::inject(text,doors,file==ScriptSprites::File::Objects?ScriptDoors::File::Objects:ScriptDoors::File::Level,report);
    if(injected.valid)text=std::move(injected.text);
    else report.push_back("script doors: the file could not be read; nothing added");
    for(const auto& line:report)ModLog::write("SecondNeighbor",(line+" ("+ScriptXmlActions::narrow(folder)+")\r\n").c_str());
}
// New actors declared by scripts (actor.define) for a level folder: "@actor<\t>name<\t>room<\t>layer<\t>x<\t>y".
struct ScriptActorRecord { std::wstring name,room; int layer=4,x=0,y=0; };
static std::vector<ScriptActorRecord> parseActors(const std::wstring& records) {
    std::vector<ScriptActorRecord> out;
    for(const auto& line:ScriptSprites::split(records,L'\n')) {
        const auto f=ScriptSprites::split(line,L'\t');
        if(f.size()!=6||f[0]!=L"@actor")continue;
        ScriptActorRecord a;a.name=f[1];a.room=f[2];
        if(!ScriptSprites::ascii(a.name)||!ScriptSprites::ascii(a.room)||a.name.empty()||a.name.size()>32
            ||!ScriptSprites::number(f[3],a.layer)||!ScriptSprites::number(f[4],a.x)||!ScriptSprites::number(f[5],a.y))continue;
        out.push_back(a);
    }
    return out;
}
// Clone names for this level: neighbor2 plus its script actors; also what the native side treats as clones.
static std::vector<std::string> cloneNamesFor(const std::wstring& = {}) {
    std::vector<std::string> names{"neighbor2"};
    for(const auto& a:parseActors(ScriptBridge::sprites(L"*"))) {
        names.push_back(PathXml::utf8(a.name));
        std::lock_guard<std::mutex> lock(cloneMutex);
        bool known=false;for(const auto& c:scriptClones)if(!_wcsicmp(c.c_str(),a.name.c_str()))known=true;
        if(!known&&scriptClones.size()<16) scriptClones.push_back(a.name);
    }
    return names;
}
// level.xml: <actor name="x" layer="l" position="px/py"/> inside the room, as the stock level places neighbor2.
template<class C> static void scriptActors(std::basic_string<C>& text,const std::wstring& folder,const std::wstring& records,ScriptSprites::File file) {
    if(file!=ScriptSprites::File::Level)return;
    const auto actors=parseActors(records);
    if(actors.empty())return;
    std::vector<SecondNeighborXml::Node> nodes;
    if(!SecondNeighborXml::parse(text,nodes))return;
    std::vector<std::pair<size_t,std::basic_string<C>>> edits;
    for(const auto& a:actors) {
        if(a.room.empty())continue;
        bool placed=false;
        for(const auto& n:nodes)if(SecondNeighborXml::tag(text,n,"actor")&&ScriptSprites::value(text,n,"name")==a.name)placed=true;
        if(placed)continue;
        size_t room=static_cast<size_t>(-1);
        for(size_t i=0;i<nodes.size();++i)if(SecondNeighborXml::tag(text,nodes[i],"room")&&ScriptSprites::value(text,nodes[i],"name")==a.room) { room=i;break; }
        if(room==static_cast<size_t>(-1)||nodes[room].end==nodes[room].openEnd) {
            ModLog::write("SecondNeighbor",("script actor "+PathXml::utf8(a.name)+": not placed, room "+PathXml::utf8(a.room)+" is not in level.xml ("+ScriptXmlActions::narrow(folder)+")\r\n").c_str());
            continue;
        }
        const size_t close=text.rfind(static_cast<C>('<'),nodes[room].end-1);
        if(close==std::basic_string<C>::npos||close<nodes[room].openEnd)continue;
        edits.push_back({close,ScriptSprites::text<C>(L"\t<actor name=\""+a.name+L"\" layer=\""+std::to_wstring(a.layer)+L"\" position=\""+std::to_wstring(a.x)+L"/"+std::to_wstring(a.y)+L"\"/>\r\n")});
        ModLog::write("SecondNeighbor",("script actor "+PathXml::utf8(a.name)+": placed in room "+PathXml::utf8(a.room)+" ("+ScriptXmlActions::narrow(folder)+")\r\n").c_str());
    }
    std::sort(edits.begin(),edits.end(),[](const auto& x,const auto& y){ return x.first>y.first; });
    for(const auto& e:edits)text.insert(e.first,e.second);
}
// XML extensions: attributes declared with xml.attribute are removed from level.xml / objects.xml before the game
// reads them, and reported to the scripts as "file\ttag\tname\tparent\tkey=value|key=value" lines.
struct XmlRuleRecord { std::wstring tag,name; };
static std::vector<XmlRuleRecord> parseXmlRules(const std::wstring& records) {
    std::vector<XmlRuleRecord> out;
    for(const auto& line:ScriptSprites::split(records,L'\n')) {
        const auto f=ScriptSprites::split(line,L'\t');
        if(f.size()==3&&f[0]==L"@xml"&&ScriptSprites::ascii(f[1])&&ScriptSprites::ascii(f[2])&&!f[2].empty())out.push_back({f[1],f[2]});
    }
    return out;
}
template<class C> static void scriptXml(std::basic_string<C>& text,const std::wstring& folder,const std::wstring& records,ScriptSprites::File file) {
    if(file!=ScriptSprites::File::Level&&file!=ScriptSprites::File::Objects)return;
    const auto rules=parseXmlRules(records);
    if(rules.empty())return;
    std::vector<SecondNeighborXml::Node> nodes;
    if(!SecondNeighborXml::parse(text,nodes))return;
    std::vector<std::pair<size_t,size_t>> cuts;
    std::wstring seen;
    unsigned count=0;
    for(size_t i=0;i<nodes.size()&&count<2048;++i) {
        const auto& n=nodes[i];
        std::wstring tag;
        for(size_t k=n.name;k<n.nameEnd;++k)tag.push_back(static_cast<wchar_t>(static_cast<std::make_unsigned_t<C>>(text[k])));
        std::wstring pairs;
        for(const auto& a:n.attributes) {
            std::wstring key;
            for(size_t k=a.name;k<a.nameEnd;++k)key.push_back(static_cast<wchar_t>(static_cast<std::make_unsigned_t<C>>(text[k])));
            bool match=false;
            for(const auto& r:rules) {
                if(r.tag!=L"*"&&_wcsicmp(r.tag.c_str(),tag.c_str()))continue;
                if(r.name.back()==L'*'?key.size()>=r.name.size()-1&&!_wcsnicmp(key.c_str(),r.name.c_str(),r.name.size()-1):!_wcsicmp(key.c_str(),r.name.c_str()))match=true;
            }
            if(!match)continue;
            std::wstring value;
            for(size_t k=a.value;k<a.valueEnd;++k)value.push_back(static_cast<wchar_t>(static_cast<std::make_unsigned_t<C>>(text[k])));
            // remove "<space>key=\"value\"": from the blank before the name to the closing quote
            size_t from=a.name;
            while(from>n.nameEnd&&SecondNeighborXml::space(text[from-1]))--from;
            size_t to=a.valueEnd;
            if(to<text.size()&&(text[to]==static_cast<C>('"')||text[to]==static_cast<C>(39)))++to;
            cuts.push_back({from,to});
            if(value.find_first_of(L"|\t\n\r")!=std::wstring::npos)continue;
            if(!pairs.empty())pairs.push_back(L'|');
            pairs+=key+L"="+value;
        }
        if(pairs.empty())continue;
        const std::wstring parent=n.parent==static_cast<size_t>(-1)?L"":ScriptSprites::value(text,nodes[n.parent],"name");
        seen+=std::wstring(file==ScriptSprites::File::Level?L"level":L"objects")+L"\t"+tag+L"\t"+ScriptSprites::value(text,n,"name")+L"\t"+parent+L"\t"+pairs+L"\n";
        ++count;
    }
    if(ScriptBridge::xmlSeen)ScriptBridge::xmlSeen(folder.c_str(),file==ScriptSprites::File::Level?L"level":L"objects",seen.c_str());
    std::sort(cuts.begin(),cuts.end(),[](const auto& x,const auto& y){ return x.first>y.first; });
    for(const auto& c:cuts)if(c.second<=text.size()&&c.first<c.second)text.erase(c.first,c.second-c.first);
    if(!cuts.empty())ModLog::write("SecondNeighbor",("script xml: "+std::to_string(cuts.size())+" custom attribute(s) taken out of "+(file==ScriptSprites::File::Level?"level.xml":"objects.xml")+" ("+ScriptXmlActions::narrow(folder)+")\r\n").c_str());
}
// World sprites declared by scripts, written into one file of the level being read.
template<class C> static void scriptSprites(std::basic_string<C>& text,const std::wstring& folder,ScriptSprites::File file) {
    if(folder.empty())return;
    const std::wstring records=ScriptBridge::sprites(folder);
    if(records.empty())return;
    scriptBorrows(text,folder,records,file);
    scriptDoors(text,folder,records,file);
    scriptActors(text,folder,records,file);
    scriptXml(text,folder,records,file);
    const auto sprites=ScriptSprites::parse(records);
    if(sprites.empty())return;
    std::vector<std::string> report;
    auto injected=ScriptSprites::inject(text,sprites,file,report);
    if(injected.valid)text=std::move(injected.text);
    else report.push_back("script sprites: the file could not be read; nothing added");
    for(const auto& line:report)ModLog::write("SecondNeighbor",(line+" ("+ScriptXmlActions::narrow(folder)+")\r\n").c_str());
}
template<class C> static void scriptSpriteKinds(std::basic_string<C>& text,const std::wstring& folder,Kind kind) {
    if(kind==Kind::Objects)scriptSprites(text,folder,ScriptSprites::File::Objects);
    else if(kind==Kind::Graphics)scriptSprites(text,folder,ScriptSprites::File::Graphics);
    else if(kind==Kind::Animations)scriptSprites(text,folder,ScriptSprites::File::Animations);
}
// level.xml: only script placements, nothing else of SecondNeighbor touches it.
static std::vector<BYTE> levelBytes(const std::vector<BYTE>& bytes,const std::wstring& folder) {
    if(bytes.size()>=2&&((bytes[0]==0xff&&bytes[1]==0xfe)||(bytes[0]==0xfe&&bytes[1]==0xff))) {
        if(bytes.size()%2)return bytes;
        const bool big=bytes[0]==0xfe;
        std::wstring text; text.reserve((bytes.size()-2)/2);
        for(size_t i=2;i<bytes.size();i+=2)text.push_back(static_cast<wchar_t>(big?(bytes[i]<<8)|bytes[i+1]:bytes[i]|(bytes[i+1]<<8)));
        const std::wstring before=text;
        scriptSprites(text,folder,ScriptSprites::File::Level);
        if(text==before)return bytes;
        std::vector<BYTE> out{bytes[0],bytes[1]}; out.reserve(2+text.size()*2);
        for(wchar_t c:text) { out.push_back(static_cast<BYTE>(big?c>>8:c)); out.push_back(static_cast<BYTE>(big?c:c>>8)); }
        return out;
    }
    std::string text(bytes.begin(),bytes.end());
    const std::string before=text;
    scriptSprites(text,folder,ScriptSprites::File::Level);
    if(text==before)return bytes;
    return std::vector<BYTE>(text.begin(),text.end());
}
// Scripted actions from ScriptEnginemod.dll for the objects.xml in folder.
template<class C> static void scriptActions(std::basic_string<C>& text,const std::wstring& folder) {
    if(folder.empty())return;
    const auto defs=ScriptXmlActions::split(ScriptBridge::actions(folder));
    if(defs.empty())return;
    std::vector<std::string> report;
    auto injected=ScriptXmlActions::inject(text,defs,report);
    if(injected.valid)text=std::move(injected.text);
    else report.push_back("script actions: the file could not be read; nothing added");
    for(const auto& line:report)ModLog::write("SecondNeighbor",(line+" ("+ScriptXmlActions::narrow(folder)+"/objects.xml)\r\n").c_str());
}
static std::vector<BYTE> expandBytes(const std::vector<BYTE>& bytes,Kind kind,bool behaviors=false,const std::wstring& folder={}) {
    if(kind==Kind::Level)return levelBytes(bytes,folder);
    static volatile LONG documentSerial;
    const unsigned document=static_cast<unsigned>(InterlockedIncrement(&documentSerial));
    if(bytes.size()>=2&&((bytes[0]==0xff&&bytes[1]==0xfe)||(bytes[0]==0xfe&&bytes[1]==0xff))) {
        if(bytes.size()%2)return bytes;
        const bool big=bytes[0]==0xfe;
        std::wstring text; text.reserve((bytes.size()-2)/2);
        for(size_t i=2;i<bytes.size();i+=2)
            text.push_back(static_cast<wchar_t>(big?(bytes[i]<<8)|bytes[i+1]:bytes[i]|(bytes[i+1]<<8)));
        if(kind==Kind::Objects)readPixelSource(text);
        auto result=SecondNeighborXml::expand(text,kind,!behaviors,cloneNamesFor(folder));
        if(!result.valid)return bytes;
        if(kind==Kind::Objects)scriptActions(result.text,folder);
        scriptSpriteKinds(result.text,folder,kind);
        if(kind==Kind::Objects) { ScriptXmlInfo::scanObjects(result.text); ScriptXmlInfo::scanNames(result.text,folder); }
        if(kind==Kind::Triggers)ScriptXmlInfo::scanTriggers(result.text);
        if(behaviors&&(kind==Kind::Objects||kind==Kind::Triggers)) {
            auto behavior=InvestigateXml::transform(result.text,document,kind==Kind::Objects);
            if(behavior.valid)result.text=std::move(behavior.text);
        }
        if(behaviors&&kind==Kind::Objects) {
            auto stuck=StuckActions::inject(result.text);
            if(stuck.valid)result.text=std::move(stuck.text);
        }
        if(behaviors&&kind==Kind::Objects) {
            auto capture=SecondNeighborXml::expand(result.text,kind,true,cloneNamesFor(folder));
            if(capture.valid)result.text=std::move(capture.text);
        }
        if(kind==Kind::Objects)ScriptFlags::scan(result.text);
        if(result.text==text)return bytes;
        std::vector<BYTE> out{bytes[0],bytes[1]}; out.reserve(2+result.text.size()*2);
        for(wchar_t c:result.text) { out.push_back(static_cast<BYTE>(big?c>>8:c)); out.push_back(static_cast<BYTE>(big?c:c>>8)); }
        return out;
    }
    const std::string text(bytes.begin(),bytes.end());
    if(kind==Kind::Objects)readPixelSource(text);
    auto result=SecondNeighborXml::expand(text,kind,!behaviors,cloneNamesFor(folder));
    if(!result.valid)return bytes;
    if(kind==Kind::Objects)scriptActions(result.text,folder);
    scriptSpriteKinds(result.text,folder,kind);
    if(kind==Kind::Objects) { ScriptXmlInfo::scanObjects(result.text); ScriptXmlInfo::scanNames(result.text,folder); }
    if(kind==Kind::Triggers)ScriptXmlInfo::scanTriggers(result.text);
    if(behaviors&&(kind==Kind::Objects||kind==Kind::Triggers)) {
        auto behavior=InvestigateXml::transform(result.text,document,kind==Kind::Objects);
        if(behavior.valid)result.text=std::move(behavior.text);
    }
    if(behaviors&&kind==Kind::Objects) {
        auto stuck=StuckActions::inject(result.text);
        if(stuck.valid)result.text=std::move(stuck.text);
    }
    if(behaviors&&kind==Kind::Objects) {
        // Copy already-encoded behavior IDs as well as the action parameters;
        // public and capture names must not acquire separate trigger quotas.
        auto capture=SecondNeighborXml::expand(result.text,kind,true,cloneNamesFor(folder));
        if(capture.valid)result.text=std::move(capture.text);
    }
    if(kind==Kind::Objects)ScriptFlags::scan(result.text);
    return std::vector<BYTE>(result.text.begin(),result.text.end());
}
// The folder that holds a file: "level_peep/objects.xml" -> level_peep.
static std::wstring folderOf(const char* path) {
    std::wstring folder;
    if(!path)return folder;
    const char* end=nullptr; const char* begin=path;
    for(const char* p=path;*p;++p)if(*p=='/'||*p=='\\') { if(end)begin=end+1; end=p; }
    if(end&&end-begin<=64)for(const char* p=begin;p<end;++p)folder.push_back(static_cast<wchar_t>(static_cast<unsigned char>(*p)));
    return folder;
}
static bool levelFile(const char* path) {
    if(!path)return false;
    const char* name=path;
    for(const char* p=path;*p;++p)if(*p=='/'||*p=='\\')name=p+1;
    return !_stricmp(name,"level.xml");
}
// Loader's XML decoder only uses File slots 0/4/18. A bounded read keeps the
// original bytes for replay on malformed input, allocation failure or size cap.
// No BND archive is written and no image pixels are copied.
struct XmlFile {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    // Build 84's decoder peeks a BOM and rewinds with seek(-2,SEEK_CUR). The
    // proxy owns the whole stream, so rewinding stays inside its buffer.
    virtual unsigned seek(int offset,unsigned origin) {
        if(!prepared)prepare();
        long long target=origin==1?static_cast<long long>(position)+offset
            :origin==2?static_cast<long long>(bytes.size())+offset:offset;
        if(target<0)target=0;
        if(static_cast<size_t>(target)>bytes.size())target=static_cast<long long>(bytes.size());
        position=static_cast<size_t>(target);return 0;
    }
    virtual unsigned unusedC() { return 0; }
    virtual unsigned unused10() { return 0; }
    virtual unsigned unused14() { return 0; }
    virtual unsigned read(void* output,unsigned size) {
        if(!prepared)prepare();
        size_t available=bytes.size()-position;
        unsigned count=static_cast<unsigned>(available<size?available:size);
        if(count)memcpy(output,bytes.data()+position,count);
        position+=count;
        if(!complete&&count<size)
            count+=method<unsigned(__thiscall*)(void*,void*,unsigned)>(original,0x18)(
                original,static_cast<BYTE*>(output)+count,size-count);
        return count;
    }
    unsigned references=1;
    void* original;
    Kind kind;
    std::wstring folder;          // folder of the file inside the game data ("level_peep")
    std::vector<BYTE> bytes;
    size_t position=0;
    bool prepared=false,complete=false;
    XmlFile(void* file,Kind value,const char* path=nullptr):original(file),kind(value) {
        retain(original);
        folder=folderOf(path);
    }
    ~XmlFile() { release(original); }
    // Contents supplied by a mod archive (mods/<name>/gamedata/...): used instead of the game's file.
    void preload(std::vector<BYTE>&& data) {
        bytes.swap(data);prepared=true;complete=true;
        if(kind!=Kind::Other)try { auto expanded=expandBytes(bytes,kind,true,folder); bytes.swap(expanded); } catch(const std::bad_alloc&) {}
    }
    void prepare() {
        prepared=true;
        constexpr size_t limit=16*1024*1024,chunk=4096;
        try {
            while(bytes.size()<limit) {
                size_t old=bytes.size();
                bytes.resize(old+chunk); // Allocate before consuming the source.
                unsigned got=method<unsigned(__thiscall*)(void*,void*,unsigned)>(original,0x18)(original,bytes.data()+old,chunk);
                if(got>chunk) { bytes.resize(old); return; }
                bytes.resize(old+got);
                if(!got) { complete=true; break; }
            }
            if(complete) { auto expanded=expandBytes(bytes,kind,true,folder); bytes.swap(expanded); }
        } catch(const std::bad_alloc&) {
            // Previously consumed bytes remain available, followed by the
            // unread original stream. Failed transformation leaves bytes intact.
        }
    }
};
// The constructor is below createGameLoader's public factory, so PetAlarm's
// filesystem adapter and this one can coexist in either mod initialization order.
struct ActorFileSystem {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    virtual unsigned unused8() { return 0; }
    virtual unsigned unusedC() { return 0; }
    virtual unsigned unused10() { return 0; }
    virtual void** open(void** output,const char* path) {
        Ref file;
        method<void**(__thiscall*)(void*,void**,const char*)>(original,0x14)(original,&file.value,path);
        Kind kind=resourceKind(path);
        // level.xml stays untouched unless scripts place sprites in this level.
        if(kind==Kind::Other&&levelFile(path)&&!ScriptBridge::sprites(folderOf(path)).empty())kind=Kind::Level;
        // A mod archive replaces (or adds) the file: mods/<name>/gamedata/<path>.
        std::vector<BYTE> modBytes;std::string modKey;
        if(ModOverlay::read("gamedata",path,modBytes,&modKey))try {
            if(auto* proxy=new(std::nothrow) XmlFile(file.value,kind,path)) {
                proxy->preload(std::move(modBytes));
                static int told;if(told++<64)ModLog::write("SecondNeighbor",("mod file "+modKey+" replaces "+std::string(path)+"\r\n").c_str());
                *output=proxy;return output;
            }
        } catch(const std::bad_alloc&) {}
        if(file.value&&kind!=Kind::Other)try {
            if(auto* proxy=new(std::nothrow) XmlFile(file.value,kind,path)) { *output=proxy;return output; }
        } catch(const std::bad_alloc&) {}
        *output=file.value;file.value=nullptr;return output;
    }
    unsigned references=1;
    void* original;
    explicit ActorFileSystem(void* fs):original(fs) { retain(original); }
    ~ActorFileSystem() { release(original); }
};
static void* __stdcall loaderConstructorHook(void* self,void* fs,void* screen) {
    auto* proxy=fs?new(std::nothrow) ActorFileSystem(fs):nullptr;
    if(!proxy)return loaderConstructorOriginal(self,fs,screen);
    Ref owner;owner.value=proxy;
    return loaderConstructorOriginal(self,proxy,screen);
}

static bool secondImage(const char* path) {
    if(!path)return false;
    std::wstring wide;for(const unsigned char* p=reinterpret_cast<const unsigned char*>(path);*p&&wide.size()<80;++p)wide.push_back(*p);
    return cloneImageLength(wide)>0;
}
static bool archivedImage(ModResources::Reader& archive,const char* path) {
    if(!archive.ready)return true; // Unknown source: keep the game's normal lookup.
    std::wstring relative;
    for(const unsigned char* p=reinterpret_cast<const unsigned char*>(path);*p;++p) {
        if(*p>=0x80)return true;
        relative.push_back(*p=='\\'?L'/':static_cast<wchar_t>(*p));
    }
    mz_zip_archive_file_stat info{};
    return archive.stat(relative,info);
}
static bool tryOwnImage(const char* path,ModResources::Reader* source=nullptr) {
    static ModResources::Reader archive(ModStorage::dataRoot()+L"\\gfxdata.bnd");
    static std::mutex mutex;
    std::lock_guard<std::mutex> lock(mutex);
    return archivedImage(source?*source:archive,path);
}
// Graphics opens pixels through FileSystem slot C, separately from Loader's
// slot 14 for XML. Keep authored neighbor2 pixels first; missing pixels reuse
// neighbor's source files while templates and animation cursors stay separate.
// A game File that serves bytes from memory (slots: 0/4 refs, 8 seek, 0xC tell, 0x10 size, 0x14 write, 0x18 read, 0x1C length).
struct OverlayFile {
    virtual void addRef() { InterlockedIncrement(&references); }
    virtual void dropRef() { if(!InterlockedDecrement(&references))delete this; }
    virtual unsigned seek(int offset,unsigned origin) {
        const long long start=origin==0?0:origin==1?static_cast<long long>(position):origin==2?static_cast<long long>(bytes.size()):-1;
        const long long next=start+offset;
        if(start>=0&&next>=0&&static_cast<unsigned long long>(next)<=bytes.size())position=static_cast<size_t>(next);
        return static_cast<unsigned>(position);
    }
    virtual unsigned tell() { return static_cast<unsigned>(position); }
    virtual unsigned size() { return static_cast<unsigned>(bytes.size()); }
    virtual unsigned write(const void*,unsigned) { return 0; }
    virtual unsigned read(void* out,unsigned requested) {
        const unsigned count=static_cast<unsigned>(requested<bytes.size()-position?requested:bytes.size()-position);
        if(count)memcpy(out,bytes.data()+position,count);
        position+=count;return count;
    }
    virtual unsigned length() { return static_cast<unsigned>(bytes.size()); }
    volatile LONG references=1;
    std::vector<BYTE> bytes;
    size_t position=0;
    explicit OverlayFile(std::vector<BYTE>&& data):bytes(std::move(data)) {}
};
struct ImageFileSystem {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    virtual unsigned unused8() { return 0; }
    virtual void** open(void** output,const char* path) {
        auto openOriginal=method<void**(__thiscall*)(void*,void**,const char*)>(original,0xc);
        // A mod archive's picture (mods/<name>/gfxdata/<object>/x.tga) wins over the game's.
        { std::vector<BYTE> modBytes;std::string key;
          if(ModOverlay::read("gfxdata",path,modBytes,&key))
              if(auto* file=new(std::nothrow) OverlayFile(std::move(modBytes))) {
                  static int told;if(told++<16)ModLog::write("SecondNeighbor",("mod picture "+key+"\r\n").c_str());
                  *output=file;return output;
              } }
        if(!secondImage(path))return openOriginal(original,output,path);
        Ref file;
        if(tryOwnImage(path,archive))try { openOriginal(original,&file.value,path); } catch(...) {
            // An additional source may still fail to open this image.
        }
        if(!file.value) {
            std::string folder;
            { std::lock_guard<std::mutex> lock(pixelSourceMutex); folder=pixelSource; }
            std::wstring wide;for(const unsigned char* p=reinterpret_cast<const unsigned char*>(path);*p&&wide.size()<80;++p)wide.push_back(*p);
            const std::string fallback=folder+(path+cloneImageLength(wide));
            openOriginal(original,&file.value,fallback.c_str());
        }
        *output=file.value;file.value=nullptr;return output;
    }
    unsigned references=1;
    void* original;
    ModResources::Reader* archive;
    explicit ImageFileSystem(void* fs,ModResources::Reader* source=nullptr):original(fs),archive(source) { retain(original); }
    ~ImageFileSystem() { release(original); }
};
// The sound engine's own FileSystem (SFXEngine+0x48): slot 8 streams music, 0xC graphics, 0x10 short sounds, 0x14 XML.
// Sounds and music of a mod archive (mods/<name>/sfxdata/... or sfxdatahigh/...) are served from memory.
struct SoundFileSystem {
    virtual void addRef() { InterlockedIncrement(&references); }
    virtual void dropRef() { if(!InterlockedDecrement(&references))delete this; }
    virtual void** stream(void** out,const char* path) { return open(out,path,8); }
    virtual void** graphics(void** out,const char* path) { return forward(out,path,0xc); }
    virtual void** sound(void** out,const char* path) { return open(out,path,0x10); }
    virtual void** xml(void** out,const char* path) { return forward(out,path,0x14); }
    volatile LONG references=1;
    void* original;
    explicit SoundFileSystem(void* value):original(value) { retain(original); }
    ~SoundFileSystem() { release(original); }
    void** forward(void** out,const char* path,size_t slot) {
        return method<void**(__thiscall*)(void*,void**,const char*)>(original,slot)(original,out,path);
    }
    void** open(void** out,const char* path,size_t slot) {
        std::vector<BYTE> bytes;std::string key;
        if(ModOverlay::readSound(path,bytes,&key))
            if(auto* file=new(std::nothrow) OverlayFile(std::move(bytes))) {
                static int told;if(told++<16)ModLog::write("SecondNeighbor",("mod sound "+key+"\r\n").c_str());
                *out=file;return out;
            }
        return forward(out,path,slot);
    }
};
// Probe the current mount: the first named sound mod can arrive on reload.
static bool soundOverlayWanted() { return ModOverlay::any(); }
// The sound engine is the global at SFXEngine.dll+0x184c8 (Build 84), valid once its byte +0x54 is set.
static void attachSoundOverlay() {
    if(!GameBuild::b84||!soundOverlayWanted())return;
    static HMODULE module=GetModuleHandleW(L"SFXEngine.dll");
    if(!module)return;
    void* engine=*reinterpret_cast<void**>(reinterpret_cast<BYTE*>(module)+0x184c8);
    if(!engine||!field<BYTE>(engine,0x54))return;
    void*& fs=field<void*>(engine,0x48);if(!fs)return;
    static const void* table=[](){ SoundFileSystem sample(nullptr);return field<void*>(&sample,0); }();
    if(field<void*>(fs,0)==table)return;
    auto* proxy=new(std::nothrow) SoundFileSystem(fs);if(!proxy)return;
    void* old=fs;fs=proxy;release(old);
    ModLog::write("SecondNeighbor","Sound files: mod archives (mods/<name>/sfxdata, sfxdatahigh) are served.\r\n");
}
static void __fastcall imageLoadHook(void* offset,void*,void* graphics,void* name,unsigned id,void* video,void* fs) {
    const auto path=pathString(name);
    const bool second=cloneImageLength(path)>0||ModOverlay::any();
    auto* proxy=second&&fs?new(std::nothrow) ImageFileSystem(fs):nullptr;
    Ref owner;owner.value=proxy;
    imageLoadOriginal(offset,graphics,name,id,video,proxy?static_cast<void*>(proxy):fs);
}

// Build 84 only: game.exe 0x436bb0 decides the level mode each frame while the
// mode is 0 or 1. It answers 3 ("caught") when woody and neighbor share a room,
// neither is hidden and the neighbor is able to catch; 4 = time over, 5 = won
// (analysis\script-engine\capture-re.md, rechecked in the disassembly).
// Scripts get "woody_caught" before the mode changes; answering false keeps the
// current mode. The question is repeated at most once a second while it lasts.
using LevelMode=unsigned(__thiscall*)(void*);
static LevelMode modeOriginal;
static unsigned __fastcall modeCore(void* world) {
    const unsigned mode=modeOriginal(world);
    if(GameBuild::b84&&world==ScriptActors::world) {
        using namespace ScriptActors;
        if(mode==4||mode==5) {
            clearOutcomeRequests(); // a native result wins over pending requests
        } else {
            if(catchRequested&&(mode==0||mode==1)) { clearOutcomeRequests();return 3; }
            if(mode==3)catchRequested=false;
            // A scripted win/loss accepted while playing can beat the next
            // native capture decision, but it never survives this result.
            if(loseRequested) { clearOutcomeRequests();return 4; }
            if(winRequested) { clearOutcomeRequests();return 5; }
            if(mode!=3&&goalOverride>=0&&field<int>(world,0x60)>=goalOverride) {
                clearOutcomeRequests();return 5;
            }
        }
    }
    static void* askedWorld;static unsigned askedClock,askedRun;static bool asked,cancelled;
    if(mode!=3||!ScriptBridge::emitEvent) { if(mode!=3)asked=false; return mode; }
    try {
        const unsigned clock=field<unsigned>(world,GameBuild::world(0x58));
        if(!asked||askedWorld!=world||askedRun!=ScriptActors::runGeneration||clock-askedClock>=12) {
            ScriptActors::Live live(world);
            Ref woody;pathLookup(woody,world,L"woody");
            void* room=woody.value?field<void*>(woody.value,0x1c):nullptr;
            asked=true;askedWorld=world;askedClock=clock;askedRun=ScriptActors::runGeneration;
            cancelled=ScriptBridge::emitEvent("woody_caught",L"neighbor",room?pathString(field<void*>(room,4)).c_str():L"",0)!=0;
        }
    } catch(const std::bad_alloc&) { cancelled=false; }
    return cancelled?field<unsigned>(world,GameBuild::world(0x84)):mode;
}
// Scripts also hear every change of the level mode: "level_mode"(name, "", number): play / caught (3) / lost (4, time over) / won (5).
static unsigned __fastcall modeHook(void* world) {
    const unsigned mode=modeCore(world);
    static void* seenWorld;static unsigned seenMode=~0u,seenRun;
    if(seenWorld!=world||seenRun!=ScriptActors::runGeneration) {
        seenWorld=world;seenRun=ScriptActors::runGeneration;seenMode=~0u;
    }
    if(mode!=seenMode) {
        seenMode=mode;
        static const wchar_t* const names[6]={L"play",L"play",L"play",L"caught",L"lost",L"won"};
        try { if(ScriptBridge::emitEvent)ScriptBridge::emitEvent("level_mode",mode<6?names[mode]:L"play",L"",static_cast<double>(mode)); } catch(const std::bad_alloc&) {}
    }
    return mode;
}
static NativeHooks hookSet;
static NativeHook hooks[14+_countof(routes)]{};
static bool install(BYTE* base,BYTE* loaderBase,BYTE* gfxBase) {
    image=base; loader=loaderBase;
    struct Spec { DWORD rva,seh; };
    static const Spec game78[]={{0x1b310,0x91058},{0x2f2d0,0x92aa0},{0x2f250,0x92a60},{0x31cc0,0x92eb8},{0x32320,0x92f90},{0x33030,0x931cc}};
    static const Spec game84[]={{0x39fe0,0x8c228},{0x44db0,0x8d360},{0x44d30,0x8d320},{0x47730,0x8d778},{0x47d90,0x8d850},{0x48bf0,0x8daec}};
    const Spec* g=GameBuild::b84?game84:game78;
    void* const callbacks[6]={reinterpret_cast<void*>(&setupHook),reinterpret_cast<void*>(&updateHook),reinterpret_cast<void*>(&queueHook),
        reinterpret_cast<void*>(&interruptHook),reinterpret_cast<void*>(&triggerHook),reinterpret_cast<void*>(&lookupHook)};
    for(size_t n=0;n<6;++n)
        hooks[n]={base+g[n].rva,callbacks[n],static_cast<DWORD>(reinterpret_cast<uintptr_t>(base)+g[n].seh)};
    hooks[6]={loaderBase+(GameBuild::b84?0x41b0u:0x40b0u),reinterpret_cast<void*>(&loaderConstructorHook),static_cast<DWORD>(reinterpret_cast<uintptr_t>(loaderBase)+(GameBuild::b84?0x1a39cu:0x1a4bcu))};
    hooks[6].prefix=6;
    hooks[7]={native<BYTE*>(0x46aa40),reinterpret_cast<void*>(&enterHook),
        static_cast<DWORD>(reinterpret_cast<uintptr_t>(native<void*>(0x4990c8)))};
    hooks[8]={native<BYTE*>(0x46e540),reinterpret_cast<void*>(&useHook),
        static_cast<DWORD>(reinterpret_cast<uintptr_t>(native<void*>(0x499cbc)))};
    hooks[9]={native<BYTE*>(0x46acf0),reinterpret_cast<void*>(&leaveHook),
        static_cast<DWORD>(reinterpret_cast<uintptr_t>(native<void*>(0x499158)))};
    hooks[10]={gfxBase+(GameBuild::b84?0x29a60u:0x29460u),reinterpret_cast<void*>(&imageLoadHook),
        static_cast<DWORD>(reinterpret_cast<uintptr_t>(gfxBase)+(GameBuild::b84?0x55b55u:0x5da75u))};
    hooks[11]={native<BYTE*>(0x470530),reinterpret_cast<void*>(&replaceHook),
        static_cast<DWORD>(reinterpret_cast<uintptr_t>(native<void*>(0x49a1b8)))};
    hooks[12]={native<BYTE*>(0x472120),reinterpret_cast<void*>(&repairHook),
        static_cast<DWORD>(reinterpret_cast<uintptr_t>(native<void*>(0x49a8c0)))};
    if(GameBuild::b84) for(size_t i:{0u,3u,4u,10u}) { routes[i].state-=4; routes[i].checkpoint-=4; } // base class lost field 0xc
    size_t count=13;
    for(size_t i=0;i<_countof(routes);++i)if(routes[i].run)
        hooks[count++]={native<BYTE*>(routes[i].run),routineCallbacks[i],
            static_cast<DWORD>(reinterpret_cast<uintptr_t>(native<void*>(routes[i].handler)))};
    const size_t modeIndex=count;
    if(GameBuild::b84)hooks[count++]={base+0x36bb0,reinterpret_cast<void*>(&modeHook),static_cast<DWORD>(reinterpret_cast<uintptr_t>(base)+0x8baf8)};
    if(!hookSet.prepare(hooks,count)) { ModLog::write("SecondNeighbor",(std::string("hook prepare failed: ")+hookSet.failure+"\r\n").c_str()); hookSet.discard(); return false; }
    if(GameBuild::b84)modeOriginal=reinterpret_cast<LevelMode>(hooks[modeIndex].original);
    setupOriginal=reinterpret_cast<Setup>(hooks[0].original);
    updateOriginal=reinterpret_cast<Update>(hooks[1].original);
    queueOriginal=reinterpret_cast<Queue>(hooks[2].original);
    interruptOriginal=reinterpret_cast<Interrupt>(hooks[3].original);
    triggerOriginal=reinterpret_cast<Trigger>(hooks[4].original);
    lookupOriginal=reinterpret_cast<Lookup>(hooks[5].original);
    loaderConstructorOriginal=reinterpret_cast<LoaderConstructor>(hooks[6].original);
    enterOriginal=reinterpret_cast<InteractionRun>(hooks[7].original);
    useOriginal=reinterpret_cast<InteractionRun>(hooks[8].original);
    leaveOriginal=reinterpret_cast<InteractionRun>(hooks[9].original);
    imageLoadOriginal=reinterpret_cast<ImageLoad>(hooks[10].original);
    replaceOriginal=reinterpret_cast<InteractionEffect>(hooks[11].original);
    repairOriginal=reinterpret_cast<RepairJobs>(hooks[12].original);
    count=13;
    for(size_t i=0;i<_countof(routes);++i)if(routes[i].run)
        routineOriginal[i]=reinterpret_cast<RoutineRun>(hooks[count++].original);
    if(!hookSet.install()) { ModLog::write("SecondNeighbor",(std::string("hook install failed: ")+hookSet.failure+"\r\n").c_str()); hookSet.discard(); return false; }
    xmlReady=true;
    return true;
}
static_assert(sizeof(void*)==4,"Use the x86 game ABI");
}

#ifndef SECOND_NEIGHBOR_TEST
// PetAlarm defers XML encoding to our outer adapter, after editable actor
// resources. Keep this ABI C-only: the two DLLs own separate CRT heaps.
// ScriptEnginemod.dll calls this for actor.* and object.* script functions.
extern "C" int __cdecl SecondNeighborScript(const char* what,const wchar_t* a,const wchar_t* b,const wchar_t* c,
    double x,double y,int flag,double* number,wchar_t* text,unsigned capacity) {
    try {
        // Flags come from the XML and do not need a running level.
        if(what&&a&&!strcmp(what,"object_flags"))return SecondNeighbor::ScriptActors::answer(SecondNeighbor::ScriptFlags::list(a),text,capacity);
        // Object, door and actor names of a level (a = level folder; empty = the level running now).
        if(what&&!strcmp(what,"object_names")) {
            const std::wstring folder=a&&*a&&wcscmp(a,L"*")?std::wstring(a):SecondNeighbor::ScriptBridge::seenName;
            return SecondNeighbor::ScriptActors::answer(SecondNeighbor::ScriptXmlInfo::names(folder),text,capacity);
        }
        if(what&&a&&!strcmp(what,"action_list"))
            return SecondNeighbor::ScriptActors::answer(SecondNeighbor::ScriptXmlInfo::actionNames(a,b?b:L""),text,capacity);
        // XML attributes of actions and behaviors (a, b, c = object, action, actor / actor, behavior, source).
        if(what&&a&&b&&(!strcmp(what,"action_info")||!strcmp(what,"behavior_info"))) {
            std::wstring out;
            const bool found=!strcmp(what,"action_info")
                ?SecondNeighbor::ScriptXmlInfo::action(a,b,c?c:L"",out)
                :SecondNeighbor::ScriptXmlInfo::behavior(a,b,c?c:L"",out);
            return found?SecondNeighbor::ScriptActors::answer(out,text,capacity):0;
        }
        return SecondNeighbor::ScriptActors::command(what,a,b,c,x,y,flag,number,text,capacity);
    }
    catch(const std::bad_alloc&) { return 0; }
}
extern "C" __declspec(dllexport) unsigned __cdecl SecondNeighborXmlStage() {
    return SecondNeighbor::xmlReady?1u:0u;
}
#ifdef SECOND_NEIGHBOR_EMBED
extern "C" void __cdecl SecondNeighborInit() {
#else
extern "C" __declspec(dllexport) void __cdecl ModInit() {
#endif
    using namespace SecondNeighbor;
    if(InterlockedCompareExchange(&started,1,0))return;
    HMODULE xmlLoader=GetModuleHandleW(L"Loader.dll");
    HMODULE gfxEngine=GetModuleHandleW(L"GFXEngine.dll");
    const HostGuard::Build build=HostGuard::exeBuild(HostGuard::path(nullptr));
    if(build==HostGuard::Build::None||!xmlLoader
        ||HostGuard::engineBuild(gfxEngine,build)!=build
        ||!HostGuard::loaderMatches(xmlLoader,build)) {
        ModLog::write("SecondNeighbor","REFUSED: unsupported executable, XML loader or graphics engine.\r\n"); return;
    }
    GameBuild::select84(build==HostGuard::Build::B84);
    StuckActions::loadInstalled();
    HMODULE pinned;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&SecondNeighborScript),&pinned)) {
        ModLog::write("SecondNeighbor","REFUSED: cannot pin mod.\r\n"); return;
    }
    ModLog::write("SecondNeighbor",install(reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr)),reinterpret_cast<BYTE*>(xmlLoader),reinterpret_cast<BYTE*>(gfxEngine))
        ? "ACTIVE: neighbor2 has independent animation clocks; objects/gfxdata/anims/trigger XML from game data; pixels from game graphics; per-level neighbor_path.json, object waiting after arrival; explicit level XML placement required.\r\n"
        : "REFUSED: native hook locations are unavailable.\r\n");
}
#ifndef SECOND_NEIGHBOR_EMBED
BOOL WINAPI DllMain(HINSTANCE module,DWORD reason,LPVOID) {
    if(reason==DLL_PROCESS_ATTACH)DisableThreadLibraryCalls(module);
    return TRUE;
}
#endif
#endif

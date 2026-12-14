#define UNICODE
#define NOMINMAX
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <new>
#include <string>
#include <vector>
#include <memory>
#include <intrin.h>
#include "../host_guard.h"
#include "../GameBuild.h"
#include "../ModLog.h"
#include "../room_neighbors.h"
#include "../second-neighbor/NativeHooks.h"
#include "InvestigateXml.h"
#include "StuckActions.h"

namespace PetAlarm {
static BYTE* image;
static LONG started;
template<class T> static T& field(void* p, size_t offset) {
    return *reinterpret_cast<T*>(static_cast<BYTE*>(p) + offset);
}
template<class T> static T native(DWORD va) {
    return reinterpret_cast<T>(image + GameBuild::va(va) - 0x400000);
}
template<class T> static T method(void* p, size_t offset) {
    return field<T>(*static_cast<void**>(p), offset);
}
static void retain(void* p) { if(p) method<void(__thiscall*)(void*)>(p,0)(p); }
static void release(void* p) { if(p) method<void(__thiscall*)(void*)>(p,4)(p); }
struct Ref {
    void* value = nullptr;
    ~Ref() { release(value); }
    Ref() = default;
    Ref(const Ref&) = delete;
    Ref& operator=(const Ref&) = delete;
};
using Trigger = void(__thiscall*)(void*,void*,void*,void*,void*,unsigned);
using Filter = bool(__thiscall*)(void*,void*,void*,void*,void*,unsigned);
struct Profile { DWORD table, trigger, filter; size_t state, resume; size_t state84, resume84; };
static size_t stateOf(const Profile* p) { return GameBuild::b84?p->state84:p->state; }
static size_t resumeOf(const Profile* p) { return GameBuild::b84?p->resume84:p->resume; }
static constexpr Profile profiles[] = {
    {0x4ea800,0x45af40,0x45afb0,0x10,0x14,0xc,0x10}, // level_peep
    {0x4e8b94,0x4488d0,0x448940,0x10,0x14,0x10,0x14}, // level_mail
    {0x4ea62c,0x459a40,0x459bc0,0x0c,0x10,0xc,0x10}, // level_sofa
    {0x4e916c,0x44bac0,0x44bb30,0x0c,0x10,0xc,0x10}, // level_pie
    {0x4ea414,0x457a60,0x457c20,0x0c,0x14,0xc,0x14}, // level_piano
    {0x4ea0cc,0x455e20,0x455fb0,0x10,0x14,0xc,0x10} // level_bath
};
static constexpr Profile investigateProfiles[] = {
    {0x4e9d48,0x452e70,0x452be0,0x10,0x14,0xc,0x10}, // level_pig
    {0x4e7870,0x43e6c0,0x43eb50,0x0c,0x10,0xc,0x10}, // level_laundry
    {0x4e9868,0x44f850,0x44fa30,0x0c,0x10,0xc,0x10}, // level_hunter
    {0x4e93d8,0x44d1f0,0x44d170,0x0c,0x10,0xc,0x10}, // level_fitness
    {0x4e8e40,0x4499f0,0x449bd0,0x0c,0x10,0xc,0x10}, // level_barbecue
    {0x4e72d8,0x43b660,0x43b840,0x10,0x14,0xc,0x10}, // level_DIY
    {0x4e7d5c,0x4411f0,0x4413d0,0x0c,0x10,0xc,0x10}, // level_art
    {0x4e87cc,0x4468c0,0x446aa0,0x0c,0x10,0xc,0x10}, // level_suntan
    {0x4e8404,0x444fd0,0x4457b0,0x0c,0x10,0xc,0x10}, // tutorial_2
    {0x4e80f4,0x444080,0x443c60,0x0c,0x10,0xc,0x10} // tutorial_3
};
static const Profile* profile(void* script) {
    auto table = reinterpret_cast<uintptr_t>(*static_cast<void**>(script));
    for(const auto& p:profiles)
        if(table == reinterpret_cast<uintptr_t>(image) + GameBuild::va(p.table) - 0x400000) return &p;
    for(const auto& p:investigateProfiles)
        if(table == reinterpret_cast<uintptr_t>(image) + GameBuild::va(p.table) - 0x400000) return &p;
    return nullptr;
}
static bool seasonOne(const Profile* value) {
    for(const auto& p:profiles)if(value==&p)return true;
    return false;
}
static bool isAlarm(void* behavior) {
    void* alarm = *native<void**>(0x524488);
    return alarm && native<bool(__cdecl*)(void*,void*)>(0x4125d0)(behavior,alarm);
}
static void queue(void* control,void* job,void* actor) {
    native<void(__thiscall*)(void*,void*,void*,bool)>(0x42f250)(control,job,actor,false);
}
static void motion(void* actor,void* name) {
    method<void(__thiscall*)(void*,void*,bool)>(actor,0x20)(actor,name,true);
}
#include "InvestigateFiles.h"
static void resetNearestAlarms(void* world);
#include "InvestigateJob.h"

using ActorDispatch=bool(__thiscall*)(void*,void*,void*,void*,unsigned);
static bool dispatchStuck(void* actor,void* world,void* behavior,void* source,unsigned flags,
                          ActorDispatch original) {
    Investigation spec;
    if(!investigateReady||!investigation(behavior,spec)||!spec.stuck)
        return original(actor,world,behavior,source,flags);
    if(!actor||!world||field<unsigned>(world,GameBuild::world(0x84))>2)return true;
    // The game's trigger matcher already checked object and position. Record
    // every true condition, including those suppressed by the entry latch.
    InvestigationUse* use=nullptr;
    try { use=investigationUse(world,actor,spec,true); }
    catch(const std::bad_alloc&) { return true; }
    if(!use)return true;
    use->seen=true;
    if(!investigationAvailable(world,actor,spec))return true;
    for(auto& state:investigationWorlds)if(state.world==world)
        for(auto& who:state.actors)if(who.actor==actor)
            for(auto& rule:who.rules)if(rule.activeJob&&queuedJob(actor,rule.activeJob.get()))return true;
    // Never put the animation ahead of a protected door or use action. A false
    // delivery result keeps the native event pending for its next evaluation.
    if(!native<bool(__thiscall*)(void*,void*,unsigned)>(0x42fa30)(actor,world,2))return false;
    const auto* actorName=field<const wchar_t*>(field<void*>(actor,4),4);
    const auto* actorEnd=field<const wchar_t*>(field<void*>(actor,4),8);
    if(!actorName||actorEnd<=actorName||actorEnd-actorName>256)return true;
    Ref action;
    try {
        const auto name=StuckActions::actionName(std::wstring(actorName,actorEnd),spec.animation);
        makeName(action,name.c_str());
    } catch(const std::bad_alloc&) { return true; }
    if(!action.value||!hasAction(actor,actor,action.value)) {
        ModLog::write("PetAlarmFix","stuck: authored actor animation action unavailable.\r\n");
        return true;
    }
    Ref job;
    native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(
        &job.value,field<void*>(actor,4),action.value,false,false);
    if(!job.value)return true;
    field<BYTE>(job.value,4)=0;
    try {
        void* owned=job.value;
        job.value=nullptr;
        std::shared_ptr<void> held(owned,[](void* value){ release(value); });
        // Native cancellation preserves an uninterruptible door or use job.
        // The stuck action is then queued at this actor's current position.
        native<void(__thiscall*)(void*,void*,void*,unsigned)>(0x431cc0)(actor,world,nullptr,2);
        queue(actor,held.get(),world);
        consumeInvestigation(world,actor,spec);
        use=investigationUse(world,actor,spec,false);
        if(use)use->activeJob=std::move(held);
    } catch(const std::bad_alloc&) { return true; }
    ModLog::write("PetAlarmFix","stuck: actor animation queued.\r\n");
    return true;
}
// The engine jobs have six virtual slots, an interruptible byte at +4 and
// a priority at +8. Ownership stays with its existing intrusive job queue.
struct AlarmJob {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references) delete this; }
    virtual bool run(void* actor,void* control) {
        if(phase == 0) {
            Ref move;
            native<void**(__cdecl*)(void**,void*,void*,bool)>(0x46d6d0)(
                &move.value,source,actor,false);
            if(!move.value) return true;
            native<void(__thiscall*)(void*,void*,unsigned,unsigned)>(0x419180)(
                actor,*native<void**>(0x52204c),0,0);
            motion(actor,*native<void**>(0x522038));
            field<unsigned>(control,0x38) = 2;
            phase = 1;
            queue(control,move.value,actor);
        } else if(phase == 1) {
            phase = 2;
            native<void(__cdecl*)(void*,void*,void*)>(0x471940)(actor,control,source);
        } else {
            return true;
        }
        return false;
    }
    virtual void** interrupt(void** output,void* actor,void* control) {
        if(phase == 1) {
            field<unsigned>(control,0x38) = 0;
            if(!anotherDanger(actor,control)&&!anotherFastNeighbor(actor,control)) {
                motion(actor,nullptr);
                if(investigateReady)
                    native<void(__thiscall*)(void*,void*,unsigned,unsigned)>(0x419180)(actor,nullptr,0,0);
            }
        }
        *output = nullptr;
        return output;
    }
    virtual void trigger(void*,void*,void*,void*,unsigned) {}
    virtual bool accepts(void*,void*,void*,void*,unsigned) { return false; }
    BYTE interruptible = 1;
    BYTE padding[3]{};
    unsigned priority = 2;
    unsigned references = 1;
    unsigned phase = 0;
    void* source;
    explicit AlarmJob(void* value):source(value) { retain(source); }
    // A virtual destructor would insert a seventh slot into the engine ABI.
    ~AlarmJob() { release(source); }
};
static_assert(sizeof(void*) == 4,"This mod uses the supported x86 game ABI");
static_assert(sizeof(AlarmJob) == 24,"Native job prefix must stay at +4/+8");

static bool active(void* control) {
    AlarmJob marker(nullptr);
    void* table = *reinterpret_cast<void**>(&marker);
    void* jobs = field<void*>(control,0x18);
    void* sentinel = field<void*>(jobs,8);
    for(void* node=field<void*>(sentinel,0);node!=sentinel;node=field<void*>(node,0)) {
        void* job = field<void*>(node,8);
        if(job && *static_cast<void**>(job) == table) return true;
    }
    return false;
}

// Normal noise events supply an actor name. Flag 0x100 supplies the already
// resolved room name. This is the same conversion used by Seasons 2 and 3.
static void resolveSource(Ref& result,void* actor,void* source,unsigned flags) {
    if(flags & 0x100) { result.value=source; retain(source); return; }
    if(!source) return;
    Ref context,sourceActor,object;
    native<void**(__thiscall*)(void*,void**)>(0x4616c0)(actor,&context.value);
    if(!context.value) return;
    native<void**(__thiscall*)(void*,void**,void*)>(0x433030)(
        context.value,&sourceActor.value,source);
    if(!sourceActor.value) return;
    native<void**(__thiscall*)(void*,void**)>(0x470e10)(sourceActor.value,&object.value);
    if(object.value)
        native<void**(__thiscall*)(void*,void**)>(0x4616c0)(object.value,&result.value);
}

static bool isDirtyMicrowave(void* behavior) {
    void* name = *native<void**>(0x524988);
    return name && native<bool(__cdecl*)(void*,void*)>(0x4125d0)(behavior,name);
}
// Stock dirty_microwave (native 0x474b80) builds its whole sequence while the
// trigger runs: approach to the object's neighbor hotspot, doubletake1/3, the
// "clean" repair and the prank bookkeeping. With reaction="<action>" on its
// trigger only the doubletake name is swapped for the chosen neighbor action
// during that build; everything else stays native so the prank still counts.
template<class F> static void withDirtyReaction(void* control,F&& call) {
    const std::wstring reaction = InvestigateXml::recallDirtyReaction();
    Ref custom;
    bool swap = false;
    if(!reaction.empty()) {
        makeName(custom,reaction.c_str());
        // A missing action would give the native sequence a broken job.
        swap = custom.value && hasAction(control,control,custom.value);
        if(!swap) ModLog::write("PetAlarmFix","dirty microwave: reaction action missing; stock doubletake kept.\r\n");
    }
    void** slots[2] = { native<void**>(0x5244ec), native<void**>(0x5244b4) };
    void* saved[2] = { *slots[0], *slots[1] };
    if(swap) { *slots[0] = custom.value; *slots[1] = custom.value; }
    call();
    *slots[0] = saved[0]; *slots[1] = saved[1];
}
static void __fastcall triggerHook(void* script,void*,void* actor,void* control,
                                   void* behavior,void* source,unsigned flags) {
    const Profile* p = profile(script);
    if(!p) return;
    if(seasonOne(p)&&isDirtyMicrowave(behavior)) {
        withDirtyReaction(control,[&] { native<Trigger>(p->trigger)(script,actor,control,behavior,source,flags); });
        return;
    }
    Investigation spec;
    if(investigateReady&&investigation(behavior,spec)) {
        if(spec.anger) { startAnger(actor,control,spec);return; }
        if(investigating(control)||active(control)||!investigationAvailable(actor,control,spec))return;
        Ref noiseSource;
                if(spec.target==L"$noise"&&!spec.danger) {
            resolveSource(noiseSource,actor,source,flags);
            if(!noiseSource.value&&source&&!(flags&0x100)) {
                Ref origin;lookupObject(origin,actor,source);
                void* room=origin.value?field<void*>(origin.value,0x1c):nullptr;
                if(room) { noiseSource.value=field<void*>(room,4);retain(noiseSource.value); }
            }
                        if(!noiseSource.value)return;
        }
        auto* job=new(std::nothrow) InvestigateJob(actor,spec,noiseSource.value);
        if(!job)return;
        try { job->destroyAfterReaction=consumeInvestigation(actor,control,spec); }
        catch(const std::bad_alloc&) { job->dropRef();return; }
        field<unsigned>(script,stateOf(p))=field<unsigned>(script,resumeOf(p));
        queue(control,job,actor); job->dropRef();
        ModLog::write("PetAlarmFix",spec.danger?"danger: room tour accepted.\r\n":"investigate: walking to target.\r\n");
        return;
    }
    if(!isAlarm(behavior)||!seasonOne(p)) {
        native<Trigger>(p->trigger)(script,actor,control,behavior,source,flags);
        return;
    }
    if(active(control)) return;
    // Piano's +10 checkpoint can replay the seated action without approaching
    // the piano. Its native phone handler returns through +14 after leaving
    // the room; alarms need that same return point. Other S1 routes keep their
    // existing checkpoint. Counters and auxiliary state remain untouched.
    field<unsigned>(script,stateOf(p)) = field<unsigned>(script,resumeOf(p));
    Ref target;
    resolveSource(target,actor,source,flags);
    if(!target.value) { ModLog::write("PetAlarmFix","SKIPPED: alarm source is unavailable.\r\n"); return; }
    auto* job = new(std::nothrow) AlarmJob(target.value);
    if(!job) { ModLog::write("PetAlarmFix","SKIPPED: cannot allocate alarm job.\r\n"); return; }
    queue(control,job,actor);
    job->dropRef();
    ModLog::write("PetAlarmFix","Alarm queued for a Season 1 neighbor.\r\n");
}
// Bounded diagnostic: shows whether the engine delivers investigate events and
// whether their names still parse.
static void traceInvestigate(void* behavior,bool parsed,void* actor) {
    static unsigned logged;
    static char lastKey[64];static DWORD lastTick;
    if(!behavior||logged>=400)return;
    const auto* first=field<const wchar_t*>(behavior,4);
    const auto* last=field<const wchar_t*>(behavior,8);
    if(!first||last-first<6)return;
    const bool ours=(last-first>=11&&!wmemcmp(first,L"investigate",11))||!wmemcmp(first,L"anger2@",7)
        ||!wmemcmp(first,L"danger2@",8)||!wmemcmp(first,L"stuck2@",7);
    if(!ours)return;
    char who[40]="?";
    if(void* name=actor?field<void*>(actor,4):nullptr) {
        const auto* b=field<const wchar_t*>(name,4);const auto* e=field<const wchar_t*>(name,8);
        size_t n=0;for(;b&&b+n<e&&n<39;++n)who[n]=static_cast<char>(b[n]);who[n]=0;
    }
    char kind[12]{};for(size_t i=0;i<11&&first+i<last&&first[i]!=L'@';++i)kind[i]=static_cast<char>(first[i]);
    {char key[64];sprintf_s(key,"%s/%s",kind,who);const DWORD now=GetTickCount();
     if(!strcmp(key,lastKey)&&now-lastTick<3000)return;strcpy_s(lastKey,key);lastTick=now;}
    char text[160];
    sprintf_s(text,"behavior event: %s actor=%s length=%u parsed=%d\r\n",kind,who,static_cast<unsigned>(last-first),parsed?1:0);
    ModLog::write("PetAlarmFix",text);++logged;
}
static bool __fastcall filterHook(void* script,void*,void* actor,void* control,
                                  void* behavior,void* source,unsigned flags) {
    const Profile* p = profile(script);
    if(!p) return false;
    Investigation spec;
    const bool parsed=investigateReady&&investigation(behavior,spec);
    traceInvestigate(behavior,parsed,control);
    if(parsed) {
                if(spec.anger) {
            // Native432320 interrupts every child before calling an accepting
            // job's handler. Handle this passive event during its dispatch
            // filter, then decline job ownership so the queue stays intact.
            startAnger(actor,control,spec);return false;
        }
        return !investigating(control)&&!active(control)&&investigationAvailable(actor,control,spec);
    }
    if(seasonOne(p)&&isAlarm(behavior) && active(control)) return false;
    return native<Filter>(p->filter)(script,actor,control,behavior,source,flags);
}
static bool installCallbacks(BYTE* base,const Profile* values,size_t size) {
    struct Page { BYTE* address; DWORD previous; } pages[16]{};
    size_t count=0;
    SYSTEM_INFO info{}; GetSystemInfo(&info);
    for(size_t n=0;n<size;++n) {
        const auto& p=values[n];
        auto* slots=reinterpret_cast<void**>(base+GameBuild::va(p.table)-0x400000);
        if(slots[4]!=base+GameBuild::va(p.trigger)-0x400000 || slots[5]!=base+GameBuild::va(p.filter)-0x400000) return false;
        auto* page=reinterpret_cast<BYTE*>(reinterpret_cast<uintptr_t>(slots+4)&
                                          ~(static_cast<uintptr_t>(info.dwPageSize)-1));
        bool seen=false; for(size_t i=0;i<count;i++) seen|=pages[i].address==page;
        if(!seen) pages[count++].address=page;
    }
    size_t writable=0;
    for(;writable<count;writable++)
        if(!VirtualProtect(pages[writable].address,info.dwPageSize,PAGE_READWRITE,&pages[writable].previous)) break;
    if(writable==count) {
        image=base;
        for(size_t n=0;n<size;++n) {
            const auto& p=values[n];
            auto* slots=reinterpret_cast<void* volatile*>(base+GameBuild::va(p.table)-0x400000);
            InterlockedExchangePointer(slots+4,reinterpret_cast<void*>(&triggerHook));
            InterlockedExchangePointer(slots+5,reinterpret_cast<void*>(&filterHook));
        }
    }
    for(size_t i=writable;i>0;) { --i; DWORD ignored;
        VirtualProtect(pages[i].address,info.dwPageSize,pages[i].previous,&ignored);
    }
    return writable==count;
}
static bool install(BYTE* base) { return installCallbacks(base,profiles,_countof(profiles)); }
#include "NearestAlarm.h"
using AlarmReaction=void(__cdecl*)(void*,void*,void*);
static AlarmReaction alarmReactionOriginal;
static void __cdecl alarmReactionHook(void* world,void* actor,void* sourceRoom) {
    // Native alarm completion clears/replaces the shared scene/cloud, even
    // when the other neighbor is still panicking. Restore only on this event.
    alarmReactionOriginal(world,actor,sourceRoom);restoreDangerEffects(world);
}
static NativeHooks investigateHookSet;
static NativeHook investigateHooks[6]{};
static const char* investigateFailure="";
static bool installInvestigate(BYTE* base,BYTE* loaderBase) {
    if(!installCallbacks(base,investigateProfiles,_countof(investigateProfiles))){investigateFailure="callbacks";return false;}
    struct Spec { DWORD rva,seh; };
    // game.exe RVAs + SEH-handler RVAs; Loader.dll factory and its SEH RVA below.
    static const Spec game78[]={{0x1b000,0x90e08},{0x1a8e0,0x90dab},{0x71940,0x9a6b8},{0x5cd40,0x98178},{0x32710,0x92fb8}};
    static const Spec game84[]={{0x39cd0,0x8bfd8},{0x39600,0x8bf9b},{0x7a690,0x943e8},{0x72390,0x929e8},{0x48180,0x8d898}};
    const Spec* g=GameBuild::b84?game84:game78;
    const Spec loader={GameBuild::b84?0x5680u:0x5580u,GameBuild::b84?0x1a49fu:0x1a5dfu};
    const auto seh=[](BYTE* module,DWORD rva){ return static_cast<DWORD>(reinterpret_cast<uintptr_t>(module)+rva); };
    investigateHooks[0]={base+g[0].rva,reinterpret_cast<void*>(&worldUpdateHook),seh(base,g[0].seh)};
    investigateHooks[1]={loaderBase+loader.rva,reinterpret_cast<void*>(&loaderFactoryHook),seh(loaderBase,loader.seh)};
    investigateHooks[2]={base+g[1].rva,reinterpret_cast<void*>(&worldDestroyHook),seh(base,g[1].seh)};
    investigateHooks[3]={base+g[2].rva,reinterpret_cast<void*>(&alarmReactionHook),seh(base,g[2].seh)};
    investigateHooks[4]={base+g[3].rva,reinterpret_cast<void*>(&alarmEventsHook),seh(base,g[3].seh)};
    investigateHooks[5]={base+g[4].rva,reinterpret_cast<void*>(&alarmDeliveryHook),seh(base,g[4].seh)};
    if(!investigateHookSet.prepare(investigateHooks,_countof(investigateHooks))) {
        investigateHookSet.discard(); investigateFailure="prepare"; return false;
    }
    worldUpdateOriginal=reinterpret_cast<WorldUpdate>(investigateHooks[0].original);
    loaderFactoryOriginal=reinterpret_cast<LoaderFactory>(investigateHooks[1].original);
    worldDestroyOriginal=reinterpret_cast<WorldUpdate>(investigateHooks[2].original);
    alarmReactionOriginal=reinterpret_cast<AlarmReaction>(investigateHooks[3].original);
    alarmEventsOriginal=reinterpret_cast<AlarmEvents>(investigateHooks[4].original);
    alarmDeliveryOriginal=reinterpret_cast<AlarmDelivery>(investigateHooks[5].original);
    if(!investigateHookSet.install()) { investigateHookSet.discard(); investigateFailure="install"; return false; }
    investigateReady=true; return true;
}
}

#ifndef PET_ALARM_TEST
extern "C" __declspec(dllexport) unsigned __cdecl PetAlarmCaptureNeighbor(void* level) {
    return PetAlarm::captureNeighbor(level);
}
extern "C" __declspec(dllexport) void __cdecl ModInit() {
    using namespace PetAlarm;
    if(InterlockedCompareExchange(&started,1,0)) return;
    const HostGuard::Build build=HostGuard::exeBuild(HostGuard::path(nullptr));
    if(build==HostGuard::Build::None) {
        ModLog::write("PetAlarmFix","REFUSED: unsupported executable.\r\n"); return;
    }
    GameBuild::select84(build==HostGuard::Build::B84);
    HMODULE pinned;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&ModInit),&pinned)) {
        ModLog::write("PetAlarmFix","REFUSED: cannot pin mod.\r\n"); return;
    }
    BYTE* base=reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr));
    const bool alarms=install(base);
    ModLog::write("PetAlarmFix",alarms
        ? "ACTIVE: animal alarms enabled for all six Season 1 missions.\r\n"
        : "REFUSED: Season 1 callback tables differ from the supported build.\r\n");
    HMODULE xmlLoader=GetModuleHandleW(L"Loader.dll");
    const bool loaderOk=xmlLoader&&HostGuard::loaderMatches(xmlLoader,build);
    const bool custom=alarms&&loaderOk&&installInvestigate(base,reinterpret_cast<BYTE*>(xmlLoader));
    ModLog::write("PetAlarmFix",custom
        ? "ACTIVE: nearest-neighbor alarm; independent investigate/danger/anger; surprise/destroy; legal-door danger tours.\r\n"
        : "REFUSED: investigate hook locations or XML loader are unavailable.\r\n");
    if(custom) {
        const auto data=ModStorage::dataRoot();
        const bool rules=!data.empty()&&StuckActions::loadArchive(data+L"\\gamedata.bnd");
        ModLog::write("PetAlarmFix",rules
            ? "ACTIVE: stuck triggers for all actors.\r\n"
            : "REFUSED: stuck trigger data unavailable.\r\n");
    }
}
BOOL WINAPI DllMain(HINSTANCE module,DWORD reason,LPVOID) {
    if(reason==DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(module);
    return TRUE;
}
#endif

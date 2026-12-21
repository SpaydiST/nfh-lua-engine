#pragma once

namespace PathXml=NeighborPathXml;
#include "StockNeighborPaths.h"
#include "StockNeighborJson.h"
#include "NeighborPathJson.h"
#include "NeighborPathNsc.h"
#include "NeighborPathCompatibility.h"
struct NativeActivity { const wchar_t* name; unsigned state; };
static constexpr NativeActivity pianoActivities[]={{L"piano",1},{L"football",6},{L"flower",12}};
static constexpr NativeActivity hunterActivities[]={{L"polish",1},{L"phonograph",9},{L"gun",19},{L"medals",21},{L"horn",25}};
static constexpr NativeActivity fitnessActivities[]={{L"book",1},{L"trampoline",19},{L"hometrainer",11},{L"mixer",13},{L"expander",9},{L"barbell",17},{L"skippingrope",15}};
static constexpr NativeActivity diyActivities[]={{L"water",1},{L"heater",7},{L"electricity",11},{L"toolbox",18},{L"anglegrinder",20}};
static constexpr NativeActivity artActivities[]={{L"camera",1},{L"stool",7},{L"statue",10},{L"painting",15}};
static constexpr NativeActivity wholeActivity[]={{L"routine",1}};
struct ActivityList { const NativeActivity* data; size_t count; };
static ActivityList activities(size_t route) {
    switch(route) {
    case 2:return {pianoActivities,_countof(pianoActivities)};
    case 6:return {hunterActivities,_countof(hunterActivities)};
    case 7:return {fitnessActivities,_countof(fitnessActivities)};
    case 10:return {diyActivities,_countof(diyActivities)};
    case 11:return {artActivities,_countof(artActivities)};
    default:return {wholeActivity,1};
    }
}
static size_t pathRoute(const std::wstring& level) {
    for(size_t i=0;i<_countof(routines);++i)if(level==routines[i].level)return i;
    return _countof(routines);
}
static PathXml::Actor defaultPath(size_t route,int who) {
    PathXml::Actor out;out.present=true;
    if(route==_countof(routines)) {
        PathXml::Step step;step.time=96;out.steps.push_back(step);return out;
    }
    auto list=activities(route);
    std::vector<size_t> order;
    for(size_t i=0;i<list.count;++i)order.push_back(i);
    if(who) {
        std::reverse(order.begin(),order.end());
        if(route==2)order={0,2,1};
    }
    for(size_t i:order) {
        PathXml::Step step;step.kind=PathXml::Kind::Native;step.activity=list.data[i].name;
        out.steps.push_back(std::move(step));
    }
    return out;
}
static bool nativePath(const PathXml::Actor& actor,size_t route,int who) {
    if(who>1||route==_countof(routines)||!actor.loop)return false;       // only the neighbors have stock programs
    auto stock=defaultPath(route,who);
    if(actor.steps.size()!=stock.steps.size())return false;
    for(size_t i=0;i<actor.steps.size();++i) {
        const auto& step=actor.steps[i];
        if(step.kind!=PathXml::Kind::Native||step.activity!=stock.steps[i].activity
            ||!step.ifObject.empty()||!step.unlessObject.empty())return false;
    }
    return true;
}
static std::wstring pathString(void* value) {
    if(!value)return {};
    const wchar_t* begin=field<const wchar_t*>(value,4),*end=field<const wchar_t*>(value,8);
    return begin&&end>=begin&&end-begin<=1024?std::wstring(begin,end):L"";
}
struct PathActorState {
    void* actor=nullptr;void* job=nullptr;void* child=nullptr;size_t cursor=0;
    unsigned phase=0,remaining=0,lastTick=0; // 1 approach/move, 2 use, 3 leave, 4 pause/wait, 5 native complete.
    bool nativeStarted=false;
    Ref target;
    Ref batch;
    bool collecting=false,releaseAfterBatch=false,batchSequence=false;
    size_t batchStart=0,actionIndex=0;
    unsigned batchEntry=~0u,resumePhase=0;
    std::map<std::wstring,std::wstring> variables;
    std::wstring owned,physical,waiting;
    std::vector<std::wstring> caseLocks;
    bool caseLease=false;
    unsigned expectedEntry=~0u;
    void clear() {
        actor=job=child=nullptr;cursor=actionIndex=0;phase=remaining=lastTick=0;nativeStarted=false;
        release(target.value);target.value=nullptr;
        release(batch.value);batch.value=nullptr;collecting=releaseAfterBatch=batchSequence=false;batchStart=0;batchEntry=~0u;resumePhase=0;
        variables.clear();owned.clear();physical.clear();waiting.clear();caseLocks.clear();caseLease=false;expectedEntry=~0u;
    }
};
struct PathStore {
    void* world=nullptr;void* level=nullptr;
    PathXml::Config config;
    ReactRules::Rules reacts;
    unsigned reactWarnings=0;
    PathActorState actors[actorSlotCount];
    bool loaded=false;
    void clear() {
        for(auto& actor:actors)actor.clear();
        for(auto& claim:claims)claim={};
        for(auto& name:extraActors)name.clear();
        config={};reacts.clear();reactWarnings=0;world=level=nullptr;loaded=false;
    }
};
static PathStore pathStore;
#ifdef SECOND_NEIGHBOR_TEST
static bool pathsEnabled=false; // Native tests explicitly inject temporary directories/configs.
#else
static bool pathsEnabled=true;
#endif
static std::string jsonPathTemplate(const std::wstring& level) {
    for(const auto& path:StockNeighborJson::defaults)if(level==path.level)return path.json;
    return "{\"version\":1,\"level\":"+NeighborPathJson::quoted(PathXml::utf8(level))+
        ",\"actors\":[{\"actor\":\"neighbor\",\"paths\":[{\"name\":\"main\",\"steps\":[{\"do\":\"wait\",\"time\":96}]}]},"
        "{\"actor\":\"neighbor2\",\"paths\":[{\"name\":\"main\",\"steps\":[{\"do\":\"wait\",\"time\":96}]}]}]}\n";
}
static std::wstring pathsRootOverride,pathsFallbackOverride;
static void pathLog(const std::string& text) { ModLog::write("NeighborPath",(text+"\r\n").c_str()); }
static bool pathDirectory(const std::wstring& path) {
    return ModStorage::ensureDirectory(path);
}
static std::wstring pathFile(const std::wstring& root,const std::wstring& level) {
    if(root.empty()||!PathXml::levelName(level)||!pathDirectory(root))return {};
    std::wstring directory=root+L"\\"+level;
    return pathDirectory(directory)?directory+L"\\neighbor_path.json":L"";
}
static bool pathExists(const std::wstring& path) { return !path.empty()&&GetFileAttributesW(path.c_str())!=INVALID_FILE_ATTRIBUTES; }
static std::wstring preferredPathRoot() {
    if(!pathsRootOverride.empty())return pathsRootOverride;
    return ModResources::root();
}
static std::wstring fallbackPathRoot() {
    if(!pathsFallbackOverride.empty())return pathsFallbackOverride;
    wchar_t local[32768]{};DWORD size=GetEnvironmentVariableW(L"LOCALAPPDATA",local,_countof(local));
    if(!size||size>=_countof(local))return {};
    std::wstring root=std::wstring(local)+L"\\WoodyMods\\NeighborPath";
    uint64_t hash=14695981039346656037ull;
    for(wchar_t c:HostGuard::path(nullptr)) { if(c>=L'A'&&c<=L'Z')c+=L'a'-L'A';hash=(hash^static_cast<uint64_t>(c))*1099511628211ull; }
    root+=L"\\"+std::to_wstring(hash);return root;
}
static bool validateNativeSteps(const PathXml::Config& config,std::string& error) {
    size_t route=pathRoute(config.level);
    for(const auto& actor:config.actors)for(const auto& step:actor.steps)if(step.kind==PathXml::Kind::Native) {
        bool found=false;
        if(route<_countof(routines)) {
            auto list=activities(route);for(size_t i=0;i<list.count;++i)if(step.activity==list.data[i].name)found=true;
        }
        if(!found)return PathXml::fail(error,"native activity is not defined for this level");
    }
    return true;
}
// Re:Neighbour routines (routine.nsc). Either inside this mod's level folder or in
// the ReNeighbour folder next to it. They are read when nothing of ours has been
// edited: an edited neighbor_path.json always wins.
static std::wstring nscSource(const std::wstring& root,const std::wstring& level,bool archive) {
    // Loose folders next to the archive come first (easiest to edit), then the
    // archive itself. In each place the level's own folder precedes ReNeighbour.
    std::wstring parent=root;
    if(archive) {
        const auto cut=parent.find_last_of(L"/\\");
        parent=cut==parent.npos?std::wstring():parent.substr(0,cut);
    }
    for(const auto& name:{level+L"/routine.nsc",L"ReNeighbour/"+level+L"/routine.nsc"}) {
        if(parent.empty())continue;
        std::wstring file=parent+L"\\";for(wchar_t c:name)file+=c==L'/'?L'\\':c;
        if(pathExists(file))return file;
    }
    if(archive)for(const auto& name:{level+L"/routine.nsc",L"ReNeighbour/"+level+L"/routine.nsc"})
        if(ModResources::exists(root,name))return ModResources::file(root,name,PathXml::limit);
    return {};
}
static void noteOldXml(const std::wstring& json) {
    // The XML schedule format is gone. An old file is not read and not touched.
    if(json.size()<5)return;
    const auto xml=json.substr(0,json.size()-4)+L"xml";
    if(pathExists(xml))pathLog("neighbor_path.xml is no longer read (JSON only); convert it to neighbor_path.json. File: "+PathXml::utf8(xml));
}
static std::wstring preparePathFile(const std::wstring& root,const std::wstring& level) {
    if(ModResources::archive(root)) {
        if(!PathXml::levelName(level))return {};
        const auto json=level+L"/neighbor_path.json";
        if(!ModResources::exists(root,json)) {
            for(const auto& legacy:{ModStorage::legacyRoot(),ModStorage::dataRoot(),fallbackPathRoot()}) {
                const auto old=legacy+L"\\"+level+L"\\neighbor_path.json";
                if(legacy.empty()||!ModStorage::isFile(old))continue;
                if(!ModResources::importFile(root,json,old,PathXml::limit))return {};
                break;
            }
        }
        if(ModResources::exists(root,level+L"/neighbor_path.xml"))pathLog("neighbor_path.xml is no longer read (JSON only); convert it to neighbor_path.json.");
        const auto nsc=nscSource(root,level,true);
        if(!nsc.empty()) {
            bool edited=false;
            if(ModResources::exists(root,json)) {
                const auto data=ModResources::read(root,json,PathXml::limit);
                edited=std::string(data.begin(),data.end())!=jsonPathTemplate(level);
            }
            if(!edited)return nsc;
        }
        if(ModResources::exists(root,json))return ModResources::file(root,json,PathXml::limit);
        if(!ModResources::ensure(root,json,jsonPathTemplate(level)))return {};
        return ModResources::file(root,json,PathXml::limit);
    }
    const auto json=pathFile(root,level);if(json.empty())return {};
    noteOldXml(json);
    const auto nsc=nscSource(root,level,false);
    if(!nsc.empty()) {
        std::string bytes,error;
        bool edited=false;
        if(pathExists(json))edited=!PathXml::read(json,bytes,error)||bytes!=jsonPathTemplate(level);
        if(!edited)return nsc;
    }
    if(pathsRootOverride.empty()&&!pathExists(json)) {
        for(const auto& legacy:{ModStorage::dataRoot(),fallbackPathRoot()}) {
            if(legacy.empty())continue;
            const auto oldJson=legacy+L"\\"+level+L"\\neighbor_path.json";
            if(!pathExists(oldJson))continue;
            if(!ModStorage::migrateFile(oldJson,json)) {
                pathLog("Cannot migrate authored path to data/modloader; native schedule retained.");return {};
            }
            break;
        }
    }
    if(pathExists(json))return json;
    return PathXml::createOnce(json,jsonPathTemplate(level))?json:L"";
}
// Read one optional rules file with the same per-mod precedence as objects.xml.
// Errors disable only the extension: the already parsed route is unchanged.
static void loadReactRules(const std::wstring& root,const std::wstring& level,ReactRules::Rules& output) {
    const std::wstring entry=level+L"/reacts.xml";
    const auto relative=PathXml::utf8(entry);
    std::vector<BYTE> bytes;
    std::string source;
    if(ModOverlay::has("gamedata",relative.c_str())) {
        if(!ModOverlay::read("gamedata",relative.c_str(),bytes,&source,ReactRules::maxBytes)) {
            pathLog("reacts.xml ignored: the active mod resource cannot be read within 128 KiB.");return;
        }
    } else {
        const auto data=ModStorage::dataRoot();
        const auto gamedata=data.empty()?std::wstring():data+L"\\gamedata.bnd";
        const auto selected=ModResources::exists(root,entry)?root:gamedata;
        if(selected.empty()||!ModResources::exists(selected,entry))return;
        bytes=ModResources::read(selected,entry,ReactRules::maxBytes);
        source=PathXml::utf8(selected)+":"+relative;
    }
    if(bytes.empty()) { pathLog("reacts.xml ignored ("+source+"): empty, unreadable or larger than 128 KiB.");return; }
    std::string error;
    if(!ReactRules::parse(std::string(bytes.begin(),bytes.end()),output,error))
        pathLog("reacts.xml ignored ("+source+"): "+error+"; original reactions retained.");
    else pathLog("Loaded reacts.xml ("+source+"): "+std::to_string(output.size())+" weighted rule(s).");
}
static void loadNeighborPath(void* world,bool refresh) {
    if(!pathsEnabled)return;
    std::wstring level=pathString(field<void*>(world,GameBuild::world(0x6c)));
    if(!refresh&&pathStore.loaded&&pathStore.world==world&&pathStore.level==field<void*>(world,4)&&pathStore.config.level==level)return;
    pathStore.clear();pathStore.world=world;pathStore.level=field<void*>(world,4);pathStore.loaded=true;pathStore.config.level=level;
    try {
        if(!PathXml::levelName(level)) { pathLog("REFUSED: unsafe or missing level folder name; native schedule retained.");return; }
        std::wstring file=preparePathFile(preferredPathRoot(),level);
        if(file.empty()) {
            pathLog("Cannot read/create modloader.bnd path file; native schedule retained.");return;
        }
        std::string bytes,error;PathXml::Config config;
        if(!PathXml::read(file,bytes,error)) { pathLog("REFUSED: "+error+"; native schedule retained.");return; }
        bool nsc=file.size()>=4&&file.substr(file.size()-4)==L".nsc";
        std::vector<std::string> notes;
        bool valid=nsc?NeighborPathNsc::parse(bytes,level,config,error,&notes)
            :NeighborPathJson::parse(bytes,level,config,error);
        for(size_t i=0;i<notes.size()&&i<12;++i)pathLog("routine.nsc: "+notes[i]);
        if(!valid||!validateNativeSteps(config,error)) {
            pathLog("REFUSED: "+error+"; native schedule retained. File: "+PathXml::utf8(file));return;
        }
        if(NeighborPathCompatibility::repairAlarmReturn(config))
            pathLog("Legacy alarm return repaired in memory; authored path file preserved.");
        if(GameBuild::b84&&!nsc)loadReactRules(preferredPathRoot(),level,pathStore.reacts);
        pathStore.config=std::move(config);
        for(size_t i=2;i<actorSlotCount;++i)extraActors[i]=pathStore.config.actors[i].present?pathStore.config.names[i]:std::wstring();
        for(size_t i=2;i<actorSlotCount;++i)if(!extraActors[i].empty())pathLog("Route for actor '"+PathXml::utf8(extraActors[i])+"' in this level's path file.");
        pathLog("Loaded "+PathXml::utf8(file)+"; edits reload at level setup.");
    } catch(const std::bad_alloc&) { pathLog("Allocation failed; native schedule retained."); }
}
static void resetConfiguredPath(void* actorName) {
    int who=neighborIndex(actorName);if(who>=0)pathStore.actors[who].clear();
}
static void* pathPendingChild(void* world,void* actor) {
    int who=neighborIndex(field<void*>(actor,4));
    if(who<0||pathStore.world!=world)return nullptr;
    const auto& state=pathStore.actors[who];
    return state.actor==actor&&state.child&&queued(actor,state.child)?state.child:nullptr;
}
static void* ensurePathCarrier(void* world,void* actor);
// The routine carrier left the queue without the interpreter finishing (stock
// handlers, repairs or investigations may drop it). Clearing the state alone left
// the neighbor idle for the rest of the level, so queue a fresh carrier and keep
// the authored cursor: the interrupted step is retried instead of the path lost.
static void pathRecoverCarrier(void* world,void* actor,int who) {
    auto& state=pathStore.actors[who];
    claims[who]={};release(state.target.value);state.target.value=nullptr;
    release(state.batch.value);state.batch.value=nullptr;
    state.child=nullptr;state.phase=0;state.resumePhase=0;state.nativeStarted=false;
    state.collecting=state.releaseAfterBatch=state.batchSequence=false;
    state.caseLocks.clear();state.caseLease=false;
    const size_t cursor=state.cursor;const auto variables=state.variables;
    state.job=nullptr;
    void* carrier=ensurePathCarrier(world,actor);
    if(!carrier) { state.clear();return; }
    state.actor=actor;state.job=carrier;state.cursor=cursor;state.variables=variables;
    state.batchStart=cursor;state.batchEntry=~0u;state.expectedEntry=0; // fresh carrier reports entry 0
    pathLog("Routine carrier was missing; re-queued it and resumed the authored path.");
}
// The stock caught handler interrupts priority>=2 jobs and then queues its EndJob
// behind anything left. The authored carrier (priority 1) and its children survive
// that and would keep the neighbor walking its path while Woody is being caught.
// Hand the actor to the caught scene: stop the path for good (the level restarts it).
static void pathReleaseForCapture(void* world,void* actor,void* job) {
    { const unsigned mode=world?field<unsigned>(world,GameBuild::world(0x84)):0;
      if(!world||!actor||!job||mode<3||mode>5)return; }       // caught (3), time over (4) and won (5) all end the level through the same EndJob
    if(method<void*>(job,8)!=native<void*>(0x46ff10))return;
    int who=neighborIndex(field<void*>(actor,4));
    if(who<0||pathStore.world!=world)return;
    auto& state=pathStore.actors[who];if(state.actor!=actor||!state.job)return;
    interruptOriginal(actor,world,nullptr,0);
    claims[who]={};release(state.target.value);state.target.value=nullptr;
    release(state.batch.value);state.batch.value=nullptr;
    state.clear();
    pathLog("Caught scene took over the actor; authored path stopped.");
}
static void pathInterrupted(void* world,void* actor,void* child) {
    int who=neighborIndex(field<void*>(actor,4));
    if(who<0||pathStore.world!=world)return;
    auto& state=pathStore.actors[who];if(state.actor!=actor||!state.job)return;
    if(!queued(actor,state.job)) { pathRecoverCarrier(world,actor,who);return; }
    if(child&&!queued(actor,child)) {
        // Stock trigger handlers may reset state to a checkpoint equal to the
        // already-published next state. Trust that carrier, including same-value
        // resets, instead of replaying immediate effects from the previous case.
        if(state.phase==30&&state.batchEntry!=~0u) {
            const auto& program=pathStore.config.actors[who];
            if(std::any_of(program.steps.begin(),program.steps.end(),[](const auto& step) { return step.entry!=~0u; }))
                state.expectedEntry=~0u; // Rebind to the carrier's event entry.
        }
        state.phase=0;state.child=nullptr;claims[who]={};
        state.caseLocks.clear();state.caseLease=false;
        release(state.target.value);state.target.value=nullptr;
    }
}
static void pathLookup(Ref& out,void* world,const std::wstring& text,bool room=false) {
    Ref name;native<void**(__cdecl*)(void**,const wchar_t*)>(0x412db0)(&name.value,text.c_str());
    native<Lookup>(room?0x4331b0:0x433030)(field<void*>(world,4),&out.value,name.value);
}
static bool pathLive(void* world,void* object) {
    if(!object||!(field<unsigned>(object,0x14)&0x20)||!field<void*>(object,0x1c))return false;
    Ref current;lookupOriginal(field<void*>(world,4),&current.value,field<void*>(object,4));return current.value==object;
}
static bool pathCondition(void* world,const PathXml::Step& step) {
    if(!step.ifObject.empty()) { Ref object;pathLookup(object,world,step.ifObject);if(!pathLive(world,object.value))return false; }
    if(!step.unlessObject.empty()) { Ref object;pathLookup(object,world,step.unlessObject);if(pathLive(world,object.value))return false; }
    return true;
}
static bool programSame(const wchar_t* a,const wchar_t* b);
static bool pathLeave(void* world,void* actor) {
    if(!field<void*>(actor,0x30))return false;
    Ref leave;native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&leave.value,field<void*>(actor,0x30));
    if(leave.value)queueOriginal(actor,leave.value,world,false);
    return true;
}
static bool pathAtObject(void* actor,void* object) {
    if(field<void*>(actor,0x1c)!=field<void*>(object,0x1c))return false;
    POINT point{};native<POINT*(__thiscall*)(void*,POINT*,void*)>(0x430030)(object,&point,field<void*>(actor,4));
    return field<LONG>(actor,0x28)==point.x&&field<LONG>(actor,0x2c)==point.y;
}
static bool pathHasAction(void* object,void* actor,void* action) {
    return native<bool(__thiscall*)(void*,void*,void*)>(0x4302c0)(object,field<void*>(actor,4),action);
}
static bool pathAdvance(PathActorState& state,void* world,void* actor,int who) {
    if(pathLeave(world,actor))return false;
    claims[who]={};state.phase=0;state.child=nullptr;state.nativeStarted=false;
    release(state.target.value);state.target.value=nullptr;++state.cursor;return false;
}
static bool pathWait(PathActorState& state,unsigned now) {
    if(state.remaining&&state.lastTick!=now) { --state.remaining;state.lastTick=now; }
    return state.remaining==0;
}
#include "NeighborPathProgram.h"
static bool runConfiguredRoute(size_t route,void* job,void* world,void* actor) {
    int who=neighborIndex(field<void*>(actor,4));
    if(who<0||pathStore.world!=world||pathStore.level!=field<void*>(world,4)
        ||!pathStore.config.actors[who].present||nativePath(pathStore.config.actors[who],route,who))return runRoute(route,job,world,actor);
    if(pathStore.config.actors[who].expanded)return runExpandedPath(route,job,world,actor,who);
    auto& program=pathStore.config.actors[who];auto& state=pathStore.actors[who];
    if(state.actor!=actor||state.job!=job) { state.clear();state.actor=actor;state.job=job; }
    if(state.cursor>=program.steps.size()) {
        if(pathLeave(world,actor))return false;
        claims[who]={};
        if(!program.loop||program.steps.empty()) { state.clear();return true; }
        state.cursor=0;state.phase=0;return false;
    }
    const auto& step=program.steps[state.cursor];unsigned now=field<unsigned>(world,GameBuild::world(0x58));
    if(state.phase==5)return pathAdvance(state,world,actor,who);
    if(state.phase==4) {
        if(!pathWait(state,now))return false;
        return pathAdvance(state,world,actor,who);
    }
    if(!state.phase&&!pathCondition(world,step))return pathAdvance(state,world,actor,who);
    if(step.kind==PathXml::Kind::Native) {
        auto list=activities(route);const NativeActivity* activity=nullptr;
        for(size_t i=0;i<list.count;++i)if(step.activity==list.data[i].name)activity=&list.data[i];
        if(!activity)return pathAdvance(state,world,actor,who);
        if(!state.nativeStarted) {
            if(pathLeave(world,actor))return false;
            unsigned start=activity->state;
            // Authored whole blocks run a full canonical cycle for either actor.
            // Only the untouched default program retains neighbor2's phase offset.
            if(list.count==1&&route==1)start=0;
            setRouteState(job,route,start);setRouteCheckpoint(job,route,start);
            state.nativeStarted=true;
        }
        unsigned before=routeState(job,route);
        bool finished=runRoute(route,job,world,actor,false);
        unsigned after=routeState(job,route);bool boundary=finished;
        if(list.count>1) {
            for(size_t i=0;i<list.count;++i)if(after==list.data[i].state&&after!=activity->state)boundary=true;
        } else if(before>1&&after<=1)boundary=true;
        if(boundary)state.phase=5;return false;
    }
    if(!state.phase) {
        if(pathLeave(world,actor))return false;
        if(step.kind==PathXml::Kind::Wait) {
            state.phase=4;state.remaining=step.time;state.lastTick=now;return false;
        }
        field<unsigned>(actor,0x38)=step.run?2u:0u;
        if(step.kind==PathXml::Kind::Move) {
            Ref room;pathLookup(room,world,step.room,true);
            if(!room.value) { pathLog("move: unknown room; step skipped.");return pathAdvance(state,world,actor,who); }
            Ref move;native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(&move.value,field<void*>(room.value,4),&step.point);
            if(!move.value)return pathAdvance(state,world,actor,who);
            state.phase=1;state.child=move.value;queueOriginal(actor,move.value,world,false);return false;
        }
        if(!state.target.value)pathLookup(state.target,world,step.object);
        Ref action;native<void**(__cdecl*)(void**,const wchar_t*)>(0x412db0)(&action.value,step.action.c_str());
        if(!pathLive(world,state.target.value)||!pathHasAction(state.target.value,actor,action.value)) {
            pathLog("visit: missing/inactive target or unavailable action; step skipped.");return pathAdvance(state,world,actor,who);
        }
        cleanClaim(world,actor);cleanPeer(world,who);
        auto& mine=claims[who];
        mine={world,actor,job,step.lock.c_str()};
        mine.physical=step.object.c_str();
        Ref approach;
        native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&approach.value,field<void*>(state.target.value,4),true);
        if(!approach.value)return pathAdvance(state,world,actor,who);
        state.phase=1;state.child=approach.value;queueOriginal(actor,approach.value,world,false);return false;
    }
    if(step.kind==PathXml::Kind::Move)return pathAdvance(state,world,actor,who);
    if(state.phase==1) {
        if(!pathLive(world,state.target.value)||!pathAtObject(actor,state.target.value)) {
            pathLog("visit: target disappeared or approach failed; step skipped.");return pathAdvance(state,world,actor,who);
        }
        // Native Enter/Use guards arbitrate at the target, including reactions
        // and Woody actions queued while this actor was walking.
        Ref action,use;native<void**(__cdecl*)(void**,const wchar_t*)>(0x412db0)(&action.value,step.action.c_str());
        if(!pathHasAction(state.target.value,actor,action.value))return pathAdvance(state,world,actor,who);
        native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(
            &use.value,field<void*>(state.target.value,4),action.value,false,false);
        if(!use.value)return pathAdvance(state,world,actor,who);
        state.phase=2;state.child=use.value;queueOriginal(actor,use.value,world,false);return false;
    }
    if(pathLeave(world,actor)) { state.phase=3;return false; }
    claims[who]={};state.child=nullptr;state.phase=4;state.remaining=step.pause;state.lastTick=now;return false;
}
static bool hasNativeRoutine(void* actor) {
    void* head=field<void*>(field<void*>(actor,0x18),8);
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
        void* job=field<void*>(node,8),*run=method<void*>(job,8);
        for(const auto& route:routes)if(run==native<void*>(route.run))return true;
    }
    return false;
}
static void* ensurePathCarrier(void* world,void* actor) {
    int who=neighborIndex(field<void*>(actor,4));
    if(who<0||pathStore.world!=world||!pathStore.config.actors[who].present
        ||hasNativeRoutine(actor)||pathStore.config.actors[who].steps.empty())return nullptr;
    // Reuse a serialized stock job with priority 1. Its Run is intercepted above;
    // no DLL-owned vtable or C++ state is written into a game save.
    size_t route=pathRoute(pathStore.config.level);if(route==_countof(routines))route=14;
    Ref carrier;native<Input>(routines[route].factory)(&carrier.value,world,0);
    if(carrier.value)queueOriginal(actor,carrier.value,world,false);
    return carrier.value&&queued(actor,carrier.value)?carrier.value:nullptr;
}

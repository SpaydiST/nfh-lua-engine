#pragma once
// Forwards level setup and actor updates to ScriptEnginemod.dll when it is
// installed. C-only ABI (separate CRT heaps); without the DLL every call is a
// cheap no-op, so the native tests and script-less installs are unaffected.
namespace ScriptBridge {
using LevelStart=void(__cdecl*)(void*,const wchar_t*);
using LevelEnd=void(__cdecl*)();
using Clock=void(__cdecl*)(void*,unsigned);
using Emit=int(__cdecl*)(const char*,const wchar_t*,const wchar_t*,double);
static LevelStart levelStart;
static LevelEnd levelEnd;
static Clock clockTick;
static Emit emitEvent;
using Emit3=int(__cdecl*)(const char*,const wchar_t*,const wchar_t*,const wchar_t*,double);
static Emit3 emitEvent3;      // absent in older script DLLs
using Actions=unsigned(__cdecl*)(const wchar_t*,wchar_t*,unsigned);
static Actions scriptActions; // absent in older script DLLs
static Actions scriptSprites; // same contract, world sprites (gfx.define)
using SeenFn=void(__cdecl*)(const wchar_t*,const wchar_t*,const wchar_t*);
static SeenFn xmlSeen;        // folder, "level"|"objects", lines: custom XML attributes found (xml.attribute)
static bool resolved;
static void* seenWorld;
static void* seenLevel;
static std::wstring seenName;
static std::vector<std::wstring> seenSetups;
// Engine string object: begin at +4, end at +8.
static std::wstring text(void* value) {
    if(!value)return {};
    const wchar_t* begin=*reinterpret_cast<const wchar_t**>(static_cast<BYTE*>(value)+4);
    const wchar_t* end=*reinterpret_cast<const wchar_t**>(static_cast<BYTE*>(value)+8);
    return begin&&end>=begin&&end-begin<=1024?std::wstring(begin,end):std::wstring{};
}
static bool ready() {
    if(resolved)return levelStart!=nullptr;
    HMODULE module=GetModuleHandleW(L"ScriptEnginemod.dll");
    if(!module)return false;
    auto version=reinterpret_cast<unsigned(__cdecl*)()>(GetProcAddress(module,"ScriptEngineVersion"));
    if(version&&!version())return false;    // loaded, ModInit not finished yet
    resolved=true;
    auto start=reinterpret_cast<LevelStart>(GetProcAddress(module,"ScriptEngineLevelStart"));
    auto update=reinterpret_cast<Clock>(GetProcAddress(module,"ScriptEngineClock"));
    auto emit=reinterpret_cast<Emit>(GetProcAddress(module,"ScriptEngineEmit"));
    if(version&&start&&update&&emit) {
        levelStart=start;clockTick=update;emitEvent=emit;
        levelEnd=reinterpret_cast<LevelEnd>(GetProcAddress(module,"ScriptEngineLevelEnd"));
        emitEvent3=reinterpret_cast<Emit3>(GetProcAddress(module,"ScriptEngineEmit3"));
        scriptActions=reinterpret_cast<Actions>(GetProcAddress(module,"ScriptEngineActions"));
        scriptSprites=reinterpret_cast<Actions>(GetProcAddress(module,"ScriptEngineSprites"));
        xmlSeen=reinterpret_cast<SeenFn>(GetProcAddress(module,"ScriptEngineXmlSeen"));
    }
    return levelStart!=nullptr;
}
// Scripted action records for an objects.xml in folder; empty without scripts.
static std::wstring pull(Actions source,const std::wstring& folder) {
    if(folder.empty()||!ready()||!source)return {};
    const unsigned need=source(folder.c_str(),nullptr,0);
    if(need<=1||need>1024*1024)return {};
    std::wstring out(need,L'\0');
    const unsigned got=source(folder.c_str(),&out[0],need);
    if(got!=need)return {};                 // changed between the calls; next load gets it
    out.resize(need-1);
    return out;
}
static std::wstring actions(const std::wstring& folder) { return pull(scriptActions,folder); }
static std::wstring sprites(const std::wstring& folder) { return pull(scriptSprites,folder); }
static unsigned startClock,lastClock;
// Called at the top of actor setup. A new level run is a different world, level
// object or level name, or the same actor being set up again in the same state
// while the level clock has not moved on (a restart sets the clock back). Later
// in a run the game sets actors up again on its own, for example when the player
// goes to the next episode: that keeps the run and its scripts.
// Returns true when this setup starts a new level run.
static bool freshRun(void* world,void* level,const std::wstring& name,const std::wstring& actor,bool enabled,unsigned clock) {
    const auto key=actor+(enabled?L"|1":L"|0");
    bool fresh=world!=seenWorld||level!=seenLevel||name!=seenName;
    if(!fresh&&(clock<lastClock||clock==startClock))
        for(const auto& prior:seenSetups)if(prior==key) { fresh=true; break; }
    if(fresh) { seenWorld=world;seenLevel=level;seenName=name;seenSetups.clear();startClock=clock; }
    lastClock=clock;
    seenSetups.push_back(key);
    return fresh;
}
// Detection is separate from dispatch: tear down the old Lua level, reset
// native run state, and initialize the first placement before publishing.
static bool setup(void* world,void* level,void* levelName,void* actorName,bool enabled,unsigned clock,std::wstring& freshName) {
    if(!ready())return false;
    try {
        auto name=text(levelName);
        if(!freshRun(world,level,name,text(actorName),enabled,clock))return false;
        freshName.swap(name);
        return true;
    } catch(const std::bad_alloc&) { return false; }
}
static void actorSetup(void* actorName,void* roomName,bool enabled) {
    if(!ready())return;
    try { emitEvent("object_setup",text(actorName).c_str(),text(roomName).c_str(),enabled?1.0:0.0); }
    catch(const std::bad_alloc&) {}
}
static void update(void* world,unsigned clock) {
    if(levelStart)clockTick(world,clock);
}
}

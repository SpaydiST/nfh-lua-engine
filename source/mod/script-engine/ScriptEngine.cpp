// ScriptEnginemod.dll: Lua scripting host for Neighbours from Hell (Build 84).
// Scripts, mod pages and cursors live only in data\modloader.bnd (pack_mod.py writes them there);
// no loose folders are read.
// Other mods forward game events through the C exports below; this DLL owns
// no native hooks of its own yet, so it cannot conflict with theirs.
#define UNICODE
#define NOMINMAX
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <new>
#include <set>
#include <string>
#include <vector>
#include "../host_guard.h"
#include "../ModLog.h"
#include "../ModStorage.h"
#include "../ModResources.h"
#include "ScriptCore.h"
#include "ScriptActionDefs.h"
#include "ScriptSpriteDefs.h"
#ifndef SCRIPT_ENGINE_TEST
// One DLL: the actor/object host (XML loader wrapping, actors, paths) is compiled in.
#define SECOND_NEIGHBOR_EMBED
#include "../second-neighbor/SecondNeighbor.cpp"
// Per-level loading picture/sound/music and cutscenes (formerly CustomLoadingmod.dll + Cutscenesmod.dll).
#define CUSTOM_LOADING_EMBED
#include "../custom-loading/CustomLoading.cpp"
#include "Cutscene.h"
#endif

#ifndef SCRIPT_ENGINE_TEST
namespace Menu {
static double clockMillis();
static void levelReloaded();
static void worldEnded();
}
#endif
namespace ScriptEngine {
static LONG started;
static bool active;
static ScriptCore::Engine engine;
static CRITICAL_SECTION lock;
static std::wstring level;
static void* tickWorld;
static unsigned lastClock;
static bool clockKnown;
static bool reloadHeld;
struct Guard { Guard() { EnterCriticalSection(&lock); } ~Guard() { LeaveCriticalSection(&lock); } };

static std::string utf8(const std::wstring& text) {
    if(text.empty())return {};
    const int n=WideCharToMultiByte(CP_UTF8,0,text.data(),static_cast<int>(text.size()),nullptr,0,nullptr,nullptr);
    std::string out(n>0?n:0,'\0');
    if(n>0)WideCharToMultiByte(CP_UTF8,0,text.data(),static_cast<int>(text.size()),out.data(),n,nullptr,nullptr);
    return out;
}
static std::wstring wide(const std::string& text) {
    if(text.empty())return {};
    const int n=MultiByteToWideChar(CP_UTF8,0,text.data(),static_cast<int>(text.size()),nullptr,0);
    std::wstring out(n>0?n:0,L'\0');
    if(n>0)MultiByteToWideChar(CP_UTF8,0,text.data(),static_cast<int>(text.size()),out.data(),n);
    return out;
}
#ifdef SCRIPT_ENGINE_TEST
static std::vector<std::string> testLog;
static void log(const std::string& text) { testLog.push_back(text); }
#else
static void (*logSink)(const std::string&);      // the in-game console shows the log too
static void log(const std::string& text) { ModLog::write("ScriptEngine",(text+"\r\n").c_str()); if(logSink)logSink(text); }
#endif
static const size_t scriptLimit=4u*1024u*1024u;
// Mod files (scripts/, dialogs/, cursor/) are read from data\modloader.bnd only.
static bool readScript(const std::string& relative,std::string& out) {
    // mods/<name>/scripts/... replaces scripts/... (last mod wins); mods/<name>/gamedata/<level>/script.lua replaces <level>/script.lua.
    // init.lua is not replaced: every mod's own init.lua runs after the main one (mods/list.txt names the mods).
#ifndef SCRIPT_ENGINE_TEST
    if(relative=="mods/list.txt") {
        out.clear();
        for(const auto& m:ModOverlay::modNames())out+=m+"\n";
        return true;
    }
    {
        std::vector<BYTE> bytes;
        const bool script=relative.compare(0,8,"scripts/")==0&&relative!="scripts/init.lua";
        const size_t slash=relative.find('/');
        const bool levelScript=slash!=std::string::npos&&relative.compare(slash,std::string::npos,"/script.lua")==0&&relative.compare(0,8,"scripts/")!=0;
        if((script&&ModOverlay::read("scripts",relative.c_str()+8,bytes))||(levelScript&&ModOverlay::read("gamedata",relative.c_str(),bytes))) {
            out.assign(bytes.begin(),bytes.end());
            return true;
        }
    }
#endif
    std::wstring name=wide(relative);
    for(auto& c:name)if(c==L'/')c=L'\\';
    const auto archive=ModResources::root();
    if(archive.empty()||!ModStorage::isFile(archive)||!ModResources::exists(archive,name))return false;
    const auto bytes=ModResources::read(archive,name,scriptLimit);
    out.assign(bytes.begin(),bytes.end());
    return true;
}// A file of the game's own data archive (data\gamedata.bnd), where the stock dialogs live.
static bool readGameData(const std::string& relative,std::string& out) {
    std::wstring name=wide(relative);
    for(auto& c:name)if(c==L'/')c=L'\\';
    const auto data=ModStorage::dataRoot();
    if(data.empty())return false;
    const auto archive=data+L"\\gamedata.bnd";
    if(!ModStorage::isFile(archive))return false;
    const auto bytes=ModResources::read(archive,name,scriptLimit);
    out.assign(bytes.begin(),bytes.end());
    return !out.empty();
}
// A picture of the game's own graphics archive (data\gfxdata.bnd), e.g. "gui/cursor/my.tga".
static bool readGfxData(const std::string& relative,std::string& out) {
    std::wstring name=wide(relative);
    for(auto& c:name)if(c==L'/')c=L'\\';
    const auto data=ModStorage::dataRoot();
    if(data.empty())return false;
    const auto archive=data+L"\\gfxdata.bnd";
    if(!ModStorage::isFile(archive))return false;
    const auto bytes=ModResources::read(archive,name,scriptLimit);
    out.assign(bytes.begin(),bytes.end());
    return !out.empty();
}
static std::wstring storeFile() {
    const auto folder=ModStorage::instance(L"scripts");
    return folder.empty()?L"":folder+L"\\store.lua";
}
static bool loadStore(std::string& out) {
    const auto file=storeFile();
    if(file.empty()||!ModStorage::isFile(file))return false;
    const auto slash=file.find_last_of(L'\\');
    const auto bytes=ModResources::read(file.substr(0,slash),file.substr(slash+1),ScriptCore::StoreByteLimit);
    out.assign(bytes.begin(),bytes.end());
    return !out.empty();
}
static bool saveStore(const std::string& text) {
    if(text.size()>ScriptCore::StoreByteLimit)return false;
    const auto file=storeFile();
    if(file.empty()||!ModStorage::ensureDirectory(ModStorage::directory(file)))return false;
    const auto temporary=file+L".tmp";
    HANDLE handle=CreateFileW(ModStorage::nativePath(temporary).c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(handle==INVALID_HANDLE_VALUE)return false;
    DWORD written=0;
    bool ok=WriteFile(handle,text.data(),static_cast<DWORD>(text.size()),&written,nullptr)&&written==text.size()&&FlushFileBuffers(handle);
    CloseHandle(handle);
    if(ok)ok=MoveFileExW(ModStorage::nativePath(temporary).c_str(),ModStorage::nativePath(file).c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=FALSE;
    if(!ok)DeleteFileW(ModStorage::nativePath(temporary).c_str());
    return ok;
}
#ifndef SCRIPT_ENGINE_TEST
static ScriptCore::Value hostCommand(const std::string& name,const std::vector<ScriptCore::Value>& args);
#endif
static bool boot() {
    ScriptCore::Host host;
#ifndef SCRIPT_ENGINE_TEST
    host.command=&hostCommand;
#endif
    host.read=&readScript;host.log=&log;host.loadStore=&loadStore;host.saveStore=&saveStore;host.build=84;
    if(!engine.start(host))return false;
    ScriptActionDefs::clear();          // init.lua declares them again
    ScriptSpriteDefs::clear();
#ifndef SCRIPT_ENGINE_TEST
    // init.lua may schedule a relative UI timer before the first frame of a new VM.
    engine.frame(Menu::clockMillis());
#endif
    bool found=false;
    engine.init(&found);
    log(found?"Loaded scripts/init.lua.":"No scripts/init.lua; waiting for level scripts.");
    if(const size_t n=ScriptActionDefs::count())log(std::to_string(n)+" scripted action(s) declared; they reach objects.xml when a level loads.");
    return true;
}
// gfx.define from Lua: texts level, name, gfx, room, anims ("name:type:f,f;..."); numbers x, y, layer, region flag, rx, ry, rw, rh.
inline ScriptCore::Value defineSprite(const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    std::wstring texts[5];size_t t=0;double n[8]{};size_t k=0;
    for(const auto& arg:args) {
        if(arg.type==Value::Text&&t<5)texts[t++]=wide(arg.text);
        else if(arg.type==Value::Number&&k<8)n[k++]=arg.number;
    }
    ScriptSpriteDefs::Def d;
    d.level=texts[0];d.name=texts[1];d.gfx=texts[2];d.room=texts[3];
    d.x=static_cast<int>(n[0]);d.y=static_cast<int>(n[1]);d.layer=static_cast<int>(n[2]);
    d.region=n[3]!=0;d.rx=static_cast<int>(n[4]);d.ry=static_cast<int>(n[5]);d.rw=static_cast<int>(n[6]);d.rh=static_cast<int>(n[7]);
    for(size_t from=0;from<=texts[4].size()&&!texts[4].empty();) {
        size_t end=texts[4].find(L';',from);if(end==std::wstring::npos)end=texts[4].size();
        const std::wstring item=texts[4].substr(from,end-from);
        const size_t c1=item.find(L':'),c2=c1==std::wstring::npos?c1:item.find(L':',c1+1);
        if(c2!=std::wstring::npos) {
            ScriptSpriteDefs::Animation a;a.name=item.substr(0,c1);a.type=item.substr(c1+1,c2-c1-1);
            for(size_t p=c2+1;p<=item.size();) { size_t q=item.find(L',',p);if(q==std::wstring::npos)q=item.size();a.frames.push_back(item.substr(p,q-p));p=q+1; }
            d.animations.push_back(a);
        }
        from=end+1;
    }
    std::string problem;
    if(ScriptSpriteDefs::add(d,problem))return Value(true);
    log("gfx.define '"+utf8(d.name)+"': "+problem);
    return Value(false);
}
// object.borrow from Lua: texts level, from level, from name, name, room; number layer (-1 = as in its level).
inline ScriptCore::Value borrowObject(const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    std::wstring texts[5];size_t t=0;double layer=-1;
    for(const auto& arg:args) {
        if(arg.type==Value::Text&&t<5)texts[t++]=wide(arg.text);
        else if(arg.type==Value::Number)layer=arg.number;
    }
    ScriptSpriteDefs::Borrow b;
    b.level=texts[0];b.fromLevel=texts[1];b.fromName=texts[2];b.name=texts[3];b.room=texts[4];b.layer=static_cast<int>(layer);
    std::string problem;
    if(ScriptSpriteDefs::borrow(b,problem))return Value(true);
    log("object.borrow '"+utf8(b.fromLevel)+":"+utf8(b.fromName)+"': "+problem);
    return Value(false);
}
// door.define from Lua: texts level, from, to, gfx; numbers layer, x, y, bx, by, costs.
inline ScriptCore::Value defineDoor(const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    std::wstring texts[4];size_t t=0;double n[6]={1,0,0,0,0,1000};size_t u=0;
    for(const auto& arg:args) {
        if(arg.type==Value::Text&&t<4)texts[t++]=wide(arg.text);
        else if(arg.type==Value::Number&&u<6)n[u++]=arg.number;
    }
    ScriptSpriteDefs::Door d;
    d.level=texts[0];d.from=texts[1];d.to=texts[2];d.gfx=texts[3];
    d.layer=static_cast<int>(n[0]);d.x=static_cast<int>(n[1]);d.y=static_cast<int>(n[2]);d.bx=static_cast<int>(n[3]);d.by=static_cast<int>(n[4]);d.costs=static_cast<int>(n[5]);
    std::string problem;
    if(ScriptSpriteDefs::door(d,problem))return Value(true);
    log("door.define '"+utf8(d.from)+"/"+utf8(d.to)+"': "+problem);
    return Value(false);
}
// xml.attribute from Lua: texts tag, name.
inline ScriptCore::Value defineXmlAttribute(const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    if(args.size()<2||args[0].type!=Value::Text||args[1].type!=Value::Text)return Value(false);
    ScriptSpriteDefs::XmlRule r;r.tag=wide(args[0].text);r.name=wide(args[1].text);
    std::string problem;
    if(ScriptSpriteDefs::xmlRule(r,problem))return Value(true);
    log("xml.attribute '"+utf8(r.name)+"': "+problem);
    return Value(false);
}
// actor.define from Lua: texts level, name, room; numbers layer, x, y.
inline ScriptCore::Value defineActor(const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    std::wstring texts[3];size_t t=0;double n[3]={4,0,0};size_t u=0;
    for(const auto& arg:args) {
        if(arg.type==Value::Text&&t<3)texts[t++]=wide(arg.text);
        else if(arg.type==Value::Number&&u<3)n[u++]=arg.number;
    }
    ScriptSpriteDefs::Actor a;
    a.level=texts[0];a.name=texts[1];a.room=texts[2];a.layer=static_cast<int>(n[0]);a.x=static_cast<int>(n[1]);a.y=static_cast<int>(n[2]);
    std::string problem;
    if(ScriptSpriteDefs::actor(a,problem))return Value(true);
    log("actor.define '"+utf8(a.name)+"': "+problem);
    return Value(false);
}
// action.define from Lua: texts object, name, actor, level, anim, next, objanim, objnext, time, attrs; number noise; bool click.
inline ScriptCore::Value defineAction(const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    std::wstring texts[10];size_t t=0;int noise=0;bool click=false;
    for(const auto& arg:args) {
        if(arg.type==Value::Text&&t<10)texts[t++]=wide(arg.text);
        else if(arg.type==Value::Number)noise=static_cast<int>(arg.number);
        else if(arg.type==Value::Bool)click=arg.flag;
    }
    ScriptActionDefs::Def d;
    d.object=texts[0];d.name=texts[1];d.actor=texts[2];d.level=texts[3];d.anim=texts[4];d.next=texts[5];
    d.objAnim=texts[6];d.objNext=texts[7];d.time=texts[8];d.extra=texts[9];d.noise=noise;d.click=click;
    std::string problem;
    if(ScriptActionDefs::add(d,problem))return Value(true);
    log("action.define '"+utf8(d.name)+"' on '"+utf8(d.object)+"': "+problem);
    return Value(false);
}
static void endLevel() {
    tickWorld=nullptr;clockKnown=false;
    if(level.empty())return;
#ifndef SCRIPT_ENGINE_TEST
    SecondNeighbor::ScriptActors::NoWorld noWorld;
#endif
    engine.levelEnd();
    level.clear();
#ifndef SCRIPT_ENGINE_TEST
    Menu::worldEnded();
#endif
}
static void startLevel(const std::wstring& name) {
    if(!ModStorage::levelName(name)) { endLevel(); return; }
    level=name;
    const int found=engine.levelStart(utf8(name));
    char line[160];sprintf_s(line,"Level %ls: %d script file(s).",name.c_str(),found<0?0:found);
    log(line);
#ifndef SCRIPT_ENGINE_TEST
    Cutscenes::levelStarted(name);
#endif
}
static void reload() {
    log("Reloading all scripts.");
    const auto current=level;
    // Do not discard unsaved data or reload against an archive held by old callbacks.
    if(engine.running()&&!engine.flush()) { log("Reload postponed: the script profile could not be saved."); return; }
    if(engine.running()) {
        engine.emit("cutscene_cancel");
        engine.levelEnd();
        if(!engine.flush()) {
            log("Reload postponed: level cleanup could not save the script profile.");
            if(!current.empty()) {
                // The old VM still owns the dirty store; reconstruct its level scope.
                (void)engine.levelStart(utf8(current));
#ifndef SCRIPT_ENGINE_TEST
                Menu::levelReloaded();
#endif
            }
            return;
        }
        engine.stop();
    }
#ifndef SCRIPT_ENGINE_TEST
    ModOverlay::invalidate();
#endif
    if(!boot()) { log("Reload failed; scripts are off."); return; }
    if(!current.empty()) {
        startLevel(current);
#ifndef SCRIPT_ENGINE_TEST
        Menu::levelReloaded();
#endif
    }
}
// Ctrl+F5 while the game window is in front reloads every script.
static void pollReload() {
    const bool held=(GetAsyncKeyState(VK_CONTROL)&0x8000)&&(GetAsyncKeyState(VK_F5)&0x8000);
    if(held&&!reloadHeld) {
        DWORD process=0;GetWindowThreadProcessId(GetForegroundWindow(),&process);
        if(process==GetCurrentProcessId())reload();
    }
    reloadHeld=held;
}
}

#ifndef SCRIPT_ENGINE_TEST
#include "MenuHost.h"
#include "Console.h"
namespace ScriptEngine {
static ScriptCore::Value hostCommand(const std::string& name,const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    if(name=="action_define")return defineAction(args);
    if(name=="gfx_define")return defineSprite(args);
    if(name=="gfx_borrow")return borrowObject(args);
    if(name=="door_define")return defineDoor(args);
    if(name=="gfx_actor")return defineActor(args);
    if(name=="xml_attribute")return defineXmlAttribute(args);
    if(name=="gamedata_read") {        // a text file of the game data (a mod archive may replace it): level_peep/anims.xml
        std::string file=args.size()&&args[0].type==ScriptCore::Value::Text?args[0].text:std::string();
        if(!ScriptCore::safePath(file))return ScriptCore::Value();
        std::vector<BYTE> bytes;std::string text;
#ifndef SCRIPT_ENGINE_TEST
        if(ModOverlay::read("gamedata",file.c_str(),bytes))text.assign(bytes.begin(),bytes.end());
        else
#endif
        if(!readGameData(file,text))return ScriptCore::Value();
        return ScriptCore::Value(text);
    }
    if(name=="xml_seen")return ScriptCore::Value(utf8(ScriptSpriteDefs::seenText(args.size()&&args[0].type==ScriptCore::Value::Text?wide(args[0].text):std::wstring())));
    if(!name.compare(0,9,"cutscene_"))return Cutscenes::command(name,args);
    if(!name.compare(0,8,"console_"))return Console::command(name,args);
    if(!name.compare(0,6,"input_"))return Console::inputCommand(name,args);
    if(!name.compare(0,7,"effect_")) {
        // Object effects are drawn by Layers99mod.dll inside its layer pass.
        using Set=int(__cdecl*)(const wchar_t*,const float*,const char*);
        using Clear=int(__cdecl*)(const wchar_t*);
        static Set set;static Clear clear;static bool looked;
        static std::set<std::string> told;
        if(!looked) {
            looked=true;
            if(HMODULE module=GetModuleHandleW(L"Layers99mod.dll")) {
                set=reinterpret_cast<Set>(GetProcAddress(module,"Layers99EffectSet"));
                clear=reinterpret_cast<Clear>(GetProcAddress(module,"Layers99EffectClear"));
            }
        }
        if(!set||!clear) { if(told.insert("dll").second)log("object.effect needs Layers99mod.dll with effect support."); return Value(false); }
        if(name=="effect_clear") {
            const std::wstring who=!args.empty()&&args[0].type==Value::Text?wide(args[0].text):L"";
            return Value(clear(who.empty()?nullptr:who.c_str())==1);
        }
        if(name=="effect_transform") {             // name, sx, sy, rot, flipx, flipy, hasPivot, px, py
            using Xf=int(__cdecl*)(const wchar_t*,const float*);
            static Xf transform;
            if(!transform)if(HMODULE module=GetModuleHandleW(L"Layers99mod.dll"))transform=reinterpret_cast<Xf>(GetProcAddress(module,"Layers99EffectTransform"));
            if(!transform||args.empty()||args[0].type!=Value::Text) { if(told.insert("xf").second)log("object.transform needs Layers99mod.dll with flip/scale/rotation support."); return Value(false); }
            auto num=[&](size_t i,double d) { return i<args.size()&&args[i].type==Value::Number?static_cast<float>(args[i].number):static_cast<float>(d); };
            const float v[8]={num(1,1),num(2,1),num(3,0),num(4,0),num(5,0),num(7,0),num(8,0),num(6,0)};
            const int result=transform(wide(args[0].text).c_str(),v);
            if(result==-1&&told.insert("path").second)log("object.transform: the drawing path is off (Layers99 and WindowAlphaFix must both be active).");
            return Value(result==1);
        }
        if(name=="effect_crop") {                  // name, kind, a b c d, invert
            using Crop=int(__cdecl*)(const wchar_t*,int,float,float,float,float,int);
            static Crop crop;
            if(!crop)if(HMODULE module=GetModuleHandleW(L"Layers99mod.dll"))crop=reinterpret_cast<Crop>(GetProcAddress(module,"Layers99EffectCrop"));
            if(!crop||args.size()<7||args[0].type!=Value::Text)return Value(false);
            float v[4];
            for(int i=0;i<4;++i)v[i]=args[2+i].type==Value::Number?static_cast<float>(args[2+i].number):0.0f;
            const int result=crop(wide(args[0].text).c_str(),args[1].type==Value::Number?static_cast<int>(args[1].number):0,v[0],v[1],v[2],v[3],args[6].type==Value::Bool&&args[6].flag?1:0);
            if(result==-1&&told.insert("path").second)log("object.crop: the drawing path is off (Layers99 and WindowAlphaFix must both be active).");
            return Value(result==1);
        }
        if(name=="effect_set") {                   // name, alpha, mul r g b a, add r g b, blend
            if(args.size()<10||args[0].type!=Value::Text)return Value(false);
            float values[8];
            for(int i=0;i<8;++i)values[i]=args[1+i].type==Value::Number?static_cast<float>(args[1+i].number):-1.0f;
            const std::string blend=args[9].type==Value::Text?args[9].text:"normal";
            const int result=set(wide(args[0].text).c_str(),values,blend.c_str());
            if(result==-1&&told.insert("path").second)log("object.effect: the drawing path is off (Layers99 and WindowAlphaFix must both be active).");
            return Value(result==1);
        }
        return Value(false);
    }
    if(name.compare(0,6,"actor_")&&name.compare(0,7,"object_")&&name!="action_info"&&name!="behavior_info"&&name!="action_get"&&name!="action_set"&&name!="world_music"&&name.compare(0,6,"level_")&&name.compare(0,6,"score_")&&name.compare(0,5,"goal_"))return Menu::command(name,args);   // menu_, game_, cursor_
    // Actors live in the same DLL (second-neighbor/).
    static bool told;
    auto call=&SecondNeighborScript;
    std::wstring texts[3];double numbers[2]{};int flag=0;size_t textCount=0,numberCount=0;
    for(const auto& arg:args) {
        if(arg.type==Value::Text&&textCount<3)texts[textCount++]=wide(arg.text);
        else if(arg.type==Value::Number&&numberCount<2)numbers[numberCount++]=arg.number;
        else if(arg.type==Value::Bool)flag=arg.flag?1:0;
    }
    double number=0;static wchar_t text[8192];text[0]=0;   // attribute lists can be long; one Lua thread uses it
    const int result=call(name.c_str(),texts[0].c_str(),texts[1].c_str(),texts[2].c_str(),numbers[0],numbers[1],flag,&number,text,_countof(text));
    static std::set<std::string> reported;
    if(result==-1&&reported.insert("live").second)
        log("actor/object functions work only from level code (ticks, timers, level events), not from menu events or init.lua. Use after(0, ...) to get there.");
    if(result==-2&&reported.insert(name+"|"+utf8(texts[0])).second)
        log(name+": '"+utf8(texts[0])+"' is not an actor of this level.");
    if(result==2)return text[0]?Value(utf8(text)):Value();
    if(result==3)return Value(number);
    if(result<0)return Value();
    return Value(result==1);
}
}
#endif

extern "C" __declspec(dllexport) unsigned __cdecl ScriptEngineVersion() { return ScriptEngine::active?1u:0u; }
// End before setup changes the native World; no Lua callback may operate on the next World.
extern "C" __declspec(dllexport) void __cdecl ScriptEngineLevelEnd() {
    using namespace ScriptEngine;
    if(!active)return;
    Guard guard;
    endLevel();
}
// A level is being set up. Called once per level run by the forwarding mod.
extern "C" __declspec(dllexport) void __cdecl ScriptEngineLevelStart(void* world,const wchar_t* name) {
    using namespace ScriptEngine;
    if(!active||!name)return;
    Guard guard;
    tickWorld=world;clockKnown=false;
#ifndef SCRIPT_ENGINE_TEST
    Menu::levelStarted();
#endif
    startLevel(name);
}
// Called with the level's own clock whenever an actor updates. Scripts get one
// tick per clock step, so wait(48) lasts as long as time="48" in the game XML.
// A jump (load, long pause) is capped instead of replayed.
extern "C" __declspec(dllexport) void __cdecl ScriptEngineClock(void* world,unsigned clock) {
    using namespace ScriptEngine;
    if(!active||!world||world!=tickWorld)return;
    Guard guard;
    if(!clockKnown||clock<lastClock) { clockKnown=true;lastClock=clock;return; }
    if(clock==lastClock)return;
    unsigned steps=clock-lastClock;
    if(steps>16)steps=16;
    lastClock=clock;
#ifndef SCRIPT_ENGINE_TEST
    try { Menu::flush(); } catch(const std::bad_alloc&) {}
#endif
    pollReload();
#ifndef SCRIPT_ENGINE_TEST
    try { Console::levelTick(); } catch(const std::bad_alloc&) {}
#endif
    while(steps--)engine.tick();
}
// Raises a script event with up to two text arguments and a number.
// Returns 1 when a handler answered false (the caller may treat it as "cancel").
extern "C" __declspec(dllexport) int __cdecl ScriptEngineEmit(const char* event,const wchar_t* first,const wchar_t* second,double number) {
    using namespace ScriptEngine;
    if(!active||!event)return 0;
    Guard guard;
    std::vector<ScriptCore::Value> args;
    args.emplace_back(first?utf8(first):std::string());
    args.emplace_back(second?utf8(second):std::string());
    args.emplace_back(number);
    const auto result=engine.emit(event,args);
    return result.type==ScriptCore::Value::Bool&&!result.flag?1:0;
}
// Same as ScriptEngineEmit with three text arguments.
extern "C" __declspec(dllexport) int __cdecl ScriptEngineEmit3(const char* event,const wchar_t* first,const wchar_t* second,const wchar_t* third,double number) {
    using namespace ScriptEngine;
    if(!active||!event)return 0;
    Guard guard;
    std::vector<ScriptCore::Value> args;
    args.emplace_back(first?utf8(first):std::string());
    args.emplace_back(second?utf8(second):std::string());
    args.emplace_back(third?utf8(third):std::string());
    args.emplace_back(number);
    const auto result=engine.emit(event,args);
    return result.type==ScriptCore::Value::Bool&&!result.flag?1:0;
}
// Scripted actions for an objects.xml in folder (see ScriptActionDefs::records).
// Copies at most capacity-1 characters plus a terminator; returns the length
// the full text needs including the terminator. Safe from any thread.
extern "C" __declspec(dllexport) unsigned __cdecl ScriptEngineActions(const wchar_t* folder,wchar_t* out,unsigned capacity) {
    using namespace ScriptEngine;
    if(!active)return 0;
    try {
        const std::wstring text=ScriptActionDefs::records(folder?folder:L"");
        // Asked first for the size (out == null), then for the text only when something applies.
        // Report on the first call, so a wrong folder or level name is visible in the log.
        if(!out) if(const size_t total=ScriptActionDefs::count()) {
            size_t lines=0; for(wchar_t c:text)if(c==L'\n')++lines;
            log("objects.xml in '"+utf8(folder?folder:L"")+"': "+std::to_string(lines)+" of "+std::to_string(total)+" scripted action(s) apply.");
        }
        if(out&&capacity) {
            const size_t n=text.size()<capacity?text.size():capacity-1;
            text.copy(out,n);out[n]=0;
        }
        return static_cast<unsigned>(text.size()+1);
    } catch(const std::bad_alloc&) { return 0; }
}
// Script sprites for a level folder (see ScriptSpriteDefs::records), same contract as ScriptEngineActions.
extern "C" __declspec(dllexport) unsigned __cdecl ScriptEngineSprites(const wchar_t* folder,wchar_t* out,unsigned capacity) {
    using namespace ScriptEngine;
    if(!active)return 0;
    try {
        const std::wstring text=ScriptSpriteDefs::records(folder?folder:L"");
        if(out&&capacity) {
            const size_t n=text.size()<capacity?text.size():capacity-1;
            text.copy(out,n);out[n]=0;
        }
        return static_cast<unsigned>(text.size()+1);
    } catch(const std::bad_alloc&) { return 0; }
}
// What the level loader found for xml.attribute (folder, "level"|"objects", lines).
extern "C" __declspec(dllexport) void __cdecl ScriptEngineXmlSeen(const wchar_t* folder,const wchar_t* file,const wchar_t* lines) {
    if(!folder||!file||!lines)return;
    try { ScriptSpriteDefs::seenSet(folder,file,lines); } catch(const std::bad_alloc&) {}
}
extern "C" __declspec(dllexport) void __cdecl ScriptEngineReload() {
    using namespace ScriptEngine;
    if(!active)return;
    Guard guard;
    reload();
}
extern "C" __declspec(dllexport) void __cdecl ModInit() {
    using namespace ScriptEngine;
    if(InterlockedCompareExchange(&started,1,0))return;
#ifndef SCRIPT_ENGINE_TEST
    if(HostGuard::exeBuild(HostGuard::path(nullptr))!=HostGuard::Build::B84) {
        ModLog::write("ScriptEngine","REFUSED: scripts need the Build 84 executable.\r\n"); return;
    }
#endif
    HMODULE pinned;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&ModInit),&pinned)) {
        ModLog::write("ScriptEngine","REFUSED: cannot pin mod.\r\n"); return;
    }
#ifndef SCRIPT_ENGINE_TEST
    SecondNeighborInit();     // before the game builds its XML loader; its own start-up is slow on a busy machine
#endif
    InitializeCriticalSection(&lock);
    Guard guard;
    if(!boot()) { ModLog::write("ScriptEngine","REFUSED: cannot start Lua.\r\n"); return; }
    active=true;
    ModLog::write("ScriptEngine","ACTIVE: Lua 5.4 scripts from modloader.bnd only (scripts/, dialogs/, cursor/); Ctrl+F5 reloads.\r\n");
#ifndef SCRIPT_ENGINE_TEST
    HMODULE graphics=GetModuleHandleW(L"GFXEngine.dll");
    if(HostGuard::engineBuild(graphics,HostGuard::Build::B84)!=HostGuard::Build::B84)
        ModLog::write("ScriptEngine","Menu pages are off: GFXEngine.dll is not the supported Build 84 file.\r\n");
    else if(Menu::exe=reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr)),Menu::install(reinterpret_cast<BYTE*>(graphics)))
        { ModLog::write("ScriptEngine","Menu pages are on: dialogs\\*.xml from gamedata.bnd or modloader.bnd, menu.open/close/on.\r\n"); Console::install(); }
    else ModLog::write("ScriptEngine","Menu pages are off: hook locations are unavailable.\r\n");
    if(GetModuleHandleW(L"CustomLoadingmod.dll")||GetModuleHandleW(L"Cutscenesmod.dll"))
        ModLog::write("ScriptEngine","Per-level loading/music/cutscenes are built in: remove CustomLoadingmod.dll and Cutscenesmod.dll from bin.\r\n");
    else if(CustomLoading::startup()) {
        Cutscenes::install([](std::string& xml) { return Menu::dialogXml("dialogs/cutscenes.xml",xml); });
        Menu::clickHook=&Cutscenes::menuClicked;
        Cutscenes::startScene=[](const std::string& name,const std::string& file,bool live,bool skippable) {
            Guard guard;
            try {
                const auto answer=engine.emit("cutscene_scene",{ScriptCore::Value(name),ScriptCore::Value(file),ScriptCore::Value(live),ScriptCore::Value(skippable)});
                return answer.type==ScriptCore::Value::Bool&&answer.flag;
            } catch(...) { return false; }
        };
    }
#endif
}
#ifndef SCRIPT_ENGINE_TEST
BOOL WINAPI DllMain(HINSTANCE module,DWORD reason,LPVOID) {
    if(reason==DLL_PROCESS_ATTACH)DisableThreadLibraryCalls(module);
    return TRUE;
}
#endif

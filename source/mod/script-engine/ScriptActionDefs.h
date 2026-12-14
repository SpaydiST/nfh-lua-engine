#pragma once
// Scripted object actions. init.lua declares them with action.define; the
// list is kept here as plain C++ data, and SecondNeighbormod.dll pulls it
// (export ScriptEngineActions) while the game reads a level's objects.xml,
// then writes ordinary <action> elements into that text. No Lua runs on the
// file-loading path.
#include <mutex>
#include <string>
#include <vector>

namespace ScriptActionDefs {
struct Def {
    std::wstring object,name,actor,level,anim,next,objAnim,objNext,time;
    std::wstring extra;          // own attributes "key=value|key=value"
    int noise=0;
    bool click=false;
};
inline std::mutex guard;
inline std::vector<Def> defs;
constexpr size_t limit=512;

// Names of objects, actors, levels and animations: letters, digits, _ / . -
inline bool ident(const std::wstring& s,bool optional) {
    if(s.empty())return optional;
    if(s.size()>64)return false;
    for(wchar_t c:s)if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||(c>=L'0'&&c<=L'9')||c==L'_'||c==L'/'||c==L'.'||c==L'-'))return false;
    return true;
}
inline bool timeText(const std::wstring& s) {
    if(s==L"auto")return true;
    if(s.empty()||s.size()>6)return false;
    for(wchar_t c:s)if(c<L'0'||c>L'9')return false;
    return s!=L"0"&&s[0]!=L'0';
}
// Own attributes: key=value pairs joined by |. Keys are XML names that the
// action does not already have; values are plain printable text.
inline bool extraText(const std::wstring& s) {
    if(s.empty())return true;
    if(s.size()>2048)return false;
    size_t count=0,at=0;
    static const wchar_t* stock[]={L"name",L"actor",L"actoranim",L"actornextanim",L"objanim",L"objnextanim",L"time",L"noise"};
    std::vector<std::wstring> keys;
    while(at<=s.size()) {
        size_t end=s.find(L'|',at); if(end==std::wstring::npos)end=s.size();
        const std::wstring pair=s.substr(at,end-at);
        const size_t eq=pair.find(L'=');
        if(eq==std::wstring::npos||eq==0||eq>32||pair.size()-eq-1>128||++count>16)return false;
        const std::wstring key=pair.substr(0,eq),value=pair.substr(eq+1);
        for(size_t i=0;i<key.size();++i) { const wchar_t c=key[i]; if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||c==L'_'||(i&&c>=L'0'&&c<=L'9')))return false; }
        for(const wchar_t* k:stock)if(key==k)return false;
        for(const auto& k:keys)if(k==key)return false;
        keys.push_back(key);
        for(wchar_t c:value)if(c<0x20||c>0x7e||c==L'"'||c==L'<'||c==L'>'||c==L'&'||c==L'|'||c==L'=')return false;
        at=end+1;
    }
    return true;
}
inline bool same(const std::wstring& a,const std::wstring& b) {
    if(a.size()!=b.size())return false;
    for(size_t i=0;i<a.size();++i) {
        wchar_t x=a[i],y=b[i];
        if(x>=L'A'&&x<=L'Z')x+=32;
        if(y>=L'A'&&y<=L'Z')y+=32;
        if(x!=y)return false;
    }
    return true;
}
// Adds or replaces (same level, object, name and actor). problem is set on refusal.
inline bool add(const Def& d,std::string& problem) {
    if(!ident(d.object,false)) { problem="object must be a name of letters, digits, _ / . -"; return false; }
    if(!ident(d.name,false)) { problem="name must be a name of letters, digits, _ / . -"; return false; }
    if(!ident(d.actor,false)) { problem="actor must be a name of letters, digits, _ / . -"; return false; }
    if(!ident(d.level,true)||!ident(d.anim,true)||!ident(d.next,true)||!ident(d.objAnim,true)||!ident(d.objNext,true)) {
        problem="level and animation names must be letters, digits, _ / . -"; return false;
    }
    if(!timeText(d.time)) { problem="time must be \"auto\" or a whole number of ticks 1..999999"; return false; }
    if(d.noise<0||d.noise>1000) { problem="noise must be 0..1000"; return false; }
    if(!extraText(d.extra)) { problem="attrs: up to 16 names (letters, digits, _) with plain text values, not the action's own attributes"; return false; }
    if(d.click&&d.name!=L"use") { problem="click = true needs name = \"use\" (the game only clicks use)"; return false; }
    std::lock_guard<std::mutex> lock(guard);
    for(auto& old:defs)if(same(old.level,d.level)&&old.object==d.object&&old.name==d.name&&old.actor==d.actor) { old=d; return true; }
    if(defs.size()>=limit) { problem="too many actions (512)"; return false; }
    defs.push_back(d);
    return true;
}
inline void clear() { std::lock_guard<std::mutex> lock(guard); defs.clear(); }
inline size_t count() { std::lock_guard<std::mutex> lock(guard); return defs.size(); }
// One line per action for an objects.xml in the given folder ("level_peep",
// "generic"): object, name, actor, anim, next, objanim, objnext, time, noise,
// click, own attributes separated by tabs. Actions without a level match every folder.
inline std::wstring records(const std::wstring& folder) {
    std::lock_guard<std::mutex> lock(guard);
    std::wstring out;
    for(const auto& d:defs) {
        if(!d.level.empty()&&!same(d.level,folder))continue;
        for(const std::wstring* part:{&d.object,&d.name,&d.actor,&d.anim,&d.next,&d.objAnim,&d.objNext,&d.time}) { out+=*part; out.push_back(L'\t'); }
        out+=std::to_wstring(d.noise);
        out+=d.click?L"\t1\t":L"\t0\t";
        out+=d.extra;
        out.push_back(L'\n');
    }
    return out;
}
}

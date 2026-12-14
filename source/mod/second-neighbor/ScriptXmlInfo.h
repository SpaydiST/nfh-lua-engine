#pragma once
// XML attributes for scripts. The game's own parser ignores attributes it does
// not know (checked with the real Loader.dll in the native fixture), so a mod
// can write its own ones and scripts read them here:
//   objects.xml  <object name=O><action name=N actor=A ... smoke_time="48"/>
//                actions may send a behavior: behavior=B behavioractor=A2
//   trigger.xml  <actor name=A><behavior name=B anim="fear1">
//                    <trigger object=O ... anim="fear3"/>
// Recorded as the game reads the files (before other mods rewrite behavior
// names); a later load of the same key replaces the earlier one.
#include <map>
#include <mutex>
#include <string>
#include <type_traits>
#include <vector>

namespace ScriptXmlInfo {
namespace Xml=SecondNeighborXml;
using Pairs=std::vector<std::pair<std::wstring,std::wstring>>;
struct ActionBehavior { std::wstring object,action,behavior,target; Pairs attributes; };
struct Store {
    std::map<std::wstring,Pairs> actions;      // object|actor|action
    std::vector<ActionBehavior> sends;         // actions with behavior="..."
    std::map<std::wstring,Pairs> behaviors;    // actor|behavior
    std::map<std::wstring,Pairs> triggers;     // actor|behavior|object
};
static std::mutex guard;
static Store store;

template<class C> static std::wstring wide(const Xml::Text<C>& s,size_t begin,size_t end) {
    std::wstring raw;
    for(size_t i=begin;i<end;++i)raw.push_back(static_cast<wchar_t>(static_cast<std::make_unsigned_t<C>>(s[i])));
    std::wstring out;
    for(size_t i=0;i<raw.size();) {
        if(raw[i]==L'&') {
            static const std::pair<const wchar_t*,wchar_t> names[]={{L"&amp;",L'&'},{L"&lt;",L'<'},{L"&gt;",L'>'},{L"&quot;",L'"'},{L"&apos;",L'\''}};
            bool done=false;
            for(const auto& n:names) { const size_t len=wcslen(n.first); if(!raw.compare(i,len,n.first)) { out.push_back(n.second);i+=len;done=true;break; } }
            if(done)continue;
        }
        out.push_back(raw[i++]);
    }
    return out;
}
template<class C> static Pairs pairs(const Xml::Text<C>& s,const Xml::Node& n) {
    Pairs out;
    for(const auto& a:n.attributes)out.emplace_back(wide(s,a.name,a.nameEnd),wide(s,a.value,a.valueEnd));
    return out;
}
static const std::wstring* find(const Pairs& p,const wchar_t* key) {
    for(const auto& kv:p)if(kv.first==key)return &kv.second;
    return nullptr;
}
static std::wstring get(const Pairs& p,const wchar_t* key) { const auto* v=find(p,key); return v?*v:std::wstring(); }

// objects.xml: every <action> of a top-level object, door or actor.
template<class C> static void scanObjects(const Xml::Text<C>& s) {
    std::vector<Xml::Node> nodes;
    if(!Xml::parse(s,nodes))return;
    constexpr size_t none=static_cast<size_t>(-1);
    Store found;
    for(const auto& n:nodes) {
        if(!Xml::tag(s,n,"action")||n.parent==none)continue;
        const auto& owner=nodes[n.parent];
        if(owner.parent!=none)continue;
        const auto* ownerName=Xml::attr(s,owner,"name");
        if(!ownerName)continue;
        const std::wstring object=wide(s,ownerName->value,ownerName->valueEnd);
        Pairs p=pairs(s,n);
        std::wstring actor=get(p,L"actor");
        if(actor.empty()&&Xml::tag(s,owner,"actor"))actor=object;
        const std::wstring action=get(p,L"name");
        if(object.empty()||action.empty())continue;
        if(const auto* b=find(p,L"behavior"))found.sends.push_back({object,action,*b,get(p,L"behavioractor"),p});
        found.actions[object+L"|"+actor+L"|"+action]=std::move(p);
    }
    std::lock_guard<std::mutex> lock(guard);
    for(auto& e:found.actions)store.actions[e.first]=std::move(e.second);
    for(auto& f:found.sends) {
        bool replaced=false;
        for(auto& old:store.sends)if(old.object==f.object&&old.action==f.action&&old.behavior==f.behavior) { old=f;replaced=true; }
        if(!replaced&&store.sends.size()<4096)store.sends.push_back(std::move(f));
    }
}
// trigger.xml: <actor name><behavior name ...><trigger object ...>.
// Names of a level's objects, doors and actors (top-level elements of its objects.xml), for the
// console's completion and object lists. Keyed by level folder, lower case; a new load replaces.
static std::map<std::wstring,std::vector<std::wstring>> namesByLevel;
template<class C> static void scanNames(const Xml::Text<C>& s,const std::wstring& folder) {
    if(folder.empty())return;
    std::vector<Xml::Node> nodes;
    if(!Xml::parse(s,nodes))return;
    constexpr size_t none=static_cast<size_t>(-1);
    std::vector<std::wstring> names;
    for(const auto& n:nodes) {
        if(n.parent!=none)continue;
        if(!Xml::tag(s,n,"object")&&!Xml::tag(s,n,"door")&&!Xml::tag(s,n,"actor"))continue;
        const auto* a=Xml::attr(s,n,"name");
        if(!a)continue;
        std::wstring name=wide(s,a->value,a->valueEnd);
        if(!name.empty()&&name.size()<=128&&std::find(names.begin(),names.end(),name)==names.end())names.push_back(name);
        if(names.size()>=4000)break;
    }
    std::wstring key=folder;for(auto& c:key)c=static_cast<wchar_t>(towlower(c));
    std::lock_guard<std::mutex> lock(guard);
    namesByLevel[key]=std::move(names);
}
inline std::wstring names(const std::wstring& folder) {
    std::wstring key=folder;for(auto& c:key)c=static_cast<wchar_t>(towlower(c));
    std::lock_guard<std::mutex> lock(guard);
    auto it=namesByLevel.find(key);
    std::wstring out;
    if(it!=namesByLevel.end())for(const auto& n:it->second) { out+=n;out+=L'\n'; }
    return out;
}
template<class C> static void scanTriggers(const Xml::Text<C>& s) {
    std::vector<Xml::Node> nodes;
    if(!Xml::parse(s,nodes))return;
    constexpr size_t none=static_cast<size_t>(-1);
    Store found;
    for(size_t i=0;i<nodes.size();++i) {
        const auto& n=nodes[i];
        if(!Xml::tag(s,n,"behavior")||n.parent==none||!Xml::tag(s,nodes[n.parent],"actor"))continue;
        const auto* actorName=Xml::attr(s,nodes[n.parent],"name");
        const auto* behaviorName=Xml::attr(s,n,"name");
        if(!actorName||!behaviorName)continue;
        const std::wstring key=wide(s,actorName->value,actorName->valueEnd)+L"|"+wide(s,behaviorName->value,behaviorName->valueEnd);
        found.behaviors[key]=pairs(s,n);
        for(size_t j=i+1;j<nodes.size()&&nodes[j].start<n.end;++j) {
            const auto& t=nodes[j];
            if(t.parent!=i||!Xml::tag(s,t,"trigger"))continue;
            Pairs p=pairs(s,t);
            found.triggers[key+L"|"+get(p,L"object")]=std::move(p);
        }
    }
    std::lock_guard<std::mutex> lock(guard);
    for(auto& e:found.behaviors)store.behaviors[e.first]=std::move(e.second);
    for(auto& e:found.triggers)store.triggers[e.first]=std::move(e.second);
}
// "key=value\n" lines; a value never holds a line break here (they become spaces).
static std::wstring text(const Pairs& p) {
    std::wstring out;
    for(const auto& kv:p) {
        std::wstring v=kv.second;
        for(auto& c:v)if(c==L'\n'||c==L'\r')c=L' ';
        out+=kv.first+L"="+v+L"\n";
    }
    return out;
}
static void merge(Pairs& into,const Pairs& from) {
    for(const auto& kv:from) {
        bool set=false;
        for(auto& old:into)if(old.first==kv.first) { old.second=kv.second;set=true; }
        if(!set)into.push_back(kv);
    }
}
// Attributes of an object's action; actor empty = any actor's action of that name.
static bool action(const std::wstring& object,const std::wstring& name,const std::wstring& actor,std::wstring& out) {
    std::lock_guard<std::mutex> lock(guard);
    if(!actor.empty()) {
        const auto it=store.actions.find(object+L"|"+actor+L"|"+name);
        if(it==store.actions.end())return false;
        out=text(it->second);return true;
    }
    const std::wstring head=object+L"|";
    for(auto it=store.actions.lower_bound(head);it!=store.actions.end()&&!it->first.compare(0,head.size(),head);++it) {
        const size_t bar=it->first.find(L'|',head.size());
        if(bar!=std::wstring::npos&&it->first.compare(bar+1,std::wstring::npos,name)==0) { out=text(it->second);return true; }
    }
    return false;
}
// Names of the actions an object has for an actor (actor empty = any actor), one per line.
static std::wstring actionNames(const std::wstring& object,const std::wstring& actor) {
    std::lock_guard<std::mutex> lock(guard);
    std::wstring out;
    const std::wstring head=object+L"|";
    for(auto it=store.actions.lower_bound(head);it!=store.actions.end()&&!it->first.compare(0,head.size(),head);++it) {
        const size_t bar=it->first.find(L'|',head.size());
        if(bar==std::wstring::npos)continue;
        if(!actor.empty()&&bar>head.size()&&it->first.compare(head.size(),bar-head.size(),actor)!=0)continue;
        const std::wstring name=it->first.substr(bar+1);
        if((L"\n"+out).find(L"\n"+name+L"\n")==std::wstring::npos)out+=name+L"\n";
    }
    return out;
}
// What an actor knows about a behavior that reached it from source:
// the action that sent it (on source, or anywhere), then trigger.xml's
// <behavior>, then its <trigger> for that object; later ones win.
static bool behavior(const std::wstring& actor,const std::wstring& name,const std::wstring& source,std::wstring& out) {
    std::lock_guard<std::mutex> lock(guard);
    Pairs all;bool any=false;
    const ActionBehavior* sender=nullptr;
    for(const auto& s:store.sends) {
        if(s.behavior!=name||(!s.target.empty()&&s.target!=actor))continue;
        if(!sender||(s.object==source&&sender->object!=source))sender=&s;
    }
    if(sender) { merge(all,sender->attributes);any=true; }
    const std::wstring key=actor+L"|"+name;
    if(const auto it=store.behaviors.find(key);it!=store.behaviors.end()) { merge(all,it->second);any=true; }
    if(const auto it=store.triggers.find(key+L"|"+source);it!=store.triggers.end()) { merge(all,it->second);any=true; }
    if(!any)return false;
    out=text(all);return true;
}
}

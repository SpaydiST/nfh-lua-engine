#pragma once
#include "../second-neighbor/XmlAliases.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

// Carry custom metadata through the existing native behavior string. The
// native XML reader still owns character decoding and entity expansion.
namespace InvestigateXml {
namespace X=SecondNeighborXml;
template<class C> using Text=X::Text<C>;
template<class C> struct Result { Text<C> text; unsigned changes=0; bool valid=true; };
template<class C> static Text<C> value(const Text<C>& s,const X::Node& n,const char* key) {
    const auto* a=X::attr(s,n,key);
    return a?s.substr(a->value,a->valueEnd-a->value):Text<C>{};
}
template<class C> static bool deadline(const Text<C>& s,const X::Node& n,const char* key,Text<C>& out) {
    out=value(s,n,key);
    if(out.empty()) { out=X::ascii<C>("*"); return true; }
    unsigned ticks=0;
    for(C c:out) {
        if(c<'0'||c>'9'||ticks>(0x7fffffffu-static_cast<unsigned>(c-'0'))/10)return false;
        ticks=ticks*10+static_cast<unsigned>(c-'0');
    }
    out=X::ascii<C>(std::to_string(ticks).c_str()); return true;
}
template<class C> static Text<C> quoted(Text<C> s) {
    // Existing &...; entities must reach the native decoder unchanged.
    for(size_t at=0;(at=s.find(static_cast<C>('"'),at))!=s.npos;at+=6)
        s.replace(at,1,X::ascii<C>("&quot;"));
    for(size_t at=0;(at=s.find(static_cast<C>('\''),at))!=s.npos;at+=6)
        s.replace(at,1,X::ascii<C>("&apos;"));
    return s;
}
template<class C> static Text<C> encoded(const Text<C>& ticks,const Text<C>& target) {
    return X::ascii<C>("investigate@")+ticks+X::ascii<C>("@")+quoted(target);
}
template<class C> static bool quota(const Text<C>& s,const X::Node& n,const char* key,
                                   const char* fallback,Text<C>& out) {
    out=value(s,n,key);
    if(out.empty())out=X::ascii<C>(fallback);
    if(out==X::ascii<C>("once")) { out=X::ascii<C>("1"); return true; }
    if(out==X::ascii<C>("always")||out==X::ascii<C>("-1")) { out=X::ascii<C>("-1"); return true; }
    unsigned count=0;
    for(C c:out) {
        if(c<'0'||c>'9'||count>(0x7fffffffu-static_cast<unsigned>(c-'0'))/10)return false;
        count=count*10+static_cast<unsigned>(c-'0');
    }
    out=X::ascii<C>(std::to_string(count).c_str()); return true;
}
template<class C> static bool destruction(const Text<C>& s,const X::Node& n,const char* key,bool& out) {
    const auto text=value(s,n,key);
    if(text.empty()||text==X::ascii<C>("false")) { out=false; return true; }
    if(text==X::ascii<C>("true")) { out=true; return true; }
    return false;
}
// destroy="true" removes the target; any other value is the name of an object
// that replaces it through the native replace effect. '@' separates fields in
// the encoded behavior string, so it cannot appear in a name.
template<class C> static bool destruction(const Text<C>& s,const X::Node& n,const char* key,bool& out,Text<C>& replacement) {
    const auto text=value(s,n,key);
    replacement.clear();
    if(text.empty()||text==X::ascii<C>("false")) { out=false; return true; }
    if(text==X::ascii<C>("true")) { out=true; return true; }
    if(text.find(static_cast<C>('@'))!=text.npos)return false;
    out=true;replacement=text;return true;
}
// The replacement name stays out of the behavior name: the engine stores and
// compares that string, and a long path made the walk to other objects stall.
// XML rewriting and the PetAlarmFix parser may live in different DLLs, so the
// name travels in a process environment variable keyed by the rule identity
// ("document:offset", ':' written as '_').
static std::wstring replacementVariable(const std::wstring& identity,const wchar_t* prefix=L"NFH_SWAP_") {
    std::wstring key=prefix+identity;
    for(auto& c:key)if(c==L':')c=L'_';
    return key;
}
static std::wstring widened(const std::string& text) {
    if(text.empty())return {};
    std::wstring out(text.size(),L'\0');
    int n=MultiByteToWideChar(CP_UTF8,0,text.data(),static_cast<int>(text.size()),&out[0],static_cast<int>(out.size()));
    out.resize(n>0?static_cast<size_t>(n):0);
    return out;
}
static std::wstring widened(const std::wstring& text) { return text; }
template<class C> static void rememberReplacement(unsigned document,size_t offset,const Text<C>& name,const wchar_t* prefix=L"NFH_SWAP_") {
    SetEnvironmentVariableW(replacementVariable(std::to_wstring(document)+L":"+std::to_wstring(offset),prefix).c_str(),
        widened(name).c_str());
}
static std::wstring recallReplacement(const std::wstring& identity,const wchar_t* prefix=L"NFH_SWAP_") {
    wchar_t buffer[1024];
    const DWORD n=GetEnvironmentVariableW(replacementVariable(identity,prefix).c_str(),buffer,_countof(buffer));
    return n&&n<_countof(buffer)?std::wstring(buffer,n):std::wstring();
}
// reaction="action": the neighbor action played on arrival (default surprise).
template<class C> static void rememberReaction(unsigned document,size_t offset,const Text<C>& name) {
    rememberReplacement(document,offset,name,L"NFH_REACT_");
}
static std::wstring recallReaction(const std::wstring& identity) { return recallReplacement(identity,L"NFH_REACT_"); }
// The stock dirty_microwave behavior has no per-rule identity, so its custom
// reaction is one process-wide value, rewritten by every trigger.xml that
// declares the behavior (empty clears it).
template<class C> static void rememberDirtyReaction(const Text<C>& name) {
    SetEnvironmentVariableW(L"NFH_DIRTY_REACT",name.empty()?nullptr:widened(name).c_str());
}
static std::wstring recallDirtyReaction() {
    wchar_t buffer[256];
    const DWORD n=GetEnvironmentVariableW(L"NFH_DIRTY_REACT",buffer,_countof(buffer));
    return n&&n<_countof(buffer)?std::wstring(buffer,n):std::wstring();
}
template<class C> static Text<C> encoded(const Text<C>& ticks,const Text<C>& target,const Text<C>& count,
                                        unsigned flags,unsigned document,size_t offset,bool danger=false,bool anger=false) {
    const std::string identity="@"+std::to_string(flags)+"@"+std::to_string(document)+":"+std::to_string(offset)+"@";
    return X::ascii<C>(anger?"anger2@":danger?"danger2@":"investigate2@")+ticks+X::ascii<C>("@")+count+X::ascii<C>(identity.c_str())+quoted(target);
}
template<class C> static Text<C> stuckEncoded(const Text<C>& count,unsigned position,unsigned document,size_t offset,
                                              const Text<C>& animation,const Text<C>& target) {
    return X::ascii<C>("stuck2@")+count+X::ascii<C>("@")+X::ascii<C>(std::to_string(position).c_str())
        +X::ascii<C>("@")+X::ascii<C>((std::to_string(document)+":"+std::to_string(offset)+"@").c_str())
        +quoted(animation)+X::ascii<C>("@")+quoted(target);
}
template<class C> static Result<C> transform(const Text<C>& s,unsigned document=0,bool objects=false) {
    Result<C> result{s}; std::vector<X::Node> nodes;
    if(!X::parse(s,nodes)) { result.valid=false; return result; }
    struct Edit { size_t at,length; Text<C> text; };
    std::vector<Edit> edits;
    for(size_t i=0;i<nodes.size();++i) {
        const auto& n=nodes[i];
        if(objects&&X::tag(s,n,"actor")&&(X::has(s,n,"name","neighbor")||X::has(s,n,"name","neighbor2"))) {
            bool present=false;
            for(size_t j=i+1;j<nodes.size()&&nodes[j].start<n.end;++j)
                if(nodes[j].parent==i&&X::tag(s,nodes[j],"action")&&X::has(s,nodes[j],"name","_petalarm_destroy"))present=true;
            if(!present) {
                Text<C> action=X::ascii<C>("\n<action name=\"_petalarm_destroy\" actor=\"")+value(s,n,"name")
                    // use_mid is a 24-frame loop; native time=auto rejects loops.
                    +X::ascii<C>("\" actoranim=\"use_mid\" actornextanim=\"ms0\" time=\"24\" noise=\"0\"/>\n");
                if(n.end==n.openEnd)edits.push_back({n.openEnd-2,2,X::ascii<C>(">")+action+X::ascii<C>("</actor>")});
                else edits.push_back({s.rfind(static_cast<C>('<'),n.end-1),0,std::move(action)});
            }
        }
        const bool danger=X::has(s,n,"name","danger");
        const bool anger=X::has(s,n,"name","anger");
        const bool stuck=X::has(s,n,"name","stuck");
        if(X::tag(s,n,"behavior")&&(X::has(s,n,"name","investigate")||danger||anger||stuck)) {
          if(stuck) {
            Text<C> replacement;
            const auto* originalName=X::attr(s,n,"name");
            const Text<C> behaviorAnimation=value(s,n,"anims");
            for(size_t j=i+1;j<nodes.size()&&nodes[j].start<n.end;++j) {
                const auto& child=nodes[j]; if(child.parent!=i)continue;
                if(!X::tag(s,child,"trigger")
                    ||(j+1<nodes.size()&&nodes[j+1].start<child.end)) { result.valid=false; return result; }
                Text<C> count,target=value(s,child,"object");
                const bool noiseOnly=target.empty()&&X::attr(s,child,"noise");
                if(noiseOnly)target=X::ascii<C>("$noise");
                const auto* triggerAnimation=X::attr(s,child,"anims");
                const Text<C> animation=triggerAnimation?value(s,child,"anims"):behaviorAnimation;
                const Text<C> positionText=value(s,child,"position");
                unsigned position=0;
                if(positionText==X::ascii<C>("room"))position=1;
                else if(positionText==X::ascii<C>("nearobj"))position=4;
                else if(!positionText.empty()&&positionText!=X::ascii<C>("house")) {
                    result.valid=false; return result;
                }
                if(noiseOnly||X::attr(s,child,"actor"))position=0;
                if(target.empty()||animation.empty()||animation.find(static_cast<C>('@'))!=animation.npos
                    ||!quota(s,child,"type","once",count)) { result.valid=false; return result; }
                Text<C> behaviorHeader=s.substr(n.start,n.openEnd-n.start);
                std::vector<Edit> headerChanges;
                headerChanges.push_back({originalName->value-n.start,originalName->valueEnd-originalName->value,
                    stuckEncoded(count,position,document,child.start,animation,target)});
                for(const char* key:{"anims","time"})if(const auto* a=X::attr(s,n,key))
                    headerChanges.push_back({a->name-n.start,a->valueEnd-a->name+1,{}});
                std::sort(headerChanges.begin(),headerChanges.end(),[](const Edit& a,const Edit& b){return a.at>b.at;});
                for(const auto& e:headerChanges)behaviorHeader.replace(e.at,e.length,e.text);
                Text<C> trigger=s.substr(child.start,child.end-child.start);
                std::vector<Edit> changes;
                for(const char* key:{"time","anims"})if(const auto* a=X::attr(s,child,key))
                    changes.push_back({a->name-child.start,a->valueEnd-a->name+1,{}});
                if(const auto* type=X::attr(s,child,"type"))
                    changes.push_back({type->value-child.start,type->valueEnd-type->value,X::ascii<C>("always")});
                else {
                    size_t at=child.openEnd-child.start-1;
                    if(s[child.openEnd-2]=='/')--at;
                    changes.push_back({at,0,X::ascii<C>(" type=\"always\"")});
                }
                std::sort(changes.begin(),changes.end(),[](const Edit& a,const Edit& b){return a.at>b.at;});
                for(const auto& e:changes)trigger.replace(e.at,e.length,e.text);
                replacement+=behaviorHeader+X::ascii<C>("\n")+trigger+X::ascii<C>("\n</behavior>\n");
            }
            if(replacement.empty()) { result.valid=false; return result; }
            edits.push_back({n.start,n.end-n.start,std::move(replacement)});
          } else {
            Text<C> replacement;
            for(size_t j=i+1;j<nodes.size()&&nodes[j].start<n.end;++j) {
                const auto& child=nodes[j]; if(child.parent!=i)continue;
                if(!X::tag(s,child,"trigger")
                    ||(j+1<nodes.size()&&nodes[j+1].start<child.end)) { result.valid=false; return result; }
                Text<C> ticks,count,target=value(s,child,"object"),swapName,reactName=value(s,child,"reaction"); bool destroy=false;
                const bool noiseOnly=target.empty()&&X::attr(s,child,"noise");
                if(noiseOnly)target=X::ascii<C>("$noise");
                if(anger&&target.empty())target=X::ascii<C>("woody");
                if(target.empty()||!deadline(s,child,"time",ticks)||!quota(s,child,"type","once",count)
                    ||!destruction(s,child,"destroy",destroy,swapName)||(noiseOnly&&destroy)) { result.valid=false; return result; }
                if(danger||anger) { swapName.clear();reactName.clear(); }
                unsigned flags=((!noiseOnly&&(X::has(s,child,"position","room")||X::has(s,child,"position","nearobj")))?1u:0u)|((destroy&&!danger&&!anger)?2u:0u)|(swapName.empty()?0u:8u)|(reactName.empty()?0u:16u);
                if(!swapName.empty())rememberReplacement(document,child.start,swapName);
                if(!reactName.empty())rememberReaction(document,child.start,reactName);
                const auto* name=X::attr(s,n,"name");
                Text<C> header=s.substr(n.start,n.openEnd-n.start);
                header.replace(name->value-n.start,name->valueEnd-name->value,encoded(ticks,target,count,flags,document,child.start,danger,anger));
                Text<C> trigger=s.substr(child.start,child.end-child.start);
                std::vector<Edit> changes;
                for(const char* key:{"time","destroy","reaction"})if(const auto* a=X::attr(s,child,key))
                    changes.push_back({a->name-child.start,a->valueEnd-a->name+1,{}});
                if(const auto* type=X::attr(s,child,"type"))
                    changes.push_back({type->value-child.start,type->valueEnd-type->value,X::ascii<C>("always")});
                else changes.push_back({7,0,X::ascii<C>(" type=\"always\"")});
                std::sort(changes.begin(),changes.end(),[](const Edit& a,const Edit& b){return a.at>b.at;});
                for(const auto& e:changes)trigger.replace(e.at,e.length,e.text);
                replacement+=header+X::ascii<C>("\n")+trigger+X::ascii<C>("\n</behavior>\n");
            }
            if(replacement.empty()) { result.valid=false; return result; }
            edits.push_back({n.start,n.end-n.start,std::move(replacement)});
          }
        } else if(X::tag(s,n,"behavior")&&X::has(s,n,"name","dirty_microwave")) {
            // The stock dirty-microwave reaction is built into the game. A
            // trigger reaction="<actor action>" opts into PetAlarmFix's own
            // approach (neighbor hotspot) and animation; the attribute is
            // removed so the native XML reader only sees stock attributes.
            Text<C> reaction;
            for(size_t j=i+1;j<nodes.size()&&nodes[j].start<n.end;++j) {
                const auto& child=nodes[j];
                if(child.parent!=i||!X::tag(s,child,"trigger"))continue;
                if(const auto* a=X::attr(s,child,"reaction")) {
                    reaction=s.substr(a->value,a->valueEnd-a->value);
                    edits.push_back({a->name,a->valueEnd-a->name+1,{}});
                }
            }
            rememberDirtyReaction(reaction);
        } else if(X::tag(s,n,"action")&&(X::has(s,n,"behavior","investigate")||X::has(s,n,"behavior","danger")||X::has(s,n,"behavior","anger"))) {
            const bool dangerous=X::has(s,n,"behavior","danger");
            const bool angry=X::has(s,n,"behavior","anger");
            const char* objectKey=angry?"angerobject":dangerous?"dangerobject":"investigateobject";
            const char* timeKey=angry?"angertime":dangerous?"dangertime":"investigatetime";
            const char* typeKey=angry?"angertype":dangerous?"dangertype":"investigatetype";
            Text<C> ticks,count,target=value(s,n,objectKey),replacement; bool destroy=false;
            if(target.empty())for(size_t p=n.parent;p!=static_cast<size_t>(-1);p=nodes[p].parent)
                if(X::tag(s,nodes[p],"object")) { target=value(s,nodes[p],"name"); break; }
            if(angry&&target.empty())target=X::ascii<C>("woody");
            if(target.empty()||!deadline(s,n,timeKey,ticks)||!quota(s,n,typeKey,"always",count)
                ||!destruction(s,n,"investigatedestroy",destroy,replacement)) { result.valid=false; return result; }
            Text<C> reactName=value(s,n,"investigatereaction");
            if(dangerous||angry) { replacement.clear();reactName.clear(); }
            const unsigned actionFlags=((destroy&&!dangerous&&!angry)?2u:0u)|(replacement.empty()?0u:8u)|(reactName.empty()?0u:16u);
            if(!reactName.empty())rememberReaction(document,n.start,reactName);
            if(!replacement.empty())rememberReplacement(document,n.start,replacement);
            Text<C> action=s.substr(n.start,n.end-n.start);
            std::vector<Edit> changes;
            const auto* behavior=X::attr(s,n,"behavior");
            const bool options=angry||dangerous||X::attr(s,n,typeKey)||X::attr(s,n,"investigatedestroy")||X::attr(s,n,"investigatereaction");
            changes.push_back({behavior->value-n.start,behavior->valueEnd-behavior->value,
                options?encoded(ticks,target,count,actionFlags,document,n.start,dangerous,angry):encoded(ticks,target)});
            for(const char* key:{timeKey,objectKey,typeKey,"investigatedestroy","investigatereaction"})if(const auto* a=X::attr(s,n,key))
                changes.push_back({a->name-n.start,a->valueEnd-a->name+1,{}});
            std::sort(changes.begin(),changes.end(),[](const Edit& a,const Edit& b){return a.at>b.at;});
            for(const auto& e:changes)action.replace(e.at,e.length,e.text);
            edits.push_back({n.start,n.end-n.start,std::move(action)});
        }
    }
    std::sort(edits.begin(),edits.end(),[](const Edit& a,const Edit& b){return a.at>b.at;});
    size_t boundary=s.size();
    for(const auto& e:edits) {
        if(e.at+e.length>boundary) { result.valid=false; result.text=s; return result; }
        result.text.replace(e.at,e.length,e.text); boundary=e.at; ++result.changes;
    }
    return result;
}
}

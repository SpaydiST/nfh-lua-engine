#pragma once
// Scripted actions (Lua action.define in ScriptEnginemod.dll) written into a
// level's objects.xml as ordinary <action> elements while the game reads it.
// Only names already proven by the same file are accepted for animations:
//   actoranim / actornextanim  must appear in another action of that actor,
//   objanim / objnextanim      must appear in an action of that object.
// An unknown animation name is skipped and reported, never passed to the game.
#include <string>
#include <type_traits>
#include <vector>

namespace ScriptXmlActions {
namespace Xml=SecondNeighborXml;
struct Def { std::wstring object,name,actor,anim,next,objAnim,objNext,time,noise; bool click=false; std::vector<std::pair<std::wstring,std::wstring>> extra; };

static bool asciiName(const std::wstring& s) {
    if(s.size()>64)return false;
    for(wchar_t c:s)if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||(c>=L'0'&&c<=L'9')||c==L'_'||c==L'/'||c==L'.'||c==L'-'))return false;
    return true;
}
// Plain attribute value: printable ASCII without quotes, markup or separators.
static bool plainValue(const std::wstring& s) {
    if(s.size()>128)return false;
    for(wchar_t c:s)if(c<0x20||c>0x7e||c==L'"'||c==L'<'||c==L'>'||c==L'&'||c==L'|'||c==L'=')return false;
    return true;
}
static bool attributeName(const std::wstring& s) {
    if(s.empty()||s.size()>32)return false;
    for(size_t i=0;i<s.size();++i) { const wchar_t c=s[i]; if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||c==L'_'||(i&&c>=L'0'&&c<=L'9')))return false; }
    for(const wchar_t* k:{L"name",L"actor",L"actoranim",L"actornextanim",L"objanim",L"objnextanim",L"time",L"noise"})if(s==k)return false;
    return true;
}
// Lines of "object\tname\tactor\tanim\tnext\tobjanim\tobjnext\ttime\tnoise\tclick\tkey=value|key=value".
static std::vector<Def> split(const std::wstring& records) {
    std::vector<Def> out;
    size_t at=0;
    while(at<records.size()&&out.size()<512) {
        size_t end=records.find(L'\n',at); if(end==records.npos)end=records.size();
        std::vector<std::wstring> part;
        size_t from=at;
        for(;;) { size_t tab=records.find(L'\t',from); if(tab==records.npos||tab>end)tab=end; part.push_back(records.substr(from,tab-from)); if(tab==end)break; from=tab+1; }
        at=end+1;
        if(part.size()!=11)continue;
        Def d{part[0],part[1],part[2],part[3],part[4],part[5],part[6],part[7],part[8],part[9]==L"1",{}};
        bool extraOk=true;
        for(size_t pos=0;!part[10].empty()&&pos<=part[10].size()&&extraOk;) {
            size_t bar=part[10].find(L'|',pos); if(bar==std::wstring::npos)bar=part[10].size();
            const std::wstring pair=part[10].substr(pos,bar-pos);
            const size_t eq=pair.find(L'=');
            extraOk=eq!=std::wstring::npos&&attributeName(pair.substr(0,eq))&&plainValue(pair.substr(eq+1))&&d.extra.size()<16;
            if(extraOk)d.extra.emplace_back(pair.substr(0,eq),pair.substr(eq+1));
            pos=bar+1;
        }
        if(!extraOk)continue;
        bool ok=!d.object.empty()&&!d.name.empty()&&!d.actor.empty()&&!d.time.empty()&&!d.noise.empty();
        for(const std::wstring* s:{&d.object,&d.name,&d.actor,&d.anim,&d.next,&d.objAnim,&d.objNext,&d.time,&d.noise})ok=ok&&asciiName(*s);
        if(ok)out.push_back(std::move(d));
    }
    return out;
}
template<class C> static std::wstring value(const Xml::Text<C>& s,const Xml::Node& n,const char* key) {
    std::wstring out;
    if(const auto* a=Xml::attr(s,n,key))for(size_t i=a->value;i<a->valueEnd;++i)out.push_back(static_cast<wchar_t>(static_cast<std::make_unsigned_t<C>>(s[i])));
    return out;
}
template<class C> static Xml::Text<C> text(const std::wstring& s) {
    Xml::Text<C> out; for(wchar_t c:s)out.push_back(static_cast<C>(c)); return out;
}
static std::string narrow(const std::wstring& s) { std::string out; for(wchar_t c:s)out.push_back(c<0x80?static_cast<char>(c):'?'); return out; }

template<class C> struct Result { Xml::Text<C> text; unsigned added=0; bool valid=true; };
// report gets one line per action that matched an object in this text.
template<class C> static Result<C> inject(const Xml::Text<C>& s,const std::vector<Def>& defs,std::vector<std::string>& report) {
    Result<C> result{s};
    if(defs.empty())return result;
    std::vector<Xml::Node> nodes;
    if(s.size()>16u*1024u*1024u||!Xml::parse(s,nodes)) { result.valid=false; return result; }
    constexpr size_t none=static_cast<size_t>(-1);
    struct Edit { size_t at,length; Xml::Text<C> value; };
    std::vector<Edit> edits;
    struct Pending { size_t node; Xml::Text<C> additions; bool stdUse=false; };
    std::vector<Pending> pending;
    for(const auto& d:defs) {
        size_t owner=none;
        for(size_t i=0;i<nodes.size();++i) {
            const auto& n=nodes[i];
            if(n.parent!=none||!(Xml::tag(s,n,"object")||Xml::tag(s,n,"door")||Xml::tag(s,n,"actor")))continue;
            if(value(s,n,"name")==d.object) { owner=i; break; }
        }
        if(owner==none)continue;                 // not in this file
        const std::string where="script action '"+narrow(d.name)+"' of "+narrow(d.actor)+" on "+narrow(d.object)+": ";
        bool duplicate=false;
        std::vector<std::wstring> actorAnims,objectAnims;
        for(const auto& n:nodes) {
            if(!Xml::tag(s,n,"action"))continue;
            const std::wstring actor=value(s,n,"actor");
            if(actor==d.actor) { actorAnims.push_back(value(s,n,"actoranim")); actorAnims.push_back(value(s,n,"actornextanim")); }
            if(n.parent==owner) {
                objectAnims.push_back(value(s,n,"objanim")); objectAnims.push_back(value(s,n,"objnextanim"));
                if(actor==d.actor&&value(s,n,"name")==d.name)duplicate=true;
            }
        }
        auto known=[](const std::vector<std::wstring>& list,const std::wstring& name) {
            if(name.empty())return true;
            for(const auto& x:list)if(x==name)return true;
            return false;
        };
        Pending* slot=nullptr;
        for(auto& p:pending)if(p.node==owner)slot=&p;
        const bool alreadyAdded=slot&&slot->additions.find(text<C>(L"name=\""+d.name+L"\" actor=\""+d.actor+L"\""))!=Xml::Text<C>::npos;
        if(duplicate||alreadyAdded) { report.push_back(where+"skipped, the object already has this action"); continue; }
        if(!known(actorAnims,d.anim)||!known(actorAnims,d.next)) {
            report.push_back(where+"skipped, animation '"+narrow(known(actorAnims,d.anim)?d.next:d.anim)+"' is not used by "+narrow(d.actor)+" anywhere in this file");
            continue;
        }
        if(!known(objectAnims,d.objAnim)||!known(objectAnims,d.objNext)) {
            report.push_back(where+"skipped, object animation '"+narrow(known(objectAnims,d.objAnim)?d.objNext:d.objAnim)+"' is not used by this object's actions");
            continue;
        }
        if(!slot) { pending.push_back({owner,{},false}); slot=&pending.back(); }
        std::wstring line=L"\n\t<action name=\""+d.name+L"\" actor=\""+d.actor+L"\"";
        if(!d.anim.empty())line+=L" actoranim=\""+d.anim+L"\"";
        if(!d.next.empty())line+=L" actornextanim=\""+d.next+L"\"";
        if(!d.objAnim.empty())line+=L" objanim=\""+d.objAnim+L"\"";
        if(!d.objNext.empty())line+=L" objnextanim=\""+d.objNext+L"\"";
        line+=L" time=\""+d.time+L"\" noise=\""+d.noise+L"\"";
        for(const auto& kv:d.extra)line+=L" "+kv.first+L"=\""+kv.second+L"\"";
        line+=L"/>";
        slot->additions+=text<C>(line);
        ++result.added;
        std::string note="added";
        if(d.click) {
            const Xml::Node* standard=nullptr;
            for(const auto& n:nodes)if(n.parent==owner&&Xml::tag(s,n,"stdaction")) { standard=&n; break; }
            const std::wstring old=standard?value(s,*standard,"name"):std::wstring();
            if(old==L"use") note+="; the click already uses it";
            else if(!slot->stdUse) {
                slot->stdUse=true;
                if(standard)edits.push_back({standard->start,(standard->end?standard->end:standard->openEnd)-standard->start,Xml::ascii<C>("<stdaction name=\"use\"/>")});
                else slot->additions+=Xml::ascii<C>("\n\t<stdaction name=\"use\"/>");
                note+=standard?"; the click now uses it instead of '"+narrow(old)+"'":"; the click now uses it";
            }
        }
        report.push_back(where+note);
    }
    for(auto& p:pending) {
        const auto& n=nodes[p.node];
        if(p.additions.empty())continue;
        p.additions+=Xml::ascii<C>("\n");
        if(n.end==n.openEnd) {                   // <object .../>
            const Xml::Text<C> tagName=s.substr(n.name,n.nameEnd-n.name);
            edits.push_back({n.openEnd-2,2,Xml::ascii<C>(">")+p.additions+Xml::ascii<C>("</")+tagName+Xml::ascii<C>(">")});
        } else {
            const size_t close=s.rfind(static_cast<C>('<'),n.end-1);
            if(close==s.npos||close<n.openEnd) { result.valid=false; result.added=0; result.text=s; return result; }
            edits.push_back({close,0,std::move(p.additions)});
        }
    }
    std::sort(edits.begin(),edits.end(),[](const Edit& a,const Edit& b){ return a.at>b.at; });
    size_t boundary=s.size();
    for(const auto& e:edits) {
        if(e.at+e.length>boundary) { result.valid=false; result.added=0; result.text=s; return result; }
        result.text.replace(e.at,e.length,e.value); boundary=e.at;
    }
    return result;
}
}

#pragma once
#include <algorithm>
#include <string>
#include <vector>

// Preserve the game's XML fragments and their encoding. Only ASCII identifiers
// are inspected; sprite paths, Cyrillic text, comments and formatting stay intact.
namespace SecondNeighborXml {
enum class Kind { Other, Objects, Triggers, Animations, Graphics, Level };   // Level: script sprites only
template<class C> using Text = std::basic_string<C>;
template<class C> static Text<C> ascii(const char* value) {
    Text<C> out; while(*value) out.push_back(static_cast<C>(*value++)); return out;
}
template<class C> static bool space(C c) { return c==' '||c=='\t'||c=='\r'||c=='\n'; }
struct Attribute { size_t name, nameEnd, value, valueEnd; };
struct Node {
    size_t start=0, openEnd=0, end=0, name=0, nameEnd=0;
    size_t parent=static_cast<size_t>(-1);
    std::vector<Attribute> attributes;
};
template<class C> static bool equals(const Text<C>& s,size_t a,size_t b,const char* value) {
    return s.compare(a,b-a,ascii<C>(value))==0;
}
template<class C> static const Attribute* attr(const Text<C>& s,const Node& n,const char* key) {
    for(const auto& a:n.attributes) if(equals(s,a.name,a.nameEnd,key))return &a;
    return nullptr;
}
template<class C> static bool has(const Text<C>& s,const Node& n,const char* key,const char* value) {
    const auto* a=attr(s,n,key); return a&&equals(s,a->value,a->valueEnd,value);
}
template<class C> static bool tag(const Text<C>& s,const Node& n,const char* value) {
    return equals(s,n.name,n.nameEnd,value);
}
template<class C> static bool killName(const Text<C>& name) {
    if(name.size()<5||name.compare(0,4,ascii<C>("kill")))return false;
    for(size_t i=4;i<name.size();++i)if(name[i]<'0'||name[i]>'9')return false;
    return true;
}
static constexpr const char* captureMarker="_secondneighbor_capture_";
template<class C> static bool parse(const Text<C>& s,std::vector<Node>& nodes) {
    std::vector<size_t> stack;
    size_t i=0;
    while((i=s.find(static_cast<C>('<'),i))!=s.npos) {
        const size_t start=i++;
        if(s.compare(start,4,ascii<C>("<!--"))==0) {
            i=s.find(ascii<C>("-->"),i+3); if(i==s.npos)return false; i+=3; continue;
        }
        if(s.compare(start,9,ascii<C>("<![CDATA["))==0) {
            i=s.find(ascii<C>("]]>"),i+8); if(i==s.npos)return false; i+=3; continue;
        }
        if(i==s.size())return false;
        if(s[i]=='?'||s[i]=='!') {
            C quote=0; int brackets=0;
            for(;i<s.size();++i) {
                C c=s[i];
                if(quote) { if(c==quote)quote=0; continue; }
                if(c=='\''||c=='"')quote=c;
                else if(c=='[')++brackets;
                else if(c==']')--brackets;
                else if(c=='>'&&brackets==0)break;
            }
            if(i==s.size())return false; ++i; continue;
        }
        bool closing=s[i]=='/'; if(closing)++i;
        Node n; n.start=start; n.name=i;
        while(i<s.size()&&!space(s[i])&&s[i]!='/'&&s[i]!='>')++i;
        n.nameEnd=i; if(n.name==i)return false;
        if(closing) {
            while(i<s.size()&&space(s[i]))++i;
            if(i==s.size()||s[i]!='>'||stack.empty())return false;
            Node& opening=nodes[stack.back()];
            if(s.compare(n.name,n.nameEnd-n.name,s,opening.name,opening.nameEnd-opening.name)!=0)return false;
            opening.end=++i; stack.pop_back(); continue;
        }
        bool empty=false;
        for(;;) {
            while(i<s.size()&&space(s[i]))++i;
            if(i==s.size())return false;
            if(s[i]=='>') { ++i; break; }
            if(s[i]=='/'&&i+1<s.size()&&s[i+1]=='>') { i+=2; empty=true; break; }
            Attribute a{}; a.name=i;
            while(i<s.size()&&!space(s[i])&&s[i]!='='&&s[i]!='/'&&s[i]!='>')++i;
            a.nameEnd=i; if(a.name==i)return false;
            while(i<s.size()&&space(s[i]))++i;
            if(i==s.size()||s[i++]!='=')return false;
            while(i<s.size()&&space(s[i]))++i;
            if(i==s.size()||(s[i]!='\''&&s[i]!='"'))return false;
            const C quote=s[i++]; a.value=i;
            i=s.find(quote,i); if(i==s.npos)return false; a.valueEnd=i++;
            n.attributes.push_back(a);
        }
        n.openEnd=i; n.end=empty?i:0; if(!stack.empty())n.parent=stack.back();
        nodes.push_back(n); if(!empty)stack.push_back(nodes.size()-1);
    }
    return stack.empty();
}
template<class C> struct Result { Text<C> text; unsigned copies=0; bool valid=true; };
static const std::vector<std::string>& defaultClones() { static const std::vector<std::string> names{"neighbor2"}; return names; }
// clones: the names of the actors that are copies of "neighbor" (neighbor2 by default; scripts add more).
template<class C> static Result<C> expand(const Text<C>& s,Kind kind,bool captures=true,const std::vector<std::string>& clones=defaultClones()) {
    Result<C> result{s};
    if(kind==Kind::Other)return result;
    std::vector<Node> nodes;
    if(!parse(s,nodes)) { result.valid=false; return result; }
    struct Edit { size_t at, length; Text<C> value; };
    std::vector<Edit> insertions;
    // Door sprites belong to the shared door graphics group. The second
    // actor must select the aliases, not reset the first actor's mutable clip.
    auto doorClips=[&](const Node& action,size_t origin,std::vector<Edit>& edits,const std::string& tEnter,const std::string& tLeave) {
        if(!tag(s,action,"action"))return;
        for(const char* name:{"objanim","objnextanim"})if(const auto* a=attr(s,action,name)) {
            const char* value=equals(s,a->value,a->valueEnd,"neighbor_enter")?tEnter.c_str():
                equals(s,a->value,a->valueEnd,"neighbor_leave")?tLeave.c_str():nullptr;
            if(value)edits.push_back({a->value-origin,a->valueEnd-a->value,ascii<C>(value)});
        }
    };
    for(const std::string& t:clones) {
    const std::string tOut=t+"_out",tEnter=t+"_enter",tLeave=t+"_leave";
    for(size_t i=0;i<nodes.size();++i) {
        const Node& n=nodes[i];
        const bool woodyAction=kind==Kind::Objects&&tag(s,n,"action")&&n.parent!=static_cast<size_t>(-1)
            &&tag(s,nodes[n.parent],"actor")&&has(s,nodes[n.parent],"name","woody");
        const auto* actionName=woodyAction?attr(s,n,"name"):nullptr;
        const bool kill=actionName&&killName(s.substr(actionName->value,actionName->valueEnd-actionName->value));
        if(captures&&kill&&has(s,n,"actor",t.c_str())&&!has(s,n,"secondneighborfallback","1")) {
            // Preserve the full authored action under its own dispatch key.
            // A later level's generated stock alias may share the public name,
            // but cannot replace this independently merged capture definition.
            const auto marker=ascii<C>(captureMarker)+s.substr(actionName->value,actionName->valueEnd-actionName->value);
            bool exists=false;
            for(const auto& other:nodes)if(other.parent==n.parent&&tag(s,other,"action")&&has(s,other,"actor",t.c_str())) {
                const auto* name=attr(s,other,"name");
                if(name&&s.compare(name->value,name->valueEnd-name->value,marker)==0)exists=true;
            }
            if(!exists) {
                auto copy=s.substr(n.start,n.end-n.start);
                copy.replace(actionName->value-n.start,actionName->valueEnd-actionName->value,marker);
                insertions.push_back({n.end,0,ascii<C>("\n")+copy});
                ++result.copies;
            }
        }
        if(kind==Kind::Objects&&has(s,n,"actor",t.c_str()))doorClips(n,0,insertions,tEnter,tLeave);
        if(kind==Kind::Objects&&tag(s,n,"actor")&&has(s,n,"name",t.c_str())&&has(s,n,"gfx","neighbor")) {
            const auto* gfx=attr(s,n,"gfx");
            insertions.push_back({gfx->value,gfx->valueEnd-gfx->value,ascii<C>(t.c_str())});
        }
        const char* key=nullptr; const char* target=nullptr;
        bool actorClone=false;
        if(kind==Kind::Objects&&tag(s,n,"actor")&&has(s,n,"name","neighbor")) {
            key="name"; target=t.c_str(); actorClone=true;
        } else if((kind==Kind::Graphics||kind==Kind::Animations)&&tag(s,n,"object")&&has(s,n,"name","neighbor")) {
            key="name";target=t.c_str();
        } else if(kind==Kind::Objects) {
            // The copied actor block already contains its own copied actions.
            bool inNeighbor=false;
            for(size_t p=n.parent;p!=static_cast<size_t>(-1);p=nodes[p].parent)
                if(tag(s,nodes[p],"actor")&&has(s,nodes[p],"name","neighbor"))inNeighbor=true;
            if(inNeighbor)continue;
            if(tag(s,n,"action")&&has(s,n,"actor","neighbor")) { key="actor"; target=t.c_str(); }
            else if(tag(s,n,"hotspot")&&has(s,n,"name","neighbor")) { key="name"; target=t.c_str(); }
            else if(tag(s,n,"hotspot")&&has(s,n,"name","neighbor_out")) { key="name"; target=tOut.c_str(); }
        } else if(kind==Kind::Animations&&tag(s,n,"animation")) {
            if(has(s,n,"name","neighbor_enter")) { key="name"; target=tEnter.c_str(); }
            else if(has(s,n,"name","neighbor_leave")) { key="name"; target=tLeave.c_str(); }
        }
        if(!key)continue;
        bool authored=false;
        for(const auto& other:nodes) {
            if(other.parent!=n.parent||s.compare(other.name,other.nameEnd-other.name,s,n.name,n.nameEnd-n.name)!=0
                ||!has(s,other,key,target))continue;
            if(tag(s,n,"action")) {
                const auto* a=attr(s,n,"name"); const auto* b=attr(s,other,"name");
                if(!a||!b||s.compare(a->value,a->valueEnd-a->value,s,b->value,b->valueEnd-b->value)!=0)continue;
            }
            authored=true; break;
        }
        if(authored)continue;
        Text<C> copy=s.substr(n.start,n.end-n.start);
        std::vector<Edit> changes;
        const auto* header=attr(s,n,key);
        changes.push_back({header->value-n.start,header->valueEnd-header->value,ascii<C>(target)});
        if(kill) {
            // Only the XML adapter needs this attribute: on a second pass it
            // must not mistake its own compatibility copy for an authored kill.
            const size_t close=n.openEnd-n.start-(s[n.openEnd-2]=='/'?2:1);
            changes.push_back({close,0,ascii<C>(" secondneighborfallback=\"1\"")});
        }
        if(kind==Kind::Objects)doorClips(n,n.start,changes,tEnter,tLeave);
        if(actorClone&&kind==Kind::Objects) {
            const auto* gfx=attr(s,n,"gfx");
            if(gfx&&equals(s,gfx->value,gfx->valueEnd,"neighbor"))
                changes.push_back({gfx->value-n.start,gfx->valueEnd-gfx->value,ascii<C>(t.c_str())});
        }
        if(actorClone) for(size_t j=i+1;j<nodes.size()&&nodes[j].start<n.end;++j) {
            const auto& child=nodes[j];
            if(kind==Kind::Objects&&(!attr(s,child,"actor")||has(s,child,"actor","neighbor")||has(s,child,"actor",t.c_str())))
                doorClips(child,n.start,changes,tEnter,tLeave);
            if(const auto* a=attr(s,child,"actor");a&&equals(s,a->value,a->valueEnd,"neighbor"))
                changes.push_back({a->value-n.start,a->valueEnd-a->value,ascii<C>(t.c_str())});
            if(tag(s,child,"hotspot")) {
                const auto* a=attr(s,child,"name");
                if(a&&equals(s,a->value,a->valueEnd,"neighbor"))
                    changes.push_back({a->value-n.start,a->valueEnd-a->value,ascii<C>(t.c_str())});
                else if(a&&equals(s,a->value,a->valueEnd,"neighbor_out"))
                    changes.push_back({a->value-n.start,a->valueEnd-a->value,ascii<C>(tOut.c_str())});
            }
        }
        std::sort(changes.begin(),changes.end(),[](const Edit& a,const Edit& b){return a.at>b.at;});
        for(const auto& e:changes)copy.replace(e.at,e.length,e.value);
        insertions.push_back({n.end,0,ascii<C>("\n")+copy}); ++result.copies;
    }
    }
    std::stable_sort(insertions.begin(),insertions.end(),[](const Edit& a,const Edit& b){return a.at>b.at;});
    for(const auto& e:insertions)result.text.replace(e.at,e.length,e.value);
    return result;
}
}

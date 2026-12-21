#pragma once
#include "XmlAliases.h"
#include <array>
#include <map>
#include <string>
#include <utility>
#include <vector>

// The optional level resource describes weights, not new native reaction modes.
namespace ReactRules {
inline constexpr size_t maxBytes=128u*1024u, maxRules=256, maxChoices=32;
struct Choice { std::wstring action; unsigned weight; };
using Choices=std::vector<Choice>;
using Rules=std::map<std::pair<unsigned,unsigned>,Choices>;

inline bool fail(std::string& error,const char* why) { error=why;return false; }
inline bool number(const std::string& s,unsigned lo,unsigned hi,unsigned& out) {
    if(s.empty()||s.size()>9)return false;
    unsigned n=0;
    for(char c:s) {
        if(c<'0'||c>'9')return false;
        n=n*10u+static_cast<unsigned>(c-'0');
    }
    if(n<lo||n>hi)return false;
    out=n;return true;
}
inline bool actionName(const std::string& s) {
    if(s.empty()||s.size()>64)return false;
    for(char c:s)if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||
        (c>='0'&&c<='9')||c=='_'||c=='-'||c=='.'||c=='/'))return false;
    return true;
}
inline bool parse(const std::string& bytes,Rules& output,std::string& error) {
    namespace X=SecondNeighborXml;
    if(bytes.empty()||bytes.size()>maxBytes)return fail(error,"expected a UTF-8 XML file up to 128 KiB");
    std::string xml=bytes;
    size_t pos=0;
    if(xml.compare(0,3,"\xef\xbb\xbf")==0) { xml.replace(0,3,3,' ');pos=3; }
    while(pos<xml.size()&&X::space(xml[pos]))++pos;
    if(xml.compare(pos,5,"<?xml")==0&&pos+5<xml.size()&&X::space(xml[pos+5])) {
        const auto end=xml.find("?>",pos+6);
        if(end==xml.npos)return fail(error,"unclosed XML declaration");
        xml.replace(pos,end+2-pos,end+2-pos,' ');
    }
    // Strip only comments and the optional declaration. No DTD, entities, CDATA
    // or other processing instructions are part of this data format.
    for(size_t at=0;(at=xml.find('<',at))!=xml.npos;) {
        if(xml.compare(at,4,"<!--")==0) {
            const auto end=xml.find("-->",at+4);
            if(end==xml.npos)return fail(error,"unclosed XML comment");
            xml.replace(at,end+3-at,end+3-at,' ');at=end+3;
        } else {
            if(xml.compare(at,2,"<!")==0||xml.compare(at,2,"<?")==0)
                return fail(error,"unsupported XML declaration");
            ++at;
        }
    }
    std::vector<X::Node> nodes;
    if(!X::parse(xml,nodes)||nodes.empty()||!X::tag(xml,nodes.front(),"reacts")||
       !nodes.front().attributes.empty())return fail(error,"expected <reacts> root without attributes");
    // Shared XML scanning accepts fragments and text. This format is one tree
    // of data-only elements, so enforce both the parent and text boundaries.
    std::vector<std::pair<size_t,size_t>> ranges;
    ranges.reserve(nodes.size()*2);
    for(const auto& n:nodes) {
        ranges.emplace_back(n.start,n.openEnd);
        if(n.end!=n.openEnd)ranges.emplace_back(xml.rfind('<',n.end-1),n.end);
    }
    std::sort(ranges.begin(),ranges.end());
    size_t boundary=0;
    for(const auto& r:ranges) {
        if(r.first<boundary||r.second>xml.size()||r.first>r.second)
            return fail(error,"invalid XML tag boundaries");
        for(size_t i=boundary;i<r.first;++i)if(!X::space(xml[i]))return fail(error,"unexpected XML text");
        boundary=r.second;
    }
    for(size_t i=boundary;i<xml.size();++i)if(!X::space(xml[i]))return fail(error,"unexpected XML text");

    Rules staging;
    std::map<size_t,Choices*> parents;
    auto value=[&](const X::Node& node,const char* key) {
        const auto* a=X::attr(xml,node,key);
        return a?xml.substr(a->value,a->valueEnd-a->value):std::string{};
    };
    for(size_t i=1;i<nodes.size();++i) {
        const auto& n=nodes[i];
        if(n.parent==0&&X::tag(xml,n,"react")&&n.attributes.size()==2) {
            unsigned anger=0,mode=0;
            if(staging.size()>=maxRules||!number(value(n,"anger"),0,100,anger)||!number(value(n,"mode"),0,100,mode))
                return fail(error,"react needs 0..100 anger and mode (at most 256 rules)");
            auto added=staging.emplace(std::make_pair(anger,mode),Choices{});
            if(!added.second)return fail(error,"duplicate anger/mode pair");
            parents.emplace(i,&added.first->second);
        } else if(X::tag(xml,n,"action")&&n.attributes.size()==2) {
            const auto parent=parents.find(n.parent);
            const auto name=value(n,"name");
            unsigned weight=0;
            if(parent==parents.end()||!actionName(name)||!number(value(n,"score"),1,10000,weight)||
               parent->second->size()>=maxChoices)return fail(error,"action needs name and integer score 1..10000 (at most 32 per rule)");
            const std::wstring action(name.begin(),name.end());
            for(const auto& old:*parent->second)if(old.action==action)return fail(error,"duplicate action in react");
            parent->second->push_back({action,weight});
        } else return fail(error,"unexpected XML element or attributes");
    }
    if(staging.empty())return fail(error,"reacts has no rules");
    for(const auto& entry:staging)if(entry.second.empty())return fail(error,"react must have actions");
    output=std::move(staging);error.clear();return true;
}

inline const Choices* find(const Rules& rules,unsigned anger,unsigned mode) {
    const auto at=rules.find({anger,mode});
    return at==rules.end()?nullptr:&at->second;
}

// Only the low bit of the authored mode carries the original level-result
// policy. When a use was chosen, suppress the built-in extra shout, not the
// native scoring job or its existing children.
inline unsigned replaceShoutMode(unsigned mode) { return (mode&1u)|2u; }

template<class Step>
void project(Step& result,const Step& original,Step use) {
    result=original;
    result.mode=replaceShoutMode(original.mode);
    result.container=true;
    result.children.push_back(std::move(use));
}

template<class Available,class Draw>
const Choice* pick(const Choices& choices,Available available,Draw draw) {
    if(choices.empty()||choices.size()>maxChoices)return nullptr;
    std::array<const Choice*,maxChoices> live{};
    size_t count=0;unsigned weightSum=0;
    for(const auto& c:choices)if(c.weight>=1&&c.weight<=10000&&available(c.action)) {
        weightSum+=c.weight;live[count++]=&c;
    }
    if(!weightSum)return nullptr;
    auto roll=draw(weightSum); // uniform 0..weightSum-1, once per attempt
    if(roll>=weightSum)return nullptr;
    for(size_t i=0;i<count;++i) {
        if(roll<live[i]->weight)return live[i];
        roll-=live[i]->weight;
    }
    return nullptr;
}
}

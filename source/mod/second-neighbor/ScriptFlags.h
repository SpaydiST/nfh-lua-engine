#pragma once
// Object flags for scripts. objects.xml is read as the game loads it:
//   <flag name="hideout"/>        a game flag; the game keeps reading it itself
//   <scriptflag name="spooky"/>   a flag only scripts know. It is cut out of
//                                 the text before the game's parser sees it,
//                                 so the game never meets an unknown name.
// Both kinds are remembered per object name; a later load of the same object
// (another level) replaces the earlier list.
#include <map>
#include <mutex>
namespace ScriptFlags {
static std::mutex guard;
static std::map<std::wstring,std::vector<std::wstring>> flags;
template<class C> static std::wstring wideName(const std::basic_string<C>& s,size_t begin,size_t end) {
    std::wstring out;
    for(size_t i=begin;i<end;++i)out.push_back(static_cast<wchar_t>(static_cast<std::make_unsigned_t<C>>(s[i])));
    return out;
}
// Records the flags of every object in the text and removes <scriptflag> elements.
template<class C> static void scan(std::basic_string<C>& xml) {
    using namespace SecondNeighborXml;
    std::vector<Node> nodes;
    if(!parse(xml,nodes))return;
    std::map<std::wstring,std::vector<std::wstring>> found;
    std::vector<std::pair<size_t,size_t>> cuts;
    for(const auto& n:nodes) {
        // Every top-level named element is a thing of the level: <object>, <actor>, <door>...
        const bool top=n.parent>=nodes.size();
        const bool custom=tag(xml,n,"scriptflag");
        if(top&&!custom&&!tag(xml,n,"flag")) { if(const auto* a=attr(xml,n,"name"))found[wideName(xml,a->value,a->valueEnd)]; continue; }
        if(!custom&&!tag(xml,n,"flag"))continue;
        if(custom&&n.end>n.start)cuts.emplace_back(n.start,n.end);
        if(n.parent>=nodes.size())continue;
        const Node& owner=nodes[n.parent];
        const auto* objectName=attr(xml,owner,"name");
        const auto* flagName=attr(xml,n,"name");
        if(!objectName||!flagName||owner.parent<nodes.size())continue;
        const std::wstring name=wideName(xml,flagName->value,flagName->valueEnd);
        if(name.empty()||name.size()>64||name.find(L',')!=name.npos)continue;
        found[wideName(xml,objectName->value,objectName->valueEnd)].push_back(name);
    }
    {
        std::lock_guard<std::mutex> lock(guard);
        for(auto& entry:found)flags[entry.first]=std::move(entry.second);
    }
    for(size_t i=cuts.size();i--;)xml.erase(cuts[i].first,cuts[i].second-cuts[i].first);
}
// "a,b,c" or empty.
static std::wstring list(const std::wstring& object) {
    std::lock_guard<std::mutex> lock(guard);
    const auto it=flags.find(object);
    std::wstring out;
    if(it!=flags.end())for(const auto& f:it->second) { if(!out.empty())out.push_back(L',');out+=f; }
    return out;
}
}

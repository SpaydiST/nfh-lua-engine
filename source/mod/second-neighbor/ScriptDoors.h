#pragma once
// Passages between two rooms declared by scripts (door.define in init.lua). The game's own
// door machinery is used, written as ordinary XML while the level files are read:
//   objects.xml  <door name="from/to" gfx="doorleft"> hotspots, goto, enter/leave actions, flag </door>
//                and the same for "to/from" (stock doors come in such pairs)
//   level.xml    in room "from": <door name="from/to" layer position/> and
//                <neighbor name="to" costs doorin="from/to" doorout="to/from"/>; the same in room "to"
// Records come with the script sprites: "@door \t from \t to \t gfx \t layer \t x \t y \t bx \t by \t costs".
// The door looks like the stock door of that graphics (doorleft, doorback); the timings and hotspots
// are the stock ones. A door or room that is missing is reported and skipped.
#include <set>
#include <string>
#include <vector>

namespace ScriptDoors {
namespace Xml=SecondNeighborXml;
struct Door { std::wstring from,to,gfx; int layer=1,x=0,y=0,bx=0,by=0,costs=1000; };
static bool plain(const std::wstring& s) {
    if(s.empty())return false;
    for(wchar_t c:s)if(c<0x20||c>0x7e||c==L'"'||c==L'<'||c==L'>'||c==L'&'||c==L'\\'||c==L'/'||c==L'\t')return false;
    return true;
}
static std::vector<Door> parse(const std::wstring& records) {
    std::vector<Door> out;
    size_t from=0;
    while(from<records.size()&&out.size()<128) {
        size_t end=records.find(L'\n',from);if(end==std::wstring::npos)end=records.size();
        const std::wstring line=records.substr(from,end-from);from=end+1;
        if(line.compare(0,6,L"@door\t"))continue;
        std::vector<std::wstring> f;size_t at=6;
        for(;;) { size_t t=line.find(L'\t',at);f.push_back(line.substr(at,t==std::wstring::npos?std::wstring::npos:t-at));if(t==std::wstring::npos)break;at=t+1; }
        if(f.size()!=9||!plain(f[0])||!plain(f[1])||!plain(f[2])||f[0]==f[1])continue;
        if(f[2]!=L"doorleft"&&f[2]!=L"doorback"&&f[2]!=L"none")continue;
        Door d;d.from=f[0];d.to=f[1];d.gfx=f[2];
        d.layer=_wtoi(f[3].c_str());d.x=_wtoi(f[4].c_str());d.y=_wtoi(f[5].c_str());d.bx=_wtoi(f[6].c_str());d.by=_wtoi(f[7].c_str());d.costs=_wtoi(f[8].c_str());
        if(d.layer<0||d.layer>99)d.layer=1;
        if(d.costs<0||d.costs>100000)d.costs=1000;
        out.push_back(d);
    }
    return out;
}
// One stock-shaped door block; name = "from/to".
static std::wstring block(const std::wstring& name,const std::wstring& gfx) {
    const bool back=gfx==L"doorback";
    const std::wstring woody=back?L"483/370":L"400/420",woodyOut=back?L"483/370":L"410/420",neighbor=back?L"463/370":L"400/420",neighborOut=back?L"463/370":L"400/420";
    std::wstring s=L"<door name=\""+name+L"\""+(gfx==L"none"?std::wstring():L" gfx=\""+gfx+L"\"")+L">\r\n";
    s+=L"\t<hotspot name=\"woody\" offset=\""+woody+L"\"/>\r\n\t<hotspot name=\"neighbor\" offset=\""+neighbor+L"\"/>\r\n";
    s+=L"\t<hotspot name=\"woody_out\" offset=\""+woodyOut+L"\"/>\r\n\t<hotspot name=\"neighbor_out\" offset=\""+neighborOut+L"\"/>\r\n";
    s+=L"\t<stdaction name=\"goto\"/>\r\n";
    s+=back?L"\t<action name=\"enter\" actor=\"woody\" actoranim=\"inv\" objanim=\"woody_enter\" objnextanim=\"ms\" time=\"9\" noise=\"0\"/>\r\n"
             L"\t<action name=\"leave\" actor=\"woody\" actoranim=\"inv\" objanim=\"woody_leave\" objnextanim=\"ms\" actornextanim=\"ms2\" time=\"25\" noise=\"0\"/>\r\n"
             L"\t<action name=\"enter\" actor=\"neighbor\" actoranim=\"inv\" objanim=\"neighbor_enter\" objnextanim=\"ms\" time=\"11\" noise=\"0\"/>\r\n"
             L"\t<action name=\"leave\" actor=\"neighbor\" actoranim=\"inv\" objanim=\"neighbor_leave\" objnextanim=\"ms\" actornextanim=\"ms3\" time=\"22\" noise=\"0\"/>\r\n"
           :L"\t<action name=\"enter\" actor=\"woody\" actoranim=\"inv\" objanim=\"woody_enter\" objnextanim=\"ms\" time=\"18\" noise=\"0\"/>\r\n"
             L"\t<action name=\"leave\" actor=\"woody\" actoranim=\"inv\" objanim=\"woody_leave\" objnextanim=\"ms\" actornextanim=\"ms1\" time=\"24\" noise=\"0\"/>\r\n"
             L"\t<action name=\"enter\" actor=\"neighbor\" actoranim=\"inv\" objanim=\"neighbor_enter\" objnextanim=\"ms\" time=\"19\" noise=\"0\"/>\r\n"
             L"\t<action name=\"leave\" actor=\"neighbor\" actoranim=\"inv\" objanim=\"neighbor_leave\" objnextanim=\"ms\" actornextanim=\"ms1\" time=\"19\" noise=\"0\"/>\r\n";
    s+=L"\t<flag name=\""+std::wstring(back?L"doordown":L"doorleft")+L"\"/>\r\n</door>\r\n";
    return s;
}
enum class File { Objects,Level };
template<class C> struct Result { Xml::Text<C> text; unsigned added=0; bool valid=true; };
template<class C> static Result<C> inject(const Xml::Text<C>& s,const std::vector<Door>& doors,File file,std::vector<std::string>& report) {
    Result<C> result{s};
    if(doors.empty())return result;
    std::vector<Xml::Node> nodes;
    if(s.size()>16u*1024u*1024u||!Xml::parse(s,nodes)) { result.valid=false;return result; }
    constexpr size_t none=static_cast<size_t>(-1);
    struct Edit { size_t at; Xml::Text<C> value; };
    std::vector<Edit> edits;
    Xml::Text<C> top;
    std::set<std::wstring> seen;
    for(const auto& d:doors) {
        const std::wstring there=d.from+L"/"+d.to,back=d.to+L"/"+d.from;
        const std::string label="script door "+PathXml::utf8(there)+": ";
        if(file==File::Objects) {
            for(const auto& name:{there,back}) {
                bool present=false;
                for(const auto& n:nodes)if(Xml::tag(s,n,"door")&&ScriptSprites::value(s,n,"name")==name) { present=true;break; }
                if(present||!seen.insert(name).second)continue;
                top+=ScriptSprites::text<C>(block(name,d.gfx));
                ++result.added;
            }
            report.push_back(label+"door pair added to objects.xml ("+PathXml::utf8(d.gfx)+")");
            continue;
        }
        struct Side { std::wstring room,name,toRoom,doorOut; int x,y; };
        const Side sides[2]={Side{d.from,there,d.to,back,d.x,d.y},Side{d.to,back,d.from,there,d.bx,d.by}};
        for(const Side& side:sides) {
            size_t room=none;
            for(size_t i=0;i<nodes.size();++i)if(Xml::tag(s,nodes[i],"room")&&ScriptSprites::value(s,nodes[i],"name")==side.room) { room=i;break; }
            if(room==none||nodes[room].end==nodes[room].openEnd) { report.push_back(label+"not placed, room "+PathXml::utf8(side.room)+" is not in level.xml");continue; }
            bool present=false;
            for(size_t i=0;i<nodes.size();++i)if(nodes[i].parent==room&&Xml::tag(s,nodes[i],"door")&&ScriptSprites::value(s,nodes[i],"name")==side.name)present=true;
            if(present)continue;
            const size_t close=s.rfind(static_cast<C>('<'),nodes[room].end-1);
            if(close==Xml::Text<C>::npos||close<nodes[room].openEnd) { result.valid=false;return result; }
            edits.push_back({close,ScriptSprites::text<C>(L"\t<door name=\""+side.name+L"\" layer=\""+std::to_wstring(d.layer)+L"\" position=\""+std::to_wstring(side.x)+L"/"+std::to_wstring(side.y)+L"\"/>\r\n"
                L"\t<neighbor name=\""+side.toRoom+L"\" costs=\""+std::to_wstring(d.costs)+L"\" doorin=\""+side.name+L"\" doorout=\""+side.doorOut+L"\"/>\r\n")});
            report.push_back(label+"placed in room "+PathXml::utf8(side.room));
            ++result.added;
        }
    }
    if(!top.empty()) {
        size_t at=0;
        if(!ScriptSprites::topInsert(s,nodes,at)) { result.valid=false;return result; }
        edits.push_back({at,Xml::ascii<C>("\r\n")+top});
    }
    std::sort(edits.begin(),edits.end(),[](const Edit& a,const Edit& b){ return a.at>b.at; });
    for(const auto& e:edits)result.text.insert(e.at,e.value);
    return result;
}
}

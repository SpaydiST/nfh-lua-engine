#pragma once
// Objects taken from another level (object.borrow{ from = "level_peep:lir/tv" } in a
// script). While this level's files load, the other level's own definitions are copied in:
//   objects.xml  its <object|door|actor name="..."> block (actions included), renamed if asked
//   gfxdata.xml  the <object name="gfx"> block of its graphics (unless this level has it)
//   anims.xml    the <object name="gfx"> block of its animations (unless this level has it)
//   level.xml    with a room: <object name layer position> as in its own level.xml
// The source files are the game's own (data\gamedata.bnd, <level>/<file>.xml); pictures are
// shared by all levels in gfxdata.bnd, so the copied graphics load the usual way.
// Records come with the script sprites: "@borrow \t from level \t from name \t name \t room \t layer".
#include <map>
#include <string>
#include <vector>

namespace ScriptBorrow {
namespace Xml=SecondNeighborXml;
struct Borrow { std::wstring fromLevel,fromName,name,room; int layer=-1; };
static std::vector<Borrow> parse(const std::wstring& records) {
    std::vector<Borrow> out;
    size_t from=0;
    while(from<records.size()&&out.size()<256) {
        size_t end=records.find(L'\n',from);if(end==std::wstring::npos)end=records.size();
        const std::wstring line=records.substr(from,end-from);from=end+1;
        if(line.compare(0,8,L"@borrow\t"))continue;
        std::vector<std::wstring> f;size_t at=8;
        for(;;) { size_t t=line.find(L'\t',at);f.push_back(line.substr(at,t==std::wstring::npos?std::wstring::npos:t-at));if(t==std::wstring::npos)break;at=t+1; }
        if(f.size()!=5||f[0].empty()||f[1].empty()||f[2].empty())continue;
        bool safe=true;
        for(int i=0;i<4;++i)for(wchar_t c:f[i])if(c<0x20||c>0x7e||c==L'"'||c==L'<'||c==L'>'||c==L'&'||c==L'\\')safe=false;
        if(!safe||f[0].find(L"..")!=std::wstring::npos)continue;
        Borrow b;b.fromLevel=f[0];b.fromName=f[1];b.name=f[2];b.room=f[3];
        b.layer=_wtoi(f[4].c_str());if(b.layer<-1||b.layer>99)b.layer=-1;
        out.push_back(b);
    }
    return out;
}
// The other level's file, as text with wide characters (UTF-16 with BOM, else bytes as Latin-1).
static std::wstring (*sourceOverride)(const std::wstring& level,const std::wstring& file);    // tests only
static std::wstring dataOverride;                                                              // tests only
static std::wstring source(const std::wstring& level,const std::wstring& file) {
    if(sourceOverride)return sourceOverride(level,file);
    const auto data=dataOverride.empty()?ModStorage::dataRoot():dataOverride;
    if(data.empty())return {};
    const auto bytes=ModResources::read(data+L"\\gamedata.bnd",level+L"\\"+file,8u*1024u*1024u);
    std::wstring out;
    if(bytes.size()>=3&&bytes[0]==0xef&&bytes[1]==0xbb&&bytes[2]==0xbf) {                  // UTF-8 with BOM
        const int n=MultiByteToWideChar(CP_UTF8,0,reinterpret_cast<const char*>(bytes.data()+3),static_cast<int>(bytes.size()-3),nullptr,0);
        if(n>0) { out.resize(n);MultiByteToWideChar(CP_UTF8,0,reinterpret_cast<const char*>(bytes.data()+3),static_cast<int>(bytes.size()-3),out.data(),n); }
        return out;
    }
    if(bytes.size()>=2&&((bytes[0]==0xff&&bytes[1]==0xfe)||(bytes[0]==0xfe&&bytes[1]==0xff))) {
        const bool big=bytes[0]==0xfe;
        for(size_t i=2;i+1<bytes.size();i+=2)out.push_back(static_cast<wchar_t>(big?(bytes[i]<<8)|bytes[i+1]:bytes[i]|(bytes[i+1]<<8)));
    } else for(BYTE b:bytes)out.push_back(static_cast<wchar_t>(b));
    return out;
}
static std::wstring value(const std::wstring& s,const Xml::Node& n,const char* key) {
    const auto* a=Xml::attr(s,n,key);
    return a?s.substr(a->value,a->valueEnd-a->value):std::wstring();
}
// A top-level element <object|door|actor name=want> of a parsed file: its index or -1.
static size_t topElement(const std::wstring& s,const std::vector<Xml::Node>& nodes,const std::wstring& want,bool anyTag) {
    constexpr size_t none=static_cast<size_t>(-1);
    for(size_t i=0;i<nodes.size();++i) {
        const auto& n=nodes[i];
        const bool top=n.parent==none||(n.parent!=none&&nodes[n.parent].parent==none&&!Xml::tag(s,nodes[n.parent],"object"));   // anims: inside <all_objects>
        if(!top)continue;
        if(!(Xml::tag(s,n,"object")||(anyTag&&(Xml::tag(s,n,"door")||Xml::tag(s,n,"actor")))))continue;
        if(value(s,n,"name")==want)return i;
    }
    return none;
}
// Copy text of one element, with its name attribute changed when asked. Pictures are found by
// graphics key + "/" + file, so a renamed object without gfx= keeps its old key explicitly.
static std::wstring copyElement(const std::wstring& s,const Xml::Node& n,const std::wstring& rename) {
    std::wstring text=s.substr(n.start,n.end-n.start);
    if(!rename.empty()) {
        const auto* a=Xml::attr(s,n,"name");
        if(a&&a->value>=n.start&&a->valueEnd<=n.end) {
            const std::wstring old=s.substr(a->value,a->valueEnd-a->value);
            const size_t quote=a->valueEnd-n.start;                   // closing quote of name="..."
            if(!Xml::attr(s,n,"gfx")&&quote<text.size())text.insert(quote+1,L" gfx=\""+old+L"\"");
            text.replace(a->value-n.start,a->valueEnd-a->value,rename);
        }
    }
    return text;
}
template<class C> static Xml::Text<C> narrowTo(const std::wstring& w,bool& ok) {
    Xml::Text<C> out;out.reserve(w.size());
    for(wchar_t c:w) { if(sizeof(C)==1&&c>0xff) { ok=false;return {}; } out.push_back(static_cast<C>(c)); }
    return out;
}
template<class C> static std::wstring widen(const Xml::Text<C>& s) {
    std::wstring out;out.reserve(s.size());
    for(C c:s)out.push_back(static_cast<wchar_t>(static_cast<std::make_unsigned_t<C>>(c)));
    return out;
}
enum class File { Objects,Graphics,Animations,Level };
template<class C> struct Result { Xml::Text<C> text; unsigned added=0; bool valid=true; };
// The graphics name of an object in its own level's objects.xml (gfx attribute, else its name).
static std::wstring graphicsOf(const Borrow& b) {
    const std::wstring s=source(b.fromLevel,L"objects.xml");
    std::vector<Xml::Node> nodes;
    if(s.empty()||!Xml::parse(s,nodes))return {};
    const size_t i=topElement(s,nodes,b.fromName,false);
    if(i==static_cast<size_t>(-1))return {};
    const std::wstring gfx=value(s,nodes[i],"gfx");
    return gfx.empty()?b.fromName:gfx;
}
template<class C> static Result<C> inject(const Xml::Text<C>& target,const std::vector<Borrow>& borrows,File file,std::vector<std::string>& report) {
    Result<C> result{target};
    if(borrows.empty())return result;
    std::vector<Xml::Node> nodes;
    if(target.size()>16u*1024u*1024u||!Xml::parse(target,nodes)) { result.valid=false;return result; }
    const std::wstring wide=widen(target);
    constexpr size_t none=static_cast<size_t>(-1);
    struct Edit { size_t at; std::wstring value; };
    std::vector<Edit> edits;
    std::wstring top;
    std::vector<std::wstring> added;
    for(const auto& b:borrows) {
        const std::string label="borrowed "+PathXml::utf8(b.fromLevel)+":"+PathXml::utf8(b.fromName)+" as "+PathXml::utf8(b.name)+": ";
        if(file==File::Level) {
            if(b.room.empty())continue;                                     // waits for object.place
            size_t room=none;
            for(size_t i=0;i<nodes.size();++i)if(Xml::tag(wide,nodes[i],"room")&&value(wide,nodes[i],"name")==b.room) { room=i;break; }
            if(room==none||nodes[room].end==nodes[room].openEnd) { report.push_back(label+"not placed, room "+PathXml::utf8(b.room)+" is not in level.xml");continue; }
            bool present=false;
            for(const auto& n:nodes)if(n.parent!=none&&Xml::tag(wide,n,"object")&&value(wide,n,"name")==b.name)present=true;
            if(present)continue;
            // layer and position as in its own level.xml
            std::wstring layer=L"4",position=L"0/0";
            const std::wstring src=source(b.fromLevel,L"level.xml");
            std::vector<Xml::Node> sn;
            if(!src.empty()&&Xml::parse(src,sn))for(const auto& n:sn)
                if(n.parent!=none&&Xml::tag(src,n,"object")&&value(src,n,"name")==b.fromName) {
                    if(!value(src,n,"layer").empty())layer=value(src,n,"layer");
                    if(!value(src,n,"position").empty())position=value(src,n,"position");
                    break;
                }
            if(b.layer>=0)layer=std::to_wstring(b.layer);
            const size_t close=wide.rfind(L'<',nodes[room].end-1);
            if(close==std::wstring::npos||close<nodes[room].openEnd) { result.valid=false;return result; }
            edits.push_back({close,L"\t<object name=\""+b.name+L"\" layer=\""+layer+L"\" position=\""+position+L"\"/>\r\n"});
            report.push_back(label+"placed in room "+PathXml::utf8(b.room)+", layer "+PathXml::utf8(layer));
            ++result.added;
            continue;
        }
        const std::wstring key=file==File::Objects?b.name:graphicsOf(b);
        if(key.empty()) { if(file==File::Objects)report.push_back(label+"left out, "+PathXml::utf8(b.fromLevel)+"/objects.xml has no such object");continue; }
        const wchar_t* fileName=file==File::Objects?L"objects.xml":file==File::Graphics?L"gfxdata.xml":L"anims.xml";
        if(topElement(wide,nodes,key,true)!=none||std::find(added.begin(),added.end(),key)!=added.end()) {   // already here
            if(file==File::Objects)report.push_back(label+"left out, this level already has an object named "+PathXml::utf8(key));
            else report.push_back(label+"uses this level's own "+PathXml::utf8(key)+" ("+PathXml::utf8(fileName)+")");
            continue;
        }
        const std::wstring src=source(b.fromLevel,fileName);
        std::vector<Xml::Node> sn;
        if(src.empty()||!Xml::parse(src,sn)) { report.push_back(label+"left out, "+PathXml::utf8(b.fromLevel)+"/"+PathXml::utf8(fileName)+" cannot be read");continue; }
        const size_t found=topElement(src,sn,file==File::Objects?b.fromName:key,false);
        if(found==none) {
            if(file==File::Objects) {
                const bool other=topElement(src,sn,b.fromName,true)!=none;          // a door or an actor
                report.push_back(label+(other?"left out, only objects can be borrowed (doors and actors need their level's routines, triggers and paths)"
                    :"left out, not in "+PathXml::utf8(b.fromLevel)+"/objects.xml"));
            }
            continue;
        }
        top+=copyElement(src,sn[found],file==File::Objects&&b.name!=b.fromName?b.name:L"")+L"\r\n";
        added.push_back(key);
        ++result.added;
        if(file==File::Objects)report.push_back(label+"copied"+(b.room.empty()?std::string(" (not placed: object.place shows it)"):std::string()));
    }
    if(!top.empty()) {
        size_t at=0;
        if(!ScriptSprites::topInsert(target,nodes,at)) { result.valid=false;return result; }
        edits.push_back({at,L"\r\n"+top});
    }
    std::sort(edits.begin(),edits.end(),[](const Edit& a,const Edit& b){ return a.at>b.at; });
    for(const auto& e:edits) {
        bool ok=true;
        auto piece=narrowTo<C>(e.value,ok);
        if(!ok) { report.push_back("borrowed objects: text that this file's encoding cannot hold was left out");continue; }
        result.text.insert(e.at,piece);
    }
    return result;
}
}

#pragma once
// World sprites declared by scripts (gfx.define, pulled from ScriptEnginemod.dll
// through ScriptBridge::sprites). They become ordinary stock-shaped objects:
//   objects.xml  <object name="n" gfx="g"/>
//   gfxdata.xml  <object name="g"><gfxdata><file image="f.tga" offset="x/y"/>...
//   anims.xml    <object name="g"><region/><animation name="ms" type="loop"><frame gfx="f.tga"/>...
//   level.xml    inside <room name="r">: <object name="n" layer="l" position="0/0"/>
// so the game creates, places, draws, animates and hit-tests them itself, and
// loads the pictures the way it loads its own: from gfxdata.bnd, <g>/<frame>.
// Without frames the object reuses graphics g that already exist. A sprite
// whose pictures are not all in gfxdata.bnd is left out of every file: a
// missing picture would stop the level load.
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace ScriptSprites {
namespace Xml=SecondNeighborXml;
struct Anim { std::wstring name,type; std::vector<std::wstring> frames; };
struct Sprite {
    std::wstring name,gfx,room;
    int layer=4,x=0,y=0;
    bool region=false; int rx=0,ry=0,rw=0,rh=0;
    std::vector<Anim> anims;
};
static bool ascii(const std::wstring& s) { for(wchar_t c:s)if(c<0x20||c>0x7e||c==L'"'||c==L'<'||c==L'>'||c==L'&')return false; return true; }
static bool number(const std::wstring& s,int& out) {
    if(s.empty()||s.size()>7)return false;
    size_t i=s[0]==L'-'?1:0; if(i==s.size())return false;
    long v=0; for(;i<s.size();++i) { if(s[i]<L'0'||s[i]>L'9')return false; v=v*10+(s[i]-L'0'); }
    out=static_cast<int>(s[0]==L'-'?-v:v); return true;
}
static std::vector<std::wstring> split(const std::wstring& s,wchar_t sep) {
    std::vector<std::wstring> out; size_t from=0;
    for(;;) { size_t at=s.find(sep,from); out.push_back(s.substr(from,at==std::wstring::npos?std::wstring::npos:at-from)); if(at==std::wstring::npos)break; from=at+1; }
    return out;
}
// Records: name \t gfx \t room \t layer \t x \t y \t region \t rx \t ry \t rw \t rh \t anims
static std::vector<Sprite> parse(const std::wstring& records) {
    std::vector<Sprite> out;
    for(const auto& line:split(records,L'\n')) {
        if(line.empty())continue;
        const auto f=split(line,L'\t');
        if(f.size()!=12)continue;
        bool plain=true; for(const auto& field:f)if(!ascii(field))plain=false;
        if(!plain)continue;
        Sprite s; s.name=f[0]; s.gfx=f[1]; s.room=f[2];
        int region=0;
        if(s.name.empty()||s.gfx.empty()||s.gfx.find(L"..")!=std::wstring::npos||!number(f[3],s.layer)||!number(f[4],s.x)||!number(f[5],s.y)||!number(f[6],region)
            ||!number(f[7],s.rx)||!number(f[8],s.ry)||!number(f[9],s.rw)||!number(f[10],s.rh))continue;
        s.region=region!=0;
        bool ok=true;
        if(!f[11].empty())for(const auto& item:split(f[11],L';')) {
            const auto p=split(item,L':');
            if(p.size()!=3||p[0].empty()) { ok=false;break; }
            Anim a; a.name=p[0]; a.type=p[1]; a.frames=split(p[2],L',');
            for(const auto& fr:a.frames)if(fr.empty()||fr.find(L'/')!=std::wstring::npos||fr.find(L'\\')!=std::wstring::npos)ok=false;
            s.anims.push_back(a);
        }
        if(ok&&(!s.anims.empty()||s.gfx!=s.name)&&out.size()<256)out.push_back(std::move(s));
    }
    return out;
}

// ---- pictures ---------------------------------------------------------------
static std::mutex sourceMutex;
static std::vector<BYTE> (*pictureOverride)(const std::wstring&);   // tests only
static std::set<std::wstring> (*foldersOverride)();                  // tests only
static ModResources::Reader* graphicsArchive() {
    static std::unique_ptr<ModResources::Reader> bundle;
    if(!bundle) { const auto data=ModStorage::dataRoot(); if(data.empty())return nullptr; bundle.reset(new(std::nothrow) ModResources::Reader(data+L"\\gfxdata.bnd")); }
    return bundle&&bundle->ready?bundle.get():nullptr;
}
// A picture as the game would load it: gfxdata.bnd, "<gfx>/<frame>".
static std::vector<BYTE> readPicture(const std::wstring& relative) {
    if(pictureOverride)return pictureOverride(relative);
    std::lock_guard<std::mutex> lock(sourceMutex);
    ModResources::Reader* bundle=graphicsArchive();
    if(!bundle)return {};
    mz_zip_archive_file_stat info{};
    if(!bundle->stat(relative,info)||info.m_uncomp_size>32u*1024u*1024u)return {};
    std::vector<BYTE> bytes(static_cast<size_t>(info.m_uncomp_size));
    if(!mz_zip_reader_extract_to_mem(&bundle->zip,info.m_file_index,bytes.data(),bytes.size(),0))return {};
    return bytes;
}
// Picture folders present in gfxdata.bnd (lower case), read once.
static bool graphicsFolder(const std::wstring& gfx) {
    std::wstring wanted=gfx; for(auto& c:wanted)c=static_cast<wchar_t>(towlower(c));
    if(foldersOverride) { const auto f=foldersOverride(); return f.count(wanted)!=0; }
    std::lock_guard<std::mutex> lock(sourceMutex);
    static std::set<std::wstring> folders;static bool read;
    if(!read) {
        read=true;
        if(ModResources::Reader* bundle=graphicsArchive()) {
            const mz_uint count=mz_zip_reader_get_num_files(&bundle->zip);
            for(mz_uint i=0;i<count&&i<200000;++i) {
                char name[512];
                if(!mz_zip_reader_get_filename(&bundle->zip,i,name,sizeof(name)))continue;
                std::wstring path;for(const char* p=name;*p;++p)path.push_back(static_cast<wchar_t>(towlower(static_cast<unsigned char>(*p=='\\'?'/':*p))));
                const size_t slash=path.find_last_of(L'/');
                if(slash!=std::wstring::npos)folders.insert(path.substr(0,slash));
            }
        }
    }
    return folders.count(wanted)!=0;
}
// Width/height of a TGA (header at 12/14) or BMP (BITMAPINFOHEADER at 18/22).
static bool pictureSize(const std::vector<BYTE>& b,int& w,int& h) {
    if(b.size()>=26&&b[0]=='B'&&b[1]=='M') {
        w=*reinterpret_cast<const int*>(&b[18]); h=*reinterpret_cast<const int*>(&b[22]); if(h<0)h=-h;
        return w>0&&h>0&&w<=8192&&h<=8192;
    }
    if(b.size()<18)return false;
    w=b[12]|(b[13]<<8); h=b[14]|(b[15]<<8);
    return (b[2]==2||b[2]==10||b[2]==3||b[2]==11)&&w>0&&h>0&&w<=8192&&h<=8192;
}
// ---- checks --------------------------------------------------------------------
// All frames present in gfxdata.bnd and readable (or, without frames, the reused
// picture folder exists there); the first frame's size gives the default mouse area.
static bool ready(const Sprite& s,std::string& why,int& w,int& h) {
    w=h=0;
    if(s.anims.empty()) {
        if(!graphicsFolder(s.gfx)) { why="gfx "+PathXml::utf8(s.gfx)+" is not a picture folder in gfxdata.bnd";return false; }
        return true;
    }
    std::set<std::wstring> seen;
    for(const auto& a:s.anims)for(const auto& f:a.frames) {
        if(!seen.insert(f).second)continue;
        const auto bytes=readPicture(s.gfx+L"/"+f);
        int fw=0,fh=0;
        if(bytes.empty()) { why="frame "+PathXml::utf8(s.gfx)+"/"+PathXml::utf8(f)+" not found in gfxdata.bnd";return false; }
        if(!pictureSize(bytes,fw,fh)) { why="frame "+PathXml::utf8(f)+" is not a readable TGA/BMP";return false; }
        if(!w) { w=fw;h=fh; }
    }
    return true;
}
template<class C> static Xml::Text<C> text(const std::wstring& s) { Xml::Text<C> out; for(wchar_t c:s)out.push_back(static_cast<C>(c)); return out; }
template<class C> static std::wstring value(const Xml::Text<C>& s,const Xml::Node& n,const char* key) {
    std::wstring out;
    if(const auto* a=Xml::attr(s,n,key))for(size_t i=a->value;i<a->valueEnd;++i)out.push_back(static_cast<wchar_t>(static_cast<std::make_unsigned_t<C>>(s[i])));
    return out;
}
// Where top-level objects go: before the closing tag of a single wrapping root
// (anims.xml <all_objects>), otherwise after the last top-level element.
template<class C> static bool topInsert(const Xml::Text<C>& s,const std::vector<Xml::Node>& nodes,size_t& at) {
    constexpr size_t none=static_cast<size_t>(-1);
    size_t roots=0,last=none;
    for(size_t i=0;i<nodes.size();++i)if(nodes[i].parent==none) { ++roots;last=i; }
    if(last==none) { at=s.size();return true; }
    const auto& n=nodes[last];
    if(roots==1&&!Xml::tag(s,n,"object")) {
        if(n.end==n.openEnd)return false;                  // empty self-closing root: leave alone
        at=s.rfind(static_cast<C>('<'),n.end-1);
        return at!=Xml::Text<C>::npos&&at>=n.openEnd;
    }
    at=n.end;return true;
}
enum class File { Objects,Graphics,Animations,Level };
template<class C> struct Result { Xml::Text<C> text; unsigned added=0; bool valid=true; };
// One file of a level being read. report: log lines (objects.xml and level.xml only, so each sprite is told once).
template<class C> static Result<C> inject(const Xml::Text<C>& s,const std::vector<Sprite>& sprites,File file,std::vector<std::string>& report) {
    Result<C> result{s};
    if(sprites.empty())return result;
    std::vector<Xml::Node> nodes;
    if(s.size()>16u*1024u*1024u||!Xml::parse(s,nodes)) { result.valid=false;return result; }
    constexpr size_t none=static_cast<size_t>(-1);
    struct Edit { size_t at; Xml::Text<C> value; };
    std::vector<Edit> edits;
    Xml::Text<C> top;
    const Xml::Text<C> nl=Xml::ascii<C>("\r\n");
    std::set<std::wstring> addedKeys;
    for(const auto& sp:sprites) {
        const std::string label="script sprite "+PathXml::utf8(sp.name)+": ";
        int w=0,h=0; std::string why;
        if(!ready(sp,why,w,h)) { if(file==File::Objects)report.push_back(label+"left out, "+why);continue; }
        // objects.xml and level.xml are keyed by the object, gfxdata.xml and anims.xml by its graphics.
        const std::wstring& key=(file==File::Graphics||file==File::Animations)?sp.gfx:sp.name;
        if((file==File::Graphics||file==File::Animations)&&sp.anims.empty())continue;   // reuses existing graphics
        bool present=false;
        for(const auto& n:nodes)if(Xml::tag(s,n,"object")&&value(s,n,"name")==key) { present=true;break; }
        if(present||!addedKeys.insert(key).second)continue;    // already in this file (or stock graphics of that name), or shared by an earlier sprite
        std::wstring add;
        const std::wstring off=std::to_wstring(sp.x)+L"/"+std::to_wstring(sp.y);
        if(file==File::Objects) add=L"<object name=\""+sp.name+L"\" gfx=\""+sp.gfx+L"\">\r\n</object>\r\n";
        else if(file==File::Graphics) {
            add=L"<object name=\""+sp.gfx+L"\">\r\n\t<gfxdata>\r\n";
            std::set<std::wstring> seen;
            for(const auto& a:sp.anims)for(const auto& f:a.frames)if(seen.insert(f).second)add+=L"\t\t<file image=\""+f+L"\" offset=\""+off+L"\"/>\r\n";
            add+=L"\t</gfxdata>\r\n</object>\r\n";
        } else if(file==File::Animations) {
            const int rx=sp.region?sp.rx:sp.x,ry=sp.region?sp.ry:sp.y,rw=sp.region?sp.rw:w,rh=sp.region?sp.rh:h;
            add=L"\t<object name=\""+sp.gfx+L"\">\r\n\t\t<region position=\""+std::to_wstring(rx)+L"/"+std::to_wstring(ry)
                +L"\" size=\""+std::to_wstring(rw)+L"/"+std::to_wstring(rh)+L"\"/>\r\n";
            for(const auto& a:sp.anims) {
                add+=L"\t\t<animation name=\""+a.name+L"\" type=\""+a.type+L"\">\r\n";
                for(const auto& f:a.frames)add+=L"\t\t\t<frame gfx=\""+f+L"\"/>\r\n";
                add+=L"\t\t</animation>\r\n";
            }
            add+=L"\t</object>\r\n";
        } else {
            if(sp.room.empty())continue;                       // defined but placed later by a script (object.place)
            size_t room=none;
            for(size_t i=0;i<nodes.size();++i)if(Xml::tag(s,nodes[i],"room")&&value(s,nodes[i],"name")==sp.room) { room=i;break; }
            if(room==none||nodes[room].end==nodes[room].openEnd) { report.push_back(label+"not placed, room "+PathXml::utf8(sp.room)+" is not in level.xml");continue; }
            const size_t close=s.rfind(static_cast<C>('<'),nodes[room].end-1);
            if(close==Xml::Text<C>::npos||close<nodes[room].openEnd) { result.valid=false;return result; }
            edits.push_back({close,text<C>(L"\t<object name=\""+sp.name+L"\" layer=\""+std::to_wstring(sp.layer)+L"\" position=\"0/0\"/>\r\n")});
            report.push_back(label+"placed in room "+PathXml::utf8(sp.room)+", layer "+std::to_string(sp.layer));
            ++result.added;
            continue;
        }
        top+=text<C>(add);
        ++result.added;
        if(file==File::Objects)report.push_back(label+"added ("+std::to_string(w)+"x"+std::to_string(h)+")");
    }
    if(!top.empty()) {
        size_t at=0;
        if(!topInsert(s,nodes,at)) { result.valid=false;return result; }
        edits.push_back({at,nl+top});
    }
    std::sort(edits.begin(),edits.end(),[](const Edit& a,const Edit& b){ return a.at>b.at; });
    for(const auto& e:edits)result.text.insert(e.at,e.value);
    return result;
}
}

#pragma once
// World sprites declared by scripts (gfx.define in init.lua). Like
// ScriptActionDefs, the list is plain C++ data that SecondNeighbormod.dll pulls
// (export ScriptEngineSprites) while the game reads a level's objects.xml,
// gfxdata.xml, anims.xml and level.xml; it writes ordinary stock-shaped XML, so
// the game itself creates, places, draws, animates and hit-tests the sprite.
#include <cwchar>
#include <mutex>
#include <cwctype>
#include <map>
#include <string>
#include <vector>

namespace ScriptSpriteDefs {
struct Animation { std::wstring name,type; std::vector<std::wstring> frames; };
struct Def {
    std::wstring level,name,gfx,room;  // gfx = picture folder in gfxdata.bnd (default: name)
    int x=0,y=0,layer=4;               // picture position in the room (gfxdata offset)
    bool region=false; int rx=0,ry=0,rw=0,rh=0;   // mouse area; default = first frame
    std::vector<Animation> animations; // the first one is "ms"
};
inline std::mutex guard;
inline std::vector<Def> defs;
inline bool part(const std::wstring& s,size_t most,bool slash) {
    if(s.empty()||s.size()>most)return false;
    for(wchar_t c:s)if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||(c>=L'0'&&c<=L'9')||c==L'_'||c==L'-'||c==L'.'||(slash&&c==L'/')))return false;
    return s.find(L"..")==std::wstring::npos;
}
inline bool add(const Def& d,std::string& problem) {
    if(!part(d.name,64,true)||d.name.back()==L'/') { problem="name must be letters, digits, _ - . /"; return false; }
    if(!d.gfx.empty()&&(!part(d.gfx,64,true)||d.gfx.back()==L'/')) { problem="gfx must be a picture folder such as lir/tv"; return false; }
    if(!part(d.level,32,false)) { problem="level must be a level folder name such as level_peep"; return false; }
    if(!d.room.empty()&&!part(d.room,32,true)) { problem="room must be a room name such as lir"; return false; }
    if(d.layer<0||d.layer>99) { problem="layer must be 0..99"; return false; }
    if(d.x<-20000||d.x>20000||d.y<-20000||d.y>20000) { problem="x and y must be -20000..20000"; return false; }
    if(d.region&&(d.rw<0||d.rh<0||d.rw>20000||d.rh>20000)) { problem="region size must be 0..20000"; return false; }
    if(d.animations.size()>16) { problem="up to 16 animations"; return false; }
    if(d.animations.empty()&&(d.gfx.empty()||d.gfx==d.name)) { problem="frames are needed unless gfx reuses existing graphics"; return false; }
    for(const auto& a:d.animations) {
        if(!part(a.name,32,false)) { problem="animation names: letters, digits, _"; return false; }
        if(a.type!=L"loop"&&a.type!=L"oneshot") { problem="animation type must be loop or oneshot"; return false; }
        if(a.frames.empty()||a.frames.size()>128) { problem="each animation needs 1..128 frames"; return false; }
        for(const auto& f:a.frames) {
            const size_t n=f.size();
            if(!part(f,64,false)||n<5||(_wcsicmp(f.c_str()+n-4,L".tga")&&_wcsicmp(f.c_str()+n-4,L".bmp"))) { problem="frames are .tga/.bmp file names inside the sprite folder"; return false; }
        }
    }
    std::lock_guard<std::mutex> lock(guard);
    for(auto& old:defs)if(old.name==d.name&&!_wcsicmp(old.level.c_str(),d.level.c_str())) { old=d; return true; }
    if(defs.size()>=256) { problem="too many sprites (256)"; return false; }
    defs.push_back(d);
    return true;
}
// An object taken from another level ("level_peep:lir/tv"): its objects.xml block, its
// graphics and animations are copied into this level when it loads; with a room it is
// also placed there (as in its own level.xml), without one object.place shows it later.
struct Borrow { std::wstring level,fromLevel,fromName,name,room; int layer=-1; };
inline std::vector<Borrow> borrows;
inline bool borrow(const Borrow& b,std::string& problem) {
    if(!part(b.level,32,false)||!part(b.fromLevel,32,false)) { problem="levels are level folder names such as level_peep"; return false; }
    if(!part(b.fromName,64,true)||!part(b.name,64,true)) { problem="names must be letters, digits, _ - . /"; return false; }
    if(!b.room.empty()&&!part(b.room,32,true)) { problem="room must be a room name such as lir"; return false; }
    if(b.layer<-1||b.layer>99) { problem="layer must be 0..99"; return false; }
    std::lock_guard<std::mutex> lock(guard);
    for(auto& old:borrows)if(old.name==b.name&&!_wcsicmp(old.level.c_str(),b.level.c_str())) { old=b; return true; }
    if(borrows.size()>=256) { problem="too many borrowed objects (256)"; return false; }
    borrows.push_back(b);
    return true;
}
// A passage between two rooms (door.define): the door pair and the neighbor links are written into the level files.
struct Door { std::wstring level,from,to,gfx; int layer=1,x=0,y=0,bx=0,by=0,costs=1000; };
inline std::vector<Door> doors;
inline bool door(const Door& d,std::string& problem) {
    if(!part(d.level,32,false)) { problem="level must be a level folder name such as level_peep"; return false; }
    if(!part(d.from,32,false)||!part(d.to,32,false)||d.from==d.to) { problem="from and to are two different room names such as kit and lir"; return false; }
    if(d.gfx!=L"doorleft"&&d.gfx!=L"doorback"&&d.gfx!=L"none") { problem="gfx must be doorleft, doorback or none"; return false; }
    if(d.layer<0||d.layer>99||d.costs<0||d.costs>100000) { problem="layer must be 0..99 and costs 0..100000"; return false; }
    for(int v:{d.x,d.y,d.bx,d.by})if(v<-20000||v>20000) { problem="positions must be -20000..20000"; return false; }
    std::lock_guard<std::mutex> lock(guard);
    for(auto& old:doors)if(old.from==d.from&&old.to==d.to&&!_wcsicmp(old.level.c_str(),d.level.c_str())) { old=d; return true; }
    if(doors.size()>=128) { problem="too many doors (128)"; return false; }
    doors.push_back(d);
    return true;
}
// A new actor (actor.define): a copy of "neighbor" under another name, optionally placed in a room.
// It reuses neighbor's definition, graphics and animations; pictures come from "<name>/" in gfxdata.bnd
// when authored there, else from neighbor's. It takes its walking route from neighbor_path.json.
struct Actor { std::wstring level,name,room; int layer=4,x=0,y=0; };
inline std::vector<Actor> actors;
inline bool actor(const Actor& a,std::string& problem) {
    if(!part(a.name,32,false)||a.name.find(L'.')!=std::wstring::npos) { problem="name must be letters, digits, _ -"; return false; }
    static const wchar_t* const taken[]={L"neighbor",L"neighbor2",L"woody",L"mother",L"olga",L"dog",L"cat"};
    for(const wchar_t* t:taken)if(!_wcsicmp(a.name.c_str(),t)) { problem="that name belongs to a stock actor"; return false; }
    if(!part(a.level,32,false)) { problem="level must be a level folder name such as level_peep"; return false; }
    if(!a.room.empty()&&!part(a.room,32,true)) { problem="room must be a room name such as lir"; return false; }
    if(a.layer<0||a.layer>99||a.x<-20000||a.x>20000||a.y<-20000||a.y>20000) { problem="layer 0..99, x and y -20000..20000"; return false; }
    std::lock_guard<std::mutex> lock(guard);
    for(auto& old:actors)if(!_wcsicmp(old.name.c_str(),a.name.c_str())&&!_wcsicmp(old.level.c_str(),a.level.c_str())) { old=a; return true; }
    if(actors.size()>=6) { problem="up to 6 new actors (path slots 2..7)"; return false; }
    actors.push_back(a);
    return true;
}
// XML extensions (xml.attribute): an attribute the game does not know, accepted on a tag of level.xml / objects.xml.
// The level loader removes it before the game reads the file and remembers it; scripts get it at level start.
struct XmlRule { std::wstring tag,name; };     // name may end with * (a prefix, such as sight*)
inline std::vector<XmlRule> xmlRules;
inline bool xmlRule(const XmlRule& r,std::string& problem) {
    std::wstring name=r.name;
    if(!name.empty()&&name.back()==L'*')name.pop_back();
    if(name.empty()||name.size()>32||!part(name,32,false)||name.find(L'.')!=std::wstring::npos||name.find(L'-')!=std::wstring::npos) { problem="name must be letters, digits, _ (a trailing * makes it a prefix)"; return false; }
    static const wchar_t* const stock[]={L"name",L"position",L"layer",L"room",L"type",L"x",L"y",L"gfx",L"anim"};
    for(const wchar_t* s:stock)if(!_wcsicmp(name.c_str(),s)&&r.name.back()!=L'*') { problem="that attribute belongs to the game"; return false; }
    if(r.tag!=L"*"&&(!part(r.tag,32,false)||r.tag.find(L'.')!=std::wstring::npos)) { problem="tag must be an element name such as actor, or *"; return false; }
    std::lock_guard<std::mutex> lock(guard);
    for(const auto& old:xmlRules)if(old.tag==r.tag&&old.name==r.name)return true;
    if(xmlRules.size()>=32) { problem="too many XML attributes (32)"; return false; }
    xmlRules.push_back(r);
    return true;
}
// What the loader found (folder|file -> lines "file\ttag\tname\tparent\tkey=value|key=value").
inline std::map<std::wstring,std::vector<std::wstring>> xmlSeen;
inline void seenSet(const std::wstring& folder,const std::wstring& file,const std::wstring& lines) {
    std::wstring key=folder;for(auto& c:key)c=static_cast<wchar_t>(towlower(c));
    std::vector<std::wstring> list;size_t at=0;
    while(at<lines.size()&&list.size()<2048) { size_t end=lines.find(L'\n',at);if(end==lines.npos)end=lines.size();if(end>at)list.push_back(lines.substr(at,end-at));at=end+1; }
    std::lock_guard<std::mutex> lock(guard);
    xmlSeen[key+L"|"+file]=std::move(list);
}
inline std::wstring seenText(const std::wstring& folder) {
    std::wstring key=folder;for(auto& c:key)c=static_cast<wchar_t>(towlower(c));
    std::lock_guard<std::mutex> lock(guard);
    std::wstring out;
    for(const wchar_t* file:{L"objects",L"level"}) {
        const auto it=xmlSeen.find(key+L"|"+file);
        if(it!=xmlSeen.end())for(const auto& l:it->second)out+=l+L"\n";
    }
    return out;
}
inline void clear() { std::lock_guard<std::mutex> lock(guard); defs.clear(); borrows.clear(); doors.clear(); actors.clear(); xmlRules.clear(); xmlSeen.clear(); }
inline size_t count() { std::lock_guard<std::mutex> lock(guard); return defs.size(); }
// One line per sprite of that level folder:
// name \t gfx \t room \t layer \t x \t y \t region(0|1) \t rx \t ry \t rw \t rh \t anims
// anims = "name:type:frame,frame;name:type:frame"
inline std::wstring records(const std::wstring& folder) {
    std::lock_guard<std::mutex> lock(guard);
    std::wstring out;
    if(folder==L"*") {   // every level's actors: the shared neighbor graphics (generic/) are cloned for all of them
        for(const auto& a:actors)out+=L"@actor\t"+a.name+L"\t\t0\t0\t0\n";
        return out;
    }
    for(const auto& d:defs) {
        if(_wcsicmp(d.level.c_str(),folder.c_str()))continue;
        out+=d.name+L"\t"+(d.gfx.empty()?d.name:d.gfx)+L"\t"+d.room+L"\t"+std::to_wstring(d.layer)+L"\t"+std::to_wstring(d.x)+L"\t"+std::to_wstring(d.y)+L"\t"
            +(d.region?L"1":L"0")+L"\t"+std::to_wstring(d.rx)+L"\t"+std::to_wstring(d.ry)+L"\t"+std::to_wstring(d.rw)+L"\t"+std::to_wstring(d.rh)+L"\t";
        for(size_t i=0;i<d.animations.size();++i) {
            if(i)out.push_back(L';');
            out+=d.animations[i].name+L":"+d.animations[i].type+L":";
            for(size_t f=0;f<d.animations[i].frames.size();++f) { if(f)out.push_back(L',');out+=d.animations[i].frames[f]; }
        }
        out.push_back(L'\n');
    }
    // Borrowed objects: @borrow \t from level \t from name \t name \t room \t layer (-1 = as in its level)
    for(const auto& b:borrows) {
        if(_wcsicmp(b.level.c_str(),folder.c_str()))continue;
        out+=L"@borrow\t"+b.fromLevel+L"\t"+b.fromName+L"\t"+b.name+L"\t"+b.room+L"\t"+std::to_wstring(b.layer)+L"\n";
    }
    // Doors: @door 	 from 	 to 	 gfx 	 layer 	 x 	 y 	 bx 	 by 	 costs
    for(const auto& d:doors) {
        if(_wcsicmp(d.level.c_str(),folder.c_str()))continue;
        out+=L"@door\t"+d.from+L"\t"+d.to+L"\t"+d.gfx+L"\t"+std::to_wstring(d.layer)+L"\t"+std::to_wstring(d.x)+L"\t"+std::to_wstring(d.y)+L"\t"+std::to_wstring(d.bx)+L"\t"+std::to_wstring(d.by)+L"\t"+std::to_wstring(d.costs)+L"\n";
    }
    // XML attributes: @xml \t tag \t name
    for(const auto& r:xmlRules)out+=L"@xml\t"+r.tag+L"\t"+r.name+L"\n";
    // Actors: @actor \t name \t room \t layer \t x \t y
    for(const auto& a:actors) {
        if(_wcsicmp(a.level.c_str(),folder.c_str()))continue;
        out+=L"@actor\t"+a.name+L"\t"+a.room+L"\t"+std::to_wstring(a.layer)+L"\t"+std::to_wstring(a.x)+L"\t"+std::to_wstring(a.y)+L"\n";
    }
    return out;
}
}

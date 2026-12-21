#pragma once
// Extra dialog XML attributes that the game's own parser ignores. The mod reads
// them from the same file and applies them after the game has built the page.
//   <animation name=".." time="120" type="loop|oneshot|pingpong" play="false"
//              button="yes" state="std|hover|down">
//       <image gfx=".." time="400" sfx="sfx/but2.wav" offset="x/y" event="name"/>
//   <button name=".." draw="x/y">       graphic drawn away from the hit area
#include <cstdint>
#include <string>
#include <vector>

namespace MenuXml {
// Analyze a UTF-8 copy. The native XML loader must still receive the original bytes.
inline std::string normalize(const std::string& bytes) {
    if(bytes.size()>=3 && bytes.compare(0,3,"\xef\xbb\xbf")==0)return bytes.substr(3);
    const bool little=bytes.size()>=2 && bytes.compare(0,2,"\xff\xfe")==0;
    const bool big=bytes.size()>=2 && bytes.compare(0,2,"\xfe\xff")==0;
    if(!little && !big)return bytes;
    const auto unit=[&](size_t i)->std::uint32_t {
        const auto a=static_cast<unsigned char>(bytes[i]), b=static_cast<unsigned char>(bytes[i+1]);
        return little?a|(std::uint32_t{b}<<8):(std::uint32_t{a}<<8)|b;
    };
    const auto byte=[](std::uint32_t c) { return static_cast<char>(static_cast<unsigned char>(c)); };
    std::string out;
    out.reserve(bytes.size()/2);
    for(size_t i=2;i+1<bytes.size();i+=2) {
        auto cp=unit(i);
        if(cp>=0xd800 && cp<=0xdbff && i+3<bytes.size()) {
            const auto low=unit(i+2);
            if(low>=0xdc00 && low<=0xdfff) { cp=0x10000+((cp-0xd800)<<10)+(low-0xdc00);i+=2; }
        }
        if(cp>=0xd800 && cp<=0xdfff)cp=0xfffd;
        if(cp<0x80)out+=byte(cp);
        else if(cp<0x800) { out+=byte(0xc0|(cp>>6));out+=byte(0x80|(cp&63)); }
        else {
            if(cp>=0x10000) { out+=byte(0xf0|(cp>>18));out+=byte(0x80|((cp>>12)&63)); }
            else out+=byte(0xe0|(cp>>12));
            out+=byte(0x80|((cp>>6)&63));out+=byte(0x80|(cp&63));
        }
    }
    if(bytes.size()%2)out+="\xef\xbf\xbd";
    return out;
}
enum Mode { Loop=0,OneShot=1,PingPong=2 };
enum State { Std=0,Hover=1,Down=2 };
struct Animation {
    std::string name,button;
    int time=0;                  // 0 = keep the game's 83 ms
    int mode=-1;                 // -1 = not given
    int play=-1;                 // -1 = not given, 0 stopped, 1 playing
    int state=Hover;
    std::vector<int> times;      // per frame, 0 = default
    std::vector<std::string> sounds,events;   // per frame, empty = none
    std::vector<int> dx,dy;      // per frame draw shift
    std::vector<char> moved;     // per frame: offset given
    bool custom=false;
};
struct Button { std::string name; int x=0,y=0; };
struct Extras {
    std::vector<Animation> animations;
    std::vector<Button> buttons;
    std::vector<std::string> problems;
};
inline bool number(const std::string& text,int low,int high,int& out) {
    if(text.empty()||text.size()>9)return false;
    size_t i=text[0]=='-'?1:0;
    if(i==text.size())return false;
    long value=0;
    for(;i<text.size();++i) { if(text[i]<'0'||text[i]>'9')return false; value=value*10+(text[i]-'0'); }
    if(text[0]=='-')value=-value;
    if(value<low||value>high)return false;
    out=static_cast<int>(value);return true;
}
inline bool point(const std::string& text,int& x,int& y) {
    const size_t slash=text.find('/');
    return slash!=std::string::npos&&number(text.substr(0,slash),-100000,100000,x)&&number(text.substr(slash+1),-100000,100000,y);
}
// A sound path for the game's own file system: forward or back slashes, no parent folders, no drive.
inline bool soundPath(const std::string& text) {
    if(text.empty()||text.size()>200||text.find("..")!=std::string::npos||text.find(':')!=std::string::npos||text[0]=='/'||text[0]=='\\')return false;
    for(unsigned char c:text)if(c<0x20||c>0x7e||c=='"'||c=='<'||c=='>'||c=='|'||c=='*'||c=='?')return false;
    return true;
}
inline bool eventName(const std::string& text) {
    if(text.empty()||text.size()>32)return false;
    for(char c:text)if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'))return false;
    return true;
}
inline bool modeOf(const std::string& text,int& mode) {
    if(text=="loop")mode=Loop; else if(text=="oneshot")mode=OneShot; else if(text=="pingpong")mode=PingPong; else return false;
    return true;
}
inline bool stateOf(const std::string& text,int& state) {
    if(text=="std")state=Std; else if(text=="hover")state=Hover; else if(text=="down")state=Down; else return false;
    return true;
}
struct Tag { std::string name; std::vector<std::pair<std::string,std::string>> attributes; bool closing=false,empty=false; };
inline const std::string* attribute(const Tag& tag,const char* name) {
    for(const auto& a:tag.attributes)if(a.first==name)return &a.second;
    return nullptr;
}
// Reads the tag that starts at xml[i]=='<'; leaves i after it.
inline bool readTag(const std::string& xml,size_t& i,Tag& tag) {
    const size_t n=xml.size();
    auto space=[&](char c) { return c==' '||c=='\t'||c=='\r'||c=='\n'; };
    ++i;
    if(i<n&&xml[i]=='/') { tag.closing=true;++i; }
    while(i<n&&!space(xml[i])&&xml[i]!='>'&&xml[i]!='/')tag.name.push_back(xml[i++]);
    for(;;) {
        while(i<n&&space(xml[i]))++i;
        if(i>=n)return false;
        if(xml[i]=='>') { ++i;return true; }
        if(xml[i]=='/') { tag.empty=true;++i;continue; }
        std::string key;
        while(i<n&&!space(xml[i])&&xml[i]!='='&&xml[i]!='>'&&xml[i]!='/')key.push_back(xml[i++]);
        while(i<n&&space(xml[i]))++i;
        if(i>=n||xml[i]!='=') { if(key.empty())return false; continue; }
        ++i;
        while(i<n&&space(xml[i]))++i;
        if(i>=n||(xml[i]!='"'&&xml[i]!='\''))return false;
        const char quote=xml[i++];
        const size_t end=xml.find(quote,i);
        if(end==std::string::npos)return false;
        tag.attributes.emplace_back(key,xml.substr(i,end-i));
        i=end+1;
    }
}
// dialogs/loading.xml: the loading screen (not a game page, the mod reads it itself).
//   <loading>
//     <background image="loading.tga"/>
//     <progressbar offset="214/473"><image back="gui/progress_back.tga" front="gui/progress_front.tga"/></progressbar>
//   </loading>
struct Loading {
    std::string background,barBack,barFront;   // gfxdata.bnd paths, empty = the game's own
    bool placed=false;int x=214,y=473;
    std::vector<std::string> problems;
};
inline Loading scanLoading(const std::string& bytes) {
    const auto xml=normalize(bytes);
    Loading out;bool bar=false;
    auto picture=[&](const Tag& tag,const char* key,std::string& into,const char* where) {
        if(auto* v=attribute(tag,key)) {
            if(soundPath(*v))into=*v;
            else out.problems.push_back(std::string(where)+key+"=\""+*v+"\" must be a picture path such as gui/progress_back.tga");
        }
    };
    for(size_t i=0;i<xml.size();) {
        if(xml[i]!='<') { ++i;continue; }
        if(!xml.compare(i,4,"<!--")) { const size_t end=xml.find("-->",i+4); if(end==std::string::npos)break; i=end+3;continue; }
        if(i+1<xml.size()&&(xml[i+1]=='?'||xml[i+1]=='!')) { const size_t end=xml.find('>',i); if(end==std::string::npos)break; i=end+1;continue; }
        Tag tag;
        if(!readTag(xml,i,tag))break;
        if(tag.name=="progressbar") { bar=!tag.closing&&!tag.empty;if(tag.closing)continue;
            if(auto* v=attribute(tag,"offset")) {
                if(point(*v,out.x,out.y))out.placed=true;
                else out.problems.push_back("progressbar offset=\""+*v+"\" must be x/y");
            }
        } else if(tag.closing)continue;
        else if(tag.name=="background")picture(tag,"image",out.background,"background ");
        else if(tag.name=="image"&&bar) { picture(tag,"back",out.barBack,"progressbar image ");picture(tag,"front",out.barFront,"progressbar image "); }
    }
    return out;
}
inline Extras scan(const std::string& bytes) {
    const auto xml=normalize(bytes);
    Extras out;
    Animation current;bool inside=false;
    auto finish=[&] {
        if(!inside)return;
        inside=false;
        if(!current.custom)return;
        if(current.name.empty())out.problems.push_back("an <animation> with time/type/play/button needs a name");
        else out.animations.push_back(current);
    };
    for(size_t i=0;i<xml.size();) {
        if(xml[i]!='<') { ++i;continue; }
        if(!xml.compare(i,4,"<!--")) { const size_t end=xml.find("-->",i+4); if(end==std::string::npos)break; i=end+3;continue; }
        if(i+1<xml.size()&&(xml[i+1]=='?'||xml[i+1]=='!')) { const size_t end=xml.find('>',i); if(end==std::string::npos)break; i=end+1;continue; }
        Tag tag;
        if(!readTag(xml,i,tag))break;
        if(tag.name=="animation") {
            finish();
            if(tag.closing)continue;
            current=Animation();inside=true;
            const std::string where="animation '"+(attribute(tag,"name")?*attribute(tag,"name"):std::string())+"': ";
            if(auto* v=attribute(tag,"name"))current.name=*v;
            if(auto* v=attribute(tag,"time")) { if(number(*v,1,600000,current.time))current.custom=true; else out.problems.push_back(where+"time=\""+*v+"\" must be 1..600000 (milliseconds)"); }
            if(auto* v=attribute(tag,"type")) { if(modeOf(*v,current.mode))current.custom=true; else out.problems.push_back(where+"type=\""+*v+"\" must be loop, oneshot or pingpong"); }
            if(auto* v=attribute(tag,"play")) {
                if(*v=="true"||*v=="false") { current.play=*v=="true";current.custom=true; }
                else out.problems.push_back(where+"play=\""+*v+"\" must be true or false");
            }
            if(auto* v=attribute(tag,"button")) { current.button=*v;current.custom=true; }
            if(auto* v=attribute(tag,"state")) {
                if(!stateOf(*v,current.state))out.problems.push_back(where+"state=\""+*v+"\" must be std, hover or down");
                else if(current.button.empty())out.problems.push_back(where+"state needs button=\"...\"");
            }
            if(tag.empty)finish();
        } else if(tag.name=="image"&&inside&&!tag.closing) {
            int time=0;
            if(auto* v=attribute(tag,"time")) {
                if(number(*v,1,600000,time))current.custom=true;
                else { time=0;out.problems.push_back("animation '"+current.name+"': image time=\""+*v+"\" must be 1..600000 (milliseconds)"); }
            }
            current.times.push_back(time);
            const std::string where="animation '"+current.name+"': image ";
            std::string sound,event;int x=0,y=0;char moved=0;
            if(auto* v=attribute(tag,"sfx")) {
                if(soundPath(*v)) { sound=*v;current.custom=true; }
                else out.problems.push_back(where+"sfx=\""+*v+"\" must be a sound file path such as sfx/but2.wav");
            }
            if(auto* v=attribute(tag,"offset")) {
                if(point(*v,x,y)) { moved=1;current.custom=true; }
                else { x=y=0;out.problems.push_back(where+"offset=\""+*v+"\" must be x/y"); }
            }
            if(auto* v=attribute(tag,"event")) {
                if(eventName(*v)) { event=*v;current.custom=true; }
                else out.problems.push_back(where+"event=\""+*v+"\" must be letters, digits or _ (up to 32)");
            }
            current.sounds.push_back(sound);current.events.push_back(event);
            current.dx.push_back(x);current.dy.push_back(y);current.moved.push_back(moved);
        } else if(tag.name=="button"&&!tag.closing) {
            if(auto* v=attribute(tag,"draw")) {
                Button button;
                if(auto* name=attribute(tag,"name"))button.name=*name;
                if(button.name.empty())out.problems.push_back("a <button> with draw=\"x/y\" needs a name");
                else if(!point(*v,button.x,button.y))out.problems.push_back("button '"+button.name+"': draw=\""+*v+"\" must be x/y");
                else out.buttons.push_back(button);
            }
        }
    }
    finish();
    return out;
}
}

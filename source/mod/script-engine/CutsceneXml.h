#pragma once
// dialogs/cutscenes.xml (gamedata.bnd; a copy in modloader.bnd wins): what cutscenes exist and when they play.
//   <cutscenes>
//     <cutscene name="intro1" type="video" file="level_peep/intro.mp4" on="level.intro" level="level_peep"
//               mode="freeze" skippable="true" once="false"/>
//     <cutscene name="dream" type="scene" file="dream" on="menu.start"/>          (scene: scripts/cutscenes/dream.lua)
//     <cutscene name="titles" type="frames" file="cutscenes/titles" fps="12" sound="sfx/titles.wav" on="menu.credits"/>
//   </cutscenes>
// on = level.intro | level.outro | level.start | level.win | level.lose | menu.start | menu.credits | menu.<button>
// or empty (only cutscene.play("name") from Lua starts it).
#include <string>
#include <vector>
#include "MenuXml.h"

namespace CutsceneXml {
enum Type { Video=0,Scene=1,Frames=2 };
struct Entry {
    std::string name,file,on,level,sound;
    int type=Video;
    bool live=false;          // mode="live": the game keeps running (scenes only); default "freeze"
    bool skippable=true,once=false;
    int fps=24;               // frames only
};
struct Result { std::vector<Entry> entries;std::vector<std::string> problems; };
inline bool levelId(const std::string& text) {
    if(text.empty()||text.size()>64)return false;
    for(char c:text)if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-'))return false;
    return true;
}
inline bool eventOk(const std::string& text) {
    static const char* fixed[]={"level.intro","level.outro","level.start","level.win","level.lose","menu.start","menu.credits"};
    for(const char* name:fixed)if(text==name)return true;
    return text.size()>5&&!text.compare(0,5,"menu.")&&MenuXml::eventName(text.substr(5));
}
inline bool boolean(const std::string& text,bool& out) {
    if(text=="true"||text=="yes"||text=="1") { out=true;return true; }
    if(text=="false"||text=="no"||text=="0") { out=false;return true; }
    return false;
}
inline Result scan(const std::string& xml) {
    Result out;
    for(size_t i=0;i<xml.size();) {
        if(xml[i]!='<') { ++i;continue; }
        if(!xml.compare(i,4,"<!--")) { const size_t end=xml.find("-->",i+4); if(end==std::string::npos)break; i=end+3;continue; }
        if(i+1<xml.size()&&(xml[i+1]=='?'||xml[i+1]=='!')) { const size_t end=xml.find('>',i); if(end==std::string::npos)break; i=end+1;continue; }
        MenuXml::Tag tag;
        if(!MenuXml::readTag(xml,i,tag))break;
        if(tag.name!="cutscene"||tag.closing)continue;
        Entry e;bool bad=false;
        if(auto* v=MenuXml::attribute(tag,"name"))e.name=*v;
        const std::string where="cutscene '"+e.name+"': ";
        if(!MenuXml::eventName(e.name)) { out.problems.push_back("a <cutscene> needs name=\"...\" of letters, digits and _ (up to 32)");continue; }
        for(const auto& old:out.entries)if(old.name==e.name) { out.problems.push_back(where+"the name is used twice; the second one is ignored");bad=true;break; }
        if(bad)continue;
        if(auto* v=MenuXml::attribute(tag,"type")) {
            if(*v=="video")e.type=Video; else if(*v=="scene")e.type=Scene; else if(*v=="frames")e.type=Frames;
            else { out.problems.push_back(where+"type=\""+*v+"\" must be video, scene or frames");continue; }
        }
        if(auto* v=MenuXml::attribute(tag,"file")) {
            if(MenuXml::soundPath(*v))e.file=*v;
            else { out.problems.push_back(where+"file=\""+*v+"\" must be a path inside the archives such as level_peep/intro.mp4");continue; }
        }
        if(e.file.empty()&&e.type!=Scene) { out.problems.push_back(where+"needs file=\"...\"");continue; }
        if(auto* v=MenuXml::attribute(tag,"on")) {
            if(eventOk(*v))e.on=*v;
            else out.problems.push_back(where+"on=\""+*v+"\" must be level.intro, level.outro, level.start, level.win, level.lose, menu.start, menu.credits or menu.<button>; it will only play from Lua");
        }
        if(auto* v=MenuXml::attribute(tag,"level")) {
            if(levelId(*v))e.level=*v;
            else out.problems.push_back(where+"level=\""+*v+"\" is not a level folder name; the cutscene plays on every level");
        }
        if(auto* v=MenuXml::attribute(tag,"mode")) {
            if(*v=="freeze")e.live=false; else if(*v=="live")e.live=true;
            else out.problems.push_back(where+"mode=\""+*v+"\" must be freeze or live");
        }
        if(auto* v=MenuXml::attribute(tag,"skippable"))if(!boolean(*v,e.skippable))out.problems.push_back(where+"skippable=\""+*v+"\" must be true or false");
        if(auto* v=MenuXml::attribute(tag,"once"))if(!boolean(*v,e.once))out.problems.push_back(where+"once=\""+*v+"\" must be true or false");
        if(auto* v=MenuXml::attribute(tag,"fps"))if(!MenuXml::number(*v,1,120,e.fps))out.problems.push_back(where+"fps=\""+*v+"\" must be 1..120");
        if(auto* v=MenuXml::attribute(tag,"sound")) {
            if(MenuXml::soundPath(*v))e.sound=*v;
            else out.problems.push_back(where+"sound=\""+*v+"\" must be a sound file path such as sfx/titles.wav");
        }
        out.entries.push_back(e);
    }
    return out;
}
}

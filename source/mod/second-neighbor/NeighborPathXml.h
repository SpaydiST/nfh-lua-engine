#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <array>
#include <map>
#include <sstream>
#include <string_view>

namespace NeighborPathXml {
enum class Kind { Native, Visit, Move, Wait, Label, Goto, Set, Add, Select,
    Approach, Use, Leave, Replace, Remove, Place, Activity, Speed, React,
    Recover, Event, Test, Complete, Enter, Walk, ObjectState, SelectPet, Align, Sequence, Inventory, Transfer };
struct Step {
    Kind kind=Kind::Wait;
    std::wstring activity,object,action,room,ifObject,unlessObject,lock;
    POINT point{};
    unsigned time=0,pause=0;
    bool run=false;
    std::wstring name,label,variable,value,alternative,ifVariable,equals,compare,
        from,to,type,source,actor,target,checkpoint,resume,item;
    unsigned entry=~0u,anger=0,mode=0,flags=~0u;
    bool enter=true,option=false,repeat=false,activate=true,deferred=false,container=false,boundary=false;
    std::vector<Step> children;
};
struct Actor { bool present=false,loop=true,expanded=false; std::wstring start; std::vector<Step> steps; std::map<std::wstring,size_t> labels; };
// Slots 0 and 1 are the two neighbors (they also own native activities); the other
// slots belong to any other actor named in the file ("woody", "mother", ...).
constexpr size_t maxActors=8;
struct Config {
    std::wstring level; std::array<Actor,maxActors> actors; std::array<std::wstring,maxActors> names;
    Config() { names[0]=L"neighbor";names[1]=L"neighbor2"; }
    // Slot of a name that is in the file already, else -1.
    int find(const std::wstring& name) const { for(size_t i=0;i<maxActors;++i)if(!names[i].empty()&&names[i]==name)return static_cast<int>(i);return -1; }
};
static bool actorName(const std::wstring& text) {
    if(text.empty()||text.size()>64)return false;
    for(wchar_t c:text)if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||(c>=L'0'&&c<=L'9')||c==L'_'))return false;
    return true;
}
// Slot for an actor name from the file: known slot, or the first free one from 2 up. -1 = bad name or full.
static int actorSlot(Config& config,const std::wstring& name) {
    const int known=config.find(name);
    if(known>=0)return known;
    if(!actorName(name))return -1;
    for(size_t i=2;i<maxActors;++i)if(config.names[i].empty()) { config.names[i]=name;return static_cast<int>(i); }
    return -1;
}
constexpr DWORD limit=1024*1024;
static bool fail(std::string& error,const char* text) { error=text; return false; }
static bool number(const std::wstring& text,unsigned& out,unsigned max=1000000) {
    if(text.empty())return false;
    unsigned value=0;
    for(wchar_t c:text) {
        if(c<L'0'||c>L'9'||static_cast<unsigned>(c-L'0')>max
            ||value>(max-static_cast<unsigned>(c-L'0'))/10)return false;
        value=value*10+static_cast<unsigned>(c-L'0');
    }
    out=value; return true;
}
static bool boolean(const std::wstring& text,bool& out) {
    if(text==L"true")out=true;
    else if(text==L"false")out=false;
    else return false;
    return true;
}
static bool coordinate(const std::wstring& text,LONG& out) {
    bool negative=!text.empty()&&text[0]==L'-'; unsigned value=0;
    if(!number(negative?text.substr(1):text,value,1000000))return false;
    out=negative?-static_cast<LONG>(value):static_cast<LONG>(value); return true;
}
static bool position(const std::wstring& text,POINT& out) {
    size_t slash=text.find(L'/');
    return slash!=text.npos&&coordinate(text.substr(0,slash),out.x)&&coordinate(text.substr(slash+1),out.y);
}
static bool identifier(const std::wstring& text) {
    if(text.empty()||text.size()>512)return false;
    for(wchar_t c:text)if(c<32)return false;
    return true;
}
[[maybe_unused]] static bool levelName(const std::wstring& text) {
    if(text.empty()||text.size()>120||text==L"."||text==L"..")return false;
    for(wchar_t c:text)if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')
        ||(c>=L'0'&&c<=L'9')||c==L'_'||c==L'-'))return false;
    // Windows reserved device names also apply to directories.
    std::wstring upper=text; for(auto& c:upper)if(c>=L'a'&&c<=L'z')c-=L'a'-L'A';
    if(upper==L"CON"||upper==L"PRN"||upper==L"AUX"||upper==L"NUL")return false;
    return !(upper.size()==4&&(upper.substr(0,3)==L"COM"||upper.substr(0,3)==L"LPT")
        &&upper[3]>=L'0'&&upper[3]<=L'9');
}
[[maybe_unused]] static std::wstring escape(const std::wstring& text) {
    std::wstring out;
    for(wchar_t c:text) {
        if(c==L'&')out+=L"&amp;"; else if(c==L'<')out+=L"&lt;";
        else if(c==L'>')out+=L"&gt;"; else if(c==L'\"')out+=L"&quot;";
        else out+=c;
    }
    return out;
}
static std::string utf8(const std::wstring& text) {
    if(text.empty())return {};
    int size=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,text.data(),static_cast<int>(text.size()),nullptr,0,nullptr,nullptr);
    if(size<=0)return {};
    std::string out(static_cast<size_t>(size),'\0');
    if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,text.data(),static_cast<int>(text.size()),out.data(),size,nullptr,nullptr))return {};
    return out;
}
using Attributes=std::map<std::wstring,std::wstring>;
static std::wstring take(Attributes& attrs,const wchar_t* key) {
    auto it=attrs.find(key); if(it==attrs.end())return {};
    std::wstring value=std::move(it->second);attrs.erase(it);return value;
}
static std::wstring wide(const std::string& text) {
    if(text.empty())return {};
    int size=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,text.data(),static_cast<int>(text.size()),nullptr,0);
    if(size<=0)return {};
    std::wstring out(static_cast<size_t>(size),L'\0');
    MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,text.data(),static_cast<int>(text.size()),out.data(),size);
    return out;
}
using Attrs=std::vector<std::pair<std::string,std::string>>;
// The schedule is built directly from elements (JSON and routine.nsc compile to a
// stream of open/close calls). There is no XML text and no XML parser here; the
// validation of every step is the same that used to run on parsed XML.
struct Builder {
    std::wstring level;
    Config parsed;
    bool root=false,closed=false,expanded=false;int actor=-1;bool stepOpen=false;int reaction=-1;unsigned total=0;
    int nesting=0;std::vector<std::string> stack;
    explicit Builder(const std::wstring& name):level(name) { parsed.level=name; }
    bool element(int depth,const std::wstring& tag,Attributes a,bool empty,std::string& error) {
            if(depth==0) {
                std::wstring version=take(a,L"version");
                if(root||tag!=L"neighbor_path"||(version!=L"1"&&version!=L"2"))return fail(error,"expected <neighbor_path version=\"1\" or \"2\">");
                expanded=version==L"2";
                std::wstring requested=take(a,L"level");
                if(!a.empty()||(!requested.empty()&&requested!=level))return fail(error,"unknown root attribute or level mismatch");
                root=true;closed=empty;
            } else if(depth==1&&root&&!closed&&tag==L"actor"&&actor<0) {
                std::wstring who=take(a,L"name"); actor=actorSlot(parsed,who);
                if(actor<0||parsed.actors[actor].present)return fail(error,"bad actor name (letters, digits, _), too many actors (8) or duplicate actor");
                auto& current=parsed.actors[actor];current.present=true;current.expanded=expanded;
                current.start=take(a,L"start");
                if(!current.start.empty()) { if(!identifier(current.start))return fail(error,"invalid start path");current.expanded=true; }
                std::wstring loop=take(a,L"loop");
                if((!loop.empty()&&!boolean(loop,current.loop))||!a.empty())return fail(error,"invalid actor attribute");
                if(empty)actor=-1;
            } else if(actor>=0&&((depth==2&&!stepOpen&&reaction<0)||(depth==3&&reaction>=0))) {
                Step step;
                step.ifObject=take(a,L"ifobject");step.unlessObject=take(a,L"unlessobject");
                step.ifVariable=take(a,L"ifvar");step.equals=take(a,L"equals");step.compare=take(a,L"compare");
                if((!step.ifVariable.empty()&&!identifier(step.ifVariable))
                    ||(step.ifVariable.empty()&&(!step.equals.empty()||!step.compare.empty()))
                    ||(!step.compare.empty()&&step.compare!=L"eq"&&step.compare!=L"ne"&&step.compare!=L"lt"&&step.compare!=L"le"&&step.compare!=L"gt"&&step.compare!=L"ge"))return fail(error,"invalid variable condition");
                if((!step.ifObject.empty()&&!identifier(step.ifObject))||(!step.unlessObject.empty()&&!identifier(step.unlessObject)))return fail(error,"invalid step condition");
                if(tag==L"native") {
                    step.kind=Kind::Native;step.activity=take(a,L"activity");
                    if(!identifier(step.activity))return fail(error,"native step requires an activity");
                } else if(tag==L"visit") {
                    step.kind=Kind::Visit;step.object=take(a,L"object");step.action=take(a,L"action");step.lock=take(a,L"lock");
                    std::wstring pause=take(a,L"pause"),speed=take(a,L"speed");
                    if(!identifier(step.object)||(step.action.empty()?empty:!identifier(step.action))||(!step.lock.empty()&&!identifier(step.lock))
                        ||(!pause.empty()&&!number(pause,step.pause))||(!speed.empty()&&speed!=L"walk"&&speed!=L"run"))return fail(error,"invalid visit object/action/pause/speed");
                    step.run=speed==L"run";if(step.lock.empty())step.lock=step.object;
                } else if(tag==L"move") {
                    step.kind=Kind::Move;step.room=take(a,L"room");std::wstring point=take(a,L"position"),speed=take(a,L"speed");
                    step.object=take(a,L"object");
                    if((step.object.empty()?(!identifier(step.room)||!position(point,step.point))
                        :(!identifier(step.object)||(!step.room.empty()&&!identifier(step.room))||!point.empty()))
                        ||(!speed.empty()&&speed!=L"walk"&&speed!=L"run"))return fail(error,"invalid move room/position/object/speed");
                    if(!step.object.empty())parsed.actors[actor].expanded=true;
                    step.run=speed==L"run";
                } else if(tag==L"wait") {
                    step.kind=Kind::Wait;
                    if(!number(take(a,L"time"),step.time))return fail(error,"wait requires time in game ticks");
                } else if(tag==L"label") {
                    step.kind=Kind::Label;step.name=take(a,L"name");std::wstring entry=take(a,L"entry"),boundary=take(a,L"boundary");
                    if(!boundary.empty()&&!boolean(boundary,step.boundary))return fail(error,"invalid path boundary");
                    if(!identifier(step.name)||(!entry.empty()&&!number(entry,step.entry,4095)))return fail(error,"invalid label/entry");
                    auto& current=parsed.actors[actor];
                    if(!current.labels.emplace(step.name,current.steps.size()).second)return fail(error,"duplicate path label");
                    if(step.entry!=~0u)for(const auto& old:current.steps)if(old.kind==Kind::Label&&old.entry==step.entry)return fail(error,"duplicate event entry");
                } else if(tag==L"goto") {
                    step.kind=Kind::Goto;step.label=take(a,L"label");
                    step.checkpoint=take(a,L"checkpoint");step.resume=take(a,L"resume");
                    if(!identifier(step.label)||(!step.checkpoint.empty()&&!identifier(step.checkpoint))||(!step.resume.empty()&&!identifier(step.resume)))return fail(error,"goto requires valid label/checkpoint/resume");
                } else if(tag==L"set"||tag==L"add") {
                    step.kind=tag==L"set"?Kind::Set:Kind::Add;step.variable=take(a,L"variable");step.value=take(a,L"value");
                    if(!identifier(step.variable)||(!step.value.empty()&&!identifier(step.value)))return fail(error,"set/add requires variable/value");
                    LONG value=0;if(tag==L"add"&&!coordinate(step.value,value))return fail(error,"add value must be an integer");
                } else if(tag==L"select") {
                    step.kind=Kind::Select;step.variable=take(a,L"variable");step.object=take(a,L"object");step.alternative=take(a,L"alternative");
                    if(!identifier(step.variable)||!identifier(step.object)||!identifier(step.alternative))return fail(error,"select requires variable/object/alternative");
                } else if(tag==L"approach"||tag==L"use"||tag==L"leave"||tag==L"enter") {
                    step.kind=tag==L"approach"?Kind::Approach:tag==L"use"?Kind::Use:tag==L"enter"?Kind::Enter:Kind::Leave;
                    step.object=take(a,L"object");step.action=take(a,L"action");step.alternative=take(a,L"alternative");step.lock=take(a,L"lock");
                    std::wstring enter=take(a,L"enter"),interruptible=take(a,L"interruptible"),option=take(a,L"option"),repeat=take(a,L"repeat");
                    if(!interruptible.empty()) { if(!enter.empty())return fail(error,"use only interruptible or enter");enter=interruptible; }
                    if((tag!=L"leave"&&!identifier(step.object))||(tag==L"use"&&!identifier(step.action))
                        ||(!step.object.empty()&&!identifier(step.object))||(!step.alternative.empty()&&!identifier(step.alternative))
                        ||(!step.lock.empty()&&!identifier(step.lock))||(!enter.empty()&&!boolean(enter,step.enter))
                        ||(!option.empty()&&!boolean(option,step.option))||(!repeat.empty()&&!boolean(repeat,step.repeat))
                        ||(tag!=L"use"&&(!step.action.empty()||!repeat.empty()))
                        ||(tag!=L"approach"&&!enter.empty())||(tag!=L"approach"&&tag!=L"enter"&&!step.alternative.empty())
                        ||(tag==L"enter"&&step.option))return fail(error,"invalid approach/use/leave/enter");
                } else if(tag==L"replace") {
                    step.kind=Kind::Replace;step.from=take(a,L"from");step.to=take(a,L"to");
                    std::wstring activate=take(a,L"activate"),flags=take(a,L"flags");
                    if(!identifier(step.from)||!identifier(step.to)||(!activate.empty()&&!boolean(activate,step.activate))||(!flags.empty()&&!number(flags,step.flags,2)))return fail(error,"replace requires from/to and valid activation flags");
                } else if(tag==L"remove"||tag==L"place") {
                    step.kind=tag==L"remove"?Kind::Remove:Kind::Place;step.object=take(a,L"object");step.room=take(a,L"room");
                    std::wstring activate=tag==L"place"?take(a,L"activate"):L"";
                    if(!identifier(step.object)||(tag==L"place"&&!identifier(step.room))||(tag==L"remove"&&!step.room.empty())
                        ||(!activate.empty()&&!boolean(activate,step.activate)))return fail(error,"invalid remove/place object/room");
                } else if(tag==L"activity") {
                    step.kind=Kind::Activity;step.name=take(a,L"name");
                    std::wstring deferred=take(a,L"deferred");
                    if((!step.name.empty()&&!identifier(step.name))||(!deferred.empty()&&!boolean(deferred,step.deferred)))return fail(error,"invalid activity name/deferred");
                } else if(tag==L"speed") {
                    step.kind=Kind::Speed;step.value=take(a,L"value");
                    std::wstring deferred=take(a,L"deferred");
                    unsigned speed=0;if((step.value!=L"walk"&&step.value!=L"run"&&step.value!=L"sick"&&!number(step.value,speed,7))||(!deferred.empty()&&!boolean(deferred,step.deferred)))return fail(error,"speed must be walk/run/sick or a stock motion 0..7");
                } else if(tag==L"react"||tag==L"recover") {
                    step.kind=tag==L"react"?Kind::React:Kind::Recover;
                    step.object=take(a,L"object");step.to=take(a,L"replacement");step.action=take(a,L"action");step.source=take(a,L"target");
                    std::wstring anger=take(a,L"anger"),mode=take(a,L"mode"),activate=tag==L"recover"?take(a,L"activate"):L"";
                    if(!identifier(step.object)||(tag==L"recover"&&!identifier(step.to))
                        ||(!step.action.empty()&&!identifier(step.action))||(!step.source.empty()&&!identifier(step.source))
                        ||(!anger.empty()&&!number(anger,step.anger,100))||(!mode.empty()&&!number(mode,step.mode,100))
                        ||(!activate.empty()&&!boolean(activate,step.activate)))return fail(error,"invalid react/recover");
                } else if(tag==L"event") {
                    step.kind=Kind::Event;step.type=take(a,L"type");step.object=take(a,L"object");step.value=take(a,L"value");
                    step.name=take(a,L"name");step.source=take(a,L"source");step.target=take(a,L"target");
                    if((step.type!=L"prank-start"&&step.type!=L"sick"&&step.type!=L"help"&&step.type!=L"finish"&&step.type!=L"motion"&&step.type!=L"focus"&&step.type!=L"notification")
                        ||(!step.object.empty()&&!identifier(step.object))||(!step.value.empty()&&!identifier(step.value))
                        ||(step.type==L"notification"&&(!identifier(step.name)||!identifier(step.source)||!identifier(step.target)))
                        ||(step.type!=L"notification"&&(!step.name.empty()||!step.source.empty()||!step.target.empty()))
                        ||((step.type==L"motion"||step.type==L"focus")&&step.value!=L"true"&&step.value!=L"false"))return fail(error,"unknown or invalid event");
                } else if(tag==L"test") {
                    step.kind=Kind::Test;step.type=take(a,L"type");step.variable=take(a,L"variable");step.object=take(a,L"object");step.alternative=take(a,L"alternative");step.action=take(a,L"action");
                    step.value=take(a,L"value");step.actor=take(a,L"actor");
                    if(!identifier(step.variable)||(step.type!=L"active"&&step.type!=L"variant"&&step.type!=L"action"&&step.type!=L"at-object"&&step.type!=L"object-state"&&step.type!=L"behavior-active"&&step.type!=L"motion-class"&&step.type!=L"used-object"&&step.type!=L"inventory"&&step.type!=L"has-jobs"&&step.type!=L"world-mode")
                        ||(step.type!=L"motion-class"&&step.type!=L"used-object"&&step.type!=L"world-mode"&&!identifier(step.object))
                        ||(step.type==L"action"&&!identifier(step.action))||(step.type==L"object-state"&&!identifier(step.value))
                        ||(!step.alternative.empty()&&!identifier(step.alternative))
                        ||(!step.actor.empty()&&(step.type!=L"inventory"||!identifier(step.actor))))return fail(error,"unknown or invalid test");
                } else if(tag==L"walk") {
                    step.kind=Kind::Walk;step.room=take(a,L"room");if(!identifier(step.room))return fail(error,"walk requires room");
                } else if(tag==L"object_state") {
                    step.kind=Kind::ObjectState;step.object=take(a,L"object");step.value=take(a,L"value");
                    if(!identifier(step.object)||!identifier(step.value))return fail(error,"object_state requires object/value");
                } else if(tag==L"select_pet") {
                    step.kind=Kind::SelectPet;step.variable=take(a,L"variable");step.room=take(a,L"room");
                    if(!identifier(step.variable)||!identifier(step.room))return fail(error,"select_pet requires variable/room");
                } else if(tag==L"align") {
                    step.kind=Kind::Align;step.object=take(a,L"object");if(!identifier(step.object))return fail(error,"align requires object");
                } else if(tag==L"sequence") {
                    step.kind=Kind::Sequence;step.actor=take(a,L"actor");
                    std::wstring option=take(a,L"option");
                    if((!step.actor.empty()&&!identifier(step.actor))||(!option.empty()&&!boolean(option,step.option)))return fail(error,"invalid sequence actor/option");
                } else if(tag==L"inventory") {
                    step.kind=Kind::Inventory;step.actor=take(a,L"actor");step.object=take(a,L"object");step.value=take(a,L"value");
                    LONG value=0;if(!identifier(step.actor)||!identifier(step.object)||!coordinate(step.value,value))return fail(error,"inventory requires actor/object/integer value");
                } else if(tag==L"transfer") {
                    step.kind=Kind::Transfer;step.object=take(a,L"object");step.item=take(a,L"item");step.type=take(a,L"direction");
                    if(!identifier(step.object)||!identifier(step.item)||(step.type!=L"give"&&step.type!=L"take"))return fail(error,"transfer requires object/item and give/take direction");
                } else if(tag==L"complete")step.kind=Kind::Complete;
                else return fail(error,"unknown path step");
                if(!a.empty()||++total>4096)return fail(error,"unknown step attribute or more than 4096 steps");
                if(step.kind>=Kind::Label)parsed.actors[actor].expanded=true;
                if(depth==3) {
                    const auto& parent=parsed.actors[actor].steps[reaction];
                    if(parent.kind==Kind::Visit&&(!parent.action.empty()||step.kind!=Kind::Use||step.object!=parent.object||!step.ifObject.empty()
                        ||!step.unlessObject.empty()||!step.ifVariable.empty()||!step.alternative.empty()||!step.lock.empty()||step.option||step.repeat))
                        return fail(error,"visit children must be plain use actions on the same object");
                    if(!empty||step.kind==Kind::Sequence||step.kind==Kind::React||step.kind==Kind::Label||step.kind==Kind::Goto||step.kind==Kind::Native||step.kind==Kind::Visit||step.kind==Kind::Complete||step.kind==Kind::Recover||step.kind==Kind::Wait
                        ||step.kind==Kind::Set||step.kind==Kind::Add||step.kind==Kind::Select||step.kind==Kind::SelectPet||step.kind==Kind::Test||step.kind==Kind::Inventory
                        ||(step.kind==Kind::Event&&step.type!=L"prank-start"&&step.type!=L"sick"))
                        return fail(error,"reaction children must be individual engine commands");
                    parsed.actors[actor].steps[reaction].children.push_back(std::move(step));
                } else {
                    if((step.kind==Kind::React||step.kind==Kind::Sequence||step.kind==Kind::Approach||step.kind==Kind::Visit)&&!empty) {
                        step.container=true;reaction=static_cast<int>(parsed.actors[actor].steps.size());
                        if(step.kind==Kind::Visit)parsed.actors[actor].expanded=true;
                    }
                    parsed.actors[actor].steps.push_back(std::move(step));stepOpen=!empty;
                }
            } else return fail(error,"unexpected XML nesting");
        return true;
    }
    bool endElement(int depth,const std::wstring& tag,std::string& error) {
            if(depth==2&&stepOpen) {
                if(reaction>=0) { const auto& parent=parsed.actors[actor].steps[reaction];if(parent.kind==Kind::Visit&&parent.action.empty()&&parent.children.empty())return fail(error,"visit requires at least one action"); }
                stepOpen=false;reaction=-1;
            }
            else if(depth==1&&tag==L"actor"&&actor>=0&&!stepOpen)actor=-1;
            else if(depth==0&&tag==L"neighbor_path"&&root&&!closed&&actor<0)closed=true;
            else { error="unexpected closing element "+utf8(tag)+" at depth "+std::to_string(depth);return false; }
        return true;
    }
    // Public interface used by the compilers: add a step (with children when
    // hasChildren) and, for a step with children, close() after the last child.
    bool open(const std::string& tag,const Attrs& attrs,bool hasChildren,std::string& error) {
        Attributes a;
        for(const auto& item:attrs) {
            const auto key=wide(item.first),value=wide(item.second);
            if((key.empty()&&!item.first.empty())||(value.empty()&&!item.second.empty())||value.size()>512
                ||!a.emplace(key,value).second)return fail(error,"invalid attribute or value is longer than 512 characters");
        }
        const auto name=wide(tag);
        if(!element(nesting,name,std::move(a),!hasChildren,error))return false;
        if(hasChildren) { ++nesting;stack.push_back(tag); }
        return true;
    }
    bool close(std::string& error) {
        if(stack.empty()||nesting<=0)return fail(error,"unexpected closing element");
        const auto tag=wide(stack.back());stack.pop_back();--nesting;
        return endElement(nesting,tag,error);
    }
    bool finish(Config& out,std::string& error) {
    bool anyPresent=false;for(const auto& current:parsed.actors)anyPresent=anyPresent||current.present;
    if(!root||!closed||actor>=0||stepOpen||!anyPresent)return fail(error,"incomplete path document");
    for(size_t slot=0;slot<parsed.actors.size();++slot) {
        const auto& current=parsed.actors[slot];
        if(slot>=2)for(const auto& step:current.steps)if(step.kind==Kind::Native)return fail(error,"native activities exist only for neighbor and neighbor2");
        if(!current.start.empty()&&!current.labels.count(current.start))return fail(error,"start path does not exist");
        for(const auto& step:current.steps)
        if(step.kind==Kind::Goto&&step.label[0]!=L'$'&&current.labels.find(step.label)==current.labels.end())return fail(error,"goto target label does not exist");
        else if(step.kind==Kind::Native&&current.expanded)return fail(error,"native blocks cannot be mixed with an expanded program");
    }
    out=std::move(parsed);error.clear();return true;
    }
};
[[maybe_unused]] static bool read(const std::wstring& path,std::string& bytes,std::string& error) {
    HANDLE file=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE)return fail(error,"cannot open schedule file");
    LARGE_INTEGER size{};bool ok=GetFileSizeEx(file,&size)&&size.QuadPart>0&&size.QuadPart<=limit;
    if(ok) {
        try { bytes.resize(static_cast<size_t>(size.QuadPart)); }
        catch(...) { CloseHandle(file);throw; }
        DWORD got=0,extra=0;char tail=0;
        ok=ReadFile(file,bytes.data(),static_cast<DWORD>(bytes.size()),&got,nullptr)&&got==bytes.size()
            &&ReadFile(file,&tail,1,&extra,nullptr)&&extra==0;
    }
    CloseHandle(file);return ok||fail(error,"cannot read complete path file, or size exceeds 1 MiB");
}
// Write a complete UTF-8 file under a unique name, then publish without replacing
// an existing file. A racing editor/second process always keeps its own contents.
[[maybe_unused]] static bool createOnce(const std::wstring& path,const std::string& bytes) {
    if(bytes.empty()||bytes.size()>limit)return false;
    static LONG serial=0;
    std::wstring temporary=path+L"."+std::to_wstring(GetCurrentProcessId())+L"."
        +std::to_wstring(InterlockedIncrement(&serial))+L".tmp";
    HANDLE file=CreateFileW(temporary.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE)return false;
    DWORD wrote=0;bool ok=WriteFile(file,bytes.data(),static_cast<DWORD>(bytes.size()),&wrote,nullptr)&&wrote==bytes.size();
    if(ok)ok=FlushFileBuffers(file)!=FALSE;
    CloseHandle(file);
    if(ok)ok=MoveFileExW(temporary.c_str(),path.c_str(),MOVEFILE_WRITE_THROUGH)!=FALSE;
    DWORD code=GetLastError();DeleteFileW(temporary.c_str());
    return ok||code==ERROR_ALREADY_EXISTS||code==ERROR_FILE_EXISTS;
}
}

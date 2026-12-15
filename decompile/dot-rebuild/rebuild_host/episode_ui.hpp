#pragma once

// The authored dialog subset used by the rebuilt episode picker, pause screen,
// HUD and result. This layer has no authority to open stages or mutate a run.
#include "diagnostic_viewport.hpp"
#include "scene_assets.hpp"
#include "episode_settings.hpp"
#include "scene_bindings.hpp"
#include "../rebuild_app/UserData.hpp"
#include "../rebuild_scene_render/scene_render.hpp"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nfh::rebuild::ui {
using Catalog=b84::rebuild::Catalog;
using Level=b84::rebuild::Level;
using Node=nfh84::assets::AttributeNode;
using Image=b84::tga::Image;
namespace draw=b84::scene_render;
constexpr int width=800, height=600, worldHeight=512;
constexpr std::size_t slots=5;
using Point=DiagnosticViewport::Point;
struct Box {
    int x,y,w,h;
    bool contains(Point p) const noexcept {
        return p.x>=x && p.y>=y && p.x<x+w && p.y<y+h;
    }
};
// Build 84 draws 800x600. Keep that physical pixel size whenever there is
// room; only shrink on smaller work areas, and use one exact 4:3 rectangle
// for both the presenter and click projection.
inline DiagnosticViewport fit(int w,int h) noexcept {
    const int units=std::min({width/4,w/4,h/3});
    if(units<=0)return {};
    const int dx=units*4,dy=units*3;
    const int x=(w-dx)/2,y=(h-dy)/2;
    return {x,y,x+dx,y+dy,width,height};
}
inline std::string timer(std::uint32_t elapsed,std::uint32_t limit) {
    if(!limit)return "--:--";
    const auto left=limit-std::min(elapsed,limit);
    const auto seconds=left/12u+(left%12u!=0);
    return std::to_string(seconds/60u)+":"+(seconds%60u<10u?"0":"")+std::to_string(seconds%60u);
}

enum class Page { selection, play, pause, result, options };
enum class Command { none, stage, start, quit, pause, resume, restart, episodes, prev, next, item, world,
                     options, toggleMute, toggleTime, acceptOptions, cancelOptions };
struct Target {
    Command command=Command::none;
    std::string name{};
    bool operator==(const Target& other) const {return command==other.command && name==other.name;}
};
struct Zone { Box bounds; Target target; };
struct Label {
    Box bounds;
    std::string text;
    int size;
    unsigned rgb;
    enum Align {left,center,right,wrap} align;
};
struct Frame {
    std::vector<std::uint8_t> pixels;
    std::vector<Zone> controls;
    std::vector<Label> labels;
    Target hit(Point p) const {
        if(p.x<0||p.y<0||p.x>=width||p.y>=height)return {};
        for(auto it=controls.rbegin();it!=controls.rend();++it)
            if(it->bounds.contains(p))return it->target;
        return {};
    }
};
struct Input {
    Target hot{},pressed{};
    std::string lastTile;
    bool activateTile=false;
    void clear(){hot={};pressed={};lastTile.clear();activateTile=false;}
    void press(const Target& under,bool doubleClick=false) {
        // Windows recognises a double click by position, not by dialog control.
        // Only a second press on the same enabled tile may activate a level.
        activateTile=doubleClick && under.command==Command::stage &&
            !lastTile.empty() && under.name==lastTile;
        lastTile.clear();
        pressed=hot=under;
    }
    // A changed stage/item under the same point must not receive the old click.
    Target release(const Target& under) {
        auto sent=pressed==under?pressed:Target{};
        if(activateTile && sent.command==Command::stage)sent.command=Command::start;
        clear();
        if(sent.command==Command::stage)lastTile=sent.name;
        return sent;
    }
};
inline bool allowed(const Catalog& c,const Level& l);
struct State {
    Page page=Page::selection;
    std::size_t selected=0,first=0;
    std::string selectedItem;
    bool wasRunning=false;
    Input mouse;
    Settings settings;
    Page returnPage=Page::selection;
    bool startedWithLimit=true;
    // Build 84 MenuState posts a retained level name to the application.
    // Never open a stage while dispatching its source control.
    struct OpenRequest { Page source; std::string id; std::uint64_t serial; };
    std::optional<OpenRequest> pendingOpen;
    void cancelInput(){mouse.clear();pendingOpen.reset();}
    bool canOpen(const Catalog& catalog,const std::string& id,const std::string& active) const {
        if(id.empty())return false;
        if(page==Page::selection)
            return selected<catalog.levels.size() && catalog.levels[selected].name==id &&
                allowed(catalog,catalog.levels[selected]);
        return (page==Page::pause || page==Page::result) && active==id &&
            std::any_of(catalog.levels.begin(),catalog.levels.end(),[&](const auto& level){
                return level.name==id && allowed(catalog,level);
            });
    }
    bool requestOpen(const Target& hit,const Catalog& catalog,const std::string& active,std::uint64_t serial){
        if(pendingOpen)return false;
        if(page==Page::selection ? hit.command!=Command::start : hit.command!=Command::restart)
            return false;
        const auto& id=page==Page::selection?hit.name:active;
        if(!canOpen(catalog,id,active))return false;
        pendingOpen=OpenRequest{page,id,serial};
        mouse.clear();
        return true;
    }
    std::optional<std::string> takeOpen(const Catalog& catalog,const std::string& active,std::uint64_t serial){
        if(!pendingOpen)return std::nullopt;
        auto request=std::move(*pendingOpen);
        pendingOpen.reset();
        if(page!=request.source || serial!=request.serial || !canOpen(catalog,request.id,active))
            return std::nullopt;
        return std::move(request.id);
    }
    void change(Page next){
        if(page==Page::options && next!=Page::options)settings.cancel();
        page=next;cancelInput();
    }
    bool optionsCommand(Command command) {
        if(command==Command::options){
            if((page!=Page::selection && page!=Page::pause)||!settings.begin())return false;
            returnPage=page;
            change(Page::options);
            return true;
        }
        if(page!=Page::options || !settings.editing())return false;
        if(command==Command::toggleMute)settings.toggleMasterMute();
        else if(command==Command::toggleTime)settings.toggleTimeLimit();
        else if(command==Command::acceptOptions || command==Command::cancelOptions){
            if(command==Command::acceptOptions)settings.apply();
            change(returnPage);
        } else return false;
        return true;
    }
    void open() {
        first=0;selectedItem.clear();wasRunning=false;change(Page::play);
        startedWithLimit=settings.committed().timeLimit;
    }
    void pause(bool playing){if(page==Page::play){wasRunning=playing;change(Page::pause);}}
    bool resume(){
        if(page!=Page::pause)return false;
        change(Page::play);
        return wasRunning;
    }
    void reconcile(const std::vector<std::string>& items,bool reveal=false) {
        if(!selectedItem.empty()){
            const auto it=std::find(items.begin(),items.end(),selectedItem);
            if(it==items.end())selectedItem.clear();
            else if(reveal){
                const auto n=static_cast<std::size_t>(it-items.begin());
                if(n<first)first=n;
                else if(n-first>=slots)first=n-slots+1;
            }
        }
        first=std::min(first,items.size()>slots?items.size()-slots:0);
    }
    void inventory(const Target& hit,const std::vector<std::string>& items) {
        reconcile(items);
        if(hit.command==Command::prev && first)--first;
        if(hit.command==Command::next && first+slots<items.size())++first;
        if(hit.command==Command::item && std::find(items.begin(),items.end(),hit.name)!=items.end())
            selectedItem=selectedItem==hit.name?"":hit.name;
    }
};
struct Snapshot {
    std::string stage;
    const SceneBindings* bindings=nullptr;
    std::vector<std::string> items;
    std::string time="--:--",status,outcome;
    int points=0,tricks=0;
};

inline std::string attr(const Node& n,std::string_view key) {
    const auto it=n.attrs.find(key);
    return it==n.attrs.end()?std::string{}:it->second;
}
inline const Node& child(const Node& node,std::string_view tag,std::string_view name={}) {
    const Node* found=nullptr;
    for(const auto& row:node.children)if(row.tag==tag && (name.empty()||attr(row,"name")==name)){
        if(found)throw std::runtime_error("Ambiguous dialog element");
        found=&row;
    }
    if(!found)throw std::runtime_error("Missing dialog element: "+std::string(tag)+"/"+std::string(name));
    return *found;
}
inline int number(std::string_view field) {
    int v=0;
    const auto result=std::from_chars(field.data(),field.data()+field.size(),v);
    if(result.ec!=std::errc{}||result.ptr!=field.data()+field.size()||v<0||v>1024)
        throw std::runtime_error("Dialog offset outside supported range");
    return v;
}
inline Point position(const Node& n,std::string_view key="offset") {
    const auto field=attr(n,key);
    const auto slash=field.find('/');
    if(slash==std::string::npos)throw std::runtime_error("Missing dialog coordinate");
    return {number(field.substr(0,slash)),number(field.substr(slash+1))};
}
inline Point origin(const Node& panel,const Node& element) {
    const auto a=position(panel),b=position(element);
    return {a.x+b.x,a.y+b.y};
}
inline bool allowed(const Catalog& c,const Level& l) {
    return l.state>=b84::rebuild::LevelState::playable &&
        std::any_of(c.sets.begin(),c.sets.end(),[&](const auto& group) {
            return group.name==l.set && group.state>=b84::rebuild::SetState::playable;
        });
}
inline std::string slotKey(const Catalog& c,std::size_t index) {
    const auto& l=c.levels.at(index);
    const auto n=1+std::count_if(c.levels.begin(),c.levels.begin()+static_cast<std::ptrdiff_t>(index),
        [&](const auto& other){return other.set==l.set;});
    if(l.set=="tutorial")return "tutorial_"+std::to_string(n);
    if(l.set=="set01"||l.set=="set02"||l.set=="set03")
        return "level_"+l.set.substr(4)+"_"+std::to_string(n);
    throw std::runtime_error("No native picker slot for this set");
}
class Screen {
    const bnd::Archive& game_;
    const SceneAssets& art_;
    std::map<std::string,Node> xml_;
    std::map<std::string,Image> images_;
    std::size_t cacheBytes_=0;
    Frame frame_;
    std::vector<draw::Sprite> sprites_;
    std::vector<draw::Draw> draws_;
    const Node& xml(const std::string& path,std::string_view expected) {
        const auto existing=xml_.find(path);
        if(existing!=xml_.end())return existing->second;
        if(xml_.size()>=40)throw std::runtime_error("Dialog cache limit");
        const auto bytes=game_.read(path);
        if(bytes.size()>512u*1024u)throw std::runtime_error("Dialog XML too large");
        auto nodes=nfh84::assets::parseAttributeXml(std::string(bytes.begin(),bytes.end()));
        if(nodes.size()!=1||nodes.front().tag!=expected)throw std::runtime_error("Unexpected dialog XML root");
        return xml_.emplace(path,std::move(nodes.front())).first->second;
    }
    const Node& panel(const std::string& id) {
        return xml("dialogs/"+id+".xml","dialog");
    }
    std::string text(const std::string& id,const std::string& path="mainmenu/strings.xml",
                     std::string_view category="string") {
        for(const auto& n:xml(path,"strings").children)
            if(n.tag=="string" && attr(n,"category")==category && attr(n,"name")==id)
                return attr(n,"text");
        return {};
    }
    const Image& picture(const std::string& path) {
        const auto it=images_.find(path);
        if(it!=images_.end())return it->second;
        if(path.rfind("gui/",0)!=0)throw std::runtime_error("Unexpected GUI image path");
        auto result=art_.sprite(path);
        if(!result || result.image.width>width || result.image.height>height ||
           cacheBytes_+result.image.rgba.size()>24u*1024u*1024u)
            throw std::runtime_error("Unsupported GUI image");
        cacheBytes_+=result.image.rgba.size();
        return images_.emplace(path,std::move(result.image)).first->second;
    }
    Box stamp(const std::string& path,Point at) {
        const auto& image=picture(path);
        draws_.push_back({sprites_.size(),draw::Bucket::zero,{at.x,at.y}});
        sprites_.push_back({{image.width,image.height},image.rgba.data(),image.rgba.size(),draw::Alpha::straight});
        return {at.x,at.y,image.width,image.height};
    }
    void zone(Box b,Target target){
        frame_.controls.push_back({b,std::move(target)});
    }
    const Node& background(const std::string& key) {
        const auto& p=panel(key);
        zone(stamp(attr(p,"gfx"),position(p)),{});
        return p;
    }
    void label(Box b,std::string value,int size,unsigned rgb,Label::Align align=Label::center){
        if(!value.empty())frame_.labels.push_back({b,std::move(value),size,rgb,align});
    }
    void field(const Node& p,std::string_view name,std::string value,int size,unsigned rgb=0x20201b,
               std::optional<Label::Align> overrideAlign={}) {
        const auto& n=child(p,"text",name);
        const auto at=origin(p,n),extent=position(n,"size");
        const auto align=attr(n,"halign");
        label({at.x,at.y,extent.x,extent.y},std::move(value),size,rgb,overrideAlign.value_or(
            align=="left"?Label::left:align=="right"?Label::right:Label::center));
    }
    void button(const Node& p,const State& s,std::string_view name,Target target,
                const std::string& caption={},unsigned rgb=0xffffff) {
        const auto& b=child(p,"button",name);
        const bool hot=s.mouse.hot==target;
        const auto& img=child(b,"image",hot?(s.mouse.pressed==target?"down":"hover"):"std");
        const auto bounds=stamp(attr(img,"gfx"),origin(p,b));
        zone(bounds,std::move(target));
        if(!caption.empty())label(bounds,caption,bounds.h>35?20:16,hot?0xffef92:rgb);
    }
    void picker(const State& s,const Catalog& catalog) {
        const auto& left=background("newgameleft");
        field(left,"newgamecaption",text("newgamecaption"),23,0xffffff);
        for(const auto* key:{"tutseason","season1","season2","season3"})field(left,key,text(key),17);
        std::map<std::string,std::size_t> keys;
        for(std::size_t i=0;i<catalog.levels.size();++i)keys.emplace(slotKey(catalog,i),i);
        // Missing XML slots must not turn into a different playable stage.
        for(const auto& b:left.children)if(b.tag=="levelbutton"){
            const auto k=keys.find(attr(b,"name"));
            const auto at=origin(left,b);
            if(k!=keys.end() && allowed(catalog,catalog.levels[k->second])){
                const auto& l=catalog.levels[k->second];
                const Target target{Command::stage,l.name};
                const std::string prefix=l.state==b84::rebuild::LevelState::perfect?"perfect_":
                    l.state==b84::rebuild::LevelState::finished?"finished_":"playable_";
                const auto suffix=s.mouse.hot==target && s.mouse.pressed==target?"pressed":
                    (s.mouse.hot==target||s.selected==k->second)?"hover":"std";
                const auto bounds=stamp(attr(child(b,"image",prefix+suffix),"gfx"),at);
                zone(bounds,target);
            } else {
                zone(stamp(attr(child(b,"image","disabled"),"gfx"),at),{});
            }
            if(k!=keys.end())keys.erase(k);
        }
        if(!keys.empty())throw std::runtime_error("Catalog missing a dialog slot");
        field(left,"canceltext",text("mainmenu_quit"),19);
        button(left,s,"cancel",{Command::quit});
    }
    void briefing(const State& s,const Level& level,bool playable,bool paused) {
        const auto& p=background(paused?"mmwhilegameright":"newgameright");
        if(level.name.empty()||level.name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")!=std::string::npos)
            throw std::runtime_error("Invalid briefing name");
        const auto path="dialogs/briefing/"+level.name+".xml";
        const auto brief=[&](const std::string& id) {return text(id,path,"briefing");};
        stamp("gui/main/"+level.name+".tga",origin(p,child(p,"frame","levelimage")));
        field(p,"newgamerightcaption",text("newgamerightcaption"),23,0xffffff);
        field(p,"title",brief("title"),24);
        field(p,"hinttitle",text("hinttitle"),18,0x0057b8);
        field(p,"hinttext",brief("hinttext"),13,0x222222,Label::wrap);
        field(p,"pictext",brief("pictext"),11);
        field(p,"briefing",brief("briefing"),14,0x222222,Label::wrap);
        field(p,"minquotanum",std::to_string(level.minquota),22,0xffffff);
        field(p,"minquotaperc","%",16,0xffffff);
        field(p,"minquotacap",text("minquotacap"),11,0xffffff);
        const bool timed=paused?s.startedWithLimit:s.settings.committed().timeLimit;
        field(p,"timenum",timed && level.time>0?timer(0,static_cast<std::uint32_t>(level.time)):"--:--",19,0xffffff);
        field(p,"timecap",text("timecap"),11,0xffffff);
        if(playable){
            const auto* key=paused?"continuetext":"play";
            field(p,key,text(key),15,0x222222,Label::wrap);
            button(p,s,paused?"continue":"start",{paused?Command::resume:Command::start,level.name});
        }
    }
    void pause(const State& s){
        const auto& panel=background("mainmenuwhilegame");
        field(panel,"title",text("mainmenuwhilegame_title"),24);
        button(panel,s,"backtogame",{Command::resume},text("mainmenu_back2game"));
        button(panel,s,"restart",{Command::restart},text("mainmenu_restart"));
        button(panel,s,"startother",{Command::episodes},text("mainmenu_startnew"));
        button(panel,s,"optionswhilegame",{Command::options},text("mainmenu_options"));
        button(panel,s,"backtomain",{Command::quit},text("mainmenu_quit"));
    }
    void options(const State& s) {
        const auto& p=background("options");
        const auto& logo=child(p,"frame","logo");
        stamp(attr(child(logo,"image"),"gfx"),origin(p,logo));
        const auto preview=s.settings.preview();
        constexpr auto green=0x4bff00u, yellow=0xffff00u;
        const auto toggle=[&](const std::string& id,Command action,bool checked){
            const auto& row=child(p,"button",id);
            const auto at=origin(p,row);
            const bool hot=s.mouse.hot.command==action;
            const auto key=checked?(hot?"hover_down":"down"):(hot?"hover":"std");
            auto box=stamp(attr(child(row,"image",key),"gfx"),at);
            // The authored time-limit target includes the entire caption.
            if(row.attrs.count("size")){
                const auto dimensions=position(row,"size");
                box={at.x,at.y,dimensions.x,dimensions.y};
            }
            zone(box,{action});
            return box;
        };
        const auto mute=toggle("mute_master",Command::toggleMute,preview.masterMute);
        const auto clock=toggle("timelimit",Command::toggleTime,preview.timeLimit);
        const bool overSound=s.mouse.hot.command==Command::toggleMute;
        const bool overLimit=s.mouse.hot.command==Command::toggleTime;
        field(p,"mastervolume_text",text("master volume"),16,overSound?yellow:green);
        label({mute.x+mute.w+3,mute.y,102,mute.h},preview.masterMute?"M: Off":"M: On",18,green);
        field(p,"timelimit_text",text("timelimit"),15,overLimit?yellow:green);
        label({clock.x,clock.y+clock.h+2,clock.w,34},"T: change for the next start or restart",13,green,Label::wrap);
        button(p,s,"cancel",{Command::cancelOptions},text("option_cancel"),green);
        button(p,s,"ok",{Command::acceptOptions},text("option_ok"),green);
        const auto status=overSound?text("mute_master","mainmenu/strings.xml","statusbar"):
            overLimit?text("timelimit","mainmenu/strings.xml","statusbar"):
            "Enter: apply   Esc: cancel   Settings last until you quit.";
        field(p,"statusbar",status,17);
    }
    void result(const State& s,const Snapshot& run) {
        const auto& p=background("gameover");
        const std::string path="generic/strings.xml";
        constexpr auto green=0x4bff00;
        field(p,"rating",text(run.outcome,path,"gameover"),28,green);
        field(p,"quotatext",text("quota",path,"gameover"),17,green);
        field(p,"trickstext",text("tricks",path,"gameover"),17,green);
        field(p,"quota",std::to_string(run.points),33,green);
        field(p,"percent","%",26,green);
        field(p,"tricks",std::to_string(run.tricks),33,green);
        button(p,s,"restart",{Command::restart},text("gameover_restart",path),green);
        button(p,s,"ok",{Command::episodes},text("gameover_continue",path),green);
    }
    void hud(const State& s,const Snapshot& run) {
        zone({0,0,width,worldHeight},{Command::world,run.stage});
        background("menu_bubble");
        const auto& left=background("menuleft");
        const auto& head=child(left,"button","head_01");
        stamp(attr(child(head,"image","std"),"gfx"),origin(left,head));
        background("menuleft_bar");
        background("menucentertop");
        const auto& main=background("menu");
        const auto& right=background("menuright");
        if(s.first)button(main,s,"left",{Command::prev});
        if(s.first+slots<run.items.size())button(main,s,"right",{Command::next});
        for(std::size_t i=0;i<slots && i+s.first<run.items.size();++i) {
            const auto& item=run.items.at(s.first+i);
            const auto at=origin(main,child(main,"button","inv0"+std::to_string(i)));
            const Target target{Command::item,item};
            using Pose=nfh84::assets::State;
            const auto pose=s.selectedItem==item || (s.mouse.pressed==target && s.mouse.hot==target)?Pose::pressed:
                s.mouse.hot==target?Pose::hover:Pose::normal;
            const auto path=run.bindings?run.bindings->inventoryImage(item,pose):std::nullopt;
            if(path)zone(stamp(*path,at),target);
            else {
                const Box b{at.x,at.y,75,57};
                label(b,item,13,0xffffff);
                zone(b,target);
            }
        }
        button(right,s,"info",{Command::pause});
        field(right,"time",run.time,21,0x7ab6b6);
        field(right,"quota",std::to_string(run.points),26,0xffffff);
        field(right,"percent","%",16,0xffffff);
        field(right,"trickcount",std::to_string(run.tricks),19,0xf0f000);
        field(main,"text",run.status,15,0xffffff);
    }
public:
    Screen(const bnd::Archive& game,const SceneAssets& art):game_(game),art_(art){}
    const Frame& render(const State& s,const Catalog& catalog,const Snapshot& run,
                        const std::vector<std::uint8_t>& world) {
        sprites_.clear();draws_.clear();frame_.labels.clear();frame_.controls.clear();
        frame_.pixels.resize(width*height*4);
        const bool playing=s.page==Page::play || s.page==Page::result;
        if(playing){
            if(world.size()!=width*worldHeight*4)throw std::runtime_error("Incomplete scene");
            std::copy(world.begin(),world.end(),frame_.pixels.begin());
        }
        std::fill(frame_.pixels.begin()+(playing?width*worldHeight*4:0),frame_.pixels.end(),20);
        if(s.page==Page::selection) {
            picker(s,catalog);
            const auto& active=catalog.levels.at(s.selected);
            briefing(s,active,allowed(catalog,active),false);
            label({469,475,185,69},run.status,14,0x212121,Label::wrap);
        } else if(s.page==Page::options) {
            options(s);
        } else if(s.page==Page::pause) {
            pause(s);
            const auto it=std::find_if(catalog.levels.begin(),catalog.levels.end(),[&](const auto& l){return l.name==run.stage;});
            if(it!=catalog.levels.end())briefing(s,*it,true,true);
            label({469,475,185,69},run.status,14,0x212121,Label::wrap);
        } else if(s.page==Page::result) {
            result(s,run);
            label({90,519,620,72},run.status,16,0xffffff,Label::wrap);
        } else hud(s,run);
        const auto err=draw::compose(sprites_,draws_,{width,height},
            {frame_.pixels.data(),frame_.pixels.size(),0,width*4},{0,0,width,height});
        if(err!=draw::Error::none)throw std::runtime_error("Could not compose GUI");
        return frame_;
    }
    const Frame& frame() const noexcept {return frame_;}
};
} // namespace nfh::rebuild::ui

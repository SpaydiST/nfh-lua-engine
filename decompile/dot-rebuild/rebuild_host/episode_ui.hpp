#pragma once

// The authored dialog subset used by the rebuilt episode picker, pause screen,
// HUD and result. This layer has no authority to open stages or mutate a run.
#include "diagnostic_viewport.hpp"
#include "scene_assets.hpp"
#include "episode_settings.hpp"
#include "episode_intro.hpp"
#include "scene_bindings.hpp"
#include "host_media.hpp"
#include "../rebuild_app/UserData.hpp"
#include "../rebuild_scene_render/scene_render.hpp"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <functional>
#include <map>
#include <numeric>
#include <set>
#include <array>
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
// Keep 800x600 physical pixels on the desktop, or fill a borderless
// monitor. Painting and hit-testing always share this exact 4:3 rectangle.
inline DiagnosticViewport fit(int w,int h,bool borderless=false) noexcept {
    const int available=std::min(w/4,h/3);
    const int units=borderless?available:std::min(width/4,available);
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

enum class Page { splash, title, credits, selection, play, pause, result, options, loading, episodeIntro };
enum class Command { none, stage, start, quit, pause, resume, restart, episodes, prev, next, item, world,
                     options, toggleMute, toggleTime, toggleColoredCursors, acceptOptions, cancelOptions,
                     confirmYes, confirmNo, home, credits, neighborPortrait, toggleMusicMute, masterVolume, musicVolume, toggleTrickCamera };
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
    enum Align {left,center,right,wrap,wrapCenter,bottomLeft,topLeft,topCenter,topRight,bottomRight,bottomCenter} align;
    std::string family{};
    bool italic=false;
    bool bold=false;
    // A short, fixed-height CRT caption. Its font height is a complete
    // cell, not a negative Win32 em-height. Keep space for ink on each edge.
    bool fitCell=false;
    // An authored <text> box: native line stacking, never clipped to the
    // box and never shrunk while the authored face is available.
    enum class Flow {none,line,wrap} flow=Flow::none;
    bool hudBubble=false; // This label is clipped to the presentation, not the world.
    std::optional<Point> cellOrigin(int advance,int lineHeight,int leftInk,int rightInk) const noexcept {
        const auto w=bounds.w-2,h=bounds.h-2;
        if(advance<=0 || lineHeight<=0 || leftInk<0 || rightInk<0 ||
           advance>w || lineHeight>h || leftInk>w-advance || rightInk>w-advance-leftInk)
            return std::nullopt;
        const int room=w-advance-leftInk-rightInk;
        const int shift=align==left?0:align==right?room:room/2;
        return Point{bounds.x+1+shift+leftInk,bounds.y+1+(h-lineHeight)/2};
    }
};
struct Frame {
    std::vector<std::uint8_t> pixels;
    std::vector<Zone> controls;
    std::vector<Label> labels;
    // The host paints labels after sprites. Clip only the labels belonging
    // to the underlying panel, not the prompt drawn on top.
    std::optional<Box> modal;
    std::size_t belowModal=0;
    std::optional<Box> theater;
    std::size_t theaterFrom=0;
    // Only the captured volume control owns its drag; crossing the
    // other bar or leaving its bounds does not retarget the pointer.
    std::optional<int> volumeAt(Command command,Point p) const noexcept {
        if(command!=Command::masterVolume && command!=Command::musicVolume)return {};
        for(const auto& z:controls)if(z.target.command==command && z.bounds.w>1){
            // Authored hit area includes the two ends of the interval.
            // G:1000b9bb..b9db divides the x displacement by art width;
            // it does not round to the XML "steps" value.
            const auto travel=z.bounds.w-1;
            return (std::clamp(p.x,z.bounds.x,z.bounds.x+travel)-z.bounds.x)*100/travel;
        }
        return {};
    }
    const Zone* at(Point p) const noexcept {
        if(p.x<0||p.y<0||p.x>=width||p.y>=height)return nullptr;
        for(auto it=controls.rbegin();it!=controls.rend();++it)
            if(it->bounds.contains(p))return &*it;
        return nullptr;
    }
    Target hit(Point p) const {
        const auto* z=at(p);
        return z?z->target:Target{};
    }
};
// G:10003615/20 starts a dwell once per button entry. No LookAtObject
// command, inventory mutation, or world job is required for this popup.
class InventoryHint {
    std::uint64_t scene_=0;
    std::size_t first_=0;
    std::string item_;
    Point slot_{},pixel_{};
    std::uint32_t entered_=0;
    bool shown_=false;
public:
    void clear() noexcept {item_.clear();shown_=false;}
    void sample(const Frame& frame,std::optional<Point> at,std::size_t first,
                std::uint64_t serial,std::uint32_t now) {
        const auto* z=at?frame.at(*at):nullptr;
        if(!z || z->target.command!=Command::item || z->target.name.empty()){
            clear();
            return;
        }
        pixel_=*at;
        if(scene_==serial && first_==first && item_==z->target.name &&
           slot_.x==z->bounds.x && slot_.y==z->bounds.y)return;
        scene_=serial;
        first_=first;
        item_=z->target.name;
        slot_={z->bounds.x,z->bounds.y};
        entered_=now;
        shown_=false;
    }
    // A one-shot invalidation on the GUI clock even with a stationary mouse.
    bool poll(std::uint32_t now) noexcept {
        // G:10003531..4a: DWORD(-1) is disarmed; unsigned JAE skips equality.
        if(shown_ || item_.empty() || entered_==0xffffffffu || entered_+1000u>=now)return false;
        shown_=true;
        return true;
    }
    const Zone* visible(const Frame& frame,std::size_t first) const noexcept {
        if(!shown_ || first!=first_)return nullptr;
        const auto* z=frame.at(pixel_);
        if(!z || z->target.command!=Command::item || z->target.name!=item_ ||
           z->bounds.x!=slot_.x || z->bounds.y!=slot_.y)return nullptr;
        return z;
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
    std::uint32_t menuMs=0;
    std::uint32_t panelMs=0; // since the page opened: authored <animation>s
    std::size_t selected=0,first=0;
    std::string selectedItem;
    bool wasRunning=false;
    Input mouse;
    InventoryHint inventoryHint;
    Settings settings;
    bool cursorBanksReady=false; // only when both real sets installed
    Page returnPage=Page::selection;
    bool startedWithLimit=true;
    IntroClock intro;
    bool introducing() const noexcept {return page==Page::loading || page==Page::episodeIntro;}
    // Build 84 MenuState posts a retained level name to the application.
    // Never open a stage while dispatching its source control.
    struct OpenRequest { Page source; std::string id; std::uint64_t serial; };
    std::optional<OpenRequest> pendingOpen;
    struct Confirmation { Page owner; Command action; std::string id; std::uint64_t serial; };
    std::optional<Confirmation> confirmation;
    void cancelInput(){mouse.clear();inventoryHint.clear();pendingOpen.reset();confirmation.reset();}
    // 0x402380 (restart), 0x402100/0x402220 (leave), 0x401f70
    // (action-specific dispatch only on affirmative response). The existing
    // result screen is not a pause menu and has a different restart path.
    Target gate(const Target& hit,const std::string& active,std::uint64_t serial) {
        if(confirmation){
            if(hit.command!=Command::confirmYes && hit.command!=Command::confirmNo)return {};
            auto request=std::move(*confirmation);
            confirmation.reset();
            mouse.clear();
            if(hit.command!=Command::confirmYes || page!=request.owner ||
               request.id!=active || request.serial!=serial)return {};
            return {request.action};
        }
        if(hit.command==Command::confirmYes || hit.command==Command::confirmNo)return {};
        if((page==Page::title && hit.command==Command::quit) ||
           (page==Page::pause && (hit.command==Command::restart || hit.command==Command::episodes ||
                                  hit.command==Command::home))){
            if((page==Page::title || !active.empty()) && !pendingOpen){
                mouse.clear();
                confirmation=Confirmation{page,hit.command,active,serial};
            }
            return {};
        }
        return hit;
    }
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
        if(pendingOpen || confirmation)return false;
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
        page=next;menuMs=0;cancelInput();
    }
    bool navigate(Command command){
        if(confirmation)return false;
        if(command==Command::home && (page==Page::selection || page==Page::credits ||
                                     page==Page::pause || page==Page::splash))
            change(Page::title);
        else if(command==Command::episodes && (page==Page::title || page==Page::pause || page==Page::result))
            change(Page::selection);
        else if(command==Command::credits && page==Page::title)
            change(Page::credits);
        else return false;
        return true;
    }
    // G:10022390/10022480 vs 10016bf0/10016ce5. Splash accepts any
    // change of the three buttons; credits only the left release.
    bool closeTheater(bool keyDown,unsigned down,unsigned changed) const noexcept {
        return (page==Page::splash && (keyDown || (changed&7u))) ||
               (page==Page::credits && (keyDown || ((changed&1u) && !(down&1u))));
    }
    bool optionsCommand(Command command) {
        if(confirmation)return false;
        if(command==Command::options){
            if((page!=Page::title && page!=Page::selection && page!=Page::pause)||!settings.begin())return false;
            returnPage=page;
            change(Page::options);
            return true;
        }
        if(page!=Page::options || !settings.editing())return false;
        if(command==Command::toggleMute)settings.toggleMasterMute();
        else if(command==Command::toggleMusicMute)settings.toggleMusicMute();
        else if(command==Command::toggleTime)settings.toggleTimeLimit();
        else if(command==Command::toggleColoredCursors && cursorBanksReady)settings.toggleColoredCursors();
        else if(command==Command::toggleTrickCamera)settings.toggleTrickCamera();
        else if(command==Command::acceptOptions || command==Command::cancelOptions){
            if(command==Command::acceptOptions)settings.apply();
            change(returnPage);
        } else return false;
        return true;
    }
    bool optionsVolume(Command command,int percent) noexcept {
        if(page!=Page::options || confirmation ||
           (command!=Command::masterVolume && command!=Command::musicVolume))return false;
        return settings.adjustVolume(command==Command::musicVolume,percent);
    }
    void open() {
        first=0;selectedItem.clear();wasRunning=false;change(Page::play);
        startedWithLimit=settings.committed().timeLimit;
    }
    void pause(bool playing){if(page==Page::play){wasRunning=playing;change(Page::pause);}}
    bool resume(){
        if(page!=Page::pause || confirmation)return false;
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
        if(hit.command==Command::prev || hit.command==Command::next)inventoryHint.clear();
        if(hit.command==Command::prev && first)--first;
        if(hit.command==Command::next && first+slots<items.size())++first;
        if(hit.command==Command::item && std::find(items.begin(),items.end(),hit.name)!=items.end())
            selectedItem=selectedItem==hit.name?"":hit.name;
    }
};
// Render glyphs into the world plane before HUD sprites. The Windows host
// supplies the matching device-font measure/draw pair, avoiding an independent
// character-count estimate and keeping native clipping/layer order.
struct SpeechText {
    std::function<int(const Label&)> measure;
    std::function<void(std::vector<std::uint8_t>&,const Label&)> paint;
    // The slot bubble tail overlaps the status row. Bake these glyphs
    // before stamping the bubble, preserving alpha at the tail edges.
    std::function<void(std::vector<std::uint8_t>&,const std::vector<Label>&)> bakeHud{};
};
struct Snapshot {
    std::string stage;
    const SceneBindings* bindings=nullptr;
    std::vector<std::string> items;
    std::string time="--:--",status,outcome;
    int points=0,tricks=0;
    HostMedia::WorldTarget hoverWorld{};
    std::string neighborTopic;
    std::string lookTarget;
    std::optional<Point> lookAnchor;
    bool wrongThought=false;
    std::string lesson;             // what the tutorial says now: a name in the level's strings.xml
    std::optional<Point> lessonMark; // and the arrow it points with, on the screen
};

inline std::string attr(const Node& n,std::string_view key) {
    const auto it=n.attrs.find(key);
    return it==n.attrs.end()?std::string{}:it->second;
}
// GFXEngine looks every element up by name and leaves out what a dialog does
// not have. An absent one reads as an element without attributes.
inline const Node* find(const Node& node,std::string_view tag,std::string_view name={}) {
    for(const auto& row:node.children)
        if(row.tag==tag && (name.empty()||attr(row,"name")==name))return &row;
    return nullptr;
}
inline const Node& child(const Node& node,std::string_view tag,std::string_view name={}) {
    static const Node absent{};
    const auto* found=find(node,tag,name);
    return found?*found:absent;
}
// G:10031210 reads as many digits as there are; no digits are zero.
inline int number(std::string_view field) {
    while(!field.empty() && (field.front()==' '||field.front()=='+'))field.remove_prefix(1);
    long long v=0;
    const auto result=std::from_chars(field.data(),field.data()+field.size(),v);
    if(result.ec==std::errc::result_out_of_range)return field.front()=='-'?-100000:100000;
    return static_cast<int>(std::clamp(v,-100000LL,100000LL));
}
// G:100068ab: a <text> without a color is white.
inline unsigned color(const Node& n,unsigned fallback=0xffffff) {
    const auto v=attr(n,"color");
    if(v.empty())return fallback;
    const auto a=v.find('/'),b=a==std::string::npos?a:v.find('/',a+1);
    if(b==std::string::npos)return fallback;
    const auto part=[&](std::size_t from,std::size_t to){
        return static_cast<unsigned>(std::clamp(number(std::string_view(v).substr(from,to-from)),0,255));
    };
    return part(0,a)<<16|part(a+1,b)<<8|part(b+1,v.size());
}
inline Point position(const Node& n,std::string_view key="offset") {
    const auto field=attr(n,key);
    const auto slash=field.find('/');
    if(slash==std::string::npos)return {number(field),0};
    return {number(std::string_view(field).substr(0,slash)),number(std::string_view(field).substr(slash+1))};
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
// G:1001d970 asks for a level by the place of its set and its place in the
// set, whatever their names are. A level without a button has no slot.
inline std::string slotKey(const Catalog& c,std::size_t index) {
    const auto& l=c.levels.at(index);
    const auto set=std::find_if(c.sets.begin(),c.sets.end(),[&](const auto& g){return g.name==l.set;})-c.sets.begin();
    const auto n=1+std::count_if(c.levels.begin(),c.levels.begin()+static_cast<std::ptrdiff_t>(index),
        [&](const auto& other){return other.set==l.set;});
    return (set?"level_"+std::to_string(set):std::string("tutorial"))+"_"+std::to_string(n);
}
// G:10005b20 is told of one tag after another and hangs every element on the
// dialog, inside its tag, after it or in another element alike.
inline void collectElements(const Node& from,Node& dialog) {
    constexpr std::array<std::string_view,9> elements{"button","levelbutton","frame","text","animation",
        "progressbar","slider","editcontrol","listbox"};
    if(from.tag=="dialog")for(const auto& [key,value]:from.attrs)dialog.attrs[key]=value;
    if(std::find(elements.begin(),elements.end(),from.tag)!=elements.end()){
        dialog.children.push_back(from);
        auto& own=dialog.children.back().children;
        own.erase(std::remove_if(own.begin(),own.end(),[&](const Node& n){
            return std::find(elements.begin(),elements.end(),n.tag)!=elements.end();}),own.end());
    }
    for(const auto& inner:from.children)collectElements(inner,dialog);
}
// Keep the failing archive member visible when the Windows host falls
// back to its inspection screen. Do not guess substitutes for unknown XML.
inline Node requireDialogRoot(std::string_view path,std::string_view expected,std::string_view bytes){
    std::vector<Node> nodes;
    try {
        nodes=nfh84::assets::parseAttributeXml(bytes);
    } catch(const std::runtime_error& e) {
        throw std::runtime_error(std::string(path)+": invalid XML: "+e.what());
    }
    const auto prefix=std::string(path)+": expected <"+std::string(expected)+">, found ";
    const auto root=std::find_if(nodes.begin(),nodes.end(),[&](const Node& n){return n.tag==expected;});
    if(root==nodes.end())
        throw std::runtime_error(prefix+(nodes.empty()?"nothing":"<"+nodes.front().tag.substr(0,64)+">"));
    if(expected!="dialog")return std::move(*root);
    Node dialog;
    dialog.tag="dialog";
    for(const auto& n:nodes)collectElements(n,dialog);
    return dialog;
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
    // A panel is drawn whole before the next one, its elements in their
    // authored order: one number per entry of draws_.
    std::vector<int> depths_;
    std::map<const Node*,int> panels_;
    int depth_=0;
    std::uint32_t now_=0;
    bool animated_=false;
    static constexpr int panelDepth=1<<16;
    static constexpr std::size_t imageBudget=96u*1024u*1024u;
    const Node& xml(const std::string& path,std::string_view expected) {
        const auto existing=xml_.find(path);
        if(existing!=xml_.end())return existing->second;
        if(xml_.size()>=400)throw std::runtime_error("Dialog cache limit");
        bnd::Bytes bytes;
        try { bytes=game_.read(path); }
        catch(const std::exception& e){throw std::runtime_error(path+": "+e.what());}
        if(bytes.size()>512u*1024u)throw std::runtime_error(path+": dialog XML too large");
        auto root=requireDialogRoot(path,expected,std::string(bytes.begin(),bytes.end()));
        return xml_.emplace(path,std::move(root)).first->second;
    }
    const Node& panel(const std::string& id) {
        return xml("dialogs/"+id+".xml","dialog");
    }
    std::string text(const std::string& id,const std::string& path="mainmenu/strings.xml",
                     std::string_view category="string") {
        if(!game_.contains(path))return {};
        for(const auto& n:xml(path,"strings").children)
            if(n.tag=="string" && attr(n,"category")==category && attr(n,"name")==id)
                return attr(n,"text");
        return {};
    }
    const Image& picture(const std::string& path) {
        const auto it=images_.find(path);
        if(it!=images_.end())return it->second;
        Image image;
        try {
            auto result=art_.sprite(path);
            if(result && result.image.width<=2048 && result.image.height<=2048)image=std::move(result.image);
        } catch(const std::exception&) {} // no such picture: nothing is drawn
        cacheBytes_+=image.rgba.size();
        return images_.emplace(path,std::move(image)).first->second;
    }
    Box stamp(const std::string& path,Point at,std::optional<draw::RectI> clip={}) {
        if(path.empty())return {at.x,at.y,0,0};
        const auto& image=picture(path);
        if(image.rgba.empty())return {at.x,at.y,0,0};
        depths_.push_back(depth_);
        draws_.push_back({sprites_.size(),draw::Bucket::zero,{at.x,at.y},clip});
        sprites_.push_back({{image.width,image.height},image.rgba.data(),image.rgba.size(),draw::Alpha::straight});
        return {at.x,at.y,image.width,image.height};
    }
    void zone(Box b,Target target){
        frame_.controls.push_back({b,std::move(target)});
    }
    Box stamp(const std::string& path,const Node& p,const Node& element) {
        const auto base=panels_.find(&p);
        const auto before=depth_;
        if(base!=panels_.end() && !p.children.empty() && &element>=p.children.data() &&
           &element<p.children.data()+p.children.size())
            depth_=base->second+1+static_cast<int>(&element-p.children.data());
        const auto box=stamp(path,origin(p,element));
        depth_=before;
        return box;
    }
    const Node& background(const std::string& key) {
        const auto& p=panel(key);
        const int base=(static_cast<int>(panels_.size())+1)*panelDepth;
        panels_[&p]=base;
        depth_=base;
        zone(stamp(attr(p,"gfx"),position(p)),{});
        depth_=base+panelDepth-1;
        ornaments(p);
        return p;
    }
    // What needs no state of the game: flip-books, still pictures, and the
    // buttons and captions that only a mod knows.
    void ornaments(const Node& p) {
        static const std::set<std::string,std::less<>> own{
            "start","credits","options","quit","version","cancel","canceltext","continue","continuetext","play",
            "backtogame","restart","startother","optionswhilegame","backtomain","title","newgamecaption","tutseason",
            "season1","season2","season3","newgamerightcaption","hinttitle","hinttext","pictext","briefing",
            "minquotanum","minquotaperc","minquotacap","timenum","timecap","timeunit","lastscoretitle","lasttrickscap",
            "lasttricknum","lastquotacap","lastquotaperc","lastquotanum","mute_master","mute_music","reset_userdata",
            "soundquality1","soundquality1text","timelimit","timelimit_text","autoscroll","autoscroll_text",
            "coloredcursors","coloredcursors_text","mastervolume_text","musicvolume_text","statusbar","ok","rating",
            "quotatext","trickstext","quota","percent","tricks","head_01","head_02","head_03","head_04","left","right",
            "inv00","inv01","inv02","inv03","inv04","info","time","bonus","bonuspercent","changepercent","quotachange",
            "bonuscount","trickcount","text"};
        for(const auto& n:p.children){
            const auto name=attr(n,"name");
            if(n.tag=="animation"){
                // G:100016c0: the next picture after 83 ms, round and round.
                std::vector<const Node*> frames;
                for(const auto& i:n.children)if(i.tag=="image")frames.push_back(&i);
                if(frames.empty())continue;
                animated_|=frames.size()>1;
                stamp(attr(*frames[now_/83u%frames.size()],"gfx"),p,n);
            }else if(n.tag=="frame"){
                if(name!="levelimage" && name!="icon")stamp(attr(child(n,"image"),"gfx"),p,n);
            }else if(!own.count(name)){
                if(n.tag=="button")stamp(attr(child(n,"image","std"),"gfx"),p,n);
                else if(n.tag=="text")field(p,name,text(attr(child(n,"caption"),"text")));
            }
        }
    }
    void label(Box b,std::string value,int size,unsigned rgb,Label::Align align=Label::center){
        if(!value.empty())frame_.labels.push_back({b,std::move(value),size,rgb,align});
    }
    // Face, size, color and both alignments come from the dialog. An absent
    // alignment is left/top (G:10002ba0 clears both; 10006a7b..10006b6b).
    // Only level briefing strings turn soft breaks on (G:1001f436->1001d510).
    void field(const Node& p,std::string_view name,const std::string& value,Label::Flow flow=Label::Flow::line) {
        const auto* found=find(p,"text",name);
        if(!found || value.empty())return;
        const auto& n=*found;
        const auto at=origin(p,n),extent=position(n,"size");
        authoredLabel({at.x,at.y,extent.x,extent.y},value,attr(child(n,"font"),"name").c_str(),color(n));
        auto& line=frame_.labels.back();
        line.align=placement(attr(n,"halign"),attr(n,"valign"));
        line.flow=flow;
    }
    static Label::Align placement(std::string_view h,std::string_view v) {
        const int column=h=="center"?1:h=="right"?2:0,row=v=="center"?1:v=="bottom"?2:0;
        constexpr Label::Align all[3][3]={{Label::topLeft,Label::topCenter,Label::topRight},
            {Label::left,Label::center,Label::right},{Label::bottomLeft,Label::bottomCenter,Label::bottomRight}};
        return all[row][column];
    }
    // G:10003200: a button keeps its picture when it has none for the state.
    static const Node& pose(const Node& b,std::string_view state,std::string_view usual="std") {
        const auto* image=find(b,"image",state);
        return image?*image:child(b,"image",usual);
    }
    // G:100033b0: an authored size is what the pointer meets.
    static Box sized(const Node& b,Box box) {
        if(!b.attrs.count("size"))return box;
        const auto size=position(b,"size");
        return {box.x,box.y,std::max(size.x,0),std::max(size.y,0)};
    }
    void button(const Node& p,const State& s,std::string_view name,Target target,
                const std::string& caption={}) {
        const auto* found=find(p,"button",name);
        if(!found)return;
        const auto& b=*found;
        const bool hot=s.mouse.hot==target;
        const auto& img=pose(b,hot?(s.mouse.pressed==target?"down":"hover"):"std");
        const auto bounds=sized(b,stamp(attr(img,"gfx"),p,b));
        zone(bounds,std::move(target));
        if(caption.empty())return;
        authoredLabel(bounds,caption,attr(child(b,"font"),"name").c_str(),color(img));
    }
    static std::string briefingPath(const std::string& id) {
        if(id.empty()||id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")!=std::string::npos)
            throw std::runtime_error("Invalid briefing name");
        return "dialogs/briefing/"+id+".xml";
    }
    void authoredLabel(Box box,const std::string& value,const char* key,unsigned color){
        const auto* found=*key?find(xml("fonts.xml","fonts"),"font",key):nullptr;
        const auto size=found?number(attr(*found,"size")):0;
        if(size<=0 || size>200 || value.empty())return label(box,value,14,color);
        const auto& font=*found;
        frame_.labels.push_back({box,value,size,color,Label::center,attr(font,"file"),
            attr(font,"slanted")=="true",attr(font,"bold")=="true"});
        frame_.labels.back().flow=Label::Flow::line;
    }
    void loading(const State& s){
        stamp("loading.tga",{0,0});
        const auto phase=s.intro.phase;
        // E:4093cf then E:408d08..cf. The host binds archives synchronously;
        // only actual begin/end milestones, never fake progress by wall time.
        if(phase!=IntroClock::Phase::analyse){
            stamp("gui/progress_back.tga",{214,473});
            if(phase==IntroClock::Phase::complete)stamp("gui/progress_front.tga",{214,473});
        }
        const auto caption=text(phase==IntroClock::Phase::analyse?"analyse":"loading",
                                "generic/strings.xml","loading");
        authoredLabel({0,530,800,70},caption,"loadingscreen",0xffffff);
    }
    void flushSprites(){
        std::vector<std::size_t> order(draws_.size());
        std::iota(order.begin(),order.end(),std::size_t{});
        std::stable_sort(order.begin(),order.end(),[&](auto a,auto b){return depths_[a]<depths_[b];});
        std::vector<draw::Draw> sorted;
        sorted.reserve(order.size());
        for(const auto i:order)sorted.push_back(draws_[i]);
        const auto err=draw::compose(sprites_,sorted,{width,height},
            {frame_.pixels.data(),frame_.pixels.size(),0,width*4},{0,0,width,height});
        if(err!=draw::Error::none)throw std::runtime_error("Could not compose GUI");
        sprites_.clear();
        draws_.clear();
        depths_.clear();
    }
    void descriptionBubble(const Snapshot& run,const SpeechText& speech,
                           const std::string& target,Point anchor,bool hudBubble) {
        if(!speech.measure || !speech.paint || target.empty())return;
        if(run.stage.empty()||run.stage.find_first_not_of(
               "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")!=std::string::npos)return;
        const auto clipHeight=hudBubble?height:worldHeight;
        // A projected actor extent may be partially outside the viewport.
        // Leave the native anchor there instead of clamping the tail.
        if(anchor.x < -width || anchor.x >= width ||
           anchor.y <= 0 || anchor.y >= clipHeight+height)return;
        const std::string root="gui/ingame/textbubble_";
        const std::array<std::string,4> paths{
            root+"top.tga",root+"center.tga",root+"bottom.tga",root+"spitz.tga"};
        std::array<int,4> heights{};
        int artWidth=0;
        Label textBlock{{}, "",0,0,Label::wrapCenter};
        textBlock.hudBubble=hudBubble;
        try {
            const auto strings=run.stage+"/strings.xml";
            // E:409110 loads generic strings first, then adds the level
            // bundle. The inventory hint remains a description even
            // while Woody is showing a wrong-combination thought.
            const auto category=!hudBubble && run.wrongThought?"wrong":"description";
            if(game_.contains(strings))textBlock.text=text(target,strings,category);
            if(textBlock.text.empty())textBlock.text=text(target,"generic/strings.xml",category);
            if(textBlock.text.empty())return;
            const auto& font=child(xml("fonts.xml","fonts"),"font","ingame_bubble");
            textBlock.size=number(attr(font,"size"));
            if(textBlock.size<10 || textBlock.size>96)return;
            textBlock.family=attr(font,"file");
            if(textBlock.family.empty())return;
            textBlock.bold=attr(font,"bold")=="true";
            textBlock.italic=attr(font,"slanted")=="true";
            for(std::size_t n=0;n<paths.size();++n){
                const auto& image=picture(paths[n]);
                if(n==0)artWidth=image.width;
                if(image.width!=artWidth || image.height<=0)return;
                heights[n]=image.height;
            }
        } catch(const std::exception&) {
            // A stripped mod can omit this resource without breaking scene paint.
            return;
        }
        if(artWidth<=10)return;
        // G:1002e136..1fb, loaded texture extents (stock widths 200;
        // heights 21/4/21/24). The font's measurement box reserves 5 px
        // per side, and the renderer rounds centre strips down.
        textBlock.bounds={0,0,artWidth-10,400};
        const int measured=speech.measure(textBlock);
        if(measured<=0 || measured>textBlock.bounds.h)return;
        const auto cap=heights[0]+heights[2];
        const auto mid=heights[1];
        const auto rows=std::max(0,(mid-cap+measured+20)/mid);
        const auto body=cap+rows*mid;
        const auto y=anchor.y-body-heights[3];
        const draw::RectI clip{0,0,width,clipHeight};
        if(y>=clipHeight || anchor.x+artWidth<=0)return;
        if(hudBubble && speech.bakeHud){
            flushSprites();
            speech.bakeHud(frame_.pixels,frame_.labels);
            frame_.labels.clear();
        }
        int next=y;
        const auto segment=[&](std::size_t n){
            stamp(paths[n],{anchor.x,next},clip);
            next+=heights[n];
        };
        segment(0);
        for(int n=0;n<rows;++n)segment(1);
        segment(2);
        segment(3);
        flushSprites();
        textBlock.bounds={anchor.x+5,y+(body-measured)/2,artWidth-10,measured};
        speech.paint(frame_.pixels,textBlock);
    }
    void episodeTitle(const State& s,const std::string& stage){
        // G:10011ee0 draws the 800x600 layer AFTER the scene and HUD,
        // BEFORE the two logos and captions. The Win32 host emits labels
        // later, so map their ink through the same tint as the pixels.
        constexpr auto dim=[](unsigned value,unsigned channel){
            constexpr unsigned shade[]={0x21,0x23,0x22}; // G:100c6614, BGRX
            return (value*127u+shade[channel]*128u+127u)/255u;
        };
        for(auto& l:frame_.labels)
            l.rgb=dim(l.rgb&255u,0)|(dim((l.rgb>>8)&255u,1)<<8)|(dim((l.rgb>>16)&255u,2)<<16);
        for(std::size_t n=0;n<frame_.pixels.size();n+=4)
            for(unsigned c=0;c<3;++c)
                frame_.pixels[n+c]=static_cast<std::uint8_t>(dim(frame_.pixels[n+c],c));
        constexpr auto j="gui/logo/JWD_vienna.tga",logo="gui/logo/logo_main.tga";
        const auto& jwd=picture(j);
        const auto& main=picture(logo);
        const auto pose=EpisodeIntro::sample(s.intro.elapsed,jwd.width,jwd.height,main.width,main.height);
        stamp(logo,pose.logo);
        stamp(j,pose.publisher);
        const auto pair=[&](Point p,const std::string& line,const char* key){
            authoredLabel({p.x+4,p.y+6,800,50},line,key,0);
            authoredLabel({p.x,p.y,800,50},line,key,0xffffff);
        };
        pair(pose.presents,text("presents","generic/strings.xml","levelstart"),"intro_medium");
        pair(pose.title,text("title",briefingPath(stage),"briefing"),"intro_verybig");
        pair(pose.in,text("in","generic/strings.xml","levelstart"),"intro_big");
    }
    // The pinned original PE's VS_FIXEDFILEINFO holds 1,0,0,84. E:413022
    // stores its last two words low first. G:10022137 uses +4 while the
    // ordinary main menu (G:10019787) reads +6; this difference is real.
    void version(const Node& p,bool first){
        const auto* found=find(p,"text","version");
        if(!found)return;
        const auto& v=*found;
        const auto at=origin(p,v),size=position(v,"size");
        authoredLabel({at.x,at.y,size.x,size.y},first?"Version 1.00 (Build #0084) ":"Version 1.00 (Build #0000) ",
                      attr(child(v,"font"),"name").c_str(),0xffffff);
        frame_.labels.back().align=Label::bottomLeft;
    }
    // G:10021ff5..10022021 and G:100169e6..10016a02: both dialogs
    // have a 527x342 view. Clip sprites AND late GDI text to this area.
    static constexpr Box theater{139,88,527,342};
    void beginTheater(){
        frame_.theater=theater;
        frame_.theaterFrom=frame_.labels.size();
    }
    void theaterSprite(const std::string& path,Point at){
        stamp(path,at);
        if(picture(path).rgba.empty())return;
        draws_.back().clip=draw::RectI{theater.x,theater.y,theater.x+theater.w,theater.y+theater.h};
    }
    void splash(const State& s){
        const auto& p=background("splasher");
        version(p,true);
        beginTheater();
        // G:100225b0..10022b9a. The two logo/text pairs move in 1 ms,
        // not an arbitrary fade. The last line enters over 1000 ms.
        if(s.menuMs<=3000){
            const auto path="gui/main/JWD_LOGO.tga";
            const auto& pic=picture(path);
            const int y=theater.y+(theater.h-pic.height-50)/2;
            theaterSprite(path,{theater.x+(theater.w-pic.width)/2,y});
            authoredLabel({theater.x,y+pic.height+15,theater.w,50},
                          text("presents","mainmenu/strings.xml","splasher"),"splasher_big",0);
        }else{
            const auto path="gui/logo/logo_main.tga";
            const auto& pic=picture(path);
            theaterSprite(path,{theater.x+(theater.w-pic.width)/2,theater.y+20});
            const int y=theater.y+pic.height+35;
            authoredLabel({theater.x,y,theater.w,50},
                          text("subtitle","mainmenu/strings.xml","splasher"),"splasher_big",0);
            const auto dt=static_cast<int>(std::clamp(s.menuMs,3500u,4500u)-3500u);
            const int start=theater.y+theater.h+pic.height+15+50;
            const int position=start+(y+50-start)*dt/1000;
            if(position<theater.y+theater.h)
                authoredLabel({theater.x,position,theater.w,30},
                              text("pressanykey","mainmenu/strings.xml","splasher"),"splasher_small",0);
        }
    }
    void title(const State& s){
        const auto& p=background("mainmenu");
        version(p,false);
        const auto action=[&](const char* id,Command command){
            const auto* found=find(p,"button",id);
            if(!found)return;
            const auto& b=*found;
            const bool hot=s.mouse.hot.command==command;
            const auto& img=pose(b,hot?(s.mouse.pressed.command==command?"down":"hover"):"std");
            const auto bounds=sized(b,stamp(attr(img,"gfx"),p,b));
            zone(bounds,{command});
            authoredLabel(bounds,text(attr(img,"text")),attr(child(b,"font"),"name").c_str(),color(img));
        };
        action("start",Command::episodes);
        action("credits",Command::credits);
        action("options",Command::options);
        action("quit",Command::quit);
    }
    void credits(const State& s){
        background("creditsdlg");
        beginTheater();
        const auto& roll=xml("dialogs/credits.xml","credits");
        const int speed=number(attr(roll,"speed"));
        const auto lead=static_cast<unsigned>(std::clamp(number(attr(child(roll,"pause"),"time")),0,60000));
        const auto layout=[&](int dy,bool paint){
            int cursor=0;
            for(const auto& row:roll.children){
                if(row.tag!="string" && row.tag!="image")continue;
                auto id=attr(row,"format");
                if(id.empty())id="name";
                const auto& format=child(roll,"format",id);
                // G:100175c7 (string), 10017995 (image). First row does not
                // use format.space. The cursor is shared by both row types.
                cursor=cursor?cursor+number(attr(format,"space")):150;
                const int y=cursor-dy;
                if(!paint || y<=-200 || y>=theater.y+theater.h)continue;
                const int indent=number(attr(format,"indent"));
                const auto align=attr(format,"align");
                if(row.tag=="image"){
                    const auto path=attr(row,"file");
                    const auto& pic=picture(path);
                    const int x=align=="center"?(width-pic.width)/2+indent:
                                align=="right"?width-pic.width-indent:indent;
                    theaterSprite(path,{x,y});
                    continue;
                }
                const auto value=text(attr(row,"text"),"dialogs/creditstext.xml","credit");
                const auto font=attr(format,"font");
                const auto mode=align=="left"?Label::topLeft:align=="right"?Label::topRight:Label::topCenter;
                const int x=mode==Label::topRight?0:indent;
                authoredLabel({x,y,mode==Label::topCenter?width:width-indent,96},value,font.c_str(),
                              attr(format,"color")=="0/128/255"?0x0080ff:0);
                frame_.labels.back().align=mode;
            }
            return cursor;
        };
        // One lead pause in the mounted credits.xml. G:10016e49..10016e92
        // rewinds when travel exceeds last.y, not when the panel goes blank.
        const int end=layout(0,false);
        if(speed<=0 || end<=0){layout(0,true);return;} // a still page
        const auto period=lead+((std::uint64_t(end)+1u)*1000u+speed-1u)/speed;
        const auto t=s.menuMs%period;
        layout(t<=lead?0:static_cast<int>((t-lead)*speed/1000),true);
    }
    void picker(const State& s,const Catalog& catalog) {
        const auto& left=background("newgameleft");
        field(left,"newgamecaption",text("newgamecaption"));
        for(const auto* key:{"tutseason","season1","season2","season3"})field(left,key,text(key));
        std::map<std::string,std::size_t> keys;
        for(std::size_t i=0;i<catalog.levels.size();++i)keys.emplace(slotKey(catalog,i),i);
        // Missing XML slots must not turn into a different playable stage.
        for(const auto& b:left.children)if(b.tag=="levelbutton"){
            const auto k=keys.find(attr(b,"name"));
            if(k!=keys.end() && allowed(catalog,catalog.levels[k->second])){
                const auto& l=catalog.levels[k->second];
                const Target target{Command::stage,l.name};
                const std::string prefix=l.state==b84::rebuild::LevelState::perfect?"perfect_":
                    l.state==b84::rebuild::LevelState::finished?"finished_":"playable_";
                const auto suffix=s.mouse.hot==target && s.mouse.pressed==target?"pressed":
                    (s.mouse.hot==target||s.selected==k->second)?"hover":"std";
                zone(sized(b,stamp(attr(pose(b,prefix+suffix,"playable_std"),"gfx"),left,b)),target);
            } else {
                stamp(attr(child(b,"image","disabled"),"gfx"),left,b);
            }
        }
        field(left,"canceltext",text("canceltext"));
        button(left,s,"cancel",{Command::home});
    }
    // GFX 1001c8a0: the best result of the level from the player's profile.
    // Record +10/+14/+18 are reachable/score/quota; ten dot slots exist.
    void record(const Node& p,const Level& level) {
        for(const auto* key:{"lastscoretitle","lasttrickscap","lastquotacap","lastquotaperc"})
            field(p,key,text(key));
        const auto at=position(p);
        for(int i=0;i<std::min(level.reachable,10);++i)
            stamp(i<level.score?"gui/main/punkt_rot.tga":"gui/main/punkt_hell.tga",{at.x+35+9*i,at.y+529});
        field(p,"lasttricknum",std::to_string(level.score)+"/"+std::to_string(level.reachable));
        field(p,"lastquotanum",std::to_string(level.quota));
    }
    void briefing(const State& s,const Level& level,bool playable,bool paused,const std::string& problem) {
        const auto& p=background(paused?"mmwhilegameright":"newgameright");
        const auto path=briefingPath(level.name);
        const auto brief=[&](const std::string& id) {return text(id,path,"briefing");};
        if(const auto* frame=find(p,"frame","levelimage"))stamp("gui/main/"+level.name+".tga",p,*frame);
        field(p,"newgamerightcaption",text("newgamerightcaption"));
        field(p,"title",brief("title"),Label::Flow::wrap);
        field(p,"hinttitle",text("hinttitle"));
        field(p,"hinttext",brief("hinttext"),Label::Flow::wrap);
        field(p,"pictext",brief("pictext"),Label::Flow::wrap);
        field(p,"briefing",brief("briefing"),Label::Flow::wrap);
        field(p,"minquotanum",std::to_string(level.minquota));
        field(p,"minquotaperc","%");
        field(p,"minquotacap",text("minquotacap"));
        const bool timed=paused?s.startedWithLimit:s.settings.committed().timeLimit;
        field(p,"timenum",timed && level.time>0?timer(0,static_cast<std::uint32_t>(level.time)):"--:--");
        field(p,"timecap",text("timecap"));
        if(problem.empty())record(p,level);
        else label({469,475,185,69},problem,14,0x212121,Label::wrap);
        if(playable){
            const auto* key=paused?"continuetext":"play";
            field(p,key,text(key));
            button(p,s,paused?"continue":"start",{paused?Command::resume:Command::start,level.name});
        }
    }
    void pause(const State& s){
        const auto& panel=background("mainmenuwhilegame");
        field(panel,"title",text("mainmenuwhilegame_title"));
        button(panel,s,"backtogame",{Command::resume},text("mainmenu_back2game"));
        button(panel,s,"restart",{Command::restart},text("mainmenu_restart"));
        button(panel,s,"startother",{Command::episodes},text("mainmenu_startnew"));
        button(panel,s,"optionswhilegame",{Command::options},text("mainmenu_options"));
        button(panel,s,"backtomain",{Command::home},text("mainmenu_backtomain"));
    }
    void confirm(const State& s,const SpeechText& speech) {
        const auto& measure=speech.measure;
        // The panel's own text lies under the box, whose rim is transparent.
        if(speech.bakeHud){
            flushSprites();
            speech.bakeHud(frame_.pixels,frame_.labels);
            frame_.labels.clear();
        }
        const auto& dialog=xml("dialogs/yesnomessagebox.xml","resizedialog");
        const auto& top=child(dialog,"top");
        const auto& mid=child(dialog,"mid");
        const auto& bottom=child(dialog,"bottom");
        const auto& head=child(top,"animation","head");
        const auto& field=child(mid,"text","text");
        const auto& upper=picture(attr(top,"gfx"));
        const auto& band=picture(attr(mid,"gfx"));
        const auto& lower=picture(attr(bottom,"gfx"));
        const auto offset=position(field),size=position(field,"size");
        const auto message=text(s.confirmation->action==Command::quit?"reallyquit":
            s.confirmation->action==Command::restart?"mm_restartlevel":"mm_exitlevel");
        if(message.empty())throw std::runtime_error("Missing confirmation text");
        // G:1000d5e0 repeats the middle strip until it holds the wrapped
        // text and centers the text in it; 1000d790 centers the whole box.
        authoredLabel({0,0,size.x,size.y},message,attr(child(field,"font"),"name").c_str(),color(field));
        auto caption=std::move(frame_.labels.back());
        frame_.labels.pop_back();
        caption.align=placement(attr(field,"halign"),attr(field,"valign"));
        caption.flow=Label::Flow::wrap;
        const int measured=measure?measure(caption):0;
        const int tall=measured>0?measured:2*caption.size;
        const int bands=(tall+offset.y+band.height-1)/band.height;
        const int slack=(bands*band.height-tall-offset.y)/2;
        const int h=upper.height+bands*band.height+lower.height;
        const int w=upper.width;
        if(w!=band.width || w!=lower.width || h>height || head.children.empty())
            throw std::runtime_error("Invalid confirmation dialog");
        const int x=(width-w)/2,y=(height-h)/2;
        frame_.modal=Box{x,y,w,h};
        frame_.belowModal=frame_.labels.size();
        frame_.controls.clear();
        stamp(attr(top,"gfx"),{x,y});
        const auto face=position(head);
        stamp(attr(head.children.front(),"gfx"),{x+face.x,y+face.y});
        const int midY=y+upper.height,bottomY=midY+bands*band.height;
        for(int i=0;i<bands;++i)stamp(attr(mid,"gfx"),{x,midY+i*band.height});
        stamp(attr(bottom,"gfx"),{x,bottomY});
        caption.bounds={x+offset.x,midY+offset.y+slack,size.x,tall};
        frame_.labels.push_back(std::move(caption));
        const auto answer=[&](const char* name,Command command){
            const auto& b=child(bottom,"button",name);
            const auto at=position(b);
            const auto key=s.mouse.hot.command!=command?"std":
                s.mouse.pressed.command==command?"down":"hover";
            zone(stamp(attr(child(b,"image",key),"gfx"),{x+at.x,bottomY+at.y}),{command});
        };
        answer("yes",Command::confirmYes);
        answer("no",Command::confirmNo);
    }
    void options(const State& s) {
        const auto& p=background("options");
        // E:401907 carries GameOptions+14 (sound quality) into the menu
        // seed; G:1002105d passes it to 10021a90. Quality=1 adds these
        // pictures to otherwise empty authored frames. No fake asset path.
        if(const auto* frame=find(p,"frame","speakers_left"))stamp("gui/main/box_links.tga",p,*frame);
        if(const auto* frame=find(p,"frame","speakers_right"))stamp("gui/main/box_rechts.tga",p,*frame);
        const auto preview=s.settings.preview();
        // Noninteractive entries still expose their authored hover help.
        // They are never emitted as a setting change by the input handler.
        const auto optionTarget=[](std::string_view id,Command action) {
            return Target{action,action==Command::none?std::string{id}:std::string{}};
        };
        const auto caption=[&](const Node& n,Box box,const std::string& value,unsigned rgb){
            if(value.empty())return;
            authoredLabel(box,value,attr(child(n,"font"),"name").c_str(),rgb);
            auto& line=frame_.labels.back();
            line.align=attr(n,"halign")=="left"?Label::left:Label::center;
            line.fitCell=true;
            line.flow=Label::Flow::none;
        };
        const auto fieldText=[&](std::string_view id,std::optional<std::string> value={}){
            const auto* found=find(p,"text",id);
            if(!found)return;
            const auto& n=*found;
            if(!value)value=text(attr(child(n,"caption"),"text"));
            const auto at=origin(p,n),size=position(n,"size");
            caption(n,{at.x,at.y,size.x,size.y},*value,color(n));
        };
        const auto toggle=[&](std::string_view id,Command action,bool checked){
            const auto* found=find(p,"button",id);
            if(!found)return;
            const auto target=optionTarget(id,action);
            const bool hot=action!=Command::none && s.mouse.hot==target;
            const auto key=checked?(hot?"hover_down":"down"):(hot?"hover":"std");
            zone(sized(*found,stamp(attr(pose(*found,key),"gfx"),p,*found)),target);
        };
        const auto choice=[&](std::string_view id,Command action){
            const auto* found=find(p,"button",id);
            if(!found)return;
            const auto& n=*found;
            const auto target=optionTarget(id,action);
            const auto key=action==Command::none?"disabled":!(s.mouse.hot==target)?"std":
                s.mouse.pressed==target?"down":"hover";
            const auto& image=pose(n,key);
            const auto box=sized(n,stamp(attr(image,"gfx"),p,n));
            zone(box,target);
            caption(n,box,text(attr(image,"text")),color(image));
        };
        const auto meter=[&](std::string_view id,Command action,int value){
            const auto* found=find(p,"progressbar",id);
            if(!found)return;
            const auto& n=*found;
            const auto& range=child(n,"range");
            const auto low=number(attr(range,"min")),high=number(attr(range,"max"));
            if(high<=low)return;
            const auto at=origin(p,n);
            const auto box=stamp(attr(child(n,"image","back"),"gfx"),p,n);
            zone({box.x,box.y,box.w+1,box.h+1},{action});
            const int filled=(std::clamp(value,low,high)-low)*box.w/(high-low);
            if(!box.w)return;
            // G:1000be29..be5f: the back is the unfilled remainder, not
            // an extra layer under the semitransparent filled portion.
            draws_.back().clip=draw::RectI{at.x+filled,at.y,at.x+box.w,at.y+box.h};
            if(filled){
                const bool engaged=s.mouse.hot.command==action || s.mouse.pressed.command==action;
                const auto front=stamp(attr(pose(n,engaged?"hover":"front","front"),"gfx"),p,n);
                if(front.w)draws_.back().clip=draw::RectI{at.x,at.y,at.x+filled,at.y+box.h};
            }
        };
        // E:40a8d6..40a90e constructor defaults (96,64, high=1,
        // colored=1, trick-camera=0). Unimplemented controls show stock
        // defaults, not fabricated live values or writable preferences.
        toggle("mute_master",Command::toggleMute,preview.masterMute);
        meter("mastervolume",Command::masterVolume,preview.masterVolume);
        fieldText("mastervolume_text");
        toggle("mute_music",Command::toggleMusicMute,preview.musicMute);
        meter("musicvolume",Command::musicVolume,preview.musicVolume);
        fieldText("musicvolume_text");
        choice("reset_userdata",Command::none);
        toggle("soundquality1",Command::none,true);
        fieldText("soundquality1text");
        toggle("timelimit",Command::toggleTime,preview.timeLimit);
        fieldText("timelimit_text");
        toggle("autoscroll",Command::toggleTrickCamera,preview.trickCamera);
        fieldText("autoscroll_text");
        toggle("coloredcursors",s.cursorBanksReady?Command::toggleColoredCursors:Command::none,preview.coloredCursors);
        fieldText("coloredcursors_text");
        choice("cancel",Command::cancelOptions);
        choice("ok",Command::acceptOptions);
        const char* key=nullptr;
        switch(s.mouse.hot.command){
        case Command::toggleMute:key="mute_master";break;
        case Command::toggleMusicMute:key="mute_music";break;
        case Command::masterVolume:key="mastervolume";break;
        case Command::musicVolume:key="musicvolume";break;
        case Command::toggleTime:key="timelimit";break;
        case Command::toggleColoredCursors:key="coloredcursors";break;
        case Command::toggleTrickCamera:key="autoscroll";break;
        case Command::cancelOptions:key="cancel";break;
        case Command::acceptOptions:key="ok";break;
        case Command::none:
            if(!s.mouse.hot.name.empty())key=s.mouse.hot.name.c_str();
            break;
        default:break;
        }
        if(key)fieldText("statusbar",text(key,"mainmenu/strings.xml","statusbar"));
    }
    void result(const State& s,const Snapshot& run) {
        const auto& p=background("gameover");
        const std::string path="generic/strings.xml";
        field(p,"rating",text(run.outcome,path,"gameover"));
        field(p,"quotatext",text("quota",path,"gameover"));
        field(p,"trickstext",text("tricks",path,"gameover"));
        field(p,"quota",std::to_string(run.points));
        field(p,"percent","%");
        field(p,"tricks",std::to_string(run.tricks));
        button(p,s,"restart",{Command::restart},text("gameover_restart",path));
        button(p,s,"ok",{Command::episodes},text("gameover_continue",path));
    }
    std::string hudCaption(const State& s,const Snapshot& run){
        // E:407240 -> HUD +1c. G:1000f550 retains verb/target, then
        // 1000fc90 -> 1000e740 formats names and verbs through the strings.
        using Hit=HostMedia::WorldTarget::Status;
        const std::string generic="generic/strings.xml";
        const auto validId=[](const std::string& id){
            return !id.empty() && id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")==std::string::npos;
        };
        const auto local=validId(run.stage)?run.stage+"/strings.xml":std::string{};
        const auto lookup=[&](const std::string& key,std::string_view category) {
            if(key.empty())return std::string{};
            if(!local.empty() && game_.contains(local)){
                if(auto name=text(key,local,category);!name.empty())return name;
            }
            return text(key,generic,category);
        };
        const auto item=s.mouse.hot.command==Command::item?s.mouse.hot.name:s.selectedItem;
        std::string verb,target;
        if(!item.empty())verb="use";
        switch(run.hoverWorld.status){
        case Hit::object:
            target=run.hoverWorld.object;
            if(item.empty() && run.bindings)if(const auto* def=run.bindings->cursorObject(target))
                if(def->defaultActions.size()==1)verb=def->defaultActions.front();
            break;
        case Hit::floor:
            if(item.empty())verb="goto";
            else target="floor";
            break;
        case Hit::roomGoto:
            if(item.empty()){
                target=run.hoverWorld.room;
                verb=target=="fro"?"end":"goto";
            }
            break;
        default: break;
        }
        // With no cursor verb the original only renders a localized name.
        // Never leak an internal ID or a failed diagnostic command here.
        if(verb.empty())return lookup(target,"name");
        auto caption=lookup(verb,"string");
        const auto word=[&](const std::string& value){
            if(value.empty())return;
            if(!caption.empty())caption+=' ';
            caption+=value;
        };
        if(!item.empty()){
            auto namedItem=lookup(item,verb);
            word(namedItem.empty()?lookup(item,"name"):namedItem);
            word(lookup("with","string"));
            if(target.empty())return caption+" ...";
            auto qualified=lookup(target,"with");
            word(qualified.empty()?lookup(target,"name"):qualified);
        }else{
            auto qualified=lookup(target,verb);
            word(qualified.empty()?lookup(target,"name"):qualified);
        }
        return caption;
    }
    // 0x47b150: the adviser's face and the words of a lesson, over the house.
    void lesson(const Snapshot& run,const SpeechText& speech) {
        if(run.lessonMark){ // 0x47b0a0 "arrow", ms2: each picture for two ticks of 1/12 s
            static constexpr int drop[]{0,1,3,5};
            const auto n=now_/166u%4u;
            stamp("arrow/ms_000"+std::to_string(n)+".tga",{run.lessonMark->x+6,run.lessonMark->y+drop[n]});
            animated_=true;
        }
        if(run.lesson.empty() || !game_.contains("dialogs/tutorial.xml") || !game_.contains("dialogs/tutorial_left.xml"))return;
        const auto message=text(run.lesson,run.stage+"/strings.xml","tutorial");
        if(message.empty())return;
        const auto& dialog=xml("dialogs/tutorial.xml","resizedialog");
        const auto& top=child(dialog,"top");
        const auto& mid=child(dialog,"mid");
        const auto& bottom=child(dialog,"bottom");
        const auto& words=child(mid,"text","text");
        const auto& upper=picture(attr(top,"gfx"));
        const auto& band=picture(attr(mid,"gfx"));
        const auto& lower=picture(attr(bottom,"gfx"));
        if(upper.rgba.empty() || band.rgba.empty() || lower.rgba.empty() || band.height<1)return;
        const auto at=position(dialog),offset=position(words),size=position(words,"size");
        authoredLabel({at.x+offset.x,at.y+upper.height+offset.y,size.x,size.y},message,
                      attr(child(words,"font"),"name").c_str(),color(words));
        auto caption=std::move(frame_.labels.back());
        frame_.labels.pop_back();
        caption.align=Label::left;
        caption.flow=Label::Flow::wrap;
        const int measured=speech.measure?speech.measure(caption):0;
        const int tall=measured>0?measured:2*caption.size;
        caption.bounds.h=tall;
        const int bands=std::clamp((tall+offset.y+band.height-1)/band.height,0,40);
        stamp(attr(top,"gfx"),at);
        for(int i=0;i<bands;++i)stamp(attr(mid,"gfx"),{at.x,at.y+upper.height+i*band.height});
        stamp(attr(bottom,"gfx"),{at.x,at.y+upper.height+bands*band.height});
        frame_.labels.push_back(std::move(caption));
        const auto& left=xml("dialogs/tutorial_left.xml","dialog");
        stamp(attr(left,"gfx"),position(left));
        const auto& talk=child(left,"animation","head_talk");
        if(!talk.children.empty()){
            const auto face=position(talk),corner=position(left);
            stamp(attr(talk.children[now_/83u%talk.children.size()],"gfx"),{corner.x+face.x,corner.y+face.y});
            animated_=true;
        }
    }
    void hud(const State& s,const Snapshot& run,const Catalog* intro=nullptr) {
        // G:1000f230 attaches the six panels to GUIEngine in this order.
        zone({0,0,width,worldHeight},{Command::world,run.stage});
        background("menucentertop");
        const auto& left=background("menuleft");
        button(left,s,"head_01",{Command::neighborPortrait});
        const auto& bubble=background("menu_bubble");
        // E:435e40 (+c0), G:10011410/1000ff60. Set the authored
        // frame image, not its holder, and never turn it into a hit target.
        if(run.bindings && !run.neighborTopic.empty())
            if(const auto* def=run.bindings->cursorObject(run.neighborTopic);
               def && def->kind==nfh84::assets::DefKind::icon && def->gfxKey &&
               def->gfxKey->rfind("gui/bubbles/",0)==0) {
                stamp(*def->gfxKey,bubble,child(bubble,"frame","icon"));
            }
        background("menuleft_bar");
        const auto& right=background("menuright");
        const auto& main=background("menu");
        // G:10006a3f/10006cc6 bind the font to the text field; the live
        // counter updates look it up by name, not as a new system label.
        const auto rightText=[&](const char* name,std::string value,std::optional<unsigned> shade,int fallback){
            const auto* found=find(right,"text",name);
            if(!found)return;
            const auto& n=*found;
            const auto at=origin(right,n),size=position(n,"size");
            const Box box{at.x,at.y,size.x,size.y};
            if(value.empty())value=text(attr(child(n,"caption"),"text"),"generic/strings.xml");
            if(value.empty())return;
            authoredLabel(box,value,attr(child(n,"font"),"name").c_str(),shade?*shade:ui::color(n));
            if(frame_.labels.back().family.empty())frame_.labels.back().size=fallback; // no such font
            const auto h=attr(n,"halign");
            frame_.labels.back().align=h=="right"?
                (attr(n,"valign")=="bottom"?Label::bottomRight:Label::right):
                h=="left"?Label::left:Label::center;
        };
        if(intro){
            // SetLevelSizeMsg (E:4409f0) posts the initial, zero-delta
            // score. No elapsed/limit message until updates are enabled
            // (E:43b2dc skips 438a80), so keep menuright.xml's caption.
            button(right,s,"info",{Command::pause});
            const auto stage=std::find_if(intro->levels.begin(),intro->levels.end(),
                [&](const auto& level){return level.name==run.stage;});
            rightText("time",{},{},21);
            const auto quota=s.intro.score.phase==IntroScore::Phase::visible;
            // G:10014e26..48 chooses a muted green below the goal; the
            // literal % is already present in XML before the score visit.
            const auto color=quota && stage!=intro->levels.end() && stage->minquota>0?0x85b06eu:0xffffffu;
            if(quota)rightText("quota","0",color,26);
            rightText("percent",{},color,16);
            if(s.intro.score.showTricks && stage!=intro->levels.end())
                rightText("trickcount","0/"+std::to_string(stage->reachable),{},19); // G:10015a20
            rightText("bonuscount","0",{},19); // G:1000f7be -> 10015c20
            frame_.controls.clear();
            return;
        }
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
        rightText("time",run.time,{},21);
        rightText("quota",std::to_string(run.points),0xffffff,26);
        rightText("percent","%",0xffffff,16);
        rightText("trickcount",std::to_string(run.tricks),{},19);
        if(s.page==Page::play && run.outcome.empty()){
            const auto caption=hudCaption(s,run);
            if(!caption.empty()){
                field(main,"text",caption);
                if(find(main,"text","text"))frame_.labels.back().align=Label::left;
            }
        }
    }
public:
    Screen(const bnd::Archive& game,const SceneAssets& art):game_(game),art_(art){}
    // A stripped mod may still have usable gameplay media. Never arm a
    // pending world gate if its interactive presentation cannot be drawn.
    bool prepareEpisodeIntro(const std::string& id) {
        try {
            for(const auto* path:{"loading.tga","gui/progress_back.tga","gui/progress_front.tga",
                                  "gui/logo/JWD_vienna.tga","gui/logo/logo_main.tga"})if(picture(path).rgba.empty())return false;
            for(const auto* key:{"intro_medium","intro_verybig","intro_big","loadingscreen"}){
                const auto& n=child(xml("fonts.xml","fonts"),"font",key);
                const auto size=number(attr(n,"size"));
                if(size<10 || size>96 || attr(n,"file").empty())return false;
            }
            return !text("title",briefingPath(id),"briefing").empty() &&
                   !text("presents","generic/strings.xml","levelstart").empty() &&
                   !text("in","generic/strings.xml","levelstart").empty();
        } catch(const std::exception&) {return false;}
    }
    const Frame& render(const State& s,const Catalog& catalog,const Snapshot& run,
                        const std::vector<std::uint8_t>& world,const SpeechText& speech={}) {
        sprites_.clear();draws_.clear();depths_.clear();panels_.clear();depth_=0;
        frame_.labels.clear();frame_.controls.clear();
        now_=s.panelMs;animated_=false;
        if(cacheBytes_>imageBudget){images_.clear();cacheBytes_=0;}
        frame_.modal.reset();frame_.belowModal=0;
        frame_.theater.reset();frame_.theaterFrom=0;
        frame_.pixels.resize(width*height*4);
        const bool playing=s.page==Page::play || s.page==Page::result || s.page==Page::episodeIntro;
        if(playing){
            if(world.size()!=width*worldHeight*4)throw std::runtime_error("Incomplete scene");
            std::copy(world.begin(),world.end(),frame_.pixels.begin());
        }
        std::fill(frame_.pixels.begin()+(playing?width*worldHeight*4:0),frame_.pixels.end(),20);
        if(s.page==Page::splash){
            splash(s);
        } else if(s.page==Page::title){
            title(s);
        } else if(s.page==Page::credits){
            credits(s);
        } else if(s.page==Page::loading) {
            loading(s);
        } else if(s.page==Page::episodeIntro){
            // 1000ef74 appends the title; 10009e40 walks earlier panels first.
            hud(s,run,&catalog);
            flushSprites();
            episodeTitle(s,run.stage);
        } else if(s.page==Page::selection) {
            picker(s,catalog);
            const auto& active=catalog.levels.at(s.selected);
            briefing(s,active,allowed(catalog,active),false,run.status);
        } else if(s.page==Page::options) {
            options(s);
        } else if(s.page==Page::pause) {
            pause(s);
            const auto it=std::find_if(catalog.levels.begin(),catalog.levels.end(),[&](const auto& l){return l.name==run.stage;});
            if(it!=catalog.levels.end())briefing(s,*it,true,true,run.status);
        } else if(s.page==Page::result) {
            // G:1000f230 registers the six HUD panels; 1000e48d appends
            // gameover via +34 (10009d10), not +38 (10009da0/remove).
            // Leave no live inventory, portrait, pause or world controls
            // beneath the result. Status belongs to menu.xml's text field.
            hud(s,run);
            frame_.controls.clear();
            result(s,run);
        } else {
            if(run.lookAnchor)descriptionBubble(run,speech,run.lookTarget,*run.lookAnchor,false);
            hud(s,run);
            if(run.outcome.empty())lesson(run,speech);
            // Recheck the *new* hit map: an item could have just disappeared
            // or shifted without any pointer event. Never use a sprite alias.
            if(!s.confirmation && run.outcome.empty())
                if(const auto* slot=s.inventoryHint.visible(frame_,s.first))
                    descriptionBubble(run,speech,slot->target.name,{slot->bounds.x-60,slot->bounds.y},true);
        }
        if(s.confirmation && s.page==s.confirmation->owner)confirm(s,speech);
        flushSprites();
        return frame_;
    }
    const Frame& frame() const noexcept {return frame_;}
    // The last page has a flip-book to turn.
    bool animated() const noexcept {return animated_;}
};
} // namespace nfh::rebuild::ui

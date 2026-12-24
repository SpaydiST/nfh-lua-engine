#pragma once
#include "host_core.hpp"
#include <cstdlib>

// Fingers on the 800x600 page. One tap is a left click that acts at once; a
// second tap at the same place repeats the order sneaking. A finger drags the
// camera over the world, or carries an item from its slot to a target.
namespace nfh::rebuild::host {
class Touch {
    using Point=ui::Point;
    using Command=ui::Command;
    using Result=nfh::rebuild::DiagnosticPointerResult;
    static constexpr int slop=14, reach=48, edgeZone=36;
    enum class Mode { none, press, pan, carry, volume };
    Core& core_;
    std::uint32_t doubleMs_;
    Mode mode_=Mode::none;
    Point start_{},last_{},tapAt_{};
    std::uint32_t tapMs_=0;
    bool tapped_=false;
    std::uint64_t tapScene_=0;
    Result tapResult_=Result::unavailable;
    std::string carried_;

    static bool apart(Point a,Point b,int by){return std::abs(a.x-b.x)>by || std::abs(a.y-b.y)>by;}
    bool playing() const {return core_.ui.page==ui::Page::play && !core_.ui.confirmation;}
    bool stillWalking() const {
        const auto* actor=core_.session->actor();
        return actor && actor->target() && !core_.session->startupPending();
    }
    bool twice(Point p,std::uint32_t now) const {
        return tapped_ && now-tapMs_<=doubleMs_ && !apart(p,tapAt_,reach);
    }
    void world(Point p,std::uint32_t now) {
        const auto scene=core_.session->sceneSerial();
        if(twice(p,now) && tapScene_==scene){
            tapped_=false; // a third tap starts over
            // An order already being carried out is never given again.
            if(tapResult_==Result::walk || (tapResult_==Result::action && stillWalking()))
                (void)core_.worldRelease(tapAt_,true,false);
            return;
        }
        const bool withItem=!core_.ui.selectedItem.empty();
        tapResult_=core_.worldRelease(p,false,false);
        tapped_=!withItem; // the item left the hand with the first tap
        tapScene_=scene;
        tapMs_=now;
        tapAt_=p;
    }
    void end() {
        mode_=Mode::none;
        carried_.clear();
        core_.camera.pointer({}); // never scroll without a finger
        core_.ui.inventoryHint.clear();
        core_.shell->invalidate();
    }
public:
    Touch(Core& core,std::uint32_t doubleMs):core_(core),doubleMs_(doubleMs){}
    // Where to look up names and descriptions while a finger rests.
    std::optional<Point> pointer() const {
        return mode_==Mode::press || mode_==Mode::carry?std::optional<Point>{last_}:std::nullopt;
    }
    const std::string& carried() const noexcept {return carried_;}
    Point at() const noexcept {return last_;}

    void down(Point p,std::uint32_t now) {
        if(mode_!=Mode::none || !core_.inPresentation())return;
        start_=last_=p;
        mode_=Mode::press;
        const auto hit=core_.screen->frame().hit(p);
        core_.ui.mouse.press(hit,twice(p,now));
        if(hit.command==Command::masterVolume || hit.command==Command::musicVolume){
            mode_=Mode::volume;
            core_.dragVolume(p.x);
        }
        core_.shell->invalidate();
    }
    void move(Point p) {
        if(mode_==Mode::none)return;
        const auto before=last_;
        last_=p;
        auto& ui=core_.ui;
        if(mode_==Mode::volume){core_.dragVolume(p.x);return;}
        if(mode_==Mode::press && apart(p,start_,slop)){
            const auto pressed=ui.mouse.pressed;
            if(playing() && pressed.command==Command::world){
                mode_=Mode::pan;
                ui.mouse.clear();
                tapped_=false;
                (void)core_.cameraFocus.select({},{},false);
            }else if(playing() && pressed.command==Command::item && core_.session->heldItem(pressed.name)>0){
                mode_=Mode::carry;
                ui.mouse.clear();
                ui.inventoryHint.clear();
                ui.selectedItem=carried_=pressed.name;
            }
        }
        if(mode_==Mode::pan){
            core_.camera.pan({before.x-p.x,before.y-p.y});
            core_.refreshLiveMedia(false,0,true);
        }else if(mode_==Mode::carry){
            // Holding an item at an edge scrolls, like a mouse there.
            const auto edge=[](int v,int size){return v<edgeZone?0:v>=size-edgeZone?size-1:v;};
            core_.camera.pointer(render::PointI{edge(p.x,ui::width),p.y<edgeZone?0:std::min(p.y,ui::worldHeight)});
        }else if(mode_==Mode::press)ui.mouse.hot=core_.screen->frame().hit(p);
        core_.shell->invalidate();
    }
    void up(Point p,std::uint32_t now) {
        if(mode_==Mode::none)return;
        const auto mode=mode_;
        last_=p;
        auto& ui=core_.ui;
        if(!core_.inPresentation()){end();return;}
        const auto hit=core_.screen->frame().hit(p);
        if(mode==Mode::carry){
            if(playing() && hit.command==Command::world && ui.selectedItem==carried_)
                (void)core_.worldRelease(p,false,false);
            ui.selectedItem.clear();
        }else if(mode==Mode::volume){
            core_.dragVolume(p.x);
            ui.mouse.clear();
        }else if(mode==Mode::press){
            if(ui.page==ui::Page::splash || ui.page==ui::Page::credits){
                ui.mouse.clear();
                core_.transition({Command::home});
            }else if(ui.introducing()){
                ui.mouse.clear();
                if(ui.page==ui::Page::episodeIntro)core_.stepEpisodeIntro(true);
            }else{
                const auto target=ui.mouse.release(hit);
                if(target.command==Command::world){
                    if(playing())world(p,now);
                }else{
                    tapped_=target.command==Command::stage;
                    tapMs_=now;
                    tapAt_=p;
                    tapScene_=~std::uint64_t{0};
                    core_.transition(target);
                }
            }
        }
        end();
    }
    void cancel() {
        if(mode_==Mode::none)return;
        if(mode_==Mode::carry)core_.ui.selectedItem.clear();
        core_.ui.mouse.clear();
        end();
    }
};
} // namespace nfh::rebuild::host

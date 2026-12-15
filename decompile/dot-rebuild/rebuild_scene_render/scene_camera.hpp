#pragma once

#include "scene_render.hpp"
#include "../rebuild_loader/level_config.hpp"

#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <string_view>

namespace nfh::b84::scene_render {

// A scene owns one camera in WORLD coordinates. Movement between rooms changes
// the parent for the click inverse, never the meaning of the current translation.
// Rebind with camera = {} on scene replacement, even for the same level/room.
class SceneCamera {
public:
    static constexpr Extent nativeView{800,512};
    static constexpr PointI nativeFocus{400,306};

    // Current intro jobs: the initial Neighbor snap precedes the smooth
    // actor message from Woody's second active tick. Preserve the observed
    // room as the click parent, even for a focus in a different room.
    bool updateScene(Extent view,const nfh84::config::Layout& layout,
                     const nfh84::config::Room& room,std::optional<PointI> actorLocal,
                     bool startupPending,std::uint32_t sceneFrame,bool progressing,
                     std::uint32_t elapsedMs=1000u/12u) {
        const PointI origin{room.offset.x,room.offset.y};
        if(startupPending && sceneFrame<2) {
            if(const auto focus=initialNeighbor(layout,origin))actorLocal=*focus;
        }
        return update(view,{layout.size.x,layout.size.y},room.name,origin,
                      actorLocal,progressing,elapsedMs);
    }

    // actorLocal is the live logical position, NOT artwork origin, pivot, or
    // floor hotspot. No parent (e.g. halfway through a door): leave it absent.
    // The host currently draws once per ~83ms logic tick. A presentation timer
    // may supply its actual elapsed time here and call advance() in between.
    bool update(Extent view,Extent level,std::string_view room,PointI origin,
                std::optional<PointI> actorLocal,bool progressing,
                std::uint32_t elapsedMs=1000u/12u) {
        if(room.empty() || view.width<=0 || view.height<=0 ||
           level.width<=0 || level.height<=0) {
            *this={};
            return false;
        }
        const bool changed=room_!=room || origin_.x!=origin.x || origin_.y!=origin.y;
        if(changed) {
            room_.assign(room.data(),room.size());
            origin_=origin;
            manual_=false;
        }
        view_=view;
        level_=level;
        if(!bound_) {
            // A room may be observed before an actor is installed. This
            // fallback frames its origin only; the first real focus still snaps.
            position_=bounded(-Wide{origin.x},-Wide{origin.y});
            target_=position_;
            bound_=true;
        } else {
            position_=bounded(position_.x,position_.y);
            target_=bounded(target_.x,target_.y);
        }
        if(!manual_ && actorLocal) {
            target_=translation(origin,*actorLocal);
            if(!focused_)position_=target_;
            focused_=true;
        }
        if(progressing)advance(elapsedMs);
        return true;
    }

    // A +0xb0 non-snap packet can refer to an actor in a different
    // room. It replaces the target without moving the displayed position
    // or changing the room used for the inverse mouse transformation.
    bool requestFocus(PointI parent,PointI actor) noexcept {
        if(!bound_)return false;
        target_=translation(parent,actor);
        focused_=true;
        manual_=false;
        return true;
    }

    // GFXEngine 0x10024a8f: groups of 8, max 4. A fifth group drops
    // accumulated debt *including* the fractional remainder. 0x10024b36:
    // each axis approaches independently by at most 16 per group.
    bool advance(std::uint32_t elapsedMs) noexcept {
        if(!bound_)return false;
        const auto total=std::uint64_t{elapsedMs}+remainder_;
        const auto groups=total/8;
        remainder_=groups>4?0u:static_cast<unsigned>(total%8);
        const auto budget=static_cast<Wide>(groups>4?4:groups)*16;
        const auto move=[budget](std::int32_t from,std::int32_t to){
            return static_cast<std::int32_t>(from+std::clamp(Wide{to}-from,-budget,budget));
        };
        const auto old=position_;
        position_={move(old.x,target_.x),move(old.y,target_.y)};
        return old.x!=position_.x || old.y!=position_.y;
    }

    // Ctrl-arrow inspection is immediate, not native held-key acceleration.
    // Positive delta shows more of the right or bottom of the level.
    void pan(PointI delta) noexcept {
        if(!bound_ || (!delta.x && !delta.y))return;
        target_=position_=bounded(Wide{position_.x}-delta.x,Wide{position_.y}-delta.y);
        manual_=true;
    }
    void follow() noexcept { manual_=false; }
    bool manual() const noexcept { return manual_; }
    PointI adjustment() const noexcept { return position_; }
    PointI target() const noexcept { return target_; }

    // Call after mapping the physical client pixel into the logical view.
    // Always use the current displayed translation, never the pending target.
    std::optional<PointI> worldPoint(PointI pixel) const noexcept {
        if(!bound_ || pixel.x<0 || pixel.y<0 || pixel.x>=view_.width || pixel.y>=view_.height)
            return std::nullopt;
        const auto x=Wide{pixel.x}-position_.x;
        const auto y=Wide{pixel.y}-position_.y;
        if(x>=level_.width || y>=level_.height)return std::nullopt;
        return PointI{static_cast<std::int32_t>(x),static_cast<std::int32_t>(y)};
    }
    std::optional<PointI> roomPoint(PointI pixel,std::string_view observedRoom) const noexcept {
        if(room_!=observedRoom)return std::nullopt;
        const auto world=worldPoint(pixel);
        if(!world)return std::nullopt;
        const auto x=Wide{world->x}-origin_.x;
        const auto y=Wide{world->y}-origin_.y;
        constexpr auto lo=(std::numeric_limits<std::int32_t>::min)();
        constexpr auto hi=(std::numeric_limits<std::int32_t>::max)();
        if(x<lo || y<lo || x>hi || y>hi)return std::nullopt;
        return PointI{static_cast<std::int32_t>(x),static_cast<std::int32_t>(y)};
    }

private:
    using Wide=std::int64_t;
    static std::optional<PointI> initialNeighbor(const nfh84::config::Layout& layout,
                                                PointI origin) noexcept {
        std::optional<PointI> focus;
        for(const auto& parent:layout.rooms)for(const auto& p:parent.placements) {
            if(p.kind!=nfh84::config::Placement::Kind::actor || p.name!="neighbor")continue;
            if(focus || !p.position)return std::nullopt;
            const auto x=Wide{parent.offset.x}+p.position->x-origin.x;
            const auto y=Wide{parent.offset.y}+p.position->y-origin.y;
            constexpr auto lo=(std::numeric_limits<std::int32_t>::min)();
            constexpr auto hi=(std::numeric_limits<std::int32_t>::max)();
            if(x<lo || y<lo || x>hi || y>hi)return std::nullopt;
            focus=PointI{static_cast<std::int32_t>(x),static_cast<std::int32_t>(y)};
        }
        return focus;
    }
    PointI translation(PointI origin,PointI actor) const noexcept {
        // GFXEngine.dll 0x1002a0e0 -> 0x10028dc0. Only non-native
        // diagnostic canvases scale the anchor; client scaling does not.
        const Wide fx=Wide{view_.width}*nativeFocus.x/nativeView.width;
        const Wide fy=Wide{view_.height}*nativeFocus.y/nativeView.height;
        return bounded(fx-origin.x-actor.x,fy-origin.y-actor.y);
    }
    PointI bounded(Wide x,Wide y) const noexcept {
        // GFXEngine 0x10024d20: min(0, max(view-level, request)).
        // A smaller-than-canvas world pins to zero, not to its centre.
        const auto axis=[](Wide request,Wide view,Wide level) {
            return static_cast<std::int32_t>((std::min)(Wide{0},(std::max)(view-level,request)));
        };
        return {axis(x,view_.width,level_.width),axis(y,view_.height,level_.height)};
    }
    std::string room_;
    Extent view_{},level_{};
    PointI origin_{},position_{},target_{};
    unsigned remainder_=0;
    bool bound_=false,focused_=false,manual_=false;
};

} // namespace nfh::b84::scene_render

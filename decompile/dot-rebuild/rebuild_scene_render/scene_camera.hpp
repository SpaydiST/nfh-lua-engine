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

    // Bind changes the inverse click transform only. No amount of drawing,
    // movement or room replacement can implicitly request a camera target.
    bool bind(Extent view,Extent level,std::string_view room,PointI origin) {
        if(room.empty() || view.width<=0 || view.height<=0 ||
           level.width<=0 || level.height<=0) {
            *this={};
            return false;
        }
        if(room_!=room)room_.assign(room.data(),room.size());
        origin_=origin;
        view_=view;
        level_=level;
        position_=bounded(position_.x,position_.y);
        if(target_)target_=bounded(target_->x,target_->y);
        return true;
    }

    bool bindScene(Extent view,const nfh84::config::Layout& layout,
                   const nfh84::config::Room& room) {
        const bool initial=room_.empty();
        if(!bind(view,{layout.size.x,layout.size.y},room.name,{room.offset.x,room.offset.y}))return false;
        // World actor placement (0x43a27d). The active main neighbor gets
        // one snap, never neighbor2. No actor means native initial (0,0).
        if(initial)for(const auto& parent:layout.rooms)for(const auto& p:parent.placements) {
            if(p.kind!=nfh84::config::Placement::Kind::actor || p.name!="neighbor" ||
               !p.visible.value_or(true))continue;
            const auto local=p.position.value_or(nfh84::config::Point{0,0});
            snapFocus({parent.offset.x,parent.offset.y},{local.x,local.y});
        }
        return true;
    }

    // GFX 10028dc0: a packet copies coordinates once. The actor is never
    // stored here. Even an unresolved packet suppresses edge input this pass.
    void noteFocusPacket() noexcept { packet_=true; }
    bool snapFocus(PointI parent,PointI actor) noexcept {
        if(room_.empty())return false;
        noteFocusPacket();
        position_=translation(parent,actor);
        return true;
    }
    bool requestFocus(PointI parent,PointI actor) noexcept {
        if(room_.empty())return false;
        noteFocusPacket();
        target_=translation(parent,actor);
        return true;
    }

    enum class Arrow { left, right, up, down };
    void arrow(Arrow key,bool down) noexcept {
        const int value=down?2:0;
        switch(key) {
            case Arrow::left: left_=value;break;
            case Arrow::right: right_=value;break;
            case Arrow::up: up_=value;break;
            case Arrow::down: down_=value;break;
        }
    }
    // Logical pointer coordinates include the HUD (800x600, not 800x512).
    void pointer(std::optional<PointI> p) noexcept {
        mouse_={};
        if(!p || p->x<0 || p->x>=800 || p->y<0 || p->y>=600)return;
        mouse_={p->x<8?2:p->x>792?-2:0,p->y<8?2:p->y>592?-2:0};
    }
    void clearInput() noexcept {
        mouse_={};
        left_=right_=up_=down_=0;
    }

    // 10024a8f: groups of 8, max 4. A fifth group drops accumulated
    // debt including the fractional remainder. Advance once per graphics
    // pass; a zero-time logic notification is not a graphics pass.
    bool advance(std::uint32_t elapsedMs) noexcept {
        if(room_.empty() || !elapsedMs)return false;
        const auto total=std::uint64_t{elapsedMs}+remainder_;
        const auto groups=total/8;
        remainder_=groups>4?0u:static_cast<unsigned>(total%8);
        const auto steps=groups>4?4u:static_cast<unsigned>(groups);
        const bool suppress=packet_;
        packet_=false;
        if(!steps || (!target_ && suppress))return false;
        const auto old=position_;
        const auto accel=left_ || right_ || up_ || down_
            ?PointI{left_-right_,up_-down_}:mouse_;
        // The same velocity fields serve both automatic and manual modes.
        // A held arrow takes precedence over BOTH mouse axes. No coast.
        const auto speed=[](Wide n){return static_cast<std::int32_t>(std::clamp<Wide>(n,-16,16));};
        for(unsigned n=0;n<steps;++n) {
            if(target_) {
                velocity_={speed(Wide{target_->x}-position_.x),speed(Wide{target_->y}-position_.y)};
            } else {
                velocity_={accel.x?speed(velocity_.x+accel.x):0,accel.y?speed(velocity_.y+accel.y):0};
            }
            position_=bounded(Wide{position_.x}+velocity_.x,Wide{position_.y}+velocity_.y);
        }
        // 10024bbc: release only after the entire batch, not mid-batch.
        if(target_ && target_->x==position_.x && target_->y==position_.y)target_.reset();
        return old.x!=position_.x || old.y!=position_.y;
    }

    // Inspection only, not the normal play input.
    void inspect(PointI origin) noexcept {
        if(room_.empty())return;
        target_.reset();
        packet_=false;
        velocity_={};
        position_=bounded(-Wide{origin.x},-Wide{origin.y});
    }
    void pan(PointI delta) noexcept {
        const auto next=bounded(Wide{position_.x}-delta.x,Wide{position_.y}-delta.y);
        inspect({-next.x,-next.y});
    }
    PointI adjustment() const noexcept { return position_; }
    PointI target() const noexcept { return target_.value_or(position_); }
    bool targeting() const noexcept { return target_.has_value(); }

    // Call after mapping the physical client pixel into the logical view.
    // Always use the current displayed translation, never the pending target.
    std::optional<PointI> worldPoint(PointI pixel) const noexcept {
        if(room_.empty() || pixel.x<0 || pixel.y<0 || pixel.x>=view_.width || pixel.y>=view_.height)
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
    PointI origin_{},position_{},velocity_{},mouse_{};
    std::optional<PointI> target_;
    int left_=0,right_=0,up_=0,down_=0;
    unsigned remainder_=0;
    bool packet_=false;
};

} // namespace nfh::b84::scene_render

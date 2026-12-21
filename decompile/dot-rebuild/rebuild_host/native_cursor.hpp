#pragma once
#include "host_media.hpp"
#include "scene_bindings.hpp"
#include "scene_assets.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>

namespace nfh::rebuild::cursor {
// Build 84 Input::loadCursorSet (+0x24). Do not derive TGA names from
// verbs or door orientation from sprite names. See CURSOR_B84.md.
enum class Shape : unsigned {
    hide,camera,doorUp,doorRight,doorDown,doorLeft,arrow,use,useWith,move,look,noCombine,
    wait // resource 125 in the original PE, never a TGA in gfxdata
};
struct Entry {
    const char* member;
    unsigned x,y;
};
inline constexpr std::array<Entry,static_cast<unsigned>(Shape::wait)> entries{{
    {"cursor/hide.tga",17,25}, {"cursor/camera.tga",3,4},
    {"cursor/use_door_0.tga",0,0}, {"cursor/use_door_1.tga",0,0},
    {"cursor/use_door_2.tga",0,0}, {"cursor/use_door_3.tga",0,0},
    {"cursor/normal.tga",1,1}, {"cursor/use.tga",1,1},
    {"cursor/use_with.tga",1,1}, {"cursor/goto.tga",1,1},
    {"cursor/look.tga",1,1}, {"cursor/not_possible.tga",0,0}
}};

// GFX 1000ffe0, selected (+3ac), hovered (+3b0). GUI ownership
// precedes retained-camera ownership at E:407240.
constexpr Shape hud(bool selected,bool hoverItem) noexcept {
    return hoverItem?Shape::use:selected?Shape::noCombine:Shape::arrow;
}
inline Shape object(const nfh84::assets::Object* def,bool selected) noexcept {
    if(selected)return Shape::useWith;
    if(!def)return Shape::arrow;
    const auto flag=[&](std::string_view f){
        return std::find(def->flags.begin(),def->flags.end(),f)!=def->flags.end();
    };
    if(flag("doorup"))return Shape::doorUp;
    if(flag("doordown"))return Shape::doorDown;
    if(flag("doorleft"))return Shape::doorLeft;
    if(flag("doorright"))return Shape::doorRight;
    if(def->kind==nfh84::assets::DefKind::door)return Shape::move;
    if(flag("hideout"))return Shape::hide;
    return def->defaultActions.size()==1 && def->defaultActions.front()=="look" ?
        Shape::look:Shape::use;
}
// Consume the same ordered hit as the release path; never search for a
// different, actionable object behind a non-actionable one. No job mutation.
inline Shape world(const SceneBindings* scope,const HostMedia::WorldTarget& target,bool selected) noexcept {
    using Status=HostMedia::WorldTarget::Status;
    switch(target.status) {
    case Status::object: return object(scope?scope->cursorObject(target.object):nullptr,selected);
    case Status::floor: return selected?Shape::useWith:Shape::move;
    case Status::roomGoto: return Shape::move;
    case Status::illegal: return Shape::noCombine;
    case Status::ambiguous: case Status::none: case Status::unavailable: return Shape::arrow;
    }
    return Shape::arrow;
}

// Fixed logical dimensions in supplied gfxdata. Keep this conversion
// independent of Win32 so the real media can also be checked portably.
struct Pixels {
    static constexpr int side=32;
    std::array<std::uint8_t,side*side*4> bgra{};
};
inline std::optional<Pixels> pixels(const b84::tga::Image& image) noexcept {
    Pixels out;
    if(image.width!=Pixels::side || image.height!=Pixels::side ||
        image.rgba.size()!=out.bgra.size())return {};
    bool visible=false;
    for(std::size_t i=0;i<image.rgba.size();i+=4) {
        const auto a=image.rgba[i+3];
        visible=visible || a!=0;
        for(unsigned c=0;c<3;++c)
            out.bgra[i+c]=static_cast<std::uint8_t>((image.rgba[i+2-c]*a+127)/255);
        out.bgra[i+3]=a;
    }
    if(!visible)return {};
    return out;
}
inline std::optional<Pixels> read(const SceneAssets& art,const Entry& entry) noexcept {
    try {
        const auto decoded=art.sprite(entry.member);
        if(decoded)return pixels(decoded.image);
    } catch(const std::exception&) {
        // A missing user-supplied sprite does not disable the entire input set.
    }
    return {};
}
} // namespace nfh::rebuild::cursor

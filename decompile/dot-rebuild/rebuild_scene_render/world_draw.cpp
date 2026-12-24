#include "world_draw.hpp"
#include "scene_metadata_scan.hpp"

#include <charconv>
#include <limits>
#include <utility>

namespace nfh::b84::scene_render {
namespace {
namespace asset=nfh84::assets;
namespace md=metadata_detail;

std::int32_t axis(std::string_view v) {
    std::int32_t result{};
    const auto converted=std::from_chars(v.data(),v.data()+v.size(),result);
    if (v.empty() || converted.ec!=std::errc{} || converted.ptr!=v.data()+v.size())
        md::reject("invalid authored GFX hotspot axis");
    return result;
}
PointI pair(std::string_view v) {
    const auto slash=v.find('/');
    if (slash==std::string_view::npos) md::reject("invalid authored GFX hotspot pair");
    return {axis(v.substr(0,slash)),axis(v.substr(slash+1))};
}
bool same(PointI a,PointI b) noexcept {return a.x==b.x && a.y==b.y;}
DrawPlan stopped(DrawBindError error) {return {{},error};}
DrawBindError binding_error(SelectionError e) {
    switch(e) {
    case SelectionError::none: return DrawBindError::none;
    case SelectionError::no_graphic: return DrawBindError::no_graphic;
    case SelectionError::ambiguous_graphic: return DrawBindError::ambiguous_graphic;
    case SelectionError::no_animation: return DrawBindError::no_animation;
    case SelectionError::ambiguous_animation: return DrawBindError::ambiguous_animation;
    default: return DrawBindError::no_frame;
    }
}
} // namespace

SceneDrawCatalog::Scope SceneDrawCatalog::parse_scope(DrawScopeSource source) {
    Scope out;
    const auto authored=asset::parseObjectsXml(source.objects);
    out.animation=AnimationMedia::parse(source.animations);
    out.offsets=asset::parseNativeGfxDataXml(source.graphics);
    md::scan_xml(source.objects,[&](const std::vector<md::Tag>& path){
        // Ten levels wrap the whole list in <objects>.
        if (path.size()!=(path[0].name=="objects"?2u:1u)) return;
        const auto& tag=path.back();
        if (tag.name!="object" && tag.name!="actor" && tag.name!="door") return;
        const auto* key=tag.get("name");
        const auto* def=key ? authored.object(*key) : nullptr;
        if (!def) return;
        const auto* raw=tag.get("hotspot");
        const auto [row,added]=out.definitions.try_emplace(*key,GraphicDefinition{def->gfxKey,PointI{0,0},false});
        if (def->gfxKey && raw) {row->second.pivot=pair(*raw);row->second.authoredPivot=true;}
    });
    md::scan_xml(source.animations,[&](const std::vector<md::Tag>& path){
        if(path.size()!=3 || path[0].name!="all_objects" || path[1].name!="object" || path[2].name!="region")return;
        const auto& tag=path[2];
        const auto* raw_position=tag.get("position");
        const auto* raw_size=tag.get("size");
        if(!raw_position || !raw_size)return;
        if(const auto* type=tag.get("type");type && *type=="text"){
            // Loader L:10001ca0..10001d6a sends this to the separate
            // GFX text-region setter G:10028971 -> 10029eb0. The setter
            // replaces the previous rect; no input region is created.
            try {
                (void)pair(*raw_size);
                out.textRegions.insert_or_assign(md::required(path[1],"name"),pair(*raw_position));
            } catch(const asset::Error&) {
                // Optional visual anchor; malformed mod art doesn't break the scene.
            }
            return;
        }
        const auto size=pair(*raw_size);
        if(size.x<0 || size.y<0)return;
        const auto& name=md::required(path[1],"name");
        out.regions[name].push_back({pair(*raw_position),size});
    });
    return out;
}

SceneDrawCatalog SceneDrawCatalog::parse(const nfh84::config::Layout& layout,
                                        DrawScopeSource generic, DrawScopeSource episode) {
    SceneDrawCatalog result;
    result.scopes_[0]=parse_scope(generic);
    result.scopes_[1]=parse_scope(episode);
    for (const auto& room:layout.rooms) {
        if (room.name.empty() || !result.rooms_.emplace(room.name,PointI{room.offset.x,room.offset.y}).second)
            md::reject("duplicate/empty selected room");
    }
    // One table as in the game: an object the generic file already made keeps
    // its picture set, the level's row may still move its pivot.
    for (auto& [key,def]:result.scopes_[1].definitions) {
        const auto base=result.scopes_[0].definitions.find(key);
        if (base==result.scopes_[0].definitions.end()) continue;
        if (base->second.gfx) def.gfx=base->second.gfx;
        if (!def.authoredPivot) def.pivot=base->second.pivot;
        base->second=def;
    }
    return result;
}

SceneDrawCatalog::Selection SceneDrawCatalog::track(std::string_view object,std::string_view clip) const noexcept {
    const GraphicDefinition* def=nullptr;
    for (const auto& scope:scopes_) {
        const auto i=scope.definitions.find(object);
        if (i==scope.definitions.end()) continue;
        if (def && (def->gfx!=i->second.gfx || !same(def->pivot,i->second.pivot)))
            return {nullptr,nullptr,SelectionError::ambiguous_graphic};
        def=&i->second;
    }
    if (!def || !def->gfx) return {nullptr,nullptr,SelectionError::no_graphic};
    const Scope* animationScope=nullptr;
    for (const auto& scope:scopes_) {
        if (scope.animation.animations().find(*def->gfx,clip)) animationScope=&scope; // the level's clip wins
    }
    return {def,animationScope,animationScope?SelectionError::none:SelectionError::no_animation};
}

DrawBindError SceneDrawCatalog::subject_status(const DrawSubject& object) const noexcept {
    if (!object.active) return DrawBindError::inactive;
    if (object.residence==Residence::roomless) return DrawBindError::roomless;
    if (object.residence==Residence::room && rooms_.find(object.room)==rooms_.end())
        return DrawBindError::unknown_room;
    if (!object.anchor) return DrawBindError::missing_anchor;
    if (!object.layer) return DrawBindError::missing_layer;
    if (*object.layer<0 || *object.layer>4) return DrawBindError::special_layer;
    return DrawBindError::none;
}

bool SceneDrawCatalog::is_static_loop(std::string_view object,std::string_view clip) const noexcept {
    const auto selected=track(object,clip);
    if(selected.error!=SelectionError::none)return false;
    const auto& key=*selected.definition->gfx;
    const auto& media=selected.scope->animation;
    const auto* animation=media.animations().find(key,clip);
    const auto* cues=media.sounds(key,clip);
    return animation && animation->playback==asset::Playback::loop &&
           animation->frames.size()==1 && animation->frames.front().gfx &&
           cues && cues->size()==1 && !cues->front();
}

bool SceneDrawCatalog::hit_region(const DrawSubject& object,std::string_view clip,PointI point) const noexcept {
    if(object.residence!=Residence::room || subject_status(object)!=DrawBindError::none || *object.layer==0)
        return false;
    const auto selected=track(object.object,clip);
    if(selected.error!=SelectionError::none)return false;
    const auto& def=*selected.definition;
    const auto x=std::int64_t{point.x}-object.anchor->x+def.pivot.x;
    const auto y=std::int64_t{point.y}-object.anchor->y+def.pivot.y;
    const auto hit=[&](const Scope& scope) {
        const auto found=scope.regions.find(*def.gfx);
        if(found==scope.regions.end())return false;
        for(const auto& r:found->second){
            if(x>=r.position.x && x<=std::int64_t{r.position.x}+r.size.x &&
               y>=r.position.y && y<=std::int64_t{r.position.y}+r.size.y)return true;
        }
        return false;
    };
    if(selected.scope->regions.count(*def.gfx))return hit(*selected.scope);
    return hit(scopes_[0]) || hit(scopes_[1]);
}

std::optional<PointI> SceneDrawCatalog::text_origin(const DrawSubject& object,PointI adjustment) const noexcept {
    if(subject_status(object)!=DrawBindError::none)return {};
    const GraphicDefinition* def=nullptr;
    for(const auto& scope:scopes_){
        const auto it=scope.definitions.find(object.object);
        if(it==scope.definitions.end())continue;
        if(def && (def->gfx!=it->second.gfx || !same(def->pivot,it->second.pivot)))return {};
        def=&it->second;
    }
    if(!def || !def->gfx)return {};
    std::optional<PointI> region;
    for(const auto& scope:scopes_){
        const auto it=scope.textRegions.find(*def->gfx);
        if(it==scope.textRegions.end())continue;
        region=it->second;
    }
    if(!region)return {};
    const auto parent=object.residence==Residence::room?rooms_.find(object.room)->second:PointI{};
    // G:1002a801..0d first computes the shared actor base; 1002a931..61
    // adds text-region XY instead of sprite-file offsets from 1002a871..83.
    const auto x=std::int64_t{object.anchor->x}+parent.x+adjustment.x-def->pivot.x+region->x;
    const auto y=std::int64_t{object.anchor->y}+parent.y+adjustment.y-def->pivot.y+region->y;
    constexpr auto low=std::numeric_limits<std::int32_t>::min();
    constexpr auto high=std::numeric_limits<std::int32_t>::max();
    if(x<low || x>high || y<low || y>high)return {};
    return PointI{static_cast<std::int32_t>(x),static_cast<std::int32_t>(y)};
}

DrawPlan SceneDrawCatalog::plan(const DrawSubject& object,const FrozenFrame& frozen,
                                PointI adjustment) const {
    const auto eligibility=subject_status(object);
    if (eligibility!=DrawBindError::none) return stopped(eligibility);
    const auto parent=object.residence==Residence::room?rooms_.find(object.room)->second:PointI{0,0};
    if (object.object!=frozen.object) return stopped(DrawBindError::mismatched_object);
    const auto found=track(object.object,frozen.clip);
    if (found.error!=SelectionError::none) return stopped(binding_error(found.error));
    const auto& key=*found.definition->gfx;
    const auto* anim=found.scope->animation.animations().find(key,frozen.clip);
    if (frozen.index>=anim->frames.size()) return stopped(DrawBindError::no_frame);
    const auto& image=anim->frames[frozen.index].gfx;
    if (!image) return stopped(DrawBindError::no_image);
    const auto found_idx=found.scope==&scopes_[0]?0u:1u;
    const auto* main=scopes_[found_idx].offsets.find(key,*image);
    const auto* extra=scopes_[1u-found_idx].offsets.find(key,*image);
    if (!main && !extra) return stopped(DrawBindError::no_offset);
    // The level's row replaces the generic one of the same picture.
    const auto* row=main && extra?(found_idx?main:extra):main?main:extra;
    const auto scope=main && extra?OffsetScope::identical:main?OffsetScope::primary:OffsetScope::supplement;
    const FrameBinding binding{key,*image,{row->offsetX,row->offsetY},scope};
    const auto pivot=found.definition->pivot;
    const auto x=std::int64_t{object.anchor->x}+parent.x+adjustment.x-pivot.x+binding.offset.x;
    const auto y=std::int64_t{object.anchor->y}+parent.y+adjustment.y-pivot.y+binding.offset.y;
    constexpr auto low=std::numeric_limits<std::int32_t>::min();
    constexpr auto high=std::numeric_limits<std::int32_t>::max();
    if (x<low || x>high || y<low || y>high) return stopped(DrawBindError::coordinate_range);
    auto member=native_world_member(binding);
    if (!member) return stopped(DrawBindError::invalid_member);
    return {DrawablePlan{binding,{static_cast<std::int32_t>(x),static_cast<std::int32_t>(y)},
                         *object.layer,std::move(*member)},DrawBindError::none};
}

SelectionError DrawableClock::activate(const SceneDrawCatalog& scene,std::string_view object,
        std::optional<std::string_view> clip,std::int32_t first,bool reverse_door_enter) {
    clock_.clear();
    object_.clear(); clip_.clear();
    if (!clip) return SelectionError::none;
    const auto selection=scene.track(object,*clip);
    if (selection.error!=SelectionError::none) return selection.error;
    const auto& gfx=*selection.definition->gfx;
    const auto& media=selection.scope->animation;
    // An early reverse mirrors the *longer* paired duration. Native
    // 100298ec resets the shorter expired clip to frame zero; its baked
    // character then reappears while the longer exit already shows Woody.
    // Present the verified bare terminal frame instead, only on the
    // exhausted reversed-enter track of an authored stock Woody door.
    const auto* track=reverse_door_enter && *clip=="woody_enter" && first>0 &&
        (gfx=="doorleft" || gfx=="doorright" || gfx=="doorback")
        ?media.animations().find(gfx,*clip):nullptr;
    const std::string_view terminal=gfx=="doorleft"?"w_enter_0024.tga":
                                    gfx=="doorright"?"w_enter_0000.tga":"w_leave_0009.tga";
    const std::size_t stockLength=gfx=="doorleft"?19u:gfx=="doorright"?16u:10u;
    const bool settle=track && track->playback==asset::Playback::oneshot &&
        track->frames.size()==stockLength && track->frames.back().gfx==terminal &&
        static_cast<std::size_t>(first)>=stockLength;
    if(settle)first=static_cast<std::int32_t>(track->frames.size()-1);
    const auto status=clock_.activate(media,gfx,*clip,first);
    if (status==ActivationError::too_many_frames) return SelectionError::too_many_frames;
    if (status!=ActivationError::none) return SelectionError::no_animation;
    object_=object; clip_=*clip;
    // Preselect it now, including repaint-only draws. This sample is
    // intentionally silent; the exhausted action has no frame to replay.
    if(settle)(void)clock_.render_pass(true);
    return SelectionError::none;
}

FrameEntry DrawableClock::packet(const AnimationSample& sample) const {
    return {sample.index?std::optional{FrozenFrame{object_,clip_,*sample.index}}:std::nullopt,
            sample.cue,sample.progressed};
}
FrameEntry DrawableClock::render_pass(bool advance) {return packet(clock_.render_pass(advance));}
FrameEntry DrawableClock::current() const {return packet(clock_.current());}

std::optional<std::string> native_world_member(const FrameBinding& binding) {
    const auto object=binding.gfx_object;
    const auto image=binding.image;
    if (object.empty() || object.size()>254 || image.size()>254 ||
        object.size()+1+image.size()>255) return std::nullopt;
    std::string name(object);
    name+='/'; name+=image;
    // The standalone member validator enforces exact case, safe relative
    // ASCII segments and TGA suffix. No probing alternative archive names.
    const asset::ArchiveNames exact{name};
    if (!asset::exactArchiveSprite(name,exact)) return std::nullopt;
    return name;
}

SceneTexture load_world_texture(const DrawablePlan& plan,const nfh::bnd::Archive* archive,
                                Alpha alpha,tga::DecodeOptions options) {
    const auto exact=native_world_member(plan.binding);
    if (!exact || *exact!=plan.member) return {{},MediaError::invalid_reference};
    auto path_binding=plan.binding;
    path_binding.image=*exact;
    return load_scene_texture(BoundFrame{path_binding,FrameError::none},archive,plan.origin,plan.layer,alpha,options);
}
} // namespace nfh::b84::scene_render

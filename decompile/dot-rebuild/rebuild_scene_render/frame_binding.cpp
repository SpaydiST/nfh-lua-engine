#include "frame_binding.hpp"

#include <limits>
#include <utility>

namespace nfh::b84::scene_render {
namespace {
BoundFrame failed(FrameError error) noexcept { return {std::nullopt,error}; }
Preparation rejected(PrepareError error) noexcept { return {std::nullopt,error}; }
}

BoundFrame bind_frame(const nfh84::assets::ObjectIndex& definitions,
                      const nfh84::assets::AnimationIndex& animations,
                      const nfh84::assets::NativeGfxIndex& primary,
                      FrameRequest request,
                      const nfh84::assets::NativeGfxIndex* supplement) noexcept {
    const auto* object = definitions.object(request.source_object);
    if (!object) return failed(FrameError::no_object);
    if (!object->gfxKey) return failed(FrameError::no_gfx_object);
    const auto* anim = animations.find(*object->gfxKey,request.animation);
    if (!anim) return failed(FrameError::no_animation);
    if (request.frame_index >= anim->frames.size()) return failed(FrameError::no_frame);
    const auto& image = anim->frames[request.frame_index].gfx;
    if (!image) return failed(FrameError::no_frame_gfx);
    const auto* a = primary.find(*object->gfxKey,*image);
    const auto* b = supplement ? supplement->find(*object->gfxKey,*image) : nullptr;
    if (!a && !b) return failed(FrameError::no_offset);
    if (a && b && (a->offsetX!=b->offsetX || a->offsetY!=b->offsetY))
        return failed(FrameError::conflicting_offset);
    const auto* row = a ? a : b;
    const auto scope = a && b ? OffsetScope::identical :
                       a ? OffsetScope::primary : OffsetScope::supplement;
    return {FrameBinding{*object->gfxKey,*image,{row->offsetX,row->offsetY},scope},
            FrameError::none};
}

std::optional<PointI> frame_origin(const FrameBinding& binding, PointI position,
                                   PointI adjustment, PointI pivot) noexcept {
    const auto x=std::int64_t{position.x}+adjustment.x-pivot.x+binding.offset.x;
    const auto y=std::int64_t{position.y}+adjustment.y-pivot.y+binding.offset.y;
    constexpr auto low=std::numeric_limits<std::int32_t>::min();
    constexpr auto high=std::numeric_limits<std::int32_t>::max();
    if (x<low || x>high || y<low || y>high) return std::nullopt;
    return PointI{static_cast<std::int32_t>(x),static_cast<std::int32_t>(y)};
}

std::optional<std::string_view> exact_frame_member(
    const FrameBinding& binding, const nfh84::assets::ArchiveNames& entries) noexcept {
    return nfh84::assets::exactArchiveSprite(binding.image,entries);
}

Sprite PreparedFrame::sprite() const noexcept {
    return {{pixels.width,pixels.height},pixels.rgba.data(),pixels.rgba.size(),alpha};
}

Draw PreparedFrame::draw(std::size_t sprite_index) const noexcept {
    return {sprite_index,bucket,origin};
}

Preparation prepare_frame(const FrameBinding& binding,
                          const nfh84::assets::ArchiveNames& entries,
                          std::string_view member_read, const tga::Bytes& bytes,
                          PointI resolved_origin, std::int32_t layer, Alpha alpha,
                          tga::DecodeOptions options) noexcept {
    if (layer<0 || layer>4) return rejected(PrepareError::unsupported_layer);
    const auto member = exact_frame_member(binding,entries);
    if (!member || *member!=member_read) return rejected(PrepareError::unverified_member);
    auto decoded = tga::decode(bytes,options);
    if (!decoded) return {std::nullopt,PrepareError::texture_error,decoded.error};
    return {PreparedFrame{std::move(decoded.image),alpha,static_cast<Bucket>(layer),
                         resolved_origin},PrepareError::none};
}
} // namespace nfh::b84::scene_render

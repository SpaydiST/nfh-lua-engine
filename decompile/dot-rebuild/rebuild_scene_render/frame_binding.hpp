#pragma once

#include "scene_render.hpp"
#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_tga/tga.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace nfh::b84::scene_render {

struct FrameRequest {
    std::string_view source_object;
    std::string_view animation; // Explicit action result/caller observation, not a guessed idle.
    std::size_t frame_index;
};

enum class FrameError {
    none, no_object, no_gfx_object, no_animation, no_frame, no_frame_gfx,
    no_offset, conflicting_offset
};
enum class OffsetScope { primary, supplement, identical };

struct FrameBinding {
    std::string_view gfx_object;
    std::string_view image; // Exact frame gfx == file image; not a resolved archive path.
    PointI offset;
    OffsetScope scope;
};

struct BoundFrame {
    std::optional<FrameBinding> binding;
    FrameError error;
    explicit operator bool() const noexcept { return binding.has_value(); }
};

// Caller chooses the definition and animation scopes, separately from
// offset catalogs. The only secondary lookup is the explicit supplement
// using the exact same object/image pair. No scope or frame fallback guessed.
// Identifier views borrow storage from the supplied catalogs.
BoundFrame bind_frame(const nfh84::assets::ObjectIndex& definitions,
                      const nfh84::assets::AnimationIndex& animations,
                      const nfh84::assets::NativeGfxIndex& primary,
                      FrameRequest request,
                      const nfh84::assets::NativeGfxIndex* supplement = nullptr) noexcept;

// Direct projection of the native 32-bit sprite-origin arithmetic only.
// Caller supplies resolved position, adjustment and pivot in one coordinate
// system. Do not substitute XML placement/room/hotspot fields implicitly.
std::optional<PointI> frame_origin(const FrameBinding& binding, PointI position,
                                   PointI adjustment, PointI pivot) noexcept;

// Only recognizes the exact relative image token in a separately verified
// archive listing; no basename, prefix, case or alternate resource guessing.
std::optional<std::string_view> exact_frame_member(
    const FrameBinding& binding, const nfh84::assets::ArchiveNames& entries) noexcept;

enum class PrepareError { none, unverified_member, unsupported_layer, texture_error };

struct PreparedFrame {
    tga::Image pixels;
    Alpha alpha;
    Bucket bucket;
    PointI origin;
    Sprite sprite() const noexcept;
    Draw draw(std::size_t sprite_index = 0) const noexcept;
};

struct Preparation {
    std::optional<PreparedFrame> frame;
    PrepareError error;
    tga::Error texture_error = tga::Error::none;
    explicit operator bool() const noexcept { return frame.has_value(); }
};

// Bytes must come from the passed exact member in the supplied archive
// listing; this code does not perform archive lookup or prove the payload's
// origin. Raw XML layer numbers outside 0..4 are not ordinary scene buckets.
Preparation prepare_frame(const FrameBinding& binding,
                          const nfh84::assets::ArchiveNames& entries,
                          std::string_view member_read, const tga::Bytes& bytes,
                          PointI resolved_origin, std::int32_t layer, Alpha alpha,
                          tga::DecodeOptions options = {}) noexcept;

} // namespace nfh::b84::scene_render

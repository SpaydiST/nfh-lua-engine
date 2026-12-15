#pragma once

#include "../rebuild_video/video_pixels.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace nfh::b84::scene_render {

using raster::Extent;
using raster::PointI;
using raster::RectI;

// Caller declares how the decoded texture's alpha should be interpreted.
// No heuristic is used to distinguish straight from premultiplied samples.
enum class Alpha { opaque, straight, premultiplied };

struct Sprite {
    Extent extent;
    const std::uint8_t* rgba; // Tight top-left RGBA8 storage.
    std::size_t size;
    Alpha alpha;
};

enum class Bucket : std::uint8_t { zero, one, two, three, four };

struct Draw {
    std::size_t sprite;
    Bucket bucket;
    PointI position; // Top-left of the sprite, in target pixels.
    std::optional<RectI> clip = std::nullopt; // Optional local draw clip in target space.
};

struct Limits {
    std::size_t max_target_pixels = 16u*1024u*1024u;
    std::size_t max_draws = 65536;
    std::size_t max_visible_pixels = 32u*1024u*1024u;
};

enum class Error {
    none, bad_target, bad_bucket, bad_sprite, bad_alpha,
    aliasing, limit, allocation, raster
};

// Composes into a caller-owned format-3 (little-endian B,G,R,X) target.
// This preserves the caller's existing background and draws only pixels in
// the supplied half-open viewport. X is scratch (not framebuffer opacity).
// Supply same-bucket draws in original list order. All inputs are validated
// before any writes. Borrowed storage must remain valid during this call.
Error compose(const std::vector<Sprite>& sprites, const std::vector<Draw>& draws,
              Extent target, raster::WriteRows target_rows, RectI viewport,
              Limits limits = {}) noexcept;

} // namespace nfh::b84::scene_render

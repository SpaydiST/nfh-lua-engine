#include "scene_render.hpp"

#include <algorithm>
#include <functional>
#include <limits>
#include <new>
#include <stdexcept>

namespace nfh::b84::scene_render {
namespace {
constexpr auto size_max = std::numeric_limits<std::size_t>::max();

struct Footprint {
    const std::uint8_t* first;
    const std::uint8_t* last;
};

struct Visible {
    const Draw* draw;
    RectI rect;
};

std::optional<std::size_t> pixels(Extent e) noexcept {
    if (e.width <= 0 || e.height <= 0) return std::nullopt;
    const auto w = static_cast<std::uintmax_t>(e.width);
    const auto h = static_cast<std::uintmax_t>(e.height);
    if (w > size_max/4u/h) return std::nullopt;
    return static_cast<std::size_t>(w*h);
}

std::optional<Footprint> footprint(Extent e, raster::WriteRows r) noexcept {
    if (!r.data || r.first > r.size) return std::nullopt;
    const auto row_bytes = static_cast<std::size_t>(e.width)*4u;
    const auto step = r.pitch < 0
        ? static_cast<std::uintmax_t>(-(r.pitch+1))+1
        : static_cast<std::uintmax_t>(r.pitch);
    if (step > size_max || row_bytes > r.size-r.first) return std::nullopt;
    const auto n = static_cast<std::size_t>(e.height-1);
    if (n && (step < row_bytes || n > size_max/step)) return std::nullopt;
    const auto delta = n*static_cast<std::size_t>(step);
    if (r.pitch < 0) {
        if (delta > r.first) return std::nullopt;
        return Footprint{r.data+(r.first-delta),r.data+(r.first+row_bytes)};
    }
    if (delta > r.size-r.first-row_bytes) return std::nullopt;
    return Footprint{r.data+r.first,r.data+(r.first+delta+row_bytes)};
}

bool overlaps(Footprint a, Footprint b) noexcept {
    const std::less<const std::uint8_t*> less{};
    return less(a.first,b.last) && less(b.first,a.last);
}

RectI intersect(RectI a, RectI b) noexcept {
    return {std::max(a.left,b.left),std::max(a.top,b.top),
            std::min(a.right,b.right),std::min(a.bottom,b.bottom)};
}

std::optional<RectI> visible(const Draw& d, Extent sprite, RectI clip) noexcept {
    if (d.clip) clip = intersect(clip,*d.clip);
    const auto right = std::int64_t{d.position.x}+sprite.width;
    const auto bottom = std::int64_t{d.position.y}+sprite.height;
    const auto left = std::max(clip.left,d.position.x);
    const auto top = std::max(clip.top,d.position.y);
    const auto x1 = std::min(right,std::int64_t{clip.right});
    const auto y1 = std::min(bottom,std::int64_t{clip.bottom});
    if (left >= x1 || top >= y1) return std::nullopt;
    // The global clip is already bounded to the target, so casts are safe.
    return RectI{left,top,static_cast<std::int32_t>(x1),static_cast<std::int32_t>(y1)};
}

const std::uint8_t* source_row(const Sprite& s, PointI pos,
                               std::int32_t x, std::int32_t y) noexcept {
    const auto sx=static_cast<std::size_t>(std::int64_t{x}-pos.x);
    const auto sy=static_cast<std::size_t>(std::int64_t{y}-pos.y);
    return s.rgba+(sy*static_cast<std::size_t>(s.extent.width)+sx)*4u;
}

std::uint8_t premultiply(std::uint8_t c, std::uint8_t a) noexcept {
    return static_cast<std::uint8_t>((unsigned{c}*a+127u)/255u);
}
} // namespace

Error compose(const std::vector<Sprite>& sprites, const std::vector<Draw>& draws,
              Extent target, raster::WriteRows target_rows, RectI viewport,
              Limits limits) noexcept {
    const auto canvas = pixels(target);
    if (!canvas) return Error::bad_target;
    if (*canvas > limits.max_target_pixels || draws.size() > limits.max_draws)
        return Error::limit;
    const auto to = footprint(target,target_rows);
    if (!to) return Error::bad_target;
    viewport=intersect(viewport,{0,0,target.width,target.height});

    std::vector<Visible> plan;
    std::vector<std::uint8_t> scratch;
    std::size_t sum = 0, largest = 0;
    try {
        plan.reserve(draws.size());
        for (const Draw& draw : draws) {
            if (static_cast<unsigned>(draw.bucket) >= 5u) return Error::bad_bucket;
            if (draw.sprite >= sprites.size()) return Error::bad_sprite;
            const auto& s = sprites[draw.sprite];
            const auto n = pixels(s.extent);
            if (!n || !s.rgba || *n*4u > s.size) return Error::bad_sprite;
            if (s.alpha != Alpha::opaque && s.alpha != Alpha::straight &&
                s.alpha != Alpha::premultiplied) return Error::bad_alpha;
            const auto area = visible(draw,s.extent,viewport);
            if (!area) continue;
            if (overlaps(*to,{s.rgba,s.rgba+*n*4u})) return Error::aliasing;
            const auto w = static_cast<std::size_t>(area->right-area->left);
            const auto h = static_cast<std::size_t>(area->bottom-area->top);
            const auto pixel_count = w*h; // Visible area is bounded by the validated target.
            if (pixel_count > limits.max_visible_pixels-sum ||
                w > std::numeric_limits<std::ptrdiff_t>::max()/4u) return Error::limit;
            sum += pixel_count;
            largest=std::max(largest,pixel_count);
            plan.push_back(Visible{&draw,*area});
        }
        scratch.resize(largest*4u);
    } catch (const std::bad_alloc&) {
        return Error::allocation;
    } catch (const std::length_error&) {
        return Error::limit;
    }

    // Reject invalid premultiplied values before painting any draw. Native
    // packed add assumes the input domain; no clamp or alpha guess here.
    for (const auto& p : plan) {
        const auto& s = sprites[p.draw->sprite];
        if (s.alpha != Alpha::premultiplied) continue;
        for (auto y=p.rect.top;y<p.rect.bottom;++y) {
            auto* in = source_row(s,p.draw->position,p.rect.left,y);
            for (auto x=p.rect.left;x<p.rect.right;++x,in+=4) {
                if (in[0]>in[3] || in[1]>in[3] || in[2]>in[3]) return Error::bad_alpha;
            }
        }
    }

    for (unsigned bucket=0;bucket<5;++bucket) {
        for (const auto& p : plan) {
            if (static_cast<unsigned>(p.draw->bucket) != bucket) continue;
            const auto& s = sprites[p.draw->sprite];
            const Extent tile{p.rect.right-p.rect.left,p.rect.bottom-p.rect.top};
            auto* out = scratch.data();
            for (auto y=p.rect.top;y<p.rect.bottom;++y) {
                auto* in = source_row(s,p.draw->position,p.rect.left,y);
                for (auto x=p.rect.left;x<p.rect.right;++x,in+=4,out+=4) {
                    const auto a = s.alpha == Alpha::opaque ? std::uint8_t{0xff} : in[3];
                    const bool mul = s.alpha == Alpha::straight;
                    out[0] = mul ? premultiply(in[2],a) : in[2];
                    out[1] = mul ? premultiply(in[1],a) : in[1];
                    out[2] = mul ? premultiply(in[0],a) : in[0];
                    out[3] = a;
                }
            }
            const auto pitch=static_cast<std::ptrdiff_t>(tile.width)*4;
            const raster::ReadRows view{scratch.data(),scratch.size(),0,pitch};
            const PointI origin{p.rect.left,p.rect.top};
            const auto ok = s.alpha == Alpha::opaque
                ? raster::paint_opaque_xrgb(tile,origin,p.rect,view,target,target_rows)
                : raster::paint_alpha_native_80386(tile,origin,p.rect,view,target,target_rows);
            if (!ok) return Error::raster;
        }
    }
    return Error::none;
}
} // namespace nfh::b84::scene_render

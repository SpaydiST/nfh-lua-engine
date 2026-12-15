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
    std::size_t step;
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
        return Footprint{r.data+(r.first-delta),r.data+(r.first+row_bytes),static_cast<std::size_t>(step)};
    }
    if (delta > r.size-r.first-row_bytes) return std::nullopt;
    return Footprint{r.data+r.first,r.data+(r.first+delta+row_bytes),static_cast<std::size_t>(step)};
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
void paint_opaque_row(const std::uint8_t* in,std::uint8_t* out,std::size_t bytes) noexcept {
    for (std::size_t x=0;x<bytes;x+=4) {
        out[x]=in[x+2];
        out[x+1]=in[x+1];
        out[x+2]=in[x];
        out[x+3]=255;
    }
}

template<bool Straight>
void paint_alpha_row(const std::uint8_t* in,std::uint8_t* out,std::size_t bytes) noexcept {
    for (std::size_t x=0;x<bytes;x+=4) {
        const auto a=in[x+3];
        // Exactly the same packed words as blend_native_80386. With alpha
        // 0 the RGB contribution is 0 but X is still overwritten; 255
        // removes all destination contribution. House and most GUI pixels
        // take these paths without multiplication or a full-frame scratch.
        if (a == 255) {
            out[x]=in[x+2];
            out[x+1]=in[x+1];
            out[x+2]=in[x];
        } else if (a != 0) {
            const unsigned inv=256u-a;
            for (unsigned c=0;c<3;++c) {
                const auto src=Straight?premultiply(in[x+2-c],a):in[x+2-c];
                out[x+c]=static_cast<std::uint8_t>(src+((inv*out[x+c])>>8));
            }
        }
        out[x+3]=a;
    }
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
    std::size_t sum = 0;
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
            if (overlaps(*to,{s.rgba,s.rgba+*n*4u,0})) return Error::aliasing;
            const auto w = static_cast<std::size_t>(area->right-area->left);
            const auto h = static_cast<std::size_t>(area->bottom-area->top);
            const auto pixel_count = w*h; // Visible area is bounded by the validated target.
            if (pixel_count > limits.max_visible_pixels-sum ||
                w > std::numeric_limits<std::ptrdiff_t>::max()/4u) return Error::limit;
            sum += pixel_count;
            plan.push_back(Visible{&draw,*area});
        }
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
            const auto row_bytes=static_cast<std::size_t>(p.rect.right-p.rect.left)*4u;
            const auto column=static_cast<std::size_t>(p.rect.left)*4u;
            for (auto y=p.rect.top;y<p.rect.bottom;++y) {
                const auto* in = source_row(s,p.draw->position,p.rect.left,y);
                const auto dy=static_cast<std::size_t>(y)*to->step;
                auto* out=target_rows.data+(target_rows.pitch<0?target_rows.first-dy:target_rows.first+dy)+column;
                if (s.alpha==Alpha::opaque)
                    paint_opaque_row(in,out,row_bytes);
                else if (s.alpha==Alpha::straight)
                    paint_alpha_row<true>(in,out,row_bytes);
                else
                    paint_alpha_row<false>(in,out,row_bytes);
            }
        }
    }
    return Error::none;
}
} // namespace nfh::b84::scene_render

#include "video_pixels.hpp"

#include <algorithm>
#include <cstring>
#include <functional>
#include <limits>

namespace nfh::b84::raster {
namespace {
constexpr PixelLayout layouts[] = {
    {4,0xff0000,0x00ff00,0x0000ff,0xff000000}, // 1
    {4,0x0000ff,0x00ff00,0xff0000,0xff000000}, // 2
    {4,0xff0000,0x00ff00,0x0000ff,0}, // 3
    {4,0x0000ff,0x00ff00,0xff0000,0}, // 4
    {4,0xf800,0x07e0,0x001f,0x00ff0000}, // 5
    {2,0xf800,0x07e0,0x001f,0}, // 6
    {2,0x7c00,0x03e0,0x001f,0x8000}, // 7
    {2,0x7c00,0x03e0,0x001f,0}, // 8
    {2,0x0f00,0x00f0,0x000f,0xf000}, // 9
    {2,0x0f00,0x00f0,0x000f,0}, // 10
    {2,0,0,0,0xff00}, // 11
    {2,0,0,0,0xff00}, // 12
    {1,0,0,0,0}, // 13
    {1,0,0,0,0}, // 14
    {1,0xe0,0x1c,0x03,0}, // 15
    {1,0x30,0x0c,0x03,0xc0}, // 16
    {1,0,0,0,0xff}, // 17
};

constexpr std::size_t platform_max = std::numeric_limits<std::size_t>::max();

struct Footprint {
    const std::uint8_t* low;
    const std::uint8_t* end;
    std::size_t step;
};

template<class Byte>
std::optional<Footprint> footprint(Rows<Byte> r, std::size_t width,
                                   std::size_t height, unsigned bpp) noexcept {
    if (!r.data || r.first > r.size || width > platform_max / bpp)
        return std::nullopt;
    const std::size_t row_bytes = width * bpp;
    const auto magnitude = r.pitch < 0
        ? static_cast<std::uintmax_t>(-(r.pitch + 1)) + 1
        : static_cast<std::uintmax_t>(r.pitch);
    if (magnitude > platform_max || row_bytes > r.size - r.first)
        return std::nullopt;
    const auto step = static_cast<std::size_t>(magnitude);
    if (height > 1 && (step < row_bytes || height - 1 > platform_max / step))
        return std::nullopt;
    const std::size_t jump = (height - 1) * step;
    if (r.pitch < 0) {
        if (jump > r.first) return std::nullopt;
        return Footprint{r.data + (r.first - jump), r.data + (r.first + row_bytes), step};
    }
    if (jump > r.size - r.first - row_bytes) return std::nullopt;
    return Footprint{r.data + r.first, r.data + (r.first + jump + row_bytes), step};
}

bool overlaps(const Footprint& a, const Footprint& b) noexcept {
    const std::less<const std::uint8_t*> less{};
    return less(a.low, b.end) && less(b.low, a.end);
}

template<class Byte>
Byte* row(Rows<Byte> r, const Footprint& f, std::size_t y) noexcept {
    const auto distance = f.step * y;
    return r.data + (r.pitch < 0 ? r.first - distance : r.first + distance);
}

template<class RowFn>
bool map_rows(std::size_t width, std::size_t height, ReadRows src, unsigned src_bytes,
              WriteRows dst, unsigned dst_bytes, RowFn run) noexcept {
    if (!width || !height) return true;
    const auto a = footprint(src, width, height, src_bytes);
    const auto b = footprint(dst, width, height, dst_bytes);
    if (!a || !b || overlaps(*a, *b)) return false;
    for (std::size_t y = 0; y != height; ++y) run(row(src, *a, y), row(dst, *b, y));
    return true;
}
} // namespace

std::optional<PixelLayout> pixel_layout(Format format) noexcept {
    const auto n = static_cast<unsigned>(format);
    if (!n || n > sizeof layouts / sizeof *layouts) return std::nullopt;
    return layouts[n-1];
}

std::optional<SoftwareLayout> software_layout(Format format, std::size_t width,
                                              std::size_t height) noexcept {
    const auto p = pixel_layout(format);
    if (!p || width > INT32_MAX || height > INT32_MAX) return std::nullopt;
    const std::uint64_t w = width, h = height;
    const std::uint64_t prefix = 3u * p->bytes;
    const std::uint64_t pitch = ((w + 3u) * p->bytes + 7u) & ~std::uint64_t{7};
    if (pitch > UINT32_MAX || pitch > platform_max) return std::nullopt;
    const auto total = h * pitch + prefix;
    if (total > UINT32_MAX || total > platform_max) return std::nullopt;
    return SoftwareLayout{static_cast<std::size_t>(pitch), static_cast<std::size_t>(prefix),
                          static_cast<std::size_t>(total)};
}

bool copy_rows(Format format, std::size_t width, std::size_t height,
               ReadRows source, WriteRows destination) noexcept {
    const auto p = pixel_layout(format);
    return p && map_rows(width, height, source, p->bytes, destination, p->bytes,
                         [=](const auto* from, auto* to) {
                             std::memcpy(to, from, width * p->bytes);
                         });
}

bool split_a8r5g6b5(std::size_t width, std::size_t height, ReadRows source,
                    WriteRows color, WriteRows alpha) noexcept {
    if (!width || !height) return true;
    const auto a = footprint(source, width, height, 4);
    const auto b = footprint(color, width, height, 2);
    const auto c = footprint(alpha, width, height, 1);
    if (!a || !b || !c || overlaps(*a, *b) || overlaps(*a, *c) || overlaps(*b, *c))
        return false;
    for (std::size_t y = 0; y != height; ++y) {
        const auto* from = row(source, *a, y);
        auto* rgb = row(color, *b, y);
        auto* mask = row(alpha, *c, y);
        for (std::size_t x = 0; x != width; ++x) {
            rgb[2*x] = from[4*x];
            rgb[2*x+1] = from[4*x+1];
            mask[x] = from[4*x+2];
        }
    }
    return true;
}

bool convert_565(Format source_format, Format destination_format,
                 std::size_t width, std::size_t height,
                 ReadRows source, WriteRows destination) noexcept {
    if (source_format == Format::x8r8g8b8 && destination_format == Format::r5g6b5) {
        return map_rows(width, height, source, 4, destination, 2,
                        [=](const auto* from, auto* to) {
            for (std::size_t x = 0; x != width; ++x) {
                const auto p = (static_cast<unsigned>(from[4*x+2] & 0xf8u) << 8)
                             | (static_cast<unsigned>(from[4*x+1] & 0xfcu) << 3)
                             | (static_cast<unsigned>(from[4*x]) >> 3);
                to[2*x] = static_cast<std::uint8_t>(p);
                to[2*x+1] = static_cast<std::uint8_t>(p >> 8);
            }
        });
    }
    if (source_format == Format::r5g6b5 && destination_format == Format::x8r8g8b8) {
        return map_rows(width, height, source, 2, destination, 4,
                        [=](const auto* from, auto* to) {
            for (std::size_t x = 0; x != width; ++x) {
                const auto p = static_cast<unsigned>(from[2*x])
                             | (static_cast<unsigned>(from[2*x+1]) << 8);
                to[4*x] = static_cast<std::uint8_t>((p & 0x001fu) << 3);
                to[4*x+1] = static_cast<std::uint8_t>((p & 0x07e0u) >> 3);
                to[4*x+2] = static_cast<std::uint8_t>((p & 0xf800u) >> 8);
                to[4*x+3] = 0;
            }
        });
    }
    return false;
}

bool a4r4g4b4_to_a8(std::size_t width, std::size_t height, ReadRows source,
                    WriteRows destination) noexcept {
    return map_rows(width, height, source, 2, destination, 1,
                    [=](const auto* from, auto* to) {
        for (std::size_t x = 0; x != width; ++x) to[x] = from[2*x+1] & 0xf0u;
    });
}

bool xrgb_to_bgr24(std::size_t width, std::size_t height, ReadRows source,
                   WriteRows destination) noexcept {
    return map_rows(width, height, source, 4, destination, 3,
                    [=](const auto* from, auto* to) {
        for (std::size_t x = 0; x != width; ++x) {
            std::memcpy(to + 3*x, from + 4*x, 3);
        }
    });
}

bool x1r5g5b5_to_xrgb(std::size_t width, std::size_t height, ReadRows source,
                     WriteRows destination) noexcept {
    return map_rows(width, height, source, 2, destination, 4,
                    [=](const auto* from, auto* to) {
        for (std::size_t x = 0; x != width; ++x) {
            const auto v = static_cast<unsigned>(from[2*x])
                         | (static_cast<unsigned>(from[2*x+1]) << 8);
            to[4*x] = static_cast<std::uint8_t>((v & 0x001fu) << 3);
            to[4*x+1] = static_cast<std::uint8_t>((v & 0x03e0u) >> 2);
            to[4*x+2] = static_cast<std::uint8_t>((v & 0x7c00u) >> 7);
            to[4*x+3] = 0;
        }
    });
}

namespace {
template <class PaintRow>
bool paint_clipped_32(Extent sprite, PointI position, RectI clip, ReadRows source,
                       Extent target, WriteRows destination, PaintRow paint) noexcept {
    if (sprite.width < 0 || sprite.height < 0 || target.width < 0 || target.height < 0)
        return false;
    const auto right = std::int64_t{position.x} + sprite.width;
    const auto bottom = std::int64_t{position.y} + sprite.height;
    if (right > INT32_MAX || bottom > INT32_MAX) return false;
    const auto x0 = std::max({std::int64_t{position.x}, std::int64_t{clip.left}, std::int64_t{0}});
    const auto y0 = std::max({std::int64_t{position.y}, std::int64_t{clip.top}, std::int64_t{0}});
    const auto x1 = std::min({right, std::int64_t{clip.right}, std::int64_t{target.width}});
    const auto y1 = std::min({bottom, std::int64_t{clip.bottom}, std::int64_t{target.height}});
    if (x0 >= x1 || y0 >= y1) return true;
    const auto s = footprint(source, sprite.width, sprite.height, 4);
    const auto d = footprint(destination, target.width, target.height, 4);
    if (!s || !d || overlaps(*s, *d)) return false;
    const auto sx = static_cast<std::size_t>(x0 - position.x) * 4;
    const auto dx = static_cast<std::size_t>(x0) * 4;
    const auto pixels = static_cast<std::size_t>(x1-x0);
    for (auto y = y0; y != y1; ++y) {
        const auto* from = row(source, *s, static_cast<std::size_t>(y - position.y)) + sx;
        auto* to = row(destination, *d, static_cast<std::size_t>(y)) + dx;
        paint(from, to, pixels);
    }
    return true;
}

std::uint32_t read32le(const std::uint8_t* b) noexcept {
    return std::uint32_t{b[0]} | (std::uint32_t{b[1]}<<8) |
           (std::uint32_t{b[2]}<<16) | (std::uint32_t{b[3]}<<24);
}
void write32le(std::uint8_t* out,std::uint32_t value) noexcept {
    for(unsigned i=0;i<4;++i)out[i]=static_cast<std::uint8_t>(value>>(i*8));
}
} // namespace

bool paint_opaque_xrgb(Extent sprite, PointI position, RectI clip, ReadRows source,
                       Extent target, WriteRows destination) noexcept {
    return paint_clipped_32(sprite,position,clip,source,target,destination,
        [](const std::uint8_t* src,std::uint8_t* dst,std::size_t pixels) {
            std::memcpy(dst,src,pixels*4);
        });
}

std::uint32_t blend_native_80386(std::uint32_t source,std::uint32_t target) noexcept {
    // Verified word arithmetic: 0x42de2d..0x42de71. Source is the
    // renderer-normalized alpha word, not straight-alpha texture bytes.
    const std::uint32_t inv=0x100u-(source>>24);
    const auto green=(inv*(target&0x0000ff00u))&0x00ff0000u;
    const auto rb=(inv*(target&0x00ff00ffu))&0xff00ff00u;
    return source+((green+rb)>>8);
}

bool paint_alpha_native_80386(Extent sprite, PointI position, RectI clip, ReadRows source,
                             Extent target, WriteRows destination) noexcept {
    return paint_clipped_32(sprite,position,clip,source,target,destination,
        [](const std::uint8_t* src,std::uint8_t* dst,std::size_t pixels) {
            for(std::size_t i=0;i<pixels;++i)
                write32le(dst+i*4,blend_native_80386(read32le(src+i*4),read32le(dst+i*4)));
        });
}

bool paint_solid_32(Format format, Rgb color, RectI area,
                    Extent target, WriteRows destination) noexcept {
    if (format != Format::a8r8g8b8 && format != Format::x8r8g8b8) return false;
    if (area.left < 0 || area.top < 0 || area.right > target.width || area.bottom > target.height ||
        area.right < area.left || area.bottom < area.top) return false;
    if (area.left == area.right || area.top == area.bottom) return true;
    const auto d = footprint(destination, target.width, target.height, 4);
    if (!d) return false;
    for (auto y = area.top; y != area.bottom; ++y) {
        auto* to = row(destination, *d, static_cast<std::size_t>(y));
        for (auto x = area.left; x != area.right; ++x) {
            const auto o = static_cast<std::size_t>(x) * 4;
            to[o] = color.blue;
            to[o+1] = color.green;
            to[o+2] = color.red;
            to[o+3] = 0xff;
        }
    }
    return true;
}

} // namespace nfh::b84::raster

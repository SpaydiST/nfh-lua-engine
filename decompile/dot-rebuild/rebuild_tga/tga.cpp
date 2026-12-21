#include "tga.hpp"

#include <algorithm>
#include <array>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>

namespace nfh::b84::tga {
namespace {
constexpr std::size_t header_size = 18;
constexpr std::size_t footer_size = 26;
constexpr std::array<std::uint8_t,18> footer_signature{{
    'T','R','U','E','V','I','S','I','O','N','-','X','F','I','L','E','.',0
}};

struct Span {
    std::size_t begin, end;
};

std::uint16_t u16(const Bytes& b, std::size_t i) noexcept {
    return static_cast<std::uint16_t>(b[i] | (std::uint16_t{b[i+1]} << 8));
}

std::uint32_t u32(const Bytes& b, std::size_t i) noexcept {
    return std::uint32_t{u16(b,i)} | (std::uint32_t{u16(b,i+2)} << 16);
}

Result fail(Error e) noexcept { return {{},e}; }

Error image_span(const Bytes& file, Span& span, std::size_t& developer) noexcept {
    // Keep image bytes separate from metadata, including the developer
    // directory used to disambiguate some Build 84 16-bit textures.
    if (file.size() < footer_size ||
        !std::equal(footer_signature.begin(), footer_signature.end(), file.end()-18))
        return Error::none;

    const auto footer = file.size()-footer_size;
    if (footer < span.begin) return Error::invalid_footer;
    span.end = footer;
    for (std::size_t i : {std::size_t{0},std::size_t{4}}) {
        const auto offset = u32(file,footer+i);
        if (!offset) continue;
        if (offset < span.begin || offset >= footer) return Error::invalid_footer;
        span.end = std::min(span.end,static_cast<std::size_t>(offset));
    }
    developer = u32(file,footer+4);
    return Error::none;
}

// 0x41ee80 -> 0x41eb30: tag 0x1000 contains four LE DWORDs, A/R/G/B.
// The descriptor alone identifies format #9, but not opaque format #6.
Error check_masks(const Bytes& file, Span& data, std::size_t directory,
                  bool argb4444) noexcept {
    bool found = false;
    if (directory != 0) {
        const auto footer = file.size()-footer_size;
        if (footer-directory < 2) return Error::invalid_footer;
        const auto count = u16(file,directory);
        const auto first = directory+2;
        if (count > (footer-first)/10) return Error::invalid_footer;
        const auto end = first+count*10u;
        for (auto entry=first; entry<end; entry+=10) {
            const std::size_t pos = u32(file,entry+2);
            const std::size_t size = u32(file,entry+6);
            if (size != 0) {
                if (pos<data.begin || pos>footer || size>footer-pos ||
                    (pos<end && pos+size>directory)) return Error::invalid_footer;
                data.end = std::min(data.end,pos);
            }
            if (u16(file,entry)!=0x1000) continue;
            if (found || size!=16) return Error::invalid_footer;
            found = true;
            const std::array<std::uint32_t,4> masks{{
                u32(file,pos),u32(file,pos+4),u32(file,pos+8),u32(file,pos+12)
            }};
            constexpr std::array<std::uint32_t,4> masks4444{{0xf000,0x0f00,0x00f0,0x000f}};
            constexpr std::array<std::uint32_t,4> masks565{{0,0xf800,0x07e0,0x001f}};
            if (masks != (argb4444 ? masks4444 : masks565)) return Error::unsupported_pixel_format;
        }
    }
    return found || argb4444 ? Error::none : Error::unsupported_pixel_format;
}

// Shared packet parser for a cheap validation pass followed by emission.
template<class Packet>
Error scan(const Bytes& file, Span data, std::size_t count, unsigned step,
           bool compressed, Packet packet) noexcept {
    std::size_t cursor = data.begin;
    if (!compressed) {
        if (count > (data.end-cursor)/step) return Error::truncated;
        packet(cursor,count,false);
        return Error::none;
    }
    while (count != 0) {
        if (cursor == data.end) return Error::truncated;
        const auto h = file[cursor++];
        const std::size_t amount = (h & 0x7fu)+1u;
        const bool repeat = (h & 0x80u) != 0;
        if (amount > count) return Error::invalid_packet;
        const auto texels = repeat ? 1u : amount;
        if (texels > (data.end-cursor)/step) return Error::truncated;
        packet(cursor,amount,repeat);
        cursor += texels*step;
        count -= amount;
    }
    return Error::none;
}

enum class Layout { bgr24, bgra32, rgb565_a8, argb4444, rgb565 };

using Pixel = std::array<std::uint8_t,4>;

Pixel pixel(const std::uint8_t* from, Layout layout) noexcept {
    if (layout == Layout::argb4444) {
        // Native #9 -> #1 (0x4187a0) shifts, never replicates the nibble.
        return {{
            static_cast<std::uint8_t>(from[1] << 4),
            static_cast<std::uint8_t>(from[0] & 0xf0u),
            static_cast<std::uint8_t>(from[0] << 4),
            static_cast<std::uint8_t>(from[1] & 0xf0u)
        }};
    }
    if (layout == Layout::rgb565_a8 || layout == Layout::rgb565) {
        const auto rgb = unsigned{from[0]} | (unsigned{from[1]} << 8);
        return {{
            static_cast<std::uint8_t>((rgb & 0xf800u) >> 8),
            static_cast<std::uint8_t>((rgb & 0x07e0u) >> 3),
            static_cast<std::uint8_t>((rgb & 0x001fu) << 3),
            layout == Layout::rgb565_a8 ? from[2] : std::uint8_t{0xff}
        }};
    }
    return {{from[2], from[1], from[0],
             layout == Layout::bgra32 ? from[3] : std::uint8_t{0xff}}};
}

} // namespace

Result decode(const Bytes& file, DecodeOptions options) noexcept {
    if (file.size() < header_size) return fail(Error::truncated);
    const auto color_map = file[1];
    const auto type = file[2];
    if (type != 2 && type != 10) return fail(Error::unsupported_type);
    if (color_map != 0) return fail(Error::unsupported_color_map);
    const auto width = u16(file,12);
    const auto height = u16(file,14);
    if (!width || !height) return fail(Error::invalid_dimensions);

    constexpr auto max_size = std::numeric_limits<std::size_t>::max();
    if (width > max_size/height) return fail(Error::pixel_limit);
    const auto count = static_cast<std::size_t>(width)*height;
    if (count > options.max_pixels || count > max_size/4u) return fail(Error::pixel_limit);

    const unsigned depth = file[16];
    const unsigned descriptor = file[17];
    if (descriptor & 0xc0u) return fail(Error::unsupported_interleave);
    const unsigned attributes = descriptor & 0x0fu;
    Layout layout;
    if (depth == 24 && attributes == 0) layout = Layout::bgr24;
    else if (depth == 32 && (attributes == 0 || attributes == 8)) layout = Layout::bgra32;
    else if (depth == 24 && attributes == 8 && options.allow_build84_rgb565_a8)
        layout = Layout::rgb565_a8;
    else if (depth == 16 && (attributes == 4 || attributes == 0) && options.allow_build84_16bit)
        layout = attributes == 4 ? Layout::argb4444 : Layout::rgb565;
    else return fail(Error::unsupported_pixel_format);

    Span data{header_size+file[0],file.size()};
    if (data.begin > data.end) return fail(Error::truncated);
    std::size_t developer = 0;
    const auto span_error = image_span(file,data,developer);
    if (span_error != Error::none) return fail(span_error);
    if (depth == 16) {
        const auto masks = check_masks(file,data,developer,layout == Layout::argb4444);
        if (masks != Error::none) return fail(masks);
    }

    const unsigned step = depth/8;
    const bool compressed = type == 10;
    const auto truncation = scan(file,data,count,step,compressed,
                                 [](std::size_t,std::size_t,bool) {});
    if (truncation != Error::none) return fail(truncation);

    Image image{width,height,{}};
    try {
        image.rgba.resize(count*4u);
    } catch (const std::bad_alloc&) {
        return fail(Error::allocation_failed);
    } catch (const std::length_error&) {
        return fail(Error::pixel_limit);
    }

    const bool top = (descriptor & 0x20u) != 0;
    const bool right = (descriptor & 0x10u) != 0;
    std::size_t stream_x = 0, stream_y = 0;
    const auto write = [&](const Pixel& sample) {
        const auto y = top ? stream_y : height-1u-stream_y;
        const auto x = right ? width-1u-stream_x : stream_x;
        const auto to = (y*width+x)*4u;
        std::copy(sample.begin(),sample.end(),image.rgba.data()+to);
        if (++stream_x == width) { stream_x = 0; ++stream_y; }
    };
    (void)scan(file,data,count,step,compressed,
               [&](std::size_t from, std::size_t amount, bool repeat) {
        if (repeat) {
            const auto v = pixel(file.data()+from,layout);
            while (amount--) write(v);
        } else {
            while (amount--) {
                write(pixel(file.data()+from,layout));
                from += step;
            }
        }
    });
    return {std::move(image),Error::none};
}

const char* error_message(Error error) noexcept {
    switch (error) {
        case Error::none: return "ok";
        case Error::truncated: return "truncated TGA";
        case Error::unsupported_type: return "not a supported true-color TGA type";
        case Error::unsupported_color_map: return "color map not supported";
        case Error::unsupported_pixel_format: return "unsupported TGA pixel layout";
        case Error::unsupported_interleave: return "reserved/interleave bits not supported";
        case Error::invalid_dimensions: return "zero image dimension";
        case Error::pixel_limit: return "decoded pixel limit exceeded";
        case Error::invalid_packet: return "TGA packet exceeds declared dimensions";
        case Error::invalid_footer: return "invalid TGA 2.0 footer or developer directory";
        case Error::allocation_failed: return "could not allocate decoded pixels";
    }
    return "unknown TGA error";
}

} // namespace nfh::b84::tga

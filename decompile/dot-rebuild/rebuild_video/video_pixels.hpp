#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace nfh::b84::raster {

// Build 84 game.exe format IDs. These describe pixel storage, not display depth.
enum class Format : std::uint8_t {
    a8r8g8b8 = 1, a8b8g8r8 = 2, x8r8g8b8 = 3, x8b8g8r8 = 4,
    a8r5g6b5 = 5, r5g6b5 = 6, a1r5g5b5 = 7, x1r5g5b5 = 8,
    a4r4g4b4 = 9, x4r4g4b4 = 10, a8y8 = 11, a8i8 = 12, y8 = 13,
    i8 = 14, r3g3b2 = 15, a2r2g2b2 = 16, a8 = 17
};

struct PixelLayout {
    std::uint8_t bytes;
    std::uint32_t red, green, blue, alpha;
};

// Returns nullopt for unknown/unsupported format IDs.
std::optional<PixelLayout> pixel_layout(Format format) noexcept;

struct SoftwareLayout {
    std::size_t pitch;
    std::size_t first_pixel;
    std::size_t allocation_size;
};

std::optional<SoftwareLayout> software_layout(Format format, std::size_t width,
                                              std::size_t height) noexcept;

// 'data' points to the start of the storage, 'first' is the byte index of the
// first logical (top) row, and 'pitch' is its signed distance to the next row.
// It is the caller's responsibility to provide valid storage of 'size' bytes.
template<class Byte>
struct Rows {
    Byte* data;
    std::size_t size;
    std::size_t first;
    std::ptrdiff_t pitch;
};

using ReadRows = Rows<const std::uint8_t>;
using WriteRows = Rows<std::uint8_t>;

// Copies width * bytes_per_pixel bytes per row, retaining destination padding.
// Invalid or overlapping footprints fail before any write. Zero area is a no-op
// for supported formats. All multibyte pixels use Build 84 little-endian order.
bool copy_rows(Format format, std::size_t width, std::size_t height,
               ReadRows source, WriteRows destination) noexcept;

// Format 5 uses [RGB565 lo, RGB565 hi, A8, unused]. Copy, do not quantize.
bool split_a8r5g6b5(std::size_t width, std::size_t height, ReadRows source,
                    WriteRows color, WriteRows alpha) noexcept;

// Only the directly recovered pair: 3 (X8R8G8B8) to/from 6 (RGB565).
// Alpha is not inferred, RGB565->XRGB unused high byte is zero.
bool convert_565(Format source_format, Format destination_format,
                 std::size_t width, std::size_t height,
                 ReadRows source, WriteRows destination) noexcept;

// Recovered 9->17 utility: keeps the source high nibble, zeros the low one.
bool a4r4g4b4_to_a8(std::size_t width, std::size_t height, ReadRows source,
                    WriteRows destination) noexcept;

// Packs B,G,R and drops the unused fourth byte. Pitch is supplied by the
// caller; this is a row-pixel primitive, not an AVI or BMP writer.
bool xrgb_to_bgr24(std::size_t width, std::size_t height, ReadRows source,
                   WriteRows destination) noexcept;


struct PointI { std::int32_t x, y; };
struct RectI { std::int32_t left, top, right, bottom; };
struct Extent { std::int32_t width, height; };
struct Rgb { std::uint8_t red, green, blue; };

// Normalized format-3 sprite -> format-3 target, 80386 image painter slot 7.
// Half-open clip coordinates are in target space. Raw DWORDs are copied:
// the unused top byte is copied too, not treated as alpha.
// Normalize opaque format 8 to format 3 as the image painter does. The
// ignored input high bit and output high byte do not become alpha.
bool x1r5g5b5_to_xrgb(std::size_t width, std::size_t height, ReadRows source,
                     WriteRows destination) noexcept;

bool paint_opaque_xrgb(Extent sprite, PointI position, RectI clip, ReadRows source,
                       Extent target, WriteRows destination) noexcept;

// 0x42dcf0 / painter slot +0x1c for alpha source to format-3 target.
// Input must already be in the native normalized format-1 slot. This does
// not convert straight-alpha texture data or handle MMX, RGB565 or RGB332.
std::uint32_t blend_native_80386(std::uint32_t source,std::uint32_t target) noexcept;
bool paint_alpha_native_80386(Extent sprite, PointI position, RectI clip, ReadRows source,
                             Extent target, WriteRows destination) noexcept;

// 80386 32-bit solid painter slot 7 for storage format 1 or 3. The supplied
// rectangle must already be in bounds. RGB is written with high byte 0xff.
bool paint_solid_32(Format format, Rgb color, RectI area,
                    Extent target, WriteRows destination) noexcept;

} // namespace nfh::b84::raster

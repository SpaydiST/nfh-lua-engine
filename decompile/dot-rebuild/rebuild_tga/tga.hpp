#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace nfh::b84::tga {

using Bytes = std::vector<std::uint8_t>;

struct Image {
    std::uint16_t width = 0;
    std::uint16_t height = 0;
    Bytes rgba; // Top-left row-major RGBA8; no padding.
};

enum class Error {
    none,
    truncated,
    unsupported_type,
    unsupported_color_map,
    unsupported_pixel_format,
    unsupported_interleave,
    invalid_dimensions,
    pixel_limit,
    invalid_packet,
    invalid_footer,
    allocation_failed
};

struct DecodeOptions {
    std::size_t max_pixels = 16u * 1024u * 1024u;
    bool allow_build84_rgb565_a8 = true;
    bool allow_build84_16bit = true;
};

struct Result {
    Image image;
    Error error = Error::none;
    explicit operator bool() const noexcept { return error == Error::none; }
};

// True-color types 2 and 10 only. Ordinary 24-bit BGR is opaque; a stored
// 32-bit fourth byte is retained (also when the descriptor declares 0 bits).
// Build 84: 24+8 = RGB565/A8, 16+4 = ARGB4444, 16+0 = RGB565
// only with an explicit matching 0x1000 developer tag.
Result decode(const Bytes& file, DecodeOptions options = {}) noexcept;

const char* error_message(Error error) noexcept;

} // namespace nfh::b84::tga

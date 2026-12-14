#ifndef LAYER_BLEND_MODES_H
#define LAYER_BLEND_MODES_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace LayerBlend {

enum class Mode {
    Normal,
    Dissolve,
    Darken,
    Multiply,
    ColorBurn,
    LinearBurn,
    DarkerColor,
    Lighten,
    Screen,
    ColorDodge,
    LinearDodge,
    LighterColor,
    Overlay,
    SoftLight,
    HardLight,
    VividLight,
    LinearLight,
    PinLight,
    HardMix,
    Difference,
    Exclusion,
    Subtract,
    Divide,
    Hue,
    Saturation,
    Color,
    Luminosity
};

inline constexpr std::array<std::string_view, 27> names{{
    "normal", "dissolve", "darken", "multiply", "color_burn", "linear_burn",
    "darker_color", "lighten", "screen", "color_dodge", "linear_dodge",
    "lighter_color", "overlay", "soft_light", "hard_light", "vivid_light",
    "linear_light", "pin_light", "hard_mix", "difference", "exclusion",
    "subtract", "divide", "hue", "saturation", "color", "luminosity"
}};

inline constexpr std::size_t mode_count = names.size();
static_assert(static_cast<std::size_t>(Mode::Luminosity) + 1 == mode_count,
              "Mode and names must stay in the same order");

constexpr std::string_view name(Mode mode) noexcept {
    const auto index = static_cast<std::size_t>(mode);
    return index < names.size() ? names[index] : std::string_view{};
}

inline bool parse(std::string_view text, Mode& result) noexcept {
    for (std::size_t i = 0; i < names.size(); ++i) {
        if (text == names[i]) {
            result = static_cast<Mode>(i);
            return true;
        }
    }
    return false;
}

struct RGB {
    float r;
    float g;
    float b;
};

namespace detail {

inline float clamp01(float value) noexcept {
    if (std::isnan(value)) return 0.0f;
    return std::clamp(value, 0.0f, 1.0f);
}

inline RGB clamp01(RGB color) noexcept {
    return {clamp01(color.r), clamp01(color.g), clamp01(color.b)};
}

inline float color_burn(float backdrop, float source) noexcept {
    if (backdrop == 1.0f) return 1.0f;
    if (source == 0.0f) return 0.0f;
    return 1.0f - std::min(1.0f, (1.0f - backdrop) / source);
}

inline float color_dodge(float backdrop, float source) noexcept {
    if (backdrop == 0.0f) return 0.0f;
    if (source == 1.0f) return 1.0f;
    return std::min(1.0f, backdrop / (1.0f - source));
}

inline float channel(float backdrop, float source, Mode mode) noexcept {
    switch (mode) {
    case Mode::Normal:
    case Mode::Dissolve:
        return source;
    case Mode::Darken:
        return std::min(backdrop, source);
    case Mode::Multiply:
        return backdrop * source;
    case Mode::ColorBurn:
        return color_burn(backdrop, source);
    case Mode::LinearBurn:
        return std::max(0.0f, backdrop + source - 1.0f);
    case Mode::Lighten:
        return std::max(backdrop, source);
    case Mode::Screen:
        return backdrop + source - backdrop * source;
    case Mode::ColorDodge:
        return color_dodge(backdrop, source);
    case Mode::LinearDodge:
        return std::min(1.0f, backdrop + source);
    case Mode::Overlay:
        return backdrop <= 0.5f
            ? 2.0f * backdrop * source
            : 1.0f - 2.0f * (1.0f - backdrop) * (1.0f - source);
    case Mode::SoftLight:
        if (source <= 0.5f) {
            return backdrop - (1.0f - 2.0f * source) * backdrop * (1.0f - backdrop);
        }
        {
            const float d = backdrop <= 0.25f
                ? ((16.0f * backdrop - 12.0f) * backdrop + 4.0f) * backdrop
                : std::sqrt(backdrop);
            return backdrop + (2.0f * source - 1.0f) * (d - backdrop);
        }
    case Mode::HardLight:
        return source <= 0.5f
            ? backdrop * (2.0f * source)
            : backdrop + (2.0f * source - 1.0f) - backdrop * (2.0f * source - 1.0f);
    case Mode::VividLight:
        return source < 0.5f
            ? color_burn(backdrop, 2.0f * source)
            : color_dodge(backdrop, 2.0f * source - 1.0f);
    case Mode::LinearLight:
        return clamp01(backdrop + 2.0f * source - 1.0f);
    case Mode::PinLight:
        return source < 0.5f
            ? std::min(backdrop, 2.0f * source)
            : std::max(backdrop, 2.0f * source - 1.0f);
    case Mode::HardMix:
        return backdrop + source >= 1.0f ? 1.0f : 0.0f;
    case Mode::Difference:
        return std::fabs(backdrop - source);
    case Mode::Exclusion:
        return backdrop + source - 2.0f * backdrop * source;
    case Mode::Subtract:
        return std::max(0.0f, backdrop - source);
    case Mode::Divide:
        return source == 0.0f ? 1.0f : std::min(1.0f, backdrop / source);
    case Mode::DarkerColor:
    case Mode::LighterColor:
    case Mode::Hue:
    case Mode::Saturation:
    case Mode::Color:
    case Mode::Luminosity:
        break;
    }
    return source;
}

inline float luminance(RGB color) noexcept {
    return 0.3f * color.r + 0.59f * color.g + 0.11f * color.b;
}

inline float saturation(RGB color) noexcept {
    return std::max({color.r, color.g, color.b}) - std::min({color.r, color.g, color.b});
}

inline float& component(RGB& color, int index) noexcept {
    return index == 0 ? color.r : index == 1 ? color.g : color.b;
}

inline RGB set_saturation(RGB color, float value) noexcept {
    std::array<int, 3> order{{0, 1, 2}};
    std::sort(order.begin(), order.end(), [&color](int a, int b) {
        return component(color, a) < component(color, b);
    });
    float& low = component(color, order[0]);
    float& middle = component(color, order[1]);
    float& high = component(color, order[2]);
    const float range = high - low;
    if (range > 0.0f) {
        middle = ((middle - low) * value) / range;
        high = value;
    } else {
        middle = high = 0.0f;
    }
    low = 0.0f;
    return color;
}

inline RGB clip_color(RGB color) noexcept {
    const float lum = luminance(color);
    const float low = std::min({color.r, color.g, color.b});
    const float high = std::max({color.r, color.g, color.b});
    if (low < 0.0f) {
        const float denominator = lum - low;
        if (denominator > 0.0f) {
            color.r = lum + (color.r - lum) * lum / denominator;
            color.g = lum + (color.g - lum) * lum / denominator;
            color.b = lum + (color.b - lum) * lum / denominator;
        }
    }
    if (high > 1.0f) {
        const float denominator = high - lum;
        if (denominator > 0.0f) {
            color.r = lum + (color.r - lum) * (1.0f - lum) / denominator;
            color.g = lum + (color.g - lum) * (1.0f - lum) / denominator;
            color.b = lum + (color.b - lum) * (1.0f - lum) / denominator;
        }
    }
    return color;
}

inline RGB set_luminance(RGB color, float value) noexcept {
    const float delta = value - luminance(color);
    color.r += delta;
    color.g += delta;
    color.b += delta;
    return clip_color(color);
}

inline float sum(RGB color) noexcept {
    return color.r + color.g + color.b;
}

inline RGB decode(std::uint32_t argb) noexcept {
    constexpr float scale = 1.0f / 255.0f;
    return {
        static_cast<float>((argb >> 16) & 0xffu) * scale,
        static_cast<float>((argb >> 8) & 0xffu) * scale,
        static_cast<float>(argb & 0xffu) * scale
    };
}

inline float alpha(std::uint32_t argb) noexcept {
    return static_cast<float>((argb >> 24) & 0xffu) / 255.0f;
}

inline std::uint32_t encode_byte(float value) noexcept {
    return static_cast<std::uint32_t>(static_cast<int>(clamp01(value) * 255.0f + 0.5f));
}

inline std::uint32_t hash_pixel(std::uint32_t x, std::uint32_t y,
                                std::uint32_t seed) noexcept {
    std::uint32_t value = seed ^ (x * 0x9e3779b9u) ^ (y * 0x85ebca6bu);
    value ^= value >> 16;
    value *= 0x7feb352du;
    value ^= value >> 15;
    value *= 0x846ca68bu;
    value ^= value >> 16;
    return value;
}

inline std::uint32_t unpremultiply_channel(std::uint32_t channel,
                                           std::uint32_t alpha,
                                           std::uint32_t reciprocal) noexcept {
    const std::uint32_t numerator = channel * 255u + alpha / 2u;
    std::uint32_t value = (numerator * reciprocal) >> 16;
    if (value * alpha > numerator) --value;
    return std::min(255u, value);
}

inline std::uint32_t divide_round_255(std::uint32_t value) noexcept {
    return (value + 127u) / 255u;
}

inline bool integer_blend_channel(std::uint32_t backdrop, std::uint32_t source,
                                  Mode mode, std::uint32_t& result) noexcept {
    switch (mode) {
    case Mode::Darken: result = std::min(backdrop, source); return true;
    case Mode::LinearBurn: result = backdrop + source > 255u ? backdrop + source - 255u : 0u; return true;
    case Mode::Lighten: result = std::max(backdrop, source); return true;
    case Mode::Screen:
        result = divide_round_255((backdrop + source) * 255u - backdrop * source);
        return true;
    case Mode::LinearDodge: result = std::min(255u, backdrop + source); return true;
    case Mode::Overlay:
        result = backdrop <= 127u
            ? divide_round_255(2u * backdrop * source)
            : divide_round_255(65025u - 2u * (255u - backdrop) * (255u - source));
        return true;
    case Mode::HardLight:
        result = source <= 127u
            ? divide_round_255(2u * backdrop * source)
            : divide_round_255(65025u - 2u * (255u - backdrop) * (255u - source));
        return true;
    case Mode::LinearLight:
        result = backdrop + 2u * source <= 255u ? 0u
               : std::min(255u, backdrop + 2u * source - 255u);
        return true;
    case Mode::PinLight:
        result = source <= 127u ? std::min(backdrop, 2u * source)
                                : std::max(backdrop, 2u * source - 255u);
        return true;
    case Mode::HardMix:
        result = backdrop + source >= 255u ? 255u : 0u;
        return true;
    case Mode::Difference:
        result = backdrop >= source ? backdrop - source : source - backdrop;
        return true;
    case Mode::Exclusion:
        result = divide_round_255((backdrop + source) * 255u - 2u * backdrop * source);
        return true;
    case Mode::Subtract:
        result = backdrop > source ? backdrop - source : 0u;
        return true;
    default:
        return false;
    }
}

} // namespace detail

// RGB components are normalized [0, 1] values in the caller's component space;
// this operates directly on them without ICC/profile or transfer-function conversion.
inline RGB blend(RGB backdrop, RGB source, Mode mode) noexcept {
    backdrop = detail::clamp01(backdrop);
    source = detail::clamp01(source);

    switch (mode) {
    case Mode::DarkerColor:
        return detail::sum(backdrop) <= detail::sum(source) ? backdrop : source;
    case Mode::LighterColor:
        return detail::sum(backdrop) >= detail::sum(source) ? backdrop : source;
    case Mode::Hue:
        return detail::set_luminance(
            detail::set_saturation(source, detail::saturation(backdrop)),
            detail::luminance(backdrop));
    case Mode::Saturation:
        return detail::set_luminance(
            detail::set_saturation(backdrop, detail::saturation(source)),
            detail::luminance(backdrop));
    case Mode::Color:
        return detail::set_luminance(source, detail::luminance(backdrop));
    case Mode::Luminosity:
        return detail::set_luminance(backdrop, detail::luminance(source));
    default:
        return detail::clamp01({
            detail::channel(backdrop.r, source.r, mode),
            detail::channel(backdrop.g, source.g, mode),
            detail::channel(backdrop.b, source.b, mode)
        });
    }
}

// Inputs and output are straight-alpha 0xAARRGGBB. Dissolve uses a stable
// coordinate/seed hash as a repeatable approximation of Photoshop's random mask.
inline std::uint32_t composite(std::uint32_t backdropARGB,
                               std::uint32_t sourceARGB,
                               Mode mode,
                               float opacity,
                               std::uint32_t x,
                               std::uint32_t y,
                               std::uint32_t seed = 0) noexcept {
    float sourceAlpha = detail::alpha(sourceARGB) * detail::clamp01(opacity);
    if (sourceAlpha <= 0.0f) return backdropARGB;

    if (mode == Mode::Dissolve) {
        const double threshold = static_cast<double>(detail::hash_pixel(x, y, seed)) /
                                 4294967296.0;
        if (threshold >= sourceAlpha) return backdropARGB;
        sourceAlpha = 1.0f;
        mode = Mode::Normal;
    }

    const float backdropAlpha = detail::alpha(backdropARGB);
    const float outputAlpha = sourceAlpha + backdropAlpha * (1.0f - sourceAlpha);
    if (outputAlpha <= 0.0f) return 0;

    const RGB cb = detail::decode(backdropARGB);
    const RGB cs = detail::decode(sourceARGB);
    const RGB blended = blend(cb, cs, mode);
    const auto channelOut = [sourceAlpha, backdropAlpha, outputAlpha](float b, float s, float mixed) {
        const float premultiplied = sourceAlpha * (1.0f - backdropAlpha) * s
                                  + sourceAlpha * backdropAlpha * mixed
                                  + (1.0f - sourceAlpha) * backdropAlpha * b;
        return detail::encode_byte(premultiplied / outputAlpha);
    };

    const auto a = detail::encode_byte(outputAlpha);
    const auto r = channelOut(cb.r, cs.r, blended.r);
    const auto g = channelOut(cb.g, cs.g, blended.g);
    const auto b = channelOut(cb.b, cs.b, blended.b);
    return (a << 24) | (r << 16) | (g << 8) | b;
}

// Fast path for the layer renderer: the destination is opaque and the source
// is premultiplied ARGB. Its output is always opaque.
inline std::uint32_t compositeOpaque(std::uint32_t backdropARGB,
                                     std::uint32_t sourcePremulARGB,
                                     Mode mode,
                                     float opacity,
                                     std::uint32_t x,
                                     std::uint32_t y,
                                     std::uint32_t seed = 0) noexcept {
    const std::uint32_t sourceAlphaByte = sourcePremulARGB >> 24;
    const std::uint32_t opaqueBackdrop = backdropARGB | 0xff000000u;
    if (sourceAlphaByte == 0 || !(opacity > 0.0f)) return opaqueBackdrop;
    if (opacity > 1.0f) opacity = 1.0f;

    const float sourceAlpha = (static_cast<float>(sourceAlphaByte) / 255.0f) * opacity;
    if (mode == Mode::Dissolve) {
        const double threshold = static_cast<double>(detail::hash_pixel(x, y, seed)) /
                                 4294967296.0;
        if (threshold >= sourceAlpha) return opaqueBackdrop;
        const std::uint32_t reciprocalAlpha = (65536u + sourceAlphaByte - 1u) / sourceAlphaByte;
        const std::uint32_t sourceR = detail::unpremultiply_channel(
            (sourcePremulARGB >> 16) & 0xffu, sourceAlphaByte, reciprocalAlpha);
        const std::uint32_t sourceG = detail::unpremultiply_channel(
            (sourcePremulARGB >> 8) & 0xffu, sourceAlphaByte, reciprocalAlpha);
        const std::uint32_t sourceB = detail::unpremultiply_channel(
            sourcePremulARGB & 0xffu, sourceAlphaByte, reciprocalAlpha);
        return 0xff000000u | (sourceR << 16) | (sourceG << 8) | sourceB;
    }

    const std::uint32_t backdropR = (backdropARGB >> 16) & 0xffu;
    const std::uint32_t backdropG = (backdropARGB >> 8) & 0xffu;
    const std::uint32_t backdropB = backdropARGB & 0xffu;

    if (mode == Mode::Normal) {
        const float keep = 1.0f - sourceAlpha;
        const auto mixNormal = [keep, opacity](std::uint32_t d, std::uint32_t p) noexcept {
            const float out = static_cast<float>(d) * keep + static_cast<float>(p) * opacity;
            return static_cast<std::uint32_t>(static_cast<int>(out + 0.5f));
        };
        return 0xff000000u
            | (mixNormal(backdropR, (sourcePremulARGB >> 16) & 0xffu) << 16)
            | (mixNormal(backdropG, (sourcePremulARGB >> 8) & 0xffu) << 8)
            | mixNormal(backdropB, sourcePremulARGB & 0xffu);
    }
    if (mode == Mode::Multiply) {
        const float keep = 1.0f - sourceAlpha;
        const auto mixMultiply = [keep, opacity](std::uint32_t d, std::uint32_t p) noexcept {
            const float out = static_cast<float>(d) * keep
                            + static_cast<float>(d) * static_cast<float>(p) * (opacity / 255.0f);
            return static_cast<std::uint32_t>(static_cast<int>(out + 0.5f));
        };
        return 0xff000000u
            | (mixMultiply(backdropR, (sourcePremulARGB >> 16) & 0xffu) << 16)
            | (mixMultiply(backdropG, (sourcePremulARGB >> 8) & 0xffu) << 8)
            | mixMultiply(backdropB, sourcePremulARGB & 0xffu);
    }

    const std::uint32_t reciprocalAlpha = (65536u + sourceAlphaByte - 1u) / sourceAlphaByte;
    const std::uint32_t sourceR = detail::unpremultiply_channel(
        (sourcePremulARGB >> 16) & 0xffu, sourceAlphaByte, reciprocalAlpha);
    const std::uint32_t sourceG = detail::unpremultiply_channel(
        (sourcePremulARGB >> 8) & 0xffu, sourceAlphaByte, reciprocalAlpha);
    const std::uint32_t sourceB = detail::unpremultiply_channel(
        sourcePremulARGB & 0xffu, sourceAlphaByte, reciprocalAlpha);
    const bool chooseSource = mode == Mode::DarkerColor
        ? sourceR + sourceG + sourceB < backdropR + backdropG + backdropB
        : mode == Mode::LighterColor
            ? sourceR + sourceG + sourceB > backdropR + backdropG + backdropB
            : false;
    const bool wholeColor = mode == Mode::DarkerColor || mode == Mode::LighterColor;
    if (wholeColor) {
        const std::uint32_t mixedR = chooseSource ? sourceR : backdropR;
        const std::uint32_t mixedG = chooseSource ? sourceG : backdropG;
        const std::uint32_t mixedB = chooseSource ? sourceB : backdropB;
        const auto mixByte = [sourceAlpha](std::uint32_t d, std::uint32_t mixed) noexcept {
            const float out = static_cast<float>(d)
                            + sourceAlpha * (static_cast<float>(mixed) - static_cast<float>(d));
            return static_cast<std::uint32_t>(static_cast<int>(out + 0.5f));
        };
        return 0xff000000u
            | (mixByte(backdropR, mixedR) << 16)
            | (mixByte(backdropG, mixedG) << 8)
            | mixByte(backdropB, mixedB);
    }

    std::uint32_t mixedR, mixedG, mixedB;
    if (detail::integer_blend_channel(backdropR, sourceR, mode, mixedR)
        && detail::integer_blend_channel(backdropG, sourceG, mode, mixedG)
        && detail::integer_blend_channel(backdropB, sourceB, mode, mixedB)) {
        const auto mixByte = [sourceAlpha](std::uint32_t d, std::uint32_t mixed) noexcept {
            const float out = static_cast<float>(d)
                            + sourceAlpha * (static_cast<float>(mixed) - static_cast<float>(d));
            return static_cast<std::uint32_t>(static_cast<int>(out + 0.5f));
        };
        return 0xff000000u
            | (mixByte(backdropR, mixedR) << 16)
            | (mixByte(backdropG, mixedG) << 8)
            | mixByte(backdropB, mixedB);
    }

    const RGB cb{static_cast<float>(backdropR) / 255.0f,
                 static_cast<float>(backdropG) / 255.0f,
                 static_cast<float>(backdropB) / 255.0f};
    const RGB cs{static_cast<float>(sourceR) / 255.0f,
                 static_cast<float>(sourceG) / 255.0f,
                 static_cast<float>(sourceB) / 255.0f};
    RGB blended;
    switch (mode) {
    case Mode::Hue:
        blended = detail::set_luminance(
            detail::set_saturation(cs, detail::saturation(cb)), detail::luminance(cb));
        break;
    case Mode::Saturation:
        blended = detail::set_luminance(
            detail::set_saturation(cb, detail::saturation(cs)), detail::luminance(cb));
        break;
    case Mode::Color:
        blended = detail::set_luminance(cs, detail::luminance(cb));
        break;
    case Mode::Luminosity:
        blended = detail::set_luminance(cb, detail::luminance(cs));
        break;
    default:
        blended = {detail::channel(cb.r, cs.r, mode),
                   detail::channel(cb.g, cs.g, mode),
                   detail::channel(cb.b, cs.b, mode)};
        break;
    }
    const auto mix = [sourceAlpha](std::uint32_t d, float blendedChannel) noexcept {
        const float out = static_cast<float>(d)
                        + sourceAlpha * (blendedChannel * 255.0f - static_cast<float>(d));
        return static_cast<std::uint32_t>(static_cast<int>(out + 0.5f));
    };
    return 0xff000000u
        | (mix(backdropR, blended.r) << 16)
        | (mix(backdropG, blended.g) << 8)
        | mix(backdropB, blended.b);
}

} // namespace LayerBlend

#endif // LAYER_BLEND_MODES_H

#include "BlendModes.h"

#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>

using LayerBlend::Mode;
using LayerBlend::RGB;

namespace {

bool close(float a, float b, float epsilon = 0.00001f) {
    return std::fabs(a - b) <= epsilon;
}

void expect_rgb(RGB actual, RGB expected, const char* label = "RGB") {
    if (!close(actual.r, expected.r) || !close(actual.g, expected.g) ||
        !close(actual.b, expected.b)) {
        std::cerr << label << ": got (" << actual.r << ", " << actual.g << ", "
                  << actual.b << "), expected (" << expected.r << ", "
                  << expected.g << ", " << expected.b << ")\n";
        std::abort();
    }
}

void test_names_and_parse() {
    static_assert(LayerBlend::mode_count == 27);
    for (std::size_t i = 0; i < LayerBlend::mode_count; ++i) {
        const auto mode = static_cast<Mode>(i);
        Mode parsed = Mode::Normal;
        assert(LayerBlend::parse(LayerBlend::names[i], parsed));
        assert(parsed == mode);
        assert(LayerBlend::name(mode) == LayerBlend::names[i]);
    }
    Mode unchanged = Mode::Multiply;
    assert(!LayerBlend::parse("not_a_mode", unchanged));
    assert(unchanged == Mode::Multiply);
    assert(LayerBlend::name(static_cast<Mode>(255)).empty());
}

void test_known_blend_vectors() {
    const RGB cb{0.2f, 0.4f, 0.6f};
    const RGB cs{0.8f, 0.3f, 0.5f};
    struct Case { Mode mode; RGB expected; };
    const Case cases[] = {
        {Mode::Normal,       {0.8f,       0.3f,       0.5f}},
        {Mode::Dissolve,     {0.8f,       0.3f,       0.5f}},
        {Mode::Darken,       {0.2f,       0.3f,       0.5f}},
        {Mode::Multiply,     {0.16f,      0.12f,      0.30f}},
        {Mode::ColorBurn,    {0.0f,       0.0f,       0.2f}},
        {Mode::LinearBurn,   {0.0f,       0.0f,       0.1f}},
        {Mode::DarkerColor,  {0.2f,       0.4f,       0.6f}},
        {Mode::Lighten,      {0.8f,       0.4f,       0.6f}},
        {Mode::Screen,       {0.84f,      0.58f,      0.8f}},
        {Mode::ColorDodge,   {1.0f,       0.5714286f, 1.0f}},
        {Mode::LinearDodge,  {1.0f,       0.7f,       1.0f}},
        {Mode::LighterColor, {0.8f,       0.3f,       0.5f}},
        {Mode::Overlay,      {0.32f,      0.24f,      0.6f}},
        {Mode::SoftLight,    {0.3488f,    0.304f,     0.6f}},
        {Mode::HardLight,    {0.68f,      0.24f,      0.6f}},
        {Mode::VividLight,   {0.5f,       0.0f,       0.6f}},
        {Mode::LinearLight,  {0.8f,       0.0f,       0.6f}},
        {Mode::PinLight,     {0.6f,       0.4f,       0.6f}},
        {Mode::HardMix,      {1.0f,       0.0f,       1.0f}},
        {Mode::Difference,   {0.6f,       0.1f,       0.1f}},
        {Mode::Exclusion,    {0.68f,      0.46f,      0.5f}},
        {Mode::Subtract,     {0.0f,       0.1f,       0.1f}},
        {Mode::Divide,       {0.25f,      1.0f,       1.0f}},
        {Mode::Hue,          {0.6244f,    0.2244f,    0.3844f}},
        {Mode::Saturation,   {0.1595f,    0.4095f,    0.6595f}},
        {Mode::Color,        {0.69f,      0.19f,      0.39f}},
        {Mode::Luminosity,   {0.31f,      0.51f,      0.71f}}
    };
    static_assert(sizeof(cases) / sizeof(cases[0]) == LayerBlend::mode_count);
    for (const auto& test : cases) {
        expect_rgb(LayerBlend::blend(cb, cs, test.mode), test.expected,
                   LayerBlend::name(test.mode).data());
    }
}

void test_endpoints_and_gray() {
    expect_rgb(LayerBlend::blend({0.0f, 1.0f, 0.5f}, {0.0f, 0.0f, 1.0f}, Mode::ColorBurn),
               {0.0f, 1.0f, 0.5f});
    expect_rgb(LayerBlend::blend({0.0f, 1.0f, 0.5f}, {1.0f, 0.0f, 0.0f}, Mode::ColorDodge),
               {0.0f, 1.0f, 0.5f});
    expect_rgb(LayerBlend::blend({0.0f, 0.5f, 1.0f}, {0.0f, 0.5f, 0.0f}, Mode::Divide),
               {1.0f, 1.0f, 1.0f});
    expect_rgb(LayerBlend::blend({0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, Mode::LinearLight),
               {0.0f, 0.0f, 0.0f});
    expect_rgb(LayerBlend::blend({1.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 1.0f}, Mode::LinearLight),
               {1.0f, 1.0f, 1.0f});

    const RGB gray{0.4f, 0.4f, 0.4f};
    const RGB red{1.0f, 0.0f, 0.0f};
    expect_rgb(LayerBlend::blend(gray, red, Mode::Hue), gray);
    expect_rgb(LayerBlend::blend(gray, red, Mode::Saturation), gray);
    expect_rgb(LayerBlend::blend({0.2f, 0.4f, 0.6f}, gray, Mode::Color),
               {0.362f, 0.362f, 0.362f});
    expect_rgb(LayerBlend::blend({0.2f, 0.4f, 0.6f}, gray, Mode::Luminosity),
               {0.238f, 0.438f, 0.638f});

    const float nan = std::numeric_limits<float>::quiet_NaN();
    expect_rgb(LayerBlend::blend({0.0f, 0.0f, 0.0f}, {nan, 2.0f, -1.0f}, Mode::Normal),
               {0.0f, 1.0f, 0.0f});
}

void test_compositing_and_dissolve() {
    constexpr std::uint32_t backdrop = 0xff804020u;
    assert(LayerBlend::composite(backdrop, 0x004080c0u, Mode::Multiply, 1.0f, 0, 0) == backdrop);
    assert(LayerBlend::composite(backdrop, 0xff4080c0u, Mode::Multiply, 0.0f, 0, 0) == backdrop);
    assert(LayerBlend::composite(backdrop, 0xff4080c0u, Mode::Multiply, 0.5f, 0, 0) == 0xff50301cu);
    assert(LayerBlend::composite(0x800000ffu, 0x80ff0000u, Mode::Normal, 1.0f, 0, 0) == 0xc0aa0055u);

    constexpr std::uint32_t blue = 0xff0000ffu;
    constexpr std::uint32_t red = 0xffff0000u;
    const auto selected = LayerBlend::composite(blue, red, Mode::Dissolve, 0.5f, 3, 7, 42);
    assert(selected == red);
    assert(LayerBlend::composite(blue, red, Mode::Dissolve, 0.5f, 3, 7, 42) == selected);
    assert(LayerBlend::composite(blue, red, Mode::Dissolve, 0.5f, 1, 0, 42) == blue);
    assert(LayerBlend::composite(blue, red, Mode::Dissolve, 1.0f, 1, 0, 42) == red);
}

std::uint32_t next_random(std::uint32_t& state) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

std::uint32_t unpremultiply_pixel(std::uint32_t pixel) {
    const std::uint32_t a = pixel >> 24;
    if (a == 0 || a == 255) return pixel;
    const auto channel = [a](std::uint32_t c) {
        return std::min(255u, (c * 255u + a / 2u) / a);
    };
    return (a << 24)
        | (channel((pixel >> 16) & 0xffu) << 16)
        | (channel((pixel >> 8) & 0xffu) << 8)
        | channel(pixel & 0xffu);
}

void check_pixel_close(std::uint32_t expected, std::uint32_t actual,
                       Mode mode, std::uint32_t sample) {
    for (int shift : {0, 8, 16}) {
        const int a = static_cast<int>((expected >> shift) & 0xffu);
        const int b = static_cast<int>((actual >> shift) & 0xffu);
        if (std::abs(a - b) > 1 || (expected >> 24) != 0xffu || (actual >> 24) != 0xffu) {
            std::cerr << "opaque mismatch: mode=" << LayerBlend::name(mode)
                      << " sample=" << sample << " expected=0x" << std::hex << expected
                      << " actual=0x" << actual << std::dec << '\n';
            std::abort();
        }
    }
}

void test_opaque_equivalence() {
    std::uint32_t state = 0x6d2b79f5u;
    for (std::size_t modeIndex = 0; modeIndex < LayerBlend::mode_count; ++modeIndex) {
        const Mode mode = static_cast<Mode>(modeIndex);
        for (std::uint32_t i = 0; i < 512; ++i) {
            const std::uint32_t dst = 0xff000000u | (next_random(state) & 0x00ffffffu);
            const std::uint32_t a = next_random(state) & 0xffu;
            const auto premul = [a, &state]() {
                return a == 0 ? 0u : next_random(state) % (a + 1u);
            };
            const std::uint32_t src = (a << 24) | (premul() << 16) | (premul() << 8) | premul();
            const std::uint32_t x = next_random(state);
            const std::uint32_t y = next_random(state);
            const std::uint32_t seed = next_random(state);
            const float opacity = i % 8 == 0 ? 0.0f
                                : i % 8 == 1 ? 1.0f
                                : static_cast<float>(next_random(state) % 1001u) / 1000.0f;
            const std::uint32_t expected = LayerBlend::composite(
                dst, unpremultiply_pixel(src), mode, opacity, x, y, seed);
            const std::uint32_t actual = LayerBlend::compositeOpaque(
                dst, src, mode, opacity, x, y, seed);
            check_pixel_close(expected, actual, mode, i);
        }
    }
}

void test_unpremultiply_exhaustive() {
    for (std::uint32_t alpha = 1; alpha <= 255; ++alpha) {
        const std::uint32_t reciprocal = (65536u + alpha - 1u) / alpha;
        for (std::uint32_t premultiplied = 0; premultiplied <= alpha; ++premultiplied) {
            const std::uint32_t expected =
                (premultiplied * 255u + alpha / 2u) / alpha;
            const std::uint32_t actual = LayerBlend::detail::unpremultiply_channel(
                premultiplied, alpha, reciprocal);
            if (actual != expected) {
                std::cerr << "unpremultiply mismatch: alpha=" << alpha
                          << " premultiplied=" << premultiplied
                          << " expected=" << expected << " actual=" << actual << '\n';
                std::abort();
            }
        }
    }
}

void test_opaque_alpha_goldens() {
    constexpr std::uint32_t backdrop = 0xff4080c0u;
    constexpr std::uint32_t sourcePremul = 0xffc86432u;
    constexpr std::uint32_t expected[] = {
        0xff847279u, 0xffc86432u, 0xff407279u, 0xff395973u, 0xff264060u,
        0xff254060u, 0xff847279u, 0xff8480c0u, 0xff8b99c6u, 0xffa0a9d7u,
        0xffa0b2d9u, 0xff4080c0u, 0xff5272adu, 0xff5279b2u, 0xff767286u,
        0xff6a6f8fu, 0xff896573u, 0xff698092u, 0xffa04060u, 0xff644ea7u,
        0xff7280b3u, 0xff204ea7u, 0xff49c0e0u, 0xff7a6f7au, 0xff3c81c7u,
        0xff806e75u, 0xff4484c4u
    };
    static_assert(sizeof(expected) / sizeof(expected[0]) == LayerBlend::mode_count);
    for (std::size_t i = 0; i < LayerBlend::mode_count; ++i) {
        const Mode mode = static_cast<Mode>(i);
        const std::uint32_t actual = LayerBlend::compositeOpaque(
            backdrop, sourcePremul, mode, 0.5f, 3, 7, 42);
        if (actual != expected[i]) {
            check_pixel_close(expected[i], actual, mode, static_cast<std::uint32_t>(i));
        }
    }
}

void test_opaque_ties_and_nan() {
    constexpr std::uint32_t backdrop = 0xff11e2f5u;
    constexpr std::uint32_t equalSumSource = 0xffa742ffu;
    for (Mode mode : {Mode::DarkerColor, Mode::LighterColor}) {
        // Equal byte sums keep the backdrop, independent of floating-point
        // summation order in the generic reference implementation.
        assert(LayerBlend::compositeOpaque(backdrop, equalSumSource, mode, 1, 0, 0) == backdrop);
    }
    for (std::size_t i = 0; i < LayerBlend::mode_count; ++i) {
        assert(LayerBlend::compositeOpaque(backdrop, equalSumSource, static_cast<Mode>(i),
            std::numeric_limits<float>::quiet_NaN(), 0, 0) == backdrop);
    }
}

} // namespace

int main() {
    test_names_and_parse();
    test_known_blend_vectors();
    test_endpoints_and_gray();
    test_compositing_and_dissolve();
    test_opaque_alpha_goldens();
    test_opaque_ties_and_nan();
    test_unpremultiply_exhaustive();
    test_opaque_equivalence();
    std::cout << "BlendModes tests passed (27 modes, opaque equivalence).\n";
}

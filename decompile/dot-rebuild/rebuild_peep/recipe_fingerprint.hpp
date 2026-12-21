#pragma once

#include "peep_adapter.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace nfh84::peep {
namespace fingerprint_detail {
using U32 = std::uint32_t;

inline U32 rotate(U32 x, unsigned bits) noexcept { return (x >> bits) | (x << (32u - bits)); }

// Fixed-size workspace; each consumer opts into its own input ceiling.
template<std::size_t Limit>
inline std::array<U32, 8> sha256Bounded(std::string_view bytes) noexcept {
    static_assert(Limit<=2*1024*1024,"bounded Build 84 inputs only");
    constexpr std::array<U32, 64> k{{
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
    }};
    std::array<U32, 8> words{{0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
                             0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19}};
    if (bytes.size() > Limit) return {};
    const auto padded = (bytes.size() + 72) & ~std::size_t(63);
    const auto bitSize = std::uint64_t(bytes.size()) * 8;
    for (std::size_t pos = 0; pos < padded; pos += 64) {
        std::array<U32, 64> data{};
        for (unsigned j = 0; j < 64; ++j) {
            const auto abs = pos + j;
            const U32 value = abs < bytes.size() ? static_cast<unsigned char>(bytes[abs])
                            : abs == bytes.size() ? 128u
                            : abs >= padded - 8 ? U32((bitSize >> (8 * (padded - 1 - abs))) & 255u) : 0u;
            data[j / 4] = (data[j / 4] << 8) | value;
        }
        for (unsigned j = 16; j < 64; ++j) {
            const auto x = data[j - 15], y = data[j - 2];
            data[j] = data[j - 16] + (rotate(x,7) ^ rotate(x,18) ^ (x >> 3)) + data[j - 7]
                    + (rotate(y,17) ^ rotate(y,19) ^ (y >> 10));
        }
        auto v = words;
        for (unsigned j = 0; j < 64; ++j) {
            const auto a = v[0], b = v[1], c = v[2], e = v[4], f = v[5], g = v[6];
            const auto temp1 = v[7] + (rotate(e,6) ^ rotate(e,11) ^ rotate(e,25))
                             + ((e & f) ^ (~e & g)) + k[j] + data[j];
            const auto temp2 = (rotate(a,2) ^ rotate(a,13) ^ rotate(a,22)) + ((a & b) ^ (a & c) ^ (b & c));
            v = {{temp1 + temp2,a,b,c,v[3] + temp1,e,f,g}};
        }
        for (unsigned i = 0; i < 8; ++i) words[i] += v[i];
    }
    return words;
}
inline std::array<U32, 8> sha256(std::string_view bytes) noexcept {
    return sha256Bounded<32768>(bytes); // retain the recipe/profile guard
}
} // namespace fingerprint_detail

// Compare exact archive bytes without an encoding transformation. The named
// mismatch is also used for diagnostics, without changing profile eligibility.
inline std::string_view providedRecipeMismatch(std::string_view combine, std::string_view objects,
                                               std::string_view tricks, std::string_view level) noexcept {
    using fingerprint_detail::sha256;
    using Sha = std::array<std::uint32_t, 8>;
    if (combine.size() != 913 || sha256(combine) != Sha{{0x863ef1fe,0x5498fa97,0xe29692a0,0x47cba5f7,0xf387f049,0x5526fa7c,0xb8533181,0xbaede979}})
        return "level_peep/combine.xml";
    if (objects.size() != 29075 || sha256(objects) != Sha{{0xd3d1decf,0x2e43a454,0xa4743696,0x9b101686,0xd48dbaf8,0x248ae1d4,0x0378c5ce,0x0d553352}})
        return "level_peep/objects.xml";
    if (tricks.size() != 446 || sha256(tricks) != Sha{{0xbd52d4ef,0xddfce99f,0x87b97414,0xb6df73f2,0x8fab0f76,0x8f67854b,0x239437e6,0xc4984923}})
        return "level_peep/tricks.xml";
    if (level.size() != 5606 || sha256(level) != Sha{{0xf8a40611,0x31b0ab43,0x7416d324,0x8726c3ac,0x841ae453,0x4e06b28f,0x13fc0317,0x4c33796b}})
        return "level_peep/level.xml";
    return {};
}

inline RecipeSet recognizeProvidedRecipeSet(std::string_view combine, std::string_view objects,
                                            std::string_view tricks, std::string_view level) noexcept {
    return providedRecipeMismatch(combine,objects,tricks,level).empty()?
        RecipeSet::providedArchive:RecipeSet::none;
}
} // namespace nfh84::peep

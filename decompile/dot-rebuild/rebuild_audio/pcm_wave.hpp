#pragma once
#include <cstdint>
#include <vector>
#include <cstddef>
namespace nfh::b84::audio {
struct PcmInfo {
    std::uint16_t channels, bits;
    std::uint32_t frames_per_second;
    std::size_t sample_offset, sample_bytes, frames;
};
// Supported resource subset: single RIFF/WAVE PCM stream, mono/stereo 8/16 bit.
// Does not decode compressed WAV, MP3 or guess the original mixer.
PcmInfo inspect_pcm(const std::vector<std::uint8_t>&);
}

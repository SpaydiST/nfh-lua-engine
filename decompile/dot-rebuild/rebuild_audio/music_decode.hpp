#pragma once
#include "event_audio.hpp"
#include <atomic>

#if defined(_WIN32) || defined(__ANDROID__)
namespace nfh::b84::audio::detail {
// Shared in-memory decoder (Media Foundation, or AMediaCodec on Android). Pass only inspect_music()'s
// result for these exact bytes. Cancellation is checked between packets.
std::optional<scene_render::PcmCue> decode_music(const bnd::Bytes&,const MusicFrames&,
                                                 std::size_t limit,const std::atomic<bool>* cancel);
#ifdef __ANDROID__
// What the codec actually returned, for the device test.
struct DecodeReport {
    std::size_t firstFrames=0,decodedFrames=0;
    int firstOffset=0;
    unsigned framesPerInput=0;
    bool trimmed=false;
};
std::optional<scene_render::PcmCue> decode_music_report(const bnd::Bytes&,const MusicFrames&,
        std::size_t limit,const std::atomic<bool>* cancel,DecodeReport&);
#endif
}
#endif

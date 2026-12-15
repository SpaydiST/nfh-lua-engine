#pragma once
#include "event_audio.hpp"
#include <atomic>

#ifdef _WIN32
namespace nfh::b84::audio::detail {
// Shared in-memory Media Foundation decoder. Pass only inspect_music()'s
// result for these exact bytes. Cancellation is checked between packets.
std::optional<scene_render::PcmCue> decode_music(const bnd::Bytes&,const MusicFrames&,
                                                 std::size_t limit,const std::atomic<bool>* cancel);
}
#endif

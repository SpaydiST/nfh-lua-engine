#pragma once
#include <cstdint>
#include <optional>

namespace nfh::b84::audio {

enum class MusicTrack { title, menu, normal, fast, slow };

struct MusicMessage {
    std::optional<MusicTrack> track; // null name is a stop, not "no message"
    std::uint32_t transitionMs;
};

// Per-World state, not a sound device. See WORLD_MUSIC_B84.md.
// Slot writes do not enqueue sound, and repeated names DO produce events.
class WorldMusic {
    std::optional<MusicTrack> base_=MusicTrack::normal, override_;
    std::uint32_t after_=0;
    bool sneaking_=false;
public:
    void set(std::optional<MusicTrack> track,std::uint32_t flag) noexcept {
        ((flag&0xffu)?override_:base_)=track; // World+0x20, 0x436b20
    }
    void observeSneak(bool active) noexcept {
        if(active==sneaking_)return;
        sneaking_=active;
        set(active?MusicTrack::slow:MusicTrack::normal,0); // 472edf, 472d78
    }
    std::optional<MusicMessage> poll(std::uint32_t frame) noexcept {
        if(after_>=frame)return {}; // 4382a0: unsigned, equality is NOT due
        after_=frame+12u;
        return MusicMessage{override_?override_:base_,500u};
    }
};
}

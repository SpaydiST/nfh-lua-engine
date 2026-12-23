#pragma once
#include "../rebuild_scene_render/scene_media.hpp"
#include <array>
#include <atomic>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

namespace nfh::b84::audio {

// One contiguous Layer III elementary stream, excluding tags and padding.
// This describes the encoded frames, not audible samples after decoder delay.
struct MusicFrames {
    std::size_t offset, bytes, frames;
    std::uint32_t rate;
    std::uint16_t channels, samplesPerFrame;
};
std::optional<MusicFrames> inspect_music(const bnd::Bytes& data) noexcept;

// World::playEventSfx (438550). 'variant' is the zero-based range result,
// not a suffix supplied by a script. Invalid events/variants never fall back.
unsigned event_variants(std::uint32_t event) noexcept;
std::string event_member(std::uint32_t event, unsigned variant);

struct EventHit {
    std::uint32_t logicFrame{};
    std::string member;
    scene_render::MediaError error{scene_render::MediaError::none};
    std::shared_ptr<const scene_render::PcmCue> pcm;
    // Valid compressed frames can be present without an installed MP3 codec.
    std::optional<MusicFrames> music;
};

// One cursor per owner of a RunSession. The host drains its append-only
// soundRequests() journal independently of drawing. Requests are already
// due when appended; this never compares wrapping world frame numbers.
class EventAudio {
public:
    EventAudio()=default;
    ~EventAudio(){stopWarming();}
    void reset();
    template<class Journal>
    std::vector<EventHit> drain(std::uint64_t scene, const Journal& journal,
                                const bnd::Archive& game, const bnd::Archive* sound,
                                bool enabled) {
        if (!scene_ || *scene_!=scene) {
            reset();
            scene_=scene;
        }
        if (&game!=game_ || sound!=sound_) {
            // A remount must neither replay old events nor retain old buffers.
            clearMedia();
            game_=&game;
            sound_=sound;
            warmJingles();
        }
        std::vector<EventHit> out;
        if (next_>journal.size()) {
            // The producer must change serial when it resets a scene.
            next_=journal.size();
            return out;
        }
        for (;next_<journal.size();++next_) {
            const auto& request=journal[next_];
            auto name=choose(request.event,request.exactMusic,request.roll);
            // Muting skips decode; toggling audio never flushes stale jingles.
            if (!enabled) continue;
            auto hit=resolve(name);
            hit.logicFrame=request.logicFrame;
            out.push_back(std::move(hit));
        }
        return out;
    }
private:
    void clearMedia();
    static std::string choose(std::optional<std::uint32_t> event, std::string_view music, std::uint32_t roll);
    EventHit resolve(const std::string& name);
    // MP3 jingles take 50-400 ms to decode, too long for the moment a trick
    // succeeds. The thread gets copies of the bytes, never the archive.
    void warmJingles();
    void stopWarming() noexcept;
    std::thread warmer_;
    std::atomic<bool> stopWarm_{false};
    std::mutex warmGuard_;
    std::map<std::string,std::shared_ptr<const scene_render::PcmCue>> warm_;
    std::optional<std::uint64_t> scene_;
    std::size_t next_=0;
    const bnd::Archive* game_=nullptr;
    const bnd::Archive* sound_=nullptr;
    std::optional<nfh84::assets::ArchiveNames> registrations_;
    bool badRegistration_=false;
    std::map<std::string,EventHit> cache_;
    std::size_t cachedBytes_=0;
};
} // namespace nfh::b84::audio

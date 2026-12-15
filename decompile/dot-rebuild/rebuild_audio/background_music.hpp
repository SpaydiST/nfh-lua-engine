#pragma once
#include "event_audio.hpp"
#include <atomic>
#include <mutex>
#include <thread>

namespace nfh::b84::audio {

enum class MusicTrack { title, menu, normal, fast, slow };
enum class MusicState {
    stopped, loading, playing, paused, missing_archive, missing_track,
    ambiguous_track, invalid_track, decoder_error, output_error, unavailable
};

// Binding follows App::bindMusicTracks (40ef50): low bit, NOT level index.
std::string_view music_member(MusicTrack track, std::uint32_t binding=1) noexcept;

// Backend boundary for a device-free test or another platform. The worker
// exclusively owns decode(); the controller serializes loop/pause/stop.
// Once loop() succeeds the backend keeps the PCM alive until stop().
struct MusicBackend {
    using Cue=scene_render::PcmCue;
    virtual ~MusicBackend()=default;
    virtual std::optional<Cue> decode(const bnd::Bytes&,const MusicFrames&,const std::atomic<bool>& cancel)=0;
    virtual bool loop(Cue&&,bool paused)=0;
    virtual bool setPaused(bool paused) noexcept=0;
    virtual void stop() noexcept=0;
};

// One active session on one UI owner. Only decoding and preparation run off
// the UI thread. A successful start() means queued, not audible; check state().
// start() is an explicit transition (including restart), not a repaint hook.
class BackgroundMusic {
public:
    BackgroundMusic();
    explicit BackgroundMusic(std::unique_ptr<MusicBackend>);
    ~BackgroundMusic();
    BackgroundMusic(const BackgroundMusic&)=delete;
    BackgroundMusic& operator=(const BackgroundMusic&)=delete;
    bool start(MusicTrack,const bnd::Archive*,std::uint32_t binding=1,bool paused=false);
    bool start(MusicTrack,const std::filesystem::path& data,
               const std::filesystem::path& overrideFile={},std::uint32_t binding=1,bool paused=false);
    bool pause() {return setPaused(true);}
    bool resume(){return setPaused(false);}
    void stop() noexcept;
    MusicState state() const noexcept {return state_.load();}
private:
    bool queue(MusicTrack,const bnd::Archive*,std::uint32_t binding,bool paused);
    bool setPaused(bool);
    void prepare(bnd::Bytes bytes,MusicFrames frames) noexcept;
    std::unique_ptr<MusicBackend> sink_;
    std::atomic<MusicState> state_{MusicState::stopped};
    std::atomic<bool> cancel_{false};
    std::thread worker_;
    std::mutex device_;
    bool paused_=false;
};
}

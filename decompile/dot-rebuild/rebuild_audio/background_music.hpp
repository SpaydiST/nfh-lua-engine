#pragma once
#include "event_audio.hpp"
#include "world_music.hpp"
#include <atomic>
#include <mutex>
#include <thread>
#include <utility>

namespace nfh::b84::audio {

enum class MusicState {
    stopped, loading, playing, paused, missing_archive, missing_track,
    ambiguous_track, invalid_track, decoder_error, output_error, unavailable
};

// Binding follows App::bindMusicTracks (40ef50): low bit, NOT level index.
std::string_view music_member(MusicTrack track, std::uint32_t binding=1) noexcept;

// Backend boundary for a device-free test or another platform. The worker
// exclusively owns decode(); the controller serializes loop/pause/stop.
// Install atomically: a failed replacement leaves the old loop intact.
// The backend owns submitted PCM through replacement or stop().
struct MusicBackend {
    using Cue=scene_render::PcmCue;
    virtual ~MusicBackend()=default;
    virtual std::optional<Cue> decode(const bnd::Bytes&,const MusicFrames&,const std::atomic<bool>& cancel)=0;
    virtual bool loop(Cue&&,bool paused,std::uint32_t transitionMs)=0;
    virtual bool setPaused(bool paused) noexcept=0;
    // A worker can lose its stream after an initially successful install.
    virtual bool healthy() const noexcept {return true;}
    virtual void setGain(unsigned basisPoints) noexcept=0;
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
    // World message: deduplicate only successful or in-flight names. Keep the
    // old loop live during decode. With no existing loop, defer to SceneOutput.
    bool request(MusicMessage,const bnd::Archive*,std::uint32_t binding=1);
    bool pending() const noexcept {return pending_.load();}
    bool accepted(MusicTrack,std::uint32_t binding=1);
    void setGain(unsigned basisPoints);
    bool pause() {return setPaused(true);}
    bool resume(){return setPaused(false);}
    void stop() noexcept;
    MusicState state() const noexcept {return state_.load();}
private:
    void cancelDecode() noexcept;
    bool queue(MusicTrack,const bnd::Archive*,std::uint32_t binding,bool paused,
               std::uint32_t transitionMs=0);
    bool setPaused(bool);
    void retireFailedOutput() noexcept; // device_ must be held
    void prepare(bnd::Bytes bytes,MusicFrames frames,std::uint32_t transitionMs) noexcept;
    std::unique_ptr<MusicBackend> sink_;
    std::atomic<MusicState> state_{MusicState::stopped};
    std::atomic<bool> cancel_{false},pending_{false};
    // Both names point at literals returned by music_member. The UI owns
    // target_; accepted_ is read only after joining the worker or under lock.
    // Distinguish menu from slow even though one bank aliases their files.
    using Key=std::pair<MusicTrack,std::string_view>;
    std::optional<Key> target_,accepted_;
    std::thread worker_;
    std::mutex device_;
    bool paused_=false;
};
}

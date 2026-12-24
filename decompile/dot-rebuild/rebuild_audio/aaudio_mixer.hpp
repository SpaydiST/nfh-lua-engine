#pragma once
// Android audio backend: a software mixer over the engine's GainPcm/DevicePcm
// and one AAudio output stream. The Mixer itself is plain C++ (so it can be
// tested anywhere); only the device part needs Android.
#include "gain_wave.hpp"
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <thread>
#ifdef __ANDROID__
#include <aaudio/AAudio.h>
#endif

namespace nfh::b84::audio::detail {
constexpr unsigned mixRate=48000; // interleaved stereo PCM16

// One playing sample. The owner fills pcm (rate=mixRate, convert=true) before
// add() and keeps the voice and its sample alive until remove() returns.
struct MixVoice {
    DevicePcm pcm;
    std::atomic<unsigned> gain{fullGain};
    std::atomic<bool> paused{false},ended{false};
    std::atomic<std::uint64_t> cursor{0}; // output frames rendered so far
    std::atomic<MixVoice*> next{nullptr};
};

// Intrusive voice list. render() takes no lock and neither allocates nor
// frees. The other calls serialise on a mutex that render() never touches.
class Mixer {
    std::mutex control_;
    std::atomic<MixVoice*> head_{nullptr};
    std::atomic<std::uint64_t> epoch_{0}; // odd while render() runs
public:
    void add(MixVoice&) noexcept;
    // On return no render() can still see the voice or its samples.
    void remove(MixVoice&) noexcept;
    bool active() noexcept;     // some voice is neither paused nor finished
    void failActive() noexcept; // no device: report those voices as done
    // One renderer at a time. Writes frames*2 samples.
    void render(std::int16_t* out,std::size_t frames) noexcept;
};

#ifdef __ANDROID__
// Owns the stream. One thread makes every open/start/stop/close call, so the
// game thread never waits on the device. The stream stops after a second
// without a runnable voice and is reopened after a disconnect.
class AAudioOutput {
public:
    struct Info {
        bool open=false,running=false;
        int rate=0,channels=0,burst=0,bufferFrames=0,performance=0;
        unsigned opens=0,failures=0;
        std::uint64_t callbackFrames=0;
    };
    static AAudioOutput& get(); // never destroyed; closed at exit
    Mixer& mixer() noexcept {return mixer_;}
    void wake() noexcept; // a voice may have become runnable
    void shutdown() noexcept;
    Info info();
private:
    AAudioOutput();
    void run() noexcept;
    void service() noexcept;
    bool start() noexcept;
    bool open() noexcept;
    void stop() noexcept;
    void close() noexcept;
    void publish() noexcept;
    static aaudio_data_callback_result_t data(AAudioStream*,void*,void*,std::int32_t);
    static void error(AAudioStream*,void*,aaudio_result_t);
    Mixer mixer_;
    std::mutex guard_; // wake flags and info_ only, never held over device calls
    std::condition_variable wake_;
    bool signaled_=false,closing_=false,running_=false;
    std::atomic<bool> lost_{false};
    std::atomic<std::uint64_t> callbackFrames_{0};
    AAudioStream* stream_=nullptr; // device thread only
    std::optional<std::chrono::steady_clock::time_point> idle_;
    Info info_;
    unsigned opens_=0,failures_=0;
    std::thread worker_;
};

// The Android counterpart of the WinMM GainWave: a view over caller-owned
// samples. Destruction returns only once the mixer has let go of them.
class GainWave {
    MixVoice voice_;
    bool attached_=false;
public:
    GainWave()=default;
    GainWave(const GainWave&)=delete;
    GainWave& operator=(const GainWave&)=delete;
    ~GainWave();
    bool open(GainPcm source,unsigned gain,bool paused,bool reuse=false);
    bool done() const noexcept {return voice_.ended;}
    // Source frames handed to the stream (ahead of the speaker by its buffer,
    // which is where a successor voice will be mixed in).
    std::optional<std::uint64_t> position() noexcept;
    void setGain(unsigned gain) noexcept;
    bool setPaused(bool pause) noexcept;
};
#endif
} // namespace nfh::b84::audio::detail

#ifdef __ANDROID__
namespace nfh::b84::audio {
// A device failure shows up as done(), as on Windows.
class WaveVoice {
    std::shared_ptr<const scene_render::PcmCue> cue_;
    detail::GainWave device_; // destroyed before cue_
    unsigned gain_=detail::fullGain;
    bool failed_=false;
public:
    WaveVoice()=default;
    WaveVoice(const WaveVoice&)=delete;
    WaveVoice& operator=(const WaveVoice&)=delete;
    bool play(std::shared_ptr<const scene_render::PcmCue> cue) {
        if(!cue || cue_)return false;
        cue_=std::move(cue);
        failed_=!device_.open({cue_.get()},gain_,false);
        return true;
    }
    bool done() const noexcept {return cue_ && (failed_ || device_.done());}
    bool setPaused(bool pause) {return cue_ && !done() && device_.setPaused(pause);}
    void setGain(unsigned level) {gain_=level;device_.setGain(level);}
};
}
#endif

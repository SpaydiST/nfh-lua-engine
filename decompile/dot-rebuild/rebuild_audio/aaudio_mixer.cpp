#include "aaudio_mixer.hpp"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <exception>

namespace nfh::b84::audio::detail {

void Mixer::add(MixVoice& voice) noexcept {
    std::lock_guard<std::mutex> lock(control_);
    voice.next.store(head_.load());
    head_.store(&voice);
}
void Mixer::remove(MixVoice& voice) noexcept {
    {
        std::lock_guard<std::mutex> lock(control_);
        auto* link=&head_;
        while(auto* at=link->load()) {
            if(at==&voice){link->store(voice.next.load());break;}
            link=&at->next;
        }
    }
    // A render() that began before the unlink may still be on this voice.
    const auto seen=epoch_.load();
    if(seen&1u)
        while(epoch_.load()==seen)std::this_thread::sleep_for(std::chrono::microseconds(100));
}
bool Mixer::active() noexcept {
    std::lock_guard<std::mutex> lock(control_);
    for(auto* v=head_.load();v;v=v->next.load())
        if(!v->paused && !v->ended)return true;
    return false;
}
void Mixer::failActive() noexcept {
    std::lock_guard<std::mutex> lock(control_);
    for(auto* v=head_.load();v;v=v->next.load())
        if(!v->paused)v->ended=true;
}
void Mixer::render(std::int16_t* out,std::size_t frames) noexcept {
    constexpr std::size_t chunk=256;
    epoch_.fetch_add(1);
    while(frames) {
        const auto n=std::min(frames,chunk);
        std::int32_t sum[chunk*2];
        std::int16_t one[chunk*2]; // DevicePcm writes little-endian PCM16
        std::memset(sum,0,n*2*sizeof(sum[0]));
        for(auto* v=head_.load();v;v=v->next.load()) {
            if(v->paused || v->ended)continue;
            auto cursor=v->cursor.load();
            const auto got=v->pcm.render(cursor,reinterpret_cast<std::uint8_t*>(one),n*4,v->gain.load());
            for(std::size_t i=0;i<got*2;++i)sum[i]+=one[i];
            cursor+=got;
            v->cursor.store(cursor);
            const auto& source=v->pcm.source;
            if(got<n || (!source.loop && v->pcm.sourceFrame(cursor)>=source.cue->pcm.frames))v->ended=true;
        }
        for(std::size_t i=0;i<n*2;++i)
            out[i]=static_cast<std::int16_t>(std::clamp<std::int32_t>(sum[i],-32768,32767));
        out+=n*2;
        frames-=n;
    }
    epoch_.fetch_add(1);
}

#ifdef __ANDROID__
namespace {
constexpr std::int64_t stateTimeout=500'000'000; // ns
}
AAudioOutput& AAudioOutput::get() {
    static AAudioOutput* output=[]{
        auto* made=new AAudioOutput;
        std::atexit([]{AAudioOutput::get().shutdown();});
        return made;
    }();
    return *output;
}
AAudioOutput::AAudioOutput() {worker_=std::thread(&AAudioOutput::run,this);}
void AAudioOutput::wake() noexcept {
    {std::lock_guard<std::mutex> lock(guard_);signaled_=true;}
    wake_.notify_one();
}
void AAudioOutput::shutdown() noexcept {
    {std::lock_guard<std::mutex> lock(guard_);closing_=true;}
    wake_.notify_one();
    if(worker_.joinable())worker_.join();
}
AAudioOutput::Info AAudioOutput::info() {
    std::lock_guard<std::mutex> lock(guard_);
    auto copy=info_;
    copy.callbackFrames=callbackFrames_;
    return copy;
}
void AAudioOutput::publish() noexcept {
    Info now;
    now.open=stream_!=nullptr;
    now.running=running_;
    now.opens=opens_;
    now.failures=failures_;
    if(stream_) {
        now.rate=AAudioStream_getSampleRate(stream_);
        now.channels=AAudioStream_getChannelCount(stream_);
        now.burst=AAudioStream_getFramesPerBurst(stream_);
        now.bufferFrames=AAudioStream_getBufferSizeInFrames(stream_);
        now.performance=AAudioStream_getPerformanceMode(stream_);
    }
    std::lock_guard<std::mutex> lock(guard_);
    info_=now;
}
void AAudioOutput::run() noexcept {
    std::unique_lock<std::mutex> lock(guard_);
    const auto due=[&]{return signaled_ || closing_;};
    for(;;) {
        // Stopped: no timer at all, so nothing keeps the phone awake.
        if(running_)wake_.wait_for(lock,std::chrono::milliseconds(100),due);
        else wake_.wait(lock,due);
        if(closing_)break;
        signaled_=false;
        lock.unlock();
        service();
        publish();
        lock.lock();
    }
    lock.unlock();
    close();
    publish();
}
void AAudioOutput::service() noexcept {
    if(running_ && AAudioStream_getState(stream_)==AAUDIO_STREAM_STATE_DISCONNECTED)lost_=true;
    if(lost_.exchange(false))close();
    if(mixer_.active()) {
        idle_.reset();
        if(running_ || start())return;
        // A stopped stream may have gone stale, and a route change takes a
        // moment to settle: a few fresh attempts before giving up.
        for(int attempt=0;attempt<3;++attempt) {
            close();
            if(attempt)std::this_thread::sleep_for(std::chrono::milliseconds(100));
            if(start())return;
        }
        close();
        ++failures_;
        mixer_.failActive(); // done(), so the game never waits for silence
    } else if(running_) {
        const auto now=std::chrono::steady_clock::now();
        if(!idle_)idle_=now;
        else if(now-*idle_>=std::chrono::seconds(1))stop();
    }
}
bool AAudioOutput::start() noexcept {
    if(!stream_ && !open())return false;
    running_=AAudioStream_requestStart(stream_)==AAUDIO_OK;
    return running_;
}
bool AAudioOutput::open() noexcept {
    AAudioStreamBuilder* builder=nullptr;
    if(AAudio_createStreamBuilder(&builder)!=AAUDIO_OK)return false;
    AAudioStreamBuilder_setDirection(builder,AAUDIO_DIRECTION_OUTPUT);
    AAudioStreamBuilder_setSharingMode(builder,AAUDIO_SHARING_MODE_SHARED);
    AAudioStreamBuilder_setPerformanceMode(builder,AAUDIO_PERFORMANCE_MODE_NONE);
    AAudioStreamBuilder_setSampleRate(builder,static_cast<std::int32_t>(mixRate));
    AAudioStreamBuilder_setChannelCount(builder,2);
    AAudioStreamBuilder_setFormat(builder,AAUDIO_FORMAT_PCM_I16);
    AAudioStreamBuilder_setDataCallback(builder,&AAudioOutput::data,this);
    AAudioStreamBuilder_setErrorCallback(builder,&AAudioOutput::error,this);
    AAudioStream* opened=nullptr;
    const auto result=AAudioStreamBuilder_openStream(builder,&opened);
    AAudioStreamBuilder_delete(builder);
    if(result!=AAUDIO_OK)return false;
    if(AAudioStream_getSampleRate(opened)!=static_cast<std::int32_t>(mixRate) ||
       AAudioStream_getChannelCount(opened)!=2 || AAudioStream_getFormat(opened)!=AAUDIO_FORMAT_PCM_I16) {
        AAudioStream_close(opened);
        return false;
    }
    // Two bursts, at least 40 ms: rides out jitter, effects still start promptly.
    AAudioStream_setBufferSizeInFrames(opened,std::max<std::int32_t>(
        2*AAudioStream_getFramesPerBurst(opened),static_cast<std::int32_t>(mixRate/25)));
    stream_=opened;
    ++opens_;
    return true;
}
void AAudioOutput::stop() noexcept {
    idle_.reset();
    running_=false;
    if(!stream_ || AAudioStream_requestStop(stream_)!=AAUDIO_OK)return;
    aaudio_stream_state_t next=AAUDIO_STREAM_STATE_UNINITIALIZED;
    AAudioStream_waitForStateChange(stream_,AAUDIO_STREAM_STATE_STOPPING,&next,stateTimeout);
}
void AAudioOutput::close() noexcept {
    if(!stream_)return;
    stop();
    AAudioStream_close(stream_);
    stream_=nullptr;
}
aaudio_data_callback_result_t AAudioOutput::data(AAudioStream*,void* self,void* audio,std::int32_t frames) {
    auto& output=*static_cast<AAudioOutput*>(self);
    output.mixer_.render(static_cast<std::int16_t*>(audio),static_cast<std::size_t>(frames));
    output.callbackFrames_.fetch_add(static_cast<std::uint64_t>(frames),std::memory_order_relaxed);
    return AAUDIO_CALLBACK_RESULT_CONTINUE;
}
// Must not close the stream from here; the device thread does.
void AAudioOutput::error(AAudioStream*,void* self,aaudio_result_t) {
    auto& output=*static_cast<AAudioOutput*>(self);
    output.lost_=true;
    output.wake();
}

GainWave::~GainWave() {
    if(attached_)AAudioOutput::get().mixer().remove(voice_);
}
bool GainWave::open(GainPcm source,unsigned gain,bool paused,bool) {
    if(attached_ || !source.valid())return false;
    try {
        auto& output=AAudioOutput::get();
        voice_.pcm={source,mixRate,true};
        voice_.gain=std::min(gain,fullGain);
        voice_.paused=paused;
        output.mixer().add(voice_);
        attached_=true;
        if(!paused)output.wake();
    } catch(const std::exception&) {return false;}
    return true;
}
std::optional<std::uint64_t> GainWave::position() noexcept {
    if(!attached_)return {};
    return voice_.pcm.sourceFrame(voice_.cursor.load());
}
void GainWave::setGain(unsigned gain) noexcept {voice_.gain=std::min(gain,fullGain);}
bool GainWave::setPaused(bool pause) noexcept {
    if(!attached_ || voice_.ended)return false;
    if(voice_.paused.exchange(pause)!=pause && !pause)AAudioOutput::get().wake();
    return true;
}
#endif
} // namespace nfh::b84::audio::detail

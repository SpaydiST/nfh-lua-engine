#pragma once
#include "event_audio.hpp"
#include <algorithm>
#include <array>
#include <atomic>
#include <condition_variable>
#include <cstring>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#endif

namespace nfh::b84::audio::detail {
constexpr unsigned fullGain=10000;
struct GainLevels {
    unsigned effects,music;
    static GainLevels from(int master,int musical,bool musicMute) noexcept {
        const auto level=static_cast<unsigned>(std::clamp(master,0,100));
        const auto song=musicMute?0u:static_cast<unsigned>(std::clamp(musical,0,100));
        return {level*100,level*song};
    }
};

// Non-owning immutable sample view. An optional lead-in is a crossfade
// whose first N frames replace (not precede) N frames of the incoming loop.
struct GainPcm {
    const scene_render::PcmCue* cue=nullptr;
    const bnd::Bytes* lead=nullptr;
    std::size_t first=0;
    bool loop=false;
    std::size_t stride() const noexcept {
        return cue?cue->pcm.channels*(cue->pcm.bits/8u):0;
    }
    bool valid() const noexcept {
        if(!cue)return false;
        const auto& p=cue->pcm;
        return p.frames && first<p.frames && (p.channels==1 || p.channels==2) &&
               (p.bits==8 || p.bits==16) && p.frames_per_second>=4000 && p.frames_per_second<=192000 &&
               p.sample_offset<=cue->bytes.size() && p.sample_bytes<=cue->bytes.size()-p.sample_offset &&
               p.sample_bytes%stride()==0 && p.sample_bytes/stride()==p.frames &&
               (!lead || (loop && lead->size()%stride()==0)) && (loop || !first);
    }
    // Return frames, not bytes. Gain zero keeps consuming frames and never
    // touches the source or a submitted buffer. Eight-bit PCM is unsigned.
    std::size_t render(std::uint64_t cursor,std::uint8_t* output,
                       std::size_t capacity,unsigned gain) const noexcept {
        if(!valid() || !output)return 0;
        const auto& p=cue->pcm;
        const auto step=stride();
        const auto count=capacity/step;
        const auto prefix=lead?lead->size()/step:0;
        const auto* samples=cue->bytes.data()+p.sample_offset;
        const auto level=static_cast<int>(std::min(gain,fullGain));
        std::size_t written=0;
        while(written<count && (loop || cursor<p.frames)) {
            const bool bridge=cursor<prefix;
            const auto idx=bridge?static_cast<std::size_t>(cursor):
                           (first+static_cast<std::size_t>(cursor%p.frames))%p.frames;
            const auto* begin=(bridge?lead->data():samples)+idx*step;
            const auto frames=std::min(count-written,(bridge?prefix:p.frames)-idx);
            const auto size=frames*step;
            if(level==0)std::memset(output,p.bits==8?128:0,size);
            else if(level==static_cast<int>(fullGain))std::memcpy(output,begin,size);
            else if(p.bits==8) {
                for(std::size_t i=0;i<size;++i)
                    output[i]=static_cast<std::uint8_t>(128+(begin[i]-128)*level/10000);
            } else {
                for(std::size_t i=0;i<size;i+=2) {
                    const auto raw=begin[i]+256*begin[i+1];
                    const auto signedValue=raw<32768?raw:raw-65536;
                    const auto sample=static_cast<std::uint16_t>(signedValue*level/10000);
                    output[i]=static_cast<std::uint8_t>(sample);
                    output[i+1]=static_cast<std::uint8_t>(sample>>8);
                }
            }
            cursor+=frames;
            output+=size;
            written+=frames;
        }
        return written;
    }
};

// The mapper can reject low-rate/mono/8-bit assets on some endpoints.
// Keep the original format whenever accepted. If it is rejected, resample
// into the next common stereo PCM16 format, one device buffer at a time.
struct DevicePcm {
    GainPcm source;
    unsigned rate=0;
    bool convert=false;
    std::size_t stride() const noexcept {return convert?4u:source.stride();}
    std::uint64_t timeAt(std::uint64_t frame) const noexcept {
        return frame*source.cue->pcm.frames_per_second;
    }
    std::uint64_t sourceFrame(std::uint64_t frame) const noexcept {
        return convert?timeAt(frame)/rate:frame;
    }
    std::size_t render(std::uint64_t cursor,std::uint8_t* out,std::size_t bytes,
                       unsigned gain) const noexcept {
        if(!convert)return source.render(cursor,out,bytes,gain);
        const auto& p=source.cue->pcm;
        const auto level=static_cast<int>(std::min(gain,fullGain));
        const auto frameBytes=source.stride();
        const auto bridge=source.lead?source.lead->size()/frameBytes:0;
        const auto sample=[&](std::uint64_t frame,unsigned channel){
            const auto idx=(source.first+static_cast<std::size_t>(frame%p.frames))%p.frames;
            const auto* at=frame<bridge?source.lead->data()+frame*frameBytes:
                                     source.cue->bytes.data()+p.sample_offset+idx*frameBytes;
            at+=std::min<unsigned>(channel,p.channels-1u)*(p.bits/8u);
            if(p.bits==8)return (static_cast<int>(*at)-128)*256;
            const int raw=at[0]+256*at[1];
            return raw<32768?raw:raw-65536;
        };
        std::size_t count=0;
        for(;count<bytes/4u;++count,out+=4){
            const auto time=timeAt(cursor+count);
            const auto i=time/rate;
            if(!source.loop && i>=p.frames)break;
            if(!level){std::memset(out,0,4);continue;}
            const auto j=source.loop || i+1<p.frames?i+1:i;
            const auto f=static_cast<int>(time%rate);
            for(unsigned c=0;c<2;++c){
                const int a=sample(i,c),b=sample(j,c);
                const auto mixed=a+static_cast<int>(std::int64_t{b-a}*f/rate);
                const auto v=static_cast<std::uint16_t>(mixed*level/10000);
                out[c*2]=static_cast<std::uint8_t>(v);
                out[c*2+1]=static_cast<std::uint8_t>(v>>8);
            }
        }
        return count;
    }
};

#if defined(_WIN32) || defined(NFH_AUDIO_TEST_WINMM)
// waveOutOpen and waveOutClose take tens to hundreds of ms and stall other
// streams' waveOutWrite meanwhile, so finished devices are kept for reuse.
struct IdleDevice {
    std::uint32_t rate; std::uint16_t channels,bits; // source format
    unsigned deviceRate; bool convert,pollOnly;
    HWAVEOUT device; HANDLE ready;
};
struct IdleDevices {
    std::mutex guard;
    std::vector<IdleDevice> list; // the process exit closes what is left
    static IdleDevices& get(){static IdleDevices idle;return idle;}
    void drop() noexcept {
        std::lock_guard<std::mutex> lock(guard);
        for(const auto& d:list){waveOutClose(d.device);CloseHandle(d.ready);}
        list.clear();
    }
};

// CALLBACK_EVENT wakes our refill thread; no code runs on a WinMM callback.
// UI controls and refill share one lock. Neither needs a scene or game lock.
// Destruction joins the worker, resets all submitted buffers, then unprepares
// the stationary headers before releasing the event or the source owner.
class GainWave {
    struct Block {WAVEHDR header{}; bnd::Bytes bytes; unsigned gain=fullGain;};
    std::array<Block,10> blocks_{}; // 150 ms rides out a late refill
    std::size_t prepared_=0,head_=0,queued_=0;
    HWAVEOUT device_{};
    HANDLE ready_{};
    std::thread refill_;
    std::mutex guard_;
    std::atomic<bool> closing_{false},ended_{false};
    bool paused_=true,refresh_=false,pollOnly_=false,reuse_=false,broken_=false;
    std::uint64_t base_=0,next_=0;
    DevicePcm pcm_;
    unsigned gain_=fullGain;
    std::optional<std::uint64_t> positionLocked() const noexcept {
        if(!device_)return {};
        if(!queued_)return next_;
        MMTIME time{};
        time.wType=TIME_SAMPLES;
        if(waveOutGetPosition(device_,&time,sizeof(time))!=MMSYSERR_NOERROR)return {};
        if(time.wType==TIME_SAMPLES)return base_+time.u.sample;
        if(time.wType==TIME_BYTES)return base_+time.u.cb/pcm_.stride();
        if(time.wType==TIME_MS)
            return base_+std::uint64_t{time.u.ms}*pcm_.rate/1000u;
        return {};
    }
    bool refillLocked() noexcept {
        while(queued_ && (blocks_[head_].header.dwFlags&WHDR_DONE)) {
            head_=(head_+1)%blocks_.size();
            --queued_;
        }
        while(queued_<blocks_.size()) {
            auto& block=blocks_[(head_+queued_)%blocks_.size()];
            const auto frames=pcm_.render(next_,block.bytes.data(),block.bytes.size(),gain_);
            if(!frames)break;
            block.gain=gain_;
            block.header.dwBufferLength=static_cast<DWORD>(frames*pcm_.stride());
            if(waveOutWrite(device_,&block.header,sizeof(WAVEHDR))!=MMSYSERR_NOERROR){broken_=true;return false;}
            next_+=frames;
            ++queued_;
        }
        return queued_!=0;
    }
    bool takeIdle() {
        const auto& p=pcm_.source.cue->pcm;
        auto& idle=IdleDevices::get();
        std::lock_guard<std::mutex> lock(idle.guard);
        for(auto it=idle.list.begin();it!=idle.list.end();++it) {
            if(it->rate!=p.frames_per_second || it->channels!=p.channels || it->bits!=p.bits)continue;
            const auto found=*it;
            idle.list.erase(it);
            if(waveOutPause(found.device)!=MMSYSERR_NOERROR){
                waveOutClose(found.device);CloseHandle(found.ready);return false;
            }
            CloseHandle(ready_);
            device_=found.device;ready_=found.ready;pollOnly_=found.pollOnly;
            pcm_.rate=found.deviceRate;pcm_.convert=found.convert;
            return true;
        }
        return false;
    }
    bool keepIdle() noexcept {
        if(!reuse_ || broken_)return false;
        const auto& p=pcm_.source.cue->pcm;
        auto& idle=IdleDevices::get();
        std::lock_guard<std::mutex> lock(idle.guard);
        if(idle.list.size()>=10)return false;
        try {
            idle.list.push_back({p.frames_per_second,p.channels,p.bits,pcm_.rate,
                                 pcm_.convert,pollOnly_,device_,ready_});
        } catch(const std::exception&) {return false;}
        device_={};ready_={};
        return true;
    }
    void pump() noexcept {
#ifndef NFH_AUDIO_TEST_WINMM
        SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_HIGHEST);
#endif
        DWORD waitMs=INFINITE;
        while(!closing_) {
            const auto result=WaitForSingleObject(ready_,waitMs);
            if(result!=WAIT_OBJECT_0 && result!=WAIT_TIMEOUT){ended_=true;return;}
            std::lock_guard<std::mutex> lock(guard_);
            if(closing_)return;
            if(!paused_ && !refillLocked()){ended_=true;return;}
            // Wake on real completions, but also check for coalesced/lost
            // notifications before the queue drains. In the NULL path
            // (old mapper behavior), poll returned headers instead.
            waitMs=paused_?INFINITE:(pollOnly_?8u:20u);
        }
    }
public:
    GainWave()=default;
    GainWave(const GainWave&)=delete;
    GainWave& operator=(const GainWave&)=delete;
    ~GainWave(){
        closing_=true;
        if(ready_)SetEvent(ready_);
        if(refill_.joinable())refill_.join();
        if(device_) {
            if(waveOutReset(device_)!=MMSYSERR_NOERROR)broken_=true;
            while(prepared_)waveOutUnprepareHeader(device_,&blocks_[--prepared_].header,sizeof(WAVEHDR));
            if(broken_ && reuse_)IdleDevices::get().drop();
            if(!keepIdle())waveOutClose(device_);
        }
        if(ready_)CloseHandle(ready_);
    }
    // reuse: take a kept device of this format and give it back afterwards.
    bool open(GainPcm source,unsigned gain,bool paused,bool reuse=false) {
        if(ready_ || !source.valid())return false;
        pcm_={source,source.cue->pcm.frames_per_second,false};
        gain_=std::min(gain,fullGain);
        ready_=CreateEventW(nullptr,FALSE,FALSE,nullptr);
        if(!ready_)return false;
        reuse_=reuse;
        const bool idle=reuse && takeIdle();
        WAVEFORMATEX fmt{};
        fmt.wFormatTag=WAVE_FORMAT_PCM;
        const auto describe=[&]{
            fmt.nChannels=pcm_.convert?2u:source.cue->pcm.channels;
            fmt.wBitsPerSample=pcm_.convert?16u:source.cue->pcm.bits;
            fmt.nSamplesPerSec=pcm_.rate;
            fmt.nBlockAlign=static_cast<WORD>(pcm_.stride());
            fmt.nAvgBytesPerSec=fmt.nSamplesPerSec*fmt.nBlockAlign;
        };
        const auto openFormat=[&]{
            describe();
            HWAVEOUT candidate{};
            auto result=waveOutOpen(&candidate,WAVE_MAPPER,&fmt,reinterpret_cast<DWORD_PTR>(ready_),
                                    0,CALLBACK_EVENT);
            pollOnly_=false;
            if(result==MMSYSERR_INVALFLAG || result==MMSYSERR_NOTSUPPORTED || result==MMSYSERR_INVALPARAM){
                candidate=nullptr;
                result=waveOutOpen(&candidate,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL);
                pollOnly_=result==MMSYSERR_NOERROR;
            }
            if(result==MMSYSERR_NOERROR)device_=candidate;
            return result;
        };
        if(idle)describe();
        auto result=idle?MMSYSERR_NOERROR:openFormat();
        if(result==WAVERR_BADFORMAT) {
            for(const auto rate:{48000u,44100u}) {
                const auto& p=source.cue->pcm;
                if(p.frames_per_second==rate && p.channels==2 && p.bits==16)continue;
                pcm_.rate=rate;pcm_.convert=true;
                result=openFormat();
                if(result!=WAVERR_BADFORMAT)break;
            }
        }
        if(result!=MMSYSERR_NOERROR)return false;
        if(waveOutPause(device_)!=MMSYSERR_NOERROR){broken_=true;return false;}
        try {
            for(auto& block:blocks_) {
                block.bytes.resize((fmt.nSamplesPerSec*15u/1000u)*fmt.nBlockAlign);
                block.header.lpData=reinterpret_cast<LPSTR>(block.bytes.data());
                block.header.dwBufferLength=static_cast<DWORD>(block.bytes.size());
                if(waveOutPrepareHeader(device_,&block.header,sizeof(WAVEHDR))!=MMSYSERR_NOERROR){broken_=true;return false;}
                ++prepared_;
            }
            ResetEvent(ready_);
            if(!refillLocked())return false;
            refill_=std::thread(&GainWave::pump,this);
        } catch(const std::exception&) {return false;}
        return paused || setPaused(false);
    }
    bool done() const noexcept {return ended_;}
    std::optional<std::uint64_t> position() noexcept {
        std::lock_guard<std::mutex> lock(guard_);
        if(const auto deviceFrame=positionLocked())return pcm_.sourceFrame(*deviceFrame);
        return {};
    }
    void setGain(unsigned gain) noexcept {
        std::lock_guard<std::mutex> lock(guard_);
        const auto level=std::min(gain,fullGain);
        if(paused_ && gain_!=level)refresh_=true;
        gain_=level;
    }
    bool setPaused(bool pause) noexcept {
        std::lock_guard<std::mutex> lock(guard_);
        if(!device_ || ended_)return false;
        if(paused_==pause)return true;
        if(pause) {
            if(waveOutPause(device_)!=MMSYSERR_NOERROR)return false;
            // Do not play frames at a stale gain if a slider changed during
            // pause or just before it. Refill from the actual device cursor.
            for(std::size_t i=0;i<queued_;++i) {
                const auto& block=blocks_[(head_+i)%blocks_.size()];
                if(block.gain!=gain_ || (block.header.dwFlags&WHDR_DONE))refresh_=true;
            }
        } else {
            if(refresh_) {
                const auto frame=positionLocked();
                // Some drivers return an unsupported time type while paused.
                // Keep their queued data; updated gain reaches the next refill.
                if(frame && waveOutReset(device_)==MMSYSERR_NOERROR){
                    if(waveOutPause(device_)!=MMSYSERR_NOERROR)return false;
                    base_=next_=*frame;
                    head_=queued_=0;
                }
                refresh_=false;
            }
            // A completion can arrive after the pause-time scan. The worker
            // may consume its event while paused, so resuming must reclaim
            // returned buffers unconditionally, not wait for another WOM_DONE.
            if(!refillLocked()){ended_=true;return false;}
            if(waveOutRestart(device_)!=MMSYSERR_NOERROR){broken_=true;return false;}
        }
        paused_=pause;
        SetEvent(ready_);
        return true;
    }
};
#endif
}

#if defined(_WIN32) || defined(NFH_AUDIO_TEST_WINMM)
namespace nfh::b84::audio {
// One thread makes every device call for event voices, in posting order, so
// the UI thread never waits on WinMM.
class AudioThread {
    std::mutex guard_;
    std::condition_variable wake_;
    std::deque<std::function<void()>> jobs_;
    bool closing_=false;
    std::thread worker_;
    void run() {
        for(;;) {
            std::function<void()> job;
            {
                std::unique_lock<std::mutex> lock(guard_);
                wake_.wait(lock,[&]{return closing_ || !jobs_.empty();});
                if(jobs_.empty())return;
                job=std::move(jobs_.front());
                jobs_.pop_front();
            }
            job();
        }
    }
    AudioThread() {
        detail::IdleDevices::get(); // constructed first, destroyed after this
        worker_=std::thread(&AudioThread::run,this);
    }
    ~AudioThread() {
        {std::lock_guard<std::mutex> lock(guard_);closing_=true;}
        wake_.notify_one();
        worker_.join();
    }
public:
    static AudioThread& get(){static AudioThread audio;return audio;}
    void post(std::function<void()> job) {
        {std::lock_guard<std::mutex> lock(guard_);jobs_.push_back(std::move(job));}
        wake_.notify_one();
    }
};

// play() only queues the voice; a device failure shows up later as done().
class WaveVoice {
    struct State {
        std::shared_ptr<const scene_render::PcmCue> cue;
        detail::GainWave device; // destroyed before cue
        std::atomic<bool> failed{false};
    };
    std::shared_ptr<State> state_;
    unsigned gain_=detail::fullGain;
public:
    WaveVoice()=default;
    WaveVoice(const WaveVoice&)=delete;
    WaveVoice& operator=(const WaveVoice&)=delete;
    ~WaveVoice() { // closing also happens on the audio thread
        if(state_)AudioThread::get().post([state=std::move(state_)]{});
    }
    bool play(std::shared_ptr<const scene_render::PcmCue> cue) {
        if(!cue || state_)return false;
        state_=std::make_shared<State>();
        state_->cue=std::move(cue);
        AudioThread::get().post([state=state_,gain=gain_]{
            if(!state->device.open({state->cue.get()},gain,false,true))state->failed=true;
        });
        return true;
    }
    bool done() const noexcept {return state_ && (state_->failed || state_->device.done());}
    bool setPaused(bool pause) {
        if(!state_ || done())return false;
        AudioThread::get().post([state=state_,pause]{
            if(!state->failed && !state->device.setPaused(pause))state->failed=true;
        });
        return true;
    }
    void setGain(unsigned level) {
        gain_=level;
        if(state_)AudioThread::get().post([state=state_,level]{state->device.setGain(level);});
    }
};
}
#endif

#ifdef __ANDROID__
#include "aaudio_mixer.hpp" // GainWave and WaveVoice over one AAudio stream
#endif

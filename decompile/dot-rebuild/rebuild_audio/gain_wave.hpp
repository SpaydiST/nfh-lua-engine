#pragma once
#include "event_audio.hpp"
#include <algorithm>
#include <array>
#include <atomic>
#include <cstring>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>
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

#ifdef _WIN32
// CALLBACK_EVENT wakes our refill thread; no code runs on a WinMM callback.
// UI controls and refill share one lock. Neither needs a scene or game lock.
// Destruction joins the worker, resets all submitted buffers, then unprepares
// the stationary headers before releasing the event or the source owner.
class GainWave {
    struct Block {WAVEHDR header{}; bnd::Bytes bytes; unsigned gain=fullGain;};
    std::array<Block,3> blocks_{};
    std::size_t prepared_=0,head_=0,queued_=0;
    HWAVEOUT device_{};
    HANDLE ready_{};
    std::thread refill_;
    std::mutex guard_;
    std::atomic<bool> closing_{false},ended_{false};
    bool paused_=true,refresh_=false;
    std::uint64_t base_=0,next_=0;
    GainPcm source_;
    unsigned gain_=fullGain;
    std::optional<std::uint64_t> positionLocked() const noexcept {
        if(!device_)return {};
        if(!queued_)return next_;
        MMTIME time{};
        time.wType=TIME_SAMPLES;
        if(waveOutGetPosition(device_,&time,sizeof(time))!=MMSYSERR_NOERROR)return {};
        if(time.wType==TIME_SAMPLES)return base_+time.u.sample;
        if(time.wType==TIME_BYTES)return base_+time.u.cb/source_.stride();
        if(time.wType==TIME_MS)
            return base_+std::uint64_t{time.u.ms}*source_.cue->pcm.frames_per_second/1000u;
        return {};
    }
    bool refillLocked() noexcept {
        while(queued_ && (blocks_[head_].header.dwFlags&WHDR_DONE)) {
            head_=(head_+1)%blocks_.size();
            --queued_;
        }
        while(queued_<blocks_.size()) {
            auto& block=blocks_[(head_+queued_)%blocks_.size()];
            const auto frames=source_.render(next_,block.bytes.data(),block.bytes.size(),gain_);
            if(!frames)break;
            block.gain=gain_;
            block.header.dwBufferLength=static_cast<DWORD>(frames*source_.stride());
            if(waveOutWrite(device_,&block.header,sizeof(WAVEHDR))!=MMSYSERR_NOERROR)return false;
            next_+=frames;
            ++queued_;
        }
        return queued_!=0;
    }
    void pump() noexcept {
        while(!closing_) {
            if(WaitForSingleObject(ready_,INFINITE)!=WAIT_OBJECT_0){ended_=true;return;}
            std::lock_guard<std::mutex> lock(guard_);
            if(closing_)return;
            if(!paused_ && !refillLocked()){ended_=true;return;}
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
            waveOutReset(device_);
            while(prepared_)waveOutUnprepareHeader(device_,&blocks_[--prepared_].header,sizeof(WAVEHDR));
            waveOutClose(device_);
        }
        if(ready_)CloseHandle(ready_);
    }
    bool open(GainPcm source,unsigned gain,bool paused) {
        if(ready_ || !source.valid())return false;
        source_=source;
        gain_=std::min(gain,fullGain);
        WAVEFORMATEX fmt{};
        fmt.wFormatTag=WAVE_FORMAT_PCM;
        fmt.nChannels=source.cue->pcm.channels;
        fmt.wBitsPerSample=source.cue->pcm.bits;
        fmt.nSamplesPerSec=source.cue->pcm.frames_per_second;
        fmt.nBlockAlign=static_cast<WORD>(source.stride());
        fmt.nAvgBytesPerSec=fmt.nSamplesPerSec*fmt.nBlockAlign;
        ready_=CreateEventW(nullptr,FALSE,FALSE,nullptr);
        if(!ready_ || waveOutOpen(&device_,WAVE_MAPPER,&fmt,reinterpret_cast<DWORD_PTR>(ready_),
               0,CALLBACK_EVENT)!=MMSYSERR_NOERROR || waveOutPause(device_)!=MMSYSERR_NOERROR)return false;
        try {
            for(auto& block:blocks_) {
                block.bytes.resize((fmt.nSamplesPerSec/100u)*fmt.nBlockAlign);
                block.header.lpData=reinterpret_cast<LPSTR>(block.bytes.data());
                block.header.dwBufferLength=static_cast<DWORD>(block.bytes.size());
                if(waveOutPrepareHeader(device_,&block.header,sizeof(WAVEHDR))!=MMSYSERR_NOERROR)return false;
                ++prepared_;
            }
            if(!refillLocked())return false;
            refill_=std::thread(&GainWave::pump,this);
        } catch(const std::exception&) {return false;}
        return paused || setPaused(false);
    }
    bool done() const noexcept {return ended_;}
    std::optional<std::uint64_t> position() noexcept {
        std::lock_guard<std::mutex> lock(guard_);
        return positionLocked();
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
                if(!frame || waveOutReset(device_)!=MMSYSERR_NOERROR ||
                   waveOutPause(device_)!=MMSYSERR_NOERROR)return false;
                base_=next_=*frame;
                head_=queued_=0;
                if(!refillLocked())return false;
                refresh_=false;
            }
            if(waveOutRestart(device_)!=MMSYSERR_NOERROR)return false;
        }
        paused_=pause;
        return true;
    }
};
#endif
}

#ifdef _WIN32
namespace nfh::b84::audio {
class WaveVoice {
    std::shared_ptr<const scene_render::PcmCue> cue_;
    unsigned gain_=detail::fullGain;
    detail::GainWave device_; // destroyed before cue_
public:
    bool play(std::shared_ptr<const scene_render::PcmCue> cue) {
        if(!cue || cue_)return false;
        cue_=std::move(cue);
        return device_.open({cue_.get()},gain_,false);
    }
    bool done() const noexcept {return device_.done();}
    bool setPaused(bool pause) noexcept {return device_.setPaused(pause);}
    void setGain(unsigned level) noexcept {
        gain_=level;
        device_.setGain(level);
    }
};
}
#endif

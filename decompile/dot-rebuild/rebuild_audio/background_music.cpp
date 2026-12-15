#include "background_music.hpp"
#include "music_decode.hpp"
#include "music_blend.hpp"
#include "../rebuild_bnd/media_archives.hpp"
#include <algorithm>
#include <utility>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#endif

namespace nfh::b84::audio {
namespace {
// Longest release stream is <35 MB decoded. A replacement exceeding this
// bound is declined whole, never truncated and looped as a broken intro.
constexpr std::size_t maxPcm=40u<<20;

#ifdef _WIN32
// Each device owns its headers and immutable submitted buffers at stable
// addresses. No direct writes to device-wide volume. Queue the successor
// paused first: a device/position failure must not discard the old loop.
struct WaveStream {
    HWAVEOUT device{};
    WAVEHDR headers[3]{};
    unsigned prepared=0;
    detail::MusicBuffer buffer;

    explicit WaveStream(MusicBackend::Cue&& input):buffer(std::move(input)) {}
    ~WaveStream() {
        if(!device)return;
        waveOutReset(device);
        while(prepared)waveOutUnprepareHeader(device,&headers[--prepared],sizeof(WAVEHDR));
        waveOutClose(device);
    }
    WaveStream(const WaveStream&)=delete;
    WaveStream& operator=(const WaveStream&)=delete;
    bool openPaused() {
        WAVEFORMATEX fmt{};
        fmt.wFormatTag=WAVE_FORMAT_PCM;
        fmt.nChannels=buffer.cue.pcm.channels;
        fmt.wBitsPerSample=16;
        fmt.nSamplesPerSec=buffer.cue.pcm.frames_per_second;
        fmt.nBlockAlign=static_cast<WORD>(buffer.stride());
        fmt.nAvgBytesPerSec=fmt.nSamplesPerSec*fmt.nBlockAlign;
        return waveOutOpen(&device,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)==MMSYSERR_NOERROR &&
               setPaused(true);
    }
    bool setPaused(bool value) noexcept {
        return (value?waveOutPause(device):waveOutRestart(device))==MMSYSERR_NOERROR;
    }
    std::optional<std::uint64_t> position() const noexcept {
        MMTIME cursor{};
        cursor.wType=TIME_SAMPLES;
        if(waveOutGetPosition(device,&cursor,sizeof(cursor))!=MMSYSERR_NOERROR)return {};
        if(cursor.wType==TIME_SAMPLES)return cursor.u.sample;
        if(cursor.wType==TIME_BYTES)return cursor.u.cb/buffer.stride();
        if(cursor.wType==TIME_MS)
            return std::uint64_t{cursor.u.ms}*buffer.cue.pcm.frames_per_second/1000u;
        return {};
    }
    bool submit(std::uint8_t* bytes,std::size_t n,DWORD flags) {
        auto& header=headers[prepared];
        header.lpData=reinterpret_cast<LPSTR>(bytes);
        header.dwBufferLength=static_cast<DWORD>(n);
        if(waveOutPrepareHeader(device,&header,sizeof(header))!=MMSYSERR_NOERROR)return false;
        ++prepared;
        header.dwFlags|=flags;
        if(flags&WHDR_BEGINLOOP)header.dwLoops=0xffffffffu;
        return waveOutWrite(device,&header,sizeof(header))==MMSYSERR_NOERROR;
    }
    bool enqueue() {
        auto& lead=buffer.bridge;
        if(!lead.empty() && !submit(lead.data(),lead.size(),0))return false;
        const auto cut=buffer.loopStart();
        auto& pcm=buffer.cue.bytes;
        if(!submit(pcm.data()+cut,pcm.size()-cut,WHDR_BEGINLOOP|(cut?0u:WHDR_ENDLOOP)))return false;
        return !cut || submit(pcm.data(),cut,WHDR_ENDLOOP);
    }
};

class WaveLoop final : public MusicBackend {
    std::unique_ptr<WaveStream> live_;
public:
    std::optional<Cue> decode(const bnd::Bytes& data,const MusicFrames& frames,
                              const std::atomic<bool>& cancel) override {
        return detail::decode_music(data,frames,maxPcm,&cancel);
    }
    bool loop(Cue&& cue,bool paused,std::uint32_t transitionMs) override {
        auto next=std::make_unique<WaveStream>(std::move(cue));
        if(!next->openPaused())return false;
        if(live_ && transitionMs){
            const auto cursor=live_->position();
            if(!cursor || !next->buffer.follow(live_->buffer,*cursor,transitionMs))return false;
        }
        if(!next->enqueue())return false;
        if(!paused){
            if(live_ && !live_->setPaused(true))return false;
            if(!next->setPaused(false)){
                if(live_)live_->setPaused(false);
                return false;
            }
        }
        live_=std::move(next);
        return true;
    }
    bool setPaused(bool paused) noexcept override {
        return live_ && live_->setPaused(paused);
    }
    void stop() noexcept override {live_.reset();}
};
#endif

// Local playback policy, not a reconstruction of SFXEngine mixing. Keep
// transients audible above the music and soften both sides of the loop seam.
// No writes to global device volume or already submitted waveOut buffers.
bool mixBed(MusicBackend::Cue& cue,const MusicFrames& frames,const std::atomic<bool>& cancel) {
    const auto& p=cue.pcm;
    if (!p.frames || p.sample_offset || p.sample_bytes!=cue.bytes.size() || p.sample_bytes>maxPcm ||
        p.bits!=16 || p.channels!=frames.channels || p.frames_per_second!=frames.rate ||
        p.sample_bytes%(2u*p.channels) || p.frames!=p.sample_bytes/(2u*p.channels)) return false;
    const auto ramp=std::max<std::size_t>(1,std::min<std::size_t>(p.frames/2,p.frames_per_second/100));
    auto* out=cue.bytes.data();
    for(std::size_t f=0;f<p.frames;++f) {
        if (!(f&4095u) && cancel.load()) return false;
        const int fade=static_cast<int>(std::min({ramp,f,p.frames-1-f}));
        for(unsigned c=0;c<p.channels;++c,out+=2) {
            const int raw=out[0]+256*out[1];
            const int value=raw<32768?raw:raw-65536;
            const auto scaled=static_cast<std::uint16_t>(value*fade/(3*static_cast<int>(ramp)));
            out[0]=static_cast<std::uint8_t>(scaled);
            out[1]=static_cast<std::uint8_t>(scaled>>8);
        }
    }
    return true;
}
}

std::string_view music_member(MusicTrack track,std::uint32_t binding) noexcept {
    const bool second=(binding&1u)!=0;
    switch(track){
    case MusicTrack::title:return "music/titel.mp3";
    case MusicTrack::menu:return "music/ingame2_slow.mp3";
    case MusicTrack::normal:return second?"music/ingame2_normal.mp3":"music/ingame1_normal.mp3";
    case MusicTrack::fast:return second?"music/ingame2_fast.mp3":"music/ingame1_fast.mp3";
    case MusicTrack::slow:return second?"music/ingame2_slow.mp3":"music/ingame1_slow.mp3";
    }
    return {};
}

BackgroundMusic::BackgroundMusic() {
#ifdef _WIN32
    sink_=std::make_unique<WaveLoop>();
#endif
}
BackgroundMusic::BackgroundMusic(std::unique_ptr<MusicBackend> sink):sink_(std::move(sink)) {}
BackgroundMusic::~BackgroundMusic(){stop();}

void BackgroundMusic::cancelDecode() noexcept {
    cancel_=true;
    if (worker_.joinable()) worker_.join();
    pending_=false;
    target_={};
}

void BackgroundMusic::stop() noexcept {
    cancelDecode();
    if (sink_) sink_->stop();
    accepted_={};
    paused_=false;
    state_=MusicState::stopped;
}

bool BackgroundMusic::start(MusicTrack track,const bnd::Archive* archive,
                            std::uint32_t binding,bool paused) {
    stop();
    return queue(track,archive,binding,paused);
}
bool BackgroundMusic::start(MusicTrack track,const std::filesystem::path& data,
                            const std::filesystem::path& overrideFile,std::uint32_t binding,bool paused) {
    stop();
    const auto source=bnd::open_media(bnd::MediaRole::sound,data,overrideFile);
    return queue(track,source.get(),binding,paused);
}
bool BackgroundMusic::accepted(MusicTrack track,std::uint32_t binding) {
    std::lock_guard<std::mutex> lock(device_);
    return accepted_==Key{track,music_member(track,binding)};
}

bool BackgroundMusic::request(MusicMessage msg,const bnd::Archive* archive,std::uint32_t binding) {
    if(!msg.track){stop();return true;}
    const Key name{*msg.track,music_member(*msg.track,binding)};
    if(target_==name && pending_)return true;
    cancelDecode();
    if(accepted_==name)return true;
    return queue(*msg.track,archive,binding,!accepted_ || paused_,msg.transitionMs);
}

bool BackgroundMusic::queue(MusicTrack track,const bnd::Archive* archive,
                            std::uint32_t binding,bool paused,std::uint32_t transitionMs) {
    // Own only compressed bytes. The Win32 host may destroy/rebind the BND
    // and its entire scene as soon as start() returns.
    const auto fail=[this](MusicState status){
        if(!accepted_)state_=status;
        pending_=false;
        return false;
    };
    if (!archive) return fail(MusicState::missing_archive);
    if (!sink_) return fail(MusicState::unavailable);
    const auto logical=music_member(track,binding);
    if (logical.empty()) return fail(MusicState::invalid_track);
    bnd::Bytes bytes;
    try {
        const auto physical=archive->media_member(std::string(logical));
        if (physical.empty()) return fail(MusicState::missing_track);
        bytes=archive->read(physical);
    } catch (const bnd::AmbiguousMediaMember&) {return fail(MusicState::ambiguous_track);}
      catch (const std::runtime_error&) {return fail(MusicState::invalid_track);}
    const auto info=inspect_music(bytes);
    if (!info || std::uint64_t{info->frames}*info->samplesPerFrame*info->channels*2u>maxPcm)
        return fail(MusicState::invalid_track);
    paused_=paused;
    cancel_=false;
    target_=Key{track,logical};
    pending_=true;
    if(!accepted_)state_=MusicState::loading;
    try {
        worker_=std::thread(&BackgroundMusic::prepare,this,std::move(bytes),*info,transitionMs);
    } catch (const std::system_error&) {return fail(MusicState::output_error);}
    return true;
}

void BackgroundMusic::prepare(bnd::Bytes bytes,MusicFrames frames,std::uint32_t transitionMs) noexcept {
    std::optional<MusicBackend::Cue> cue;
    try {
        cue=sink_->decode(bytes,frames,cancel_);
        if(cue && !mixBed(*cue,frames,cancel_))cue.reset();
    } catch (const std::exception&) {cue.reset();}
    std::lock_guard<std::mutex> lock(device_);
    if(cancel_)return;
    bool installed=false;
    if(cue) {
        try {
            installed=sink_->loop(std::move(*cue),paused_,transitionMs);
        } catch(const std::exception&) {installed=false;}
    }
    if(installed){
        accepted_=target_;
        state_=paused_?MusicState::paused:MusicState::playing;
    }else if(!accepted_){
        sink_->stop();
        state_=cue?MusicState::output_error:MusicState::decoder_error;
    }
    pending_=false;
}

bool BackgroundMusic::setPaused(bool paused) {
    std::lock_guard<std::mutex> lock(device_);
    const auto current=state();
    if (current!=MusicState::loading && current!=MusicState::playing && current!=MusicState::paused)
        return false;
    if (paused_==paused) return true;
    paused_=paused;
    if (current==MusicState::loading) return true;
    if (!sink_->setPaused(paused_)) {
        sink_->stop();
        accepted_={};
        cancel_=true;
        pending_=false;
        state_=MusicState::output_error;
        return false;
    }
    state_=paused_?MusicState::paused:MusicState::playing;
    return true;
}
}

#include "background_music.hpp"
#include "music_decode.hpp"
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
class WaveLoop final : public MusicBackend {
    HWAVEOUT device_{};
    WAVEHDR header_{};
    bool prepared_=false;
    std::optional<Cue> cue_;
public:
    ~WaveLoop() override {stop();}
    std::optional<Cue> decode(const bnd::Bytes& data,const MusicFrames& frames,
                              const std::atomic<bool>& cancel) override {
        return detail::decode_music(data,frames,maxPcm,&cancel);
    }
    bool loop(Cue&& cue,bool paused) override {
        stop();
        WAVEFORMATEX fmt{};
        fmt.wFormatTag=WAVE_FORMAT_PCM;
        fmt.nChannels=cue.pcm.channels;
        fmt.wBitsPerSample=16;
        fmt.nSamplesPerSec=cue.pcm.frames_per_second;
        fmt.nBlockAlign=static_cast<WORD>(fmt.nChannels*2);
        fmt.nAvgBytesPerSec=fmt.nSamplesPerSec*fmt.nBlockAlign;
        if (waveOutOpen(&device_,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)!=MMSYSERR_NOERROR) return false;
        cue_.emplace(std::move(cue));
        header_.lpData=reinterpret_cast<LPSTR>(cue_->bytes.data());
        header_.dwBufferLength=static_cast<DWORD>(cue_->bytes.size());
        if (waveOutPrepareHeader(device_,&header_,sizeof(header_))!=MMSYSERR_NOERROR) return false;
        prepared_=true;
        header_.dwFlags|=WHDR_BEGINLOOP|WHDR_ENDLOOP;
        header_.dwLoops=0xffffffffu;
        if (paused && !setPaused(true)) return false;
        return waveOutWrite(device_,&header_,sizeof(header_))==MMSYSERR_NOERROR;
    }
    bool setPaused(bool paused) noexcept override {
        return device_ && (paused?waveOutPause(device_):waveOutRestart(device_))==MMSYSERR_NOERROR;
    }
    void stop() noexcept override {
        if (device_) {
            waveOutReset(device_);
            if (prepared_) waveOutUnprepareHeader(device_,&header_,sizeof(header_));
            waveOutClose(device_);
        }
        device_=nullptr;
        prepared_=false;
        header_={};
        cue_.reset();
    }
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

void BackgroundMusic::stop() noexcept {
    cancel_=true;
    if (worker_.joinable()) worker_.join();
    if (sink_) sink_->stop();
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
bool BackgroundMusic::queue(MusicTrack track,const bnd::Archive* archive,
                            std::uint32_t binding,bool paused) {
    // Own only compressed bytes. The Win32 host may destroy/rebind the BND
    // and its entire scene as soon as start() returns.
    const auto fail=[this](MusicState status){state_=status;return false;};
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
    state_=MusicState::loading;
    try {
        worker_=std::thread(&BackgroundMusic::prepare,this,std::move(bytes),*info);
    } catch (const std::system_error&) {return fail(MusicState::output_error);}
    return true;
}

void BackgroundMusic::prepare(bnd::Bytes bytes,MusicFrames frames) noexcept {
    try {
        auto cue=sink_->decode(bytes,frames,cancel_);
        if (cancel_) return;
        if (!cue || !mixBed(*cue,frames,cancel_)) {
            state_=MusicState::decoder_error;
            return;
        }
        std::lock_guard<std::mutex> lock(device_);
        if (cancel_) return;
        if (sink_->loop(std::move(*cue),paused_)) state_=paused_?MusicState::paused:MusicState::playing;
        else {
            sink_->stop();
            state_=MusicState::output_error;
        }
    } catch (const std::exception&) {
        sink_->stop();
        state_=MusicState::decoder_error;
    }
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
        state_=MusicState::output_error;
        return false;
    }
    state_=paused_?MusicState::paused:MusicState::playing;
    return true;
}
}

#include "background_music.hpp"
#include "music_decode.hpp"
#include "music_blend.hpp"
#include "gain_wave.hpp"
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

#if defined(_WIN32) || defined(__ANDROID__)
// A failed replacement leaves the old loop intact. Output is destroyed
// before its immutable crossfade and decoded samples.
struct WaveStream {
    detail::MusicBuffer buffer;
    detail::GainWave output;
    explicit WaveStream(MusicBackend::Cue&& input):buffer(std::move(input)) {}
    bool openPaused(unsigned gain) {
        return output.open({&buffer.cue,&buffer.bridge,buffer.start,true},gain,true,true);
    }
    bool setPaused(bool paused) noexcept {return output.setPaused(paused);}
};

class WaveLoop final : public MusicBackend {
    std::unique_ptr<WaveStream> live_;
    unsigned gain_=detail::fullGain;
public:
    std::optional<Cue> decode(const bnd::Bytes& data,const MusicFrames& frames,
                              const std::atomic<bool>& cancel) override {
        return detail::decode_music(data,frames,maxPcm,&cancel);
    }
    bool loop(Cue&& cue,bool paused,std::uint32_t transitionMs) override {
        auto next=std::make_unique<WaveStream>(std::move(cue));
        if(live_ && transitionMs){
            const auto cursor=live_->output.position();
            if(!cursor || !next->buffer.follow(live_->buffer,*cursor,transitionMs))return false;
        }
        if(!next->openPaused(gain_))return false;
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
    void setGain(unsigned value) noexcept override {
        gain_=value;
        if(live_)live_->output.setGain(gain_);
    }
    bool healthy() const noexcept override {return live_ && !live_->output.done();}
    void stop() noexcept override {live_.reset();}
};
#endif

// Keep the host's short seam ramp, but do not bake a fixed gain into
// shared samples. The output applies current percentages while queuing.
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
            const auto scaled=static_cast<std::uint16_t>(value*fade/static_cast<int>(ramp));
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
#if defined(_WIN32) || defined(__ANDROID__)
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
void BackgroundMusic::retireFailedOutput() noexcept {
    if(!accepted_ || sink_->healthy())return;
    sink_->stop();
    accepted_={};
    state_=pending_?MusicState::loading:MusicState::output_error;
}

bool BackgroundMusic::accepted(MusicTrack track,std::uint32_t binding) {
    std::lock_guard<std::mutex> lock(device_);
    retireFailedOutput();
    return accepted_==Key{track,music_member(track,binding)};
}

bool BackgroundMusic::request(MusicMessage msg,const bnd::Archive* archive,std::uint32_t binding) {
    if(!msg.track){stop();return true;}
    const Key name{*msg.track,music_member(*msg.track,binding)};
    if(target_==name && pending_)return true;
    cancelDecode();
    bool paused;
    {
        std::lock_guard<std::mutex> lock(device_);
        retireFailedOutput();
        if(accepted_==name)return true;
        paused=!accepted_ || paused_;
    }
    return queue(*msg.track,archive,binding,paused,msg.transitionMs);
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
    retireFailedOutput();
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

void BackgroundMusic::setGain(unsigned basisPoints) {
    std::lock_guard<std::mutex> lock(device_);
    if(sink_)sink_->setGain(std::min(basisPoints,detail::fullGain));
}

bool BackgroundMusic::setPaused(bool paused) {
    std::lock_guard<std::mutex> lock(device_);
    retireFailedOutput();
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

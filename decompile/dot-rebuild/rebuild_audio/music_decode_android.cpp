// Android counterpart of the Media Foundation decode_music in event_audio.cpp:
// whole MPEG frames go from memory into an "audio/mpeg" AMediaCodec decoder
// (no temporary file, no extractor, API 26).
//
// Length and alignment follow Media Foundation, measured on the release MP3s:
// it returns frames*samplesPerFrame-528 frames, having dropped the first 528
// decoder-delay samples (encoder priming stays in, as these files carry no
// gapless tag). Android's software decoder drops 529 and appends 529 zeros;
// other decoders drop nothing. The first output buffer tells them apart, and
// the result is shifted and sized to match Windows.
#ifdef __ANDROID__
#include "music_decode.hpp"
#include <media/NdkMediaCodec.h>
#include <media/NdkMediaFormat.h>
#include <algorithm>
#include <chrono>
#include <cstring>
#include <memory>

namespace nfh::b84::audio::detail {
namespace {
constexpr std::size_t maxEncoded=8u<<20;
constexpr std::size_t mfDelay=528,androidDelay=529;

struct CodecDelete {void operator()(AMediaCodec* c) const {AMediaCodec_stop(c);AMediaCodec_delete(c);}};
struct FormatDelete {void operator()(AMediaFormat* f) const {AMediaFormat_delete(f);}};
using Format=std::unique_ptr<AMediaFormat,FormatDelete>;

// Zero for anything that is not a whole frame inside 'left'.
std::size_t frame_length(const std::uint8_t* h,std::size_t left,const MusicFrames& frames) {
    if(left<4 || h[0]!=255 || (h[1]&0xe6)!=0xe2 || !frames.rate)return 0;
    constexpr unsigned full[]={0,32,40,48,56,64,80,96,112,128,160,192,224,256,320,0};
    constexpr unsigned low[]={0,8,16,24,32,40,48,56,64,80,96,112,128,144,160,0};
    const bool first=((h[1]>>3)&3)==3;
    const std::size_t length=(first?144000u*full[h[2]>>4]:72000u*low[h[2]>>4])/frames.rate+((h[2]>>1)&1);
    return length>4 && length<=left?length:0;
}
bool format_matches(AMediaCodec* codec,const MusicFrames& frames) {
    const Format format(AMediaCodec_getOutputFormat(codec));
    std::int32_t rate=0,channels=0,encoding=2; // absent means PCM16
    if(!format || !AMediaFormat_getInt32(format.get(),AMEDIAFORMAT_KEY_SAMPLE_RATE,&rate) ||
       !AMediaFormat_getInt32(format.get(),AMEDIAFORMAT_KEY_CHANNEL_COUNT,&channels))return false;
    AMediaFormat_getInt32(format.get(),"pcm-encoding",&encoding); // the key constant is API 28
    return rate==static_cast<std::int32_t>(frames.rate) && channels==frames.channels && encoding==2;
}

// One pass. framesPerInput>1 saves round trips to the codec process.
std::optional<bnd::Bytes> run_codec(const std::uint8_t* stream,std::size_t size,const MusicFrames& frames,
                                    std::size_t limit,const std::atomic<bool>* cancel,
                                    unsigned framesPerInput,DecodeReport& report) {
    const std::unique_ptr<AMediaCodec,CodecDelete> codec(AMediaCodec_createDecoderByType("audio/mpeg"));
    const Format format(AMediaFormat_new());
    if(!codec || !format)return {};
    AMediaFormat_setString(format.get(),AMEDIAFORMAT_KEY_MIME,"audio/mpeg");
    AMediaFormat_setInt32(format.get(),AMEDIAFORMAT_KEY_SAMPLE_RATE,static_cast<std::int32_t>(frames.rate));
    AMediaFormat_setInt32(format.get(),AMEDIAFORMAT_KEY_CHANNEL_COUNT,frames.channels);
    AMediaFormat_setInt32(format.get(),AMEDIAFORMAT_KEY_MAX_INPUT_SIZE,16384);
    if(AMediaCodec_configure(codec.get(),format.get(),nullptr,nullptr,0)!=AMEDIA_OK ||
       AMediaCodec_start(codec.get())!=AMEDIA_OK)return {};
    const std::size_t align=2u*frames.channels;
    const auto slack=std::size_t{2}*frames.samplesPerFrame*align;
    bnd::Bytes pcm;
    const auto estimate=std::uint64_t{frames.frames}*frames.samplesPerFrame*align;
    if(estimate<=limit+slack)pcm.reserve(static_cast<std::size_t>(estimate)+align);
    std::size_t at=0;
    std::uint64_t sent=0;
    bool inputEnded=false,checked=false,first=true;
    using Clock=std::chrono::steady_clock;
    auto progressed=Clock::now();
    for(;;) {
        if(cancel && cancel->load())return {};
        bool moved=false;
        if(!inputEnded) {
            const auto index=AMediaCodec_dequeueInputBuffer(codec.get(),0);
            if(index>=0) {
                std::size_t capacity=0,used=0;
                auto* buffer=AMediaCodec_getInputBuffer(codec.get(),static_cast<std::size_t>(index),&capacity);
                if(!buffer)return {};
                const auto time=sent*1000000u/frames.rate;
                for(unsigned n=0;n<framesPerInput && at<size;++n) {
                    const auto length=frame_length(stream+at,size-at,frames);
                    if(!length)return {};
                    if(length>capacity-used)break;
                    std::memcpy(buffer+used,stream+at,length);
                    used+=length;
                    at+=length;
                    sent+=frames.samplesPerFrame;
                }
                if(!used && at<size)return {};
                inputEnded=!used;
                if(AMediaCodec_queueInputBuffer(codec.get(),static_cast<std::size_t>(index),0,used,time,
                        inputEnded?AMEDIACODEC_BUFFER_FLAG_END_OF_STREAM:0)!=AMEDIA_OK)return {};
                moved=true;
            }
        }
        AMediaCodecBufferInfo info{};
        const auto index=AMediaCodec_dequeueOutputBuffer(codec.get(),&info,moved?0:5000);
        if(index>=0) {
            if(info.size>0) {
                const auto n=static_cast<std::size_t>(info.size);
                std::size_t capacity=0;
                // The pointer already includes info.offset.
                const auto* data=AMediaCodec_getOutputBuffer(codec.get(),static_cast<std::size_t>(index),&capacity);
                if(!checked && !(checked=format_matches(codec.get(),frames)))return {};
                if(!data || n>capacity || n%align || pcm.size()+n>limit+slack)return {};
                if(first){report.firstFrames=n/align;report.firstOffset=info.offset;first=false;}
                pcm.insert(pcm.end(),data,data+n);
            }
            const bool ended=(info.flags&AMEDIACODEC_BUFFER_FLAG_END_OF_STREAM)!=0;
            if(AMediaCodec_releaseOutputBuffer(codec.get(),static_cast<std::size_t>(index),false)!=AMEDIA_OK)return {};
            if(ended)break;
            moved=true;
        } else if(index==AMEDIACODEC_INFO_OUTPUT_FORMAT_CHANGED) {
            checked=false;
            moved=true;
        } else if(index!=AMEDIACODEC_INFO_TRY_AGAIN_LATER && index!=AMEDIACODEC_INFO_OUTPUT_BUFFERS_CHANGED) {
            return {};
        }
        if(moved)progressed=Clock::now();
        else if(Clock::now()-progressed>std::chrono::seconds(5))return {}; // wedged codec
    }
    if(pcm.empty())return {};
    return pcm;
}
}

std::optional<scene_render::PcmCue> decode_music_report(const bnd::Bytes& bytes,const MusicFrames& frames,
        std::size_t limit,const std::atomic<bool>* cancel,DecodeReport& report) {
    if(frames.offset>bytes.size() || frames.bytes>bytes.size()-frames.offset ||
       frames.bytes>maxEncoded || !frames.bytes || !frames.channels || frames.channels>2 ||
       (cancel && cancel->load()))return {};
    const std::size_t spf=frames.samplesPerFrame,align=2u*frames.channels;
    const auto encoded=std::uint64_t{frames.frames}*spf;
    if(encoded<=mfDelay || (encoded-mfDelay)*align>limit)return {};
    const auto target=static_cast<std::size_t>(encoded-mfDelay);
    // Some decoder might take only one frame per buffer: then the length is
    // far off and the second pass feeds them singly.
    for(const unsigned batch:{8u,1u}) {
        report={};
        report.framesPerInput=batch;
        auto pcm=run_codec(bytes.data()+frames.offset,frames.bytes,frames,limit,cancel,batch,report);
        if(cancel && cancel->load())return {};
        if(!pcm)continue;
        report.decodedFrames=pcm->size()/align;
        report.trimmed=(report.firstFrames+androidDelay)%spf==0;
        if(report.trimmed)pcm->insert(pcm->begin(),(androidDelay-mfDelay)*align,0);
        else if(report.firstFrames%spf==0 && pcm->size()>mfDelay*align)
            pcm->erase(pcm->begin(),pcm->begin()+mfDelay*align);
        const auto got=pcm->size()/align;
        if(got+2*spf<target || got>target+2*spf)continue;
        pcm->resize(target*align,0);
        const PcmInfo info{frames.channels,16,frames.rate,0,pcm->size(),target};
        return scene_render::PcmCue{std::move(*pcm),info};
    }
    return {};
}
std::optional<scene_render::PcmCue> decode_music(const bnd::Bytes& bytes,const MusicFrames& frames,
                                                 std::size_t limit,const std::atomic<bool>* cancel) {
    DecodeReport report;
    return decode_music_report(bytes,frames,limit,cancel,report);
}
}
#endif

#include "event_audio.hpp"
#include "music_decode.hpp"
#include "../rebuild_scene_render/animation_clock.hpp"
#include <cstring>
#include <stdexcept>
#include <utility>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <shlwapi.h>
#include <wrl/client.h>
#endif

namespace nfh::b84::audio {
namespace {
using scene_render::PcmCue;
using scene_render::MediaError;
constexpr std::size_t maxCache=32u<<20;
constexpr std::size_t maxJingle=8u<<20;
struct Family {const char* stem;unsigned count;};
// 438582..4385ca loads both a table and its extent before the 435810 call.
constexpr Family families[]={{"install",2},{"small",3},{"medium",3},{"big",3},
                             {"verybig",3},{"levelstart",1},{"applause",1}};
bool jingle_name(std::string_view name) noexcept {
    // Only explicit one-shots. Do not treat titles, background loops, paths
    // or symbolic event names as jingles, even if they are valid ZIP entries.
    constexpr std::string_view prefix="music/jingle_";
    if (name.size()<=prefix.size()+4 || name.size()>128 ||
        name.substr(0,prefix.size())!=prefix || name.substr(name.size()-4)!=".mp3") return false;
    for (char c : name.substr(prefix.size(),name.size()-prefix.size()-4)) {
        if (!(c>='a'&&c<='z') && !(c>='A'&&c<='Z') && !(c>='0'&&c<='9') && c!='_' && c!='-')
            return false;
    }
    return true;
}
#ifdef _WIN32
// Load the optional Media Foundation components only from the OS. A Windows
// N installation without the feature pack can still play normal WAV cues.
struct SystemLibrary {
    HMODULE handle;
    explicit SystemLibrary(const wchar_t* name) :
        handle(LoadLibraryExW(name,nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32)) {}
    SystemLibrary(const SystemLibrary&)=delete;
    SystemLibrary& operator=(const SystemLibrary&)=delete;
    ~SystemLibrary(){ if(handle) FreeLibrary(handle); }
    template<class Fn> Fn get(const char* name) const {
        return handle ? reinterpret_cast<Fn>(GetProcAddress(handle,name)) : nullptr;
    }
};
struct ComApartment {
    HRESULT result=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);
    ~ComApartment(){if(SUCCEEDED(result)) CoUninitialize();}
};
struct MfSession {
    decltype(&MFShutdown) stop;
    ~MfSession(){stop();}
};

#endif
} // namespace

#ifdef _WIN32
std::optional<scene_render::PcmCue> detail::decode_music(const bnd::Bytes& bytes,const MusicFrames& frames,
                                                         std::size_t limit,const std::atomic<bool>* cancel) {
    if (frames.offset>bytes.size() || frames.bytes>bytes.size()-frames.offset ||
        frames.bytes>maxJingle || !frames.bytes || (cancel && cancel->load())) return {};
    using Microsoft::WRL::ComPtr;
    ComApartment apartment;
    if (FAILED(apartment.result) && apartment.result!=RPC_E_CHANGED_MODE) return {};
    SystemLibrary plat(L"mfplat.dll"), readwrite(L"mfreadwrite.dll");
    auto start=plat.get<decltype(&MFStartup)>("MFStartup");
    auto stop=plat.get<decltype(&MFShutdown)>("MFShutdown");
    using WrapStream=HRESULT (WINAPI*)(IStream*,IMFByteStream**); // not declared by all MinGW SDKs
    auto stream=plat.get<WrapStream>("MFCreateMFByteStreamOnStream");
    auto type=plat.get<decltype(&MFCreateMediaType)>("MFCreateMediaType");
    auto source=readwrite.get<decltype(&MFCreateSourceReaderFromByteStream)>("MFCreateSourceReaderFromByteStream");
    if (!start || !stop || !stream || !type || !source || FAILED(start(MF_VERSION,MFSTARTUP_LITE))) return {};
    MfSession session{stop};
    ComPtr<IStream> memory;
    memory.Attach(SHCreateMemStream(bytes.data()+frames.offset,static_cast<UINT>(frames.bytes)));
    ComPtr<IMFByteStream> input;
    if (!memory || FAILED(stream(memory.Get(),&input))) return {};
    ComPtr<IMFAttributes> attrs;
    if (SUCCEEDED(input.As(&attrs))) attrs->SetString(MF_BYTESTREAM_CONTENT_TYPE,L"audio/mpeg");
    ComPtr<IMFSourceReader> reader;
    ComPtr<IMFMediaType> out,actual;
    constexpr DWORD audio=MF_SOURCE_READER_FIRST_AUDIO_STREAM;
    if (FAILED(source(input.Get(),nullptr,&reader)) ||
        FAILED(reader->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS,FALSE)) ||
        FAILED(reader->SetStreamSelection(audio,TRUE)) ||
        FAILED(type(&out)) ||
        FAILED(out->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Audio)) ||
        FAILED(out->SetGUID(MF_MT_SUBTYPE,MFAudioFormat_PCM)) ||
        FAILED(reader->SetCurrentMediaType(audio,nullptr,out.Get())) ||
        FAILED(reader->GetCurrentMediaType(audio,&actual))) return {};
    UINT32 rate=0,channels=0,bits=0,align=0;
    GUID subtype{};
    if (FAILED(actual->GetGUID(MF_MT_SUBTYPE,&subtype)) || !IsEqualGUID(subtype,MFAudioFormat_PCM) ||
        FAILED(actual->GetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND,&rate)) || rate!=frames.rate ||
        FAILED(actual->GetUINT32(MF_MT_AUDIO_NUM_CHANNELS,&channels)) || channels!=frames.channels ||
        FAILED(actual->GetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE,&bits)) || bits!=16 ||
        FAILED(actual->GetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT,&align)) || align!=channels*2) return {};
    bnd::Bytes pcm;
    // Keep a single contiguous allocation even for the longer background tracks.
    const auto estimate=std::uint64_t{frames.frames}*frames.samplesPerFrame*align;
    if (estimate<=limit) pcm.reserve(static_cast<std::size_t>(estimate));
    // No disk extraction, no URLs, no reinterpreting MP3 bytes as PCM.
    // The limit is a rejection threshold, not silent truncation.
    bool ended=false;
    const unsigned readLimit=cancel?65536:8192;
    for (unsigned i=0;i<readLimit && !ended;++i) {
        if (cancel && cancel->load()) return {};
        DWORD flags=0;
        ComPtr<IMFSample> sample;
        if (FAILED(reader->ReadSample(audio,0,nullptr,&flags,nullptr,&sample)) ||
            (flags&(MF_SOURCE_READERF_ERROR|MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED|
                    MF_SOURCE_READERF_NATIVEMEDIATYPECHANGED))) return {};
        ended=(flags & MF_SOURCE_READERF_ENDOFSTREAM)!=0;
        if (!sample) continue;
        ComPtr<IMFMediaBuffer> buffer;
        DWORD n=0;
        if (FAILED(sample->ConvertToContiguousBuffer(&buffer)) ||
            FAILED(buffer->GetCurrentLength(&n)) || n%align || n>limit-pcm.size()) return {};
        if (!n) continue;
        const auto offset=pcm.size();
        pcm.resize(offset+n);
        BYTE* data=nullptr;
        DWORD locked=0;
        if (FAILED(buffer->Lock(&data,nullptr,&locked))) return {};
        if (data && locked==n) std::memcpy(pcm.data()+offset,data,n);
        if (FAILED(buffer->Unlock()) || !data || locked!=n) return {};
    }
    if (!ended || pcm.empty()) return {};
    const PcmInfo info{frames.channels,16,rate,0,pcm.size(),pcm.size()/align};
    return PcmCue{std::move(pcm),info};
}
#endif

std::optional<MusicFrames> inspect_music(const bnd::Bytes& data) noexcept {
    if(data.size()<8 || data.size()>maxJingle) return {};
    std::size_t start=0,end=data.size();
    if (std::memcmp(data.data(),"ID3",3)==0) {
        if (end<10 || data[3]<2 || data[3]>4) return {};
        for (unsigned i=6;i<10;++i) {
            if (data[i]&128) return {};
            start=(start<<7)|data[i];
        }
        start+=10;
        if (data[3]==4 && (data[5]&16)) start+=10;
    }
    if (end>=128 && !std::memcmp(data.data()+end-128,"TAG",3)) end-=128;
    if (start>=end) return {};
    // The supplied high-quality archive prefixes its MPEG1 streams with
    // a 417-byte zero block. Do not search arbitrary junk for sync words.
    while (start<end && data[start]==0) ++start;
    MusicFrames result{start,end-start,0,0,0,0};
    for (auto pos=start;pos<end;) {
        if (end-pos<4 || data[pos]!=255 || (data[pos+1]&0xe6)!=0xe2) return {};
        const auto version=(data[pos+1]>>3)&3;
        const auto rateIndex=(data[pos+2]>>2)&3;
        const auto bitrateIndex=data[pos+2]>>4;
        if (version==1 || rateIndex==3 || !bitrateIndex || bitrateIndex==15) return {};
        constexpr unsigned rates[]={44100,48000,32000};
        constexpr unsigned full[]={0,32,40,48,56,64,80,96,112,128,160,192,224,256,320};
        constexpr unsigned low[]={0,8,16,24,32,40,48,56,64,80,96,112,128,144,160};
        const auto rate=rates[rateIndex]/(version==3?1u:version==2?2u:4u);
        const auto channels=(data[pos+3]>>6)==3?1u:2u;
        const auto samples=version==3?1152u:576u;
        if (result.frames && (result.rate!=rate || result.channels!=channels ||
                              result.samplesPerFrame!=samples)) return {};
        result.rate=rate;
        result.channels=static_cast<std::uint16_t>(channels);
        result.samplesPerFrame=static_cast<std::uint16_t>(samples);
        const auto length=(version==3?144000u*full[bitrateIndex]:72000u*low[bitrateIndex])/rate+
                          ((data[pos+2]>>1)&1);
        if (length>end-pos) return {};
        pos+=length;
        ++result.frames;
    }
    if (result.frames<2) return {};
    return result;
}

unsigned event_variants(std::uint32_t event) noexcept {
    return event<std::size(families) ? families[event].count : 0;
}
std::string event_member(std::uint32_t event,unsigned variant) {
    if (variant>=event_variants(event)) return {};
    const auto& family=families[event];
    return std::string("sfx/")+family.stem+(family.count==1?"":std::to_string(variant+1))+".wav";
}

void EventAudio::stopWarming() noexcept {
    stopWarm_=true;
    if(warmer_.joinable())warmer_.join();
    stopWarm_=false;
}
void EventAudio::warmJingles() {
#if defined(_WIN32) || defined(__ANDROID__)
    if(!sound_)return;
    std::vector<std::pair<std::string,bnd::Bytes>> packed;
    for(const auto* stem:{"success_normal","success_perfect","joke","caught","failed"}) {
        const auto name=std::string("music/jingle_")+stem+".mp3";
        try {
            const auto physical=sound_->media_member(name);
            if(!physical.empty())packed.emplace_back(name,sound_->read(physical));
        } catch(const std::runtime_error&) {} // resolve() reports it if played
    }
    if(packed.empty())return;
    warmer_=std::thread([this,packed=std::move(packed)]{
        for(const auto& [name,bytes]:packed) {
            try {
                const auto frames=inspect_music(bytes);
                if(!frames)continue;
                auto cue=detail::decode_music(bytes,*frames,maxJingle,&stopWarm_);
                if(!cue)continue;
                auto pcm=std::make_shared<const scene_render::PcmCue>(std::move(*cue));
                std::lock_guard<std::mutex> lock(warmGuard_);
                warm_[name]=std::move(pcm);
            } catch(const std::exception&) {}
        }
    });
#endif
}
void EventAudio::clearMedia() {
    stopWarming();
    warm_.clear();
    cache_.clear();
    registrations_.reset();
    badRegistration_=false;
    cachedBytes_=0;
}
void EventAudio::reset() {
    clearMedia();
    scene_.reset();
    next_=0;
    game_=sound_=nullptr;
}
std::string EventAudio::choose(std::optional<std::uint32_t> event,std::string_view music,std::uint32_t roll) {
    // Build 84 uses an explicit waveform for an invalid pointer context
    // (0x407d19), separate from the numbered World sounds. Do not admit
    // arbitrary path strings through the exact-jingle channel.
    if(!event) return (music=="sfx/illegal.wav" || jingle_name(music))?
        std::string(music):std::string{};
    const unsigned count=event_variants(*event);
    if (!music.empty() || !count) return {};
    // 419870: range(count) is the raw World +8c draw modulo count. The session
    // draws it when it posts the event; the player never advances the generator.
    return event_member(*event,roll%count);
}

EventHit EventAudio::resolve(const std::string& name) {
    if (const auto i=cache_.find(name); i!=cache_.end()) return i->second;
    EventHit hit;
    hit.member=name;
    if (name.empty()) hit.error=MediaError::invalid_reference;
    else if (!sound_) hit.error=MediaError::archive_unavailable;
    else if (jingle_name(name)) {
        try {
            const auto physical=sound_->media_member(name);
            if (physical.empty()) hit.error=MediaError::member_missing;
            else {
                const auto bytes=sound_->read(physical);
                hit.music=inspect_music(bytes);
#if defined(_WIN32) || defined(__ANDROID__)
                if (hit.music) {
                    {
                        std::lock_guard<std::mutex> lock(warmGuard_);
                        if (const auto i=warm_.find(name); i!=warm_.end()) hit.pcm=i->second;
                    }
                    if (hit.pcm) {}
                    else if (auto cue=detail::decode_music(bytes,*hit.music,maxJingle,nullptr))
                        hit.pcm=std::make_shared<const PcmCue>(std::move(*cue));
                }
#endif
                if (!hit.pcm) hit.error=MediaError::unsupported_payload;
            }
        } catch (const bnd::AmbiguousMediaMember&) { hit.error=MediaError::ambiguous_member; }
          catch (const std::runtime_error&) { hit.error=MediaError::bad_archive_payload; }
    } else {
        if (!registrations_ && !badRegistration_) {
            try {
                if (!game_->contains("generic/sfxdata.xml")) throw std::runtime_error("missing sound table");
                const auto xml=game_->read("generic/sfxdata.xml");
                registrations_=scene_render::parse_sound_filenames(std::string(xml.begin(),xml.end()));
            } catch (const std::runtime_error&) { badRegistration_=true; }
        }
        if (!registrations_) hit.error=MediaError::no_metadata;
        else {
            auto cue=scene_render::load_scene_cue(name,*registrations_,sound_);
            hit.error=cue.error;
            if (cue.cue && cue.cue->pcm.frames)
                hit.pcm=std::make_shared<const PcmCue>(std::move(*cue.cue));
            else if (cue.cue) hit.error=MediaError::unsupported_payload;
        }
    }
    if (hit.pcm) {
        if (hit.pcm->bytes.size()>maxCache-cachedBytes_) {
            hit.pcm.reset();
            hit.error=MediaError::unsupported_payload;
        } else cachedBytes_+=hit.pcm->bytes.size();
    }
    cache_.emplace(name,hit);
    return hit;
}
} // namespace nfh::b84::audio

// Android audio backend check.
//   test_android_audio SFXDATA.BND [--device]
// The mixer part is portable (no device, no data). On Android the program also
// decodes through AMediaCodec and, with --device, drives the real stream at
// gain zero.
#include "aaudio_mixer.hpp"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>
#ifdef __ANDROID__
#include "background_music.hpp"
#include "music_decode.hpp"
#include "scene_output.hpp"
#include "../rebuild_bnd/media_archives.hpp"
#include <dlfcn.h>
#endif

namespace {
using namespace nfh::b84::audio;
using detail::GainPcm;
using detail::MixVoice;
using detail::Mixer;
using nfh::b84::scene_render::PcmCue;
using namespace std::chrono_literals;
#define CHECK(test) do { if (!(test)) throw std::runtime_error("check failed: " #test); } while(false)

PcmCue constant(int left,int right,std::size_t frames,std::uint32_t rate=detail::mixRate) {
    nfh::bnd::Bytes bytes(frames*4);
    for(std::size_t i=0;i<bytes.size();i+=4) {
        bytes[i]=static_cast<std::uint8_t>(left);
        bytes[i+1]=static_cast<std::uint8_t>(static_cast<std::uint16_t>(left)>>8);
        bytes[i+2]=static_cast<std::uint8_t>(right);
        bytes[i+3]=static_cast<std::uint8_t>(static_cast<std::uint16_t>(right)>>8);
    }
    return PcmCue{std::move(bytes),{2,16,rate,0,frames*4,frames}};
}
void attach(Mixer& mixer,MixVoice& voice,GainPcm source,unsigned gain=10000) {
    CHECK(source.valid());
    voice.pcm={source,detail::mixRate,true};
    voice.gain=gain;
    mixer.add(voice);
}

void mixing() {
    Mixer mixer;
    std::vector<std::int16_t> out(2*1000,123);
    mixer.render(out.data(),1000);
    CHECK(std::all_of(out.begin(),out.end(),[](auto v){return v==0;}) && !mixer.active());

    const auto a=constant(1000,-1000,600),b=constant(2000,-2000,5000),c=constant(31000,-32000,5000);
    MixVoice va,vb,vc;
    attach(mixer,va,{&a});
    attach(mixer,vb,{&b},5000);
    CHECK(mixer.active());
    mixer.render(out.data(),100);
    CHECK(out[0]==2000 && out[1]==-2000 && out[199]==-2000);      // sum with gain
    attach(mixer,vc,{&c});
    mixer.render(out.data(),100);
    CHECK(out[0]==32767 && out[1]==-32768);                       // saturation
    vc.paused=true;
    vb.gain=0;
    mixer.render(out.data(),100);
    CHECK(out[0]==1000 && out[1]==-1000);
    CHECK(vc.cursor==100 && vb.cursor==300);                      // pause holds, mute advances
    vb.gain=10000;
    mixer.render(out.data(),400);                                 // va: 300 done, 300 left
    CHECK(out[2*299]==3000 && out[2*300]==2000 && va.ended && va.cursor==600);
    mixer.render(out.data(),10);
    CHECK(out[0]==2000 && va.cursor==600);
    mixer.failActive();
    CHECK(vb.ended && !vc.ended && !mixer.active());              // paused voices survive
    vc.paused=false;
    CHECK(mixer.active());
    mixer.remove(va);mixer.remove(vb);mixer.remove(vc);
    mixer.render(out.data(),10);
    CHECK(out[0]==0 && !mixer.active());

    // 22050 Hz mono resampled to the stream rate: exact length, then done.
    PcmCue mono{nfh::bnd::Bytes(2*22050),{1,16,22050,0,2*22050,22050}};
    for(std::size_t i=0;i<mono.bytes.size();i+=2){mono.bytes[i]=100;}
    MixVoice vm;
    attach(mixer,vm,{&mono});
    std::vector<std::int16_t> second(2*48000);
    mixer.render(second.data(),47999);
    CHECK(!vm.ended && second[0]==100 && second[1]==100 && second[2*47998]==100);
    mixer.render(second.data(),2);
    CHECK(vm.ended && vm.cursor==48000 && vm.pcm.sourceFrame(vm.cursor)==22050);
    mixer.remove(vm);

    // A loop never ends and plays its lead-in once.
    const auto loop=constant(10,10,4);
    const nfh::bnd::Bytes lead{90,0,90,0};
    MixVoice vl;
    attach(mixer,vl,{&loop,&lead,1,true});
    mixer.render(out.data(),1000);
    CHECK(out[0]==90 && out[2]==10 && out[2*999]==10 && !vl.ended && vl.cursor==1000);
    mixer.remove(vl);
    std::cout<<"MIX_OK sum=1 saturation=1 gain=1 pause=1 finish=1 resample=1 loop=1\n";
}

void stress() {
    Mixer mixer;
    std::atomic<bool> finished{false};
    std::exception_ptr failure;
    std::thread control([&]{
        try {
            std::vector<std::pair<std::unique_ptr<PcmCue>,std::unique_ptr<MixVoice>>> live;
            for(unsigned n=0;n<2000;++n) {
                auto cue=std::make_unique<PcmCue>(constant(3,-3,64+n%500));
                auto voice=std::make_unique<MixVoice>();
                attach(mixer,*voice,{cue.get(),nullptr,0,n%7==0});
                live.emplace_back(std::move(cue),std::move(voice));
                if(n%3==0)live.back().second->paused=true;
                while(live.size()>24) { // remove from the middle, then free at once
                    const auto at=live.begin()+static_cast<std::ptrdiff_t>((n*7)%live.size());
                    mixer.remove(*at->second);
                    live.erase(at);
                }
            }
            for(auto& entry:live)mixer.remove(*entry.second);
        } catch(...) {failure=std::current_exception();}
        finished=true;
    });
    std::vector<std::int16_t> out(2*960);
    std::size_t renders=0;
    while(!finished){mixer.render(out.data(),960);++renders;}
    control.join();
    if(failure)std::rethrow_exception(failure);
    mixer.render(out.data(),960);
    CHECK(std::all_of(out.begin(),out.end(),[](auto v){return v==0;}) && !mixer.active());
    std::cout<<"STRESS_OK voices=2000 renders="<<renders<<"\n";
}

#ifdef __ANDROID__
template<class Predicate> void waitFor(Predicate done,const char* what) {
    const auto deadline=std::chrono::steady_clock::now()+30s;
    while(!done()) {
        if(std::chrono::steady_clock::now()>deadline)throw std::runtime_error(std::string("timeout: ")+what);
        std::this_thread::sleep_for(2ms);
    }
}
double since(std::chrono::steady_clock::time_point from) {
    return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-from).count();
}

// A bare adb program has no binder threads, which the codec may need.
void binder_threads() {
    if(void* lib=dlopen("libbinder_ndk.so",RTLD_NOW)) {
        if(auto start=reinterpret_cast<void(*)()>(dlsym(lib,"ABinderProcess_startThreadPool")))start();
    }
}

void decoding(const nfh::bnd::Archive& sound) {
    for(const auto* name:{"music/titel.mp3","music/ingame2_normal.mp3","music/jingle_joke.mp3",
                          "music/jingle_levelstart.mp3"}) {
        const auto physical=sound.media_member(name);
        CHECK(!physical.empty());
        const auto bytes=sound.read(physical);
        const auto info=inspect_music(bytes);
        CHECK(info);
        detail::DecodeReport report;
        const auto began=std::chrono::steady_clock::now();
        const auto cue=detail::decode_music_report(bytes,*info,40u<<20,nullptr,report);
        const auto ms=since(began);
        std::cout<<name<<" first_buffer="<<report.firstFrames<<" offset="<<report.firstOffset
                 <<" codec_frames="<<report.decodedFrames<<" trimmed="<<report.trimmed
                 <<" per_input="<<report.framesPerInput<<'\n';
        CHECK(cue);
        std::size_t loud=0;
        const auto* p=cue->bytes.data();
        for(std::size_t i=0;i<cue->bytes.size();i+=2) {
            const int raw=p[i]+256*p[i+1];
            if(std::abs(raw<32768?raw:raw-65536)>1000){loud=i/2/cue->pcm.channels;break;}
        }
        std::cout<<name<<" frames="<<cue->pcm.frames<<" rate="<<cue->pcm.frames_per_second
                 <<" channels="<<cue->pcm.channels<<" seconds="
                 <<static_cast<double>(cue->pcm.frames)/cue->pcm.frames_per_second
                 <<" first_loud="<<loud<<" decode_ms="<<ms<<'\n';
        CHECK(cue->pcm.frames==info->frames*info->samplesPerFrame-528);
        // Alignment: the first loud frame Media Foundation gives for the same
        // member (the length above is forced, so only this can catch a shift).
        const bool low=info->rate==22050;
        const std::string member=name;
        const std::size_t windows=member=="music/titel.mp3"?(low?268:753):
            member=="music/ingame2_normal.mp3"?(low?450:950):
            member=="music/jingle_joke.mp3"?(low?482:3964):(low?6484:12489);
        std::cout<<name<<" first_loud_windows="<<windows<<'\n';
        CHECK(loud+64>=windows && loud<=windows+64);
        const auto encoded=std::size_t{info->frames}*info->samplesPerFrame;
        CHECK(report.decodedFrames+2u*info->samplesPerFrame>=encoded-528 &&
              report.decodedFrames<=encoded+2u*info->samplesPerFrame);
        CHECK(cue->pcm.frames_per_second==info->rate && cue->pcm.channels==info->channels);
        CHECK(cue->pcm.sample_bytes==cue->bytes.size() && cue->pcm.sample_bytes==cue->pcm.frames*2u*cue->pcm.channels);
        CHECK(!detail::decode_music(bytes,*info,1024,nullptr));
        std::atomic<bool> cancel{true};
        CHECK(!detail::decode_music(bytes,*info,40u<<20,&cancel));
    }
    std::cout<<"DECODE_OK\n";
}

void print_stream(const char* when) {
    const auto i=detail::AAudioOutput::get().info();
    std::cout<<"STREAM "<<when<<" open="<<i.open<<" running="<<i.running<<" rate="<<i.rate
             <<" channels="<<i.channels<<" burst="<<i.burst<<" buffer="<<i.bufferFrames
             <<" perf="<<i.performance<<" opens="<<i.opens<<" failures="<<i.failures
             <<" callback_frames="<<i.callbackFrames<<'\n';
}

void device(const nfh::bnd::Archive& sound) {
    auto& output=detail::AAudioOutput::get();
    const auto tone=std::make_shared<const PcmCue>(constant(1000,1000,detail::mixRate/2));
    {
        WaveVoice voice;
        voice.setGain(0);
        const auto began=std::chrono::steady_clock::now();
        CHECK(voice.play(tone));
        std::cout<<"play_returned_ms="<<since(began)<<'\n';
        waitFor([&]{return output.info().callbackFrames>0;},"first callback");
        std::cout<<"first_callback_ms="<<since(began)<<'\n';
        print_stream("playing");
        CHECK(voice.setPaused(true));
        waitFor([&]{return !output.info().running;},"idle stop");
        print_stream("paused");
        CHECK(!voice.done());
        const auto resumed=std::chrono::steady_clock::now();
        const auto before=output.info().callbackFrames;
        CHECK(voice.setPaused(false));
        waitFor([&]{return output.info().callbackFrames>before;},"restart");
        std::cout<<"restart_ms="<<since(resumed)<<'\n';
        waitFor([&]{return voice.done();},"voice end");
        CHECK(output.info().failures==0);
    }
    // Jingle warm-up, scene policy and the music sink, all silent.
    struct Request {std::uint32_t logicFrame;std::optional<std::uint32_t> event;std::string exactMusic;std::uint32_t roll=0;};
    EventAudio events;
    const auto hits=events.drain(1,std::vector<Request>{{1,{},"music/jingle_joke.mp3"}},sound,&sound,true);
    CHECK(hits.size()==1 && hits[0].pcm);
    BackgroundMusic bed;
    SceneOutput<WaveVoice> bus;
    bus.setLevels(bed,0,0,true);
    CHECK(bed.start(MusicTrack::normal,&sound,1,true));
    CHECK(bus.play(hits[0]));
    waitFor([&]{return bed.state()!=MusicState::loading;},"music decode");
    CHECK(bed.state()==MusicState::paused);
    waitFor([&]{bus.sync(bed,OutputMode::running);return bed.state()==MusicState::playing;},"jingle gate");
    std::this_thread::sleep_for(500ms);
    CHECK(bed.request({MusicTrack::fast,500u},&sound));
    waitFor([&]{return !bed.pending();},"crossfade");
    CHECK(bed.accepted(MusicTrack::fast) && bed.state()==MusicState::playing);
    std::this_thread::sleep_for(700ms);
    CHECK(bed.pause());
    waitFor([&]{return !output.info().running;},"music idle stop");
    print_stream("music paused");
    CHECK(bed.resume());
    waitFor([&]{return output.info().running;},"music restart");
    print_stream("music resumed");
    CHECK(bed.state()==MusicState::playing);
    bed.stop();
    waitFor([&]{return !output.info().running;},"final idle stop");
    print_stream("idle");
    output.shutdown();
    CHECK(!output.info().open);
    std::cout<<"DEVICE_OK gain=0; unplug/reconnect not exercised\n";
}
#endif
}

int main(int argc,char** argv) try {
    mixing();
    stress();
#ifdef __ANDROID__
    if(argc<2 || argc>3 || (argc==3 && std::string(argv[2])!="--device"))
        throw std::runtime_error("usage: test_android_audio SFXDATA.BND [--device]");
    binder_threads();
    auto sound=nfh::bnd::Archive::open(argv[1]);
    sound.index_media();
    decoding(sound);
    if(argc==3)device(sound);
#else
    (void)argc;(void)argv;
#endif
    return 0;
} catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}

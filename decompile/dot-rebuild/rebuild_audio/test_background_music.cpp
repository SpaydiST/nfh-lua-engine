#include "scene_output.hpp"
#include "music_blend.hpp"
#include "../rebuild_bnd/media_archives.hpp"
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <thread>

namespace {
using namespace nfh::b84::audio;
using namespace std::chrono_literals;
#define CHECK(test) do { if (!(test)) throw std::runtime_error("check failed: " #test); } while(false)

template<class Predicate> void waitFor(Predicate done) {
    const auto deadline=std::chrono::steady_clock::now()+30s;
    while (!done()) {
        CHECK(std::chrono::steady_clock::now()<deadline);
        std::this_thread::sleep_for(1ms);
    }
}
void waitReady(BackgroundMusic& bus,MusicState state) {
    waitFor([&]{return bus.state()!=MusicState::loading;});
    CHECK(bus.state()==state);
}

struct Probe final : MusicBackend {
    std::atomic<bool> entered{false},block{false};
    bool badDecode=false,badDevice=false,badPause=false;
    unsigned starts=0,stops=0,pauses=0,resumes=0,cancels=0;
    unsigned replacements=0,fade=0,gain=10000;
    void setGain(unsigned value) noexcept override {gain=value;}
    bool running=false,paused=false;
    bool lost=false;
    bool healthy() const noexcept override {return running && !lost;}
    std::optional<Cue> decode(const nfh::bnd::Bytes& data,const MusicFrames& frames,
                              const std::atomic<bool>& cancel) override {
        entered=true;
        while (block && !cancel) std::this_thread::sleep_for(1ms);
        if (cancel){++cancels;return {};}
        const auto inspect=inspect_music(data);
        if (!inspect || inspect->frames!=frames.frames || badDecode) return {};
        // Artificial stereo signal ONLY for testing policy and transitions.
        // Raw MPEG inspection and hardware decoding are separate assertions.
        constexpr std::size_t n=2048;
        nfh::bnd::Bytes bytes(n*4);
        for(std::size_t i=0;i<bytes.size();i+=4) {
            bytes[i]=255; bytes[i+1]=127; bytes[i+2]=0; bytes[i+3]=128;
        }
        return Cue{std::move(bytes),{2,16,frames.rate,0,n*4,n}};
    }
    bool loop(Cue&& cue,bool pause,std::uint32_t ms) override {
        if (badDevice) return false;
        const auto& b=cue.bytes;
        if (b.size()!=8192 || b[0] || b[1] || b[2] || b[3] || b.back() ||
            b[4096]+256*b[4097]!=32767 || b[4098]+256*b[4099]!=32768) return false;
        if(running)++replacements;
        fade=ms;
        ++starts;
        running=true;
        paused=pause;
        return true;
    }
    bool setPaused(bool pause) noexcept override {
        if (!running || badPause) return false;
        if (pause) ++pauses; else ++resumes;
        paused=pause;
        return true;
    }
    void stop() noexcept override {
        if (running) ++stops;
        paused=running=false;
    }
};

void world_policy() {
    using T=MusicTrack;
    WorldMusic w;
    CHECK(!w.poll(0));
    const auto first=w.poll(1);
    CHECK(first && first->track==T::normal && first->transitionMs==500);
    w.observeSneak(true);
    CHECK(!w.poll(13));
    CHECK(w.poll(14).value().track==T::slow);
    w.set(T::fast,0x101);
    w.observeSneak(false);
    CHECK(!w.poll(26));
    CHECK(w.poll(27).value().track==T::fast);
    CHECK(w.poll(40).value().track==T::fast); // sends again; output deduplicates
    w.set({},1u);
    CHECK(w.poll(53).value().track==T::normal);
    w.set({},0x100u);
    const auto stop=w.poll(66);
    CHECK(stop && !stop->track);
    w.set(T::normal,0);
    CHECK(w.poll(UINT32_MAX-5u) && !w.poll(6u) && w.poll(7u));
    std::cout<<"WORLD_MUSIC_OK frames=1,14,27 override=1 null=1 wrap=1\n";
}

void blend() {
    using detail::MusicBuffer;
    for(const unsigned rate:{22050u,44100u,48000u}){
        const auto make=[&](int left,int right){
            nfh::bnd::Bytes bytes(rate*4u);
            for(unsigned i=0;i<bytes.size();i+=4){
                bytes[i]=static_cast<std::uint8_t>(left);
                bytes[i+1]=static_cast<std::uint8_t>(static_cast<std::uint16_t>(left)>>8);
                bytes[i+2]=static_cast<std::uint8_t>(right);
                bytes[i+3]=static_cast<std::uint8_t>(static_cast<std::uint16_t>(right)>>8);
            }
            return MusicBuffer({std::move(bytes),{2,16,rate,0,rate*4u,rate}});
        };
        auto old=make(32767,-32768),next=make(-32768,32767);
        const auto position=rate*4u/5u;
        CHECK(next.follow(old,position,500));
        const auto n=rate/2u;
        CHECK(next.start==position && next.bridge.size()==n*4u);
        CHECK(next.sample(0,0)==32767 && next.sample(0,1)==-32768);
        CHECK(std::abs(next.sample(n/2,0))<5 && std::abs(next.sample(n/2,1))<5);
        CHECK(next.sample(n-1,0)==-32768 && next.sample(n-1,1)==32767);
        CHECK(next.sample(n,0)==-32768 && next.sample(n+rate,1)==32767);
        CHECK(next.loopStart()==(position+n-rate)*4u);
        auto rapid=make(1000,-1000);
        CHECK(!rapid.follow(next,0,0) && !rapid.follow(next,0,501));
        CHECK(rapid.follow(next,n/3,500));
        CHECK(rapid.sample(0,0)==next.sample(n/3,0));
        CHECK(rapid.sample(0,1)==next.sample(n/3,1));
        CHECK(old.sample(position,1)==-32768 && old.bridge.empty());
    }
    std::cout<<"PCM_BLEND_OK fade_ms=500 cursor=1 stereo=1 wrapped=1 interrupted=1\n";
}

void world_requests(const nfh::bnd::Archive* mounted) {
    using T=MusicTrack;
    auto probe=std::make_unique<Probe>();
    auto& p=*probe;
    BackgroundMusic bed(std::move(probe));
    const auto request=[&](T track,unsigned bank=1){return bed.request({track,500u},mounted,bank);};
    const auto settled=[&]{waitFor([&]{return !bed.pending();});};
    p.block=true;
    CHECK(request(T::normal));
    waitFor([&]{return p.entered.load();});
    CHECK(request(T::normal) && p.cancels==0);
    p.block=false;
    settled();
    CHECK(p.paused && p.starts==1 && bed.resume());
    CHECK(request(T::normal) && !bed.pending() && p.starts==1);
    p.entered=false;
    p.block=true;
    CHECK(request(T::slow));
    waitFor([&]{return p.entered.load();});
    CHECK(request(T::slow) && p.running && bed.pause() && p.paused);
    CHECK(request(T::normal) && !bed.pending() && p.cancels==1 && p.starts==1);
    p.block=false;
    CHECK(!bed.request({T::slow,500},nullptr) && bed.state()==MusicState::paused);
    p.badDecode=true;
    CHECK(request(T::slow));settled();
    CHECK(p.starts==1 && p.paused && p.running && bed.accepted(T::normal));
    p.badDecode=false;
    p.badDevice=true;
    CHECK(request(T::slow));settled();
    CHECK(p.starts==1 && p.paused && p.running && bed.accepted(T::normal));
    p.badDevice=false;
    CHECK(request(T::slow));settled();
    CHECK(p.starts==2 && p.paused && p.fade==500 && p.replacements==1 && bed.accepted(T::slow));
    CHECK(request(T::slow) && !bed.pending() && p.starts==2 && bed.resume());
    CHECK(request(T::slow,0));settled(); // different bank, different resolved file
    CHECK(p.starts==3 && p.replacements==2 && p.stops==0 && !p.paused && bed.accepted(T::slow,0));
    p.entered=false;p.block=true;
    CHECK(request(T::fast));waitFor([&]{return p.entered.load();});
    CHECK(bed.request({{},500},mounted));
    CHECK(!bed.pending() && !p.running && p.stops==1 && p.cancels==2);
    p.block=false;
    CHECK(request(T::normal));
    settled();
    CHECK(p.running && bed.resume());
    p.lost=true;
    CHECK(!bed.resume() && bed.state()==MusicState::output_error && !p.running);
    p.lost=false;
    CHECK(request(T::normal));
    settled();
    CHECK(bed.accepted(T::normal) && p.paused && bed.resume());
    bed.stop();
    std::cout<<"WORLD_REQUEST_OK repeat=1 cancellation=1 failure_retry=1 pause=1 stop=1 stream_loss_retry=1\n";
}

void mapping() {
    CHECK(music_member(MusicTrack::title,0)=="music/titel.mp3");
    CHECK(music_member(MusicTrack::menu,0)=="music/ingame2_slow.mp3");
    CHECK(music_member(MusicTrack::normal)=="music/ingame2_normal.mp3");
    CHECK(music_member(MusicTrack::normal,2)=="music/ingame1_normal.mp3");
    CHECK(music_member(MusicTrack::fast,2)=="music/ingame1_fast.mp3");
    CHECK(music_member(MusicTrack::fast,3)=="music/ingame2_fast.mp3");
    CHECK(music_member(MusicTrack::slow,0)=="music/ingame1_slow.mp3");
    CHECK(music_member(MusicTrack::slow,UINT32_MAX)=="music/ingame2_slow.mp3");
    CHECK(music_member(static_cast<MusicTrack>(100)).empty());
}

// Exercise the same SceneOutput used by HostWin32. Completion is controlled
// independently of elapsed time, world frames and the background decoder.
struct VoiceProbe {
    static inline VoiceProbe* last=nullptr;
    static inline bool reject=false;
    static inline unsigned active=0;
    bool started=false,ended=false,paused=false,badPause=false;
    unsigned gain=10000;
    void setGain(unsigned value) noexcept {gain=value;}
    bool play(const std::shared_ptr<const MusicBackend::Cue>& sample) {
        if(!sample || reject)return false;
        last=this;
        ++active;
        return started=true;
    }
    bool done() const {return ended;}
    bool setPaused(bool value) {
        if(badPause)return false;
        paused=value;
        return true;
    }
    ~VoiceProbe(){
        if(last==this)last=nullptr;
        if(started)--active;
    }
};

void gain_samples(const MusicBackend::Cue& wave) {
    using detail::GainLevels;
    using detail::GainPcm;
    const auto levels=GainLevels::from(96,64,false);
    CHECK(levels.effects==9600 && levels.music==6144);
    CHECK(GainLevels::from(120,101,false).music==10000);
    CHECK(GainLevels::from(-1,50,false).effects==0);
    CHECK(GainLevels::from(42,99,true).music==0);
    CHECK(GainLevels::from(42,99,true).effects==4200);
    // Real release WAV: never treat RIFF headers as samples; source remains
    // byte-identical across full gain, silent and half-scale submissions.
    const auto& p=wave.pcm;
    CHECK(p.bits==16 && p.sample_offset && p.frames>0);
    const auto original=wave.bytes;
    GainPcm oneShot{&wave};
    nfh::bnd::Bytes out(p.sample_bytes+oneShot.stride());
    CHECK(oneShot.render(0,out.data(),out.size(),10000)==p.frames);
    CHECK(std::equal(out.begin(),out.begin()+p.sample_bytes,wave.bytes.begin()+p.sample_offset));
    CHECK(oneShot.render(p.frames,out.data(),out.size(),10000)==0);
    CHECK(oneShot.render(0,out.data(),out.size(),0)==p.frames);
    CHECK(std::all_of(out.begin(),out.end(),[](auto v){return v==0;}));
    CHECK(oneShot.render(0,out.data(),out.size(),5000)==p.frames);
    const auto read=[](const auto* data){
        const int u=data[0]+256*data[1];return u<32768?u:u-65536;
    };
    bool nonzero=false;
    for(std::size_t n=0;n<p.sample_bytes;n+=2){
        const int actual=read(out.data()+n);
        CHECK(actual==read(wave.bytes.data()+p.sample_offset+n)/2);
        nonzero|=actual!=0;
    }
    CHECK(nonzero && original==wave.bytes);
    MusicBackend::Cue u8{{0,127,128,255},{1,8,22050,0,4,4}};
    GainPcm eight{&u8};
    CHECK(eight.render(0,out.data(),4,0)==4);
    CHECK(std::all_of(out.begin(),out.begin()+4,[](auto x){return x==128;}));
    CHECK(eight.render(0,out.data(),4,5000)==4);
    CHECK(out[0]==64 && out[1]==128 && out[2]==128 && out[3]==191);
    // Render through a crossfade, across a physical loop and through mute.
    // The sample after unmute must be the current one, not the pre-mute one.
    MusicBackend::Cue loop{{1,0,2,0,3,0,4,0},{1,16,44100,0,8,4}};
    nfh::bnd::Bytes bridge{90,0,80,0};
    GainPcm song{&loop,&bridge,1,true};
    CHECK(song.render(0,out.data(),6,10000)==3);
    CHECK(out[0]==90 && out[2]==80 && out[4]==4);
    CHECK(song.render(3,out.data(),4,0)==2 && out[0]==0 && out[2]==0);
    CHECK(song.render(5,out.data(),6,10000)==3 && out[0]==3 && out[2]==4 && out[4]==1);
    loop.pcm.frames=5;
    CHECK(!song.valid() && !song.render(0,out.data(),4,10000));
    std::cout<<"GAIN_PCM_OK frames="<<p.frames<<" unsigned8=1 muted_advance=1 shared_unchanged=1\n";
}

void jingle_gate(const std::filesystem::path& data,const nfh::bnd::Archive* mounted) {
    using Mode=OutputMode;
    using Track=MusicTrack;
    const auto game=nfh::bnd::Archive::open(data/"gamedata.bnd");
    struct Request {std::uint32_t logicFrame;std::optional<std::uint32_t> event;std::string exactMusic;std::uint32_t roll=0;};
    const Request journal[]={{0,{},"music/jingle_levelstart.mp3"},{1,5u,{}},
                             {500,{},"music/jingle_joke.mp3"}};
    EventAudio events;
    auto hits=events.drain(42,std::vector<Request>(std::begin(journal),std::end(journal)),game,mounted,true);
    CHECK(hits.size()==3 && hits[0].music && hits[1].pcm && !hits[1].music && hits[2].music);
    gain_samples(*hits[1].pcm);
    // The test double only checks submission/control, never sample content.
    // Windows codec acceptance is tested separately by test_event_audio.cpp.
    auto metadataOnly=hits[0];metadataOnly.pcm.reset();
    if(!hits[0].pcm)hits[0].pcm=hits[1].pcm;
    if(!hits[2].pcm)hits[2].pcm=hits[1].pcm;
    auto probe=std::make_unique<Probe>();
    auto& p=*probe;
    BackgroundMusic bed(std::move(probe));
    SceneOutput<VoiceProbe> bus;
    const auto sync=[&](Mode mode){bus.sync(bed,mode);};
    p.block=true;
    CHECK(bed.start(Track::normal,mounted,1,true));
    waitFor([&]{return p.entered.load();});
    sync(Mode::awaitingFirstTick);
    bus.setLevels(bed,96,64,false);
    CHECK(p.gain==6144);
    CHECK(bus.play(hits[0]));
    auto* intro=VoiceProbe::last;
    CHECK(intro && !intro->paused && intro->gain==6144);
    sync(Mode::running);
    p.block=false;
    waitReady(bed,MusicState::paused);
    for(unsigned n=0;n<8;++n) CHECK(bus.play(hits[1]));
    CHECK(!bus.play(hits[1]));
    auto* effect=VoiceProbe::last;
    CHECK(effect && effect->gain==9600);
    bus.setLevels(bed,96,64,true);
    CHECK(!p.gain && !intro->gain && !intro->paused && effect->gain==9600);
    bus.setLevels(bed,0,64,false); // Master mute supplies a zero master.
    CHECK(!p.gain && !intro->gain && !intro->paused && !effect->gain && !effect->paused);
    bus.setLevels(bed,25,40,false);
    CHECK(p.gain==1000 && intro->gain==1000 && effect->gain==2500);
    bus.setLevels(bed,96,64,false);
    for(int n=0;n<1000;++n)sync(Mode::running);
    CHECK(p.paused && p.resumes==0 && VoiceProbe::active==9);
    sync(Mode::suspended);
    CHECK(intro->paused && VoiceProbe::active==1);
    sync(Mode::running);
    CHECK(!intro->paused && p.paused && p.resumes==0);
    intro->ended=true;
    sync(Mode::running);sync(Mode::running);
    CHECK(!VoiceProbe::active && p.resumes==1 && p.starts==1 && !p.paused);

    bus.setLevels(bed,96,64,true);
    sync(Mode::running);
    CHECK(!p.gain && !p.paused && p.starts==1 && p.resumes==1 && !p.pauses);
    bus.setLevels(bed,96,64,false);
    CHECK(p.gain==6144 && !p.paused && p.starts==1 && p.resumes==1 && !p.pauses);
    std::cout<<"GAIN_BUS_OK master=96 music=64 live_jingle=1 independent_mutes_no_pause=1\n";

    // Failure to obtain a sample/device does not stop or strand music.
    CHECK(!bus.play(metadataOnly));
    VoiceProbe::reject=true;
    CHECK(!bus.play(hits[0]));
    sync(Mode::running);
    CHECK(!p.paused && p.pauses==0);
    VoiceProbe::reject=false;
    CHECK(bus.play(hits[2]));
    sync(Mode::running);
    CHECK(p.paused && p.pauses==1);
    VoiceProbe::reject=true;
    CHECK(!bus.play(hits[0]) && VoiceProbe::active==1);
    VoiceProbe::reject=false;
    CHECK(bus.play(hits[0]) && VoiceProbe::active==1);
    sync(Mode::suspended);
    VoiceProbe::last->badPause=true;
    sync(Mode::running);
    CHECK(!VoiceProbe::active && p.resumes==2 && !p.paused);

    CHECK(bus.play(hits[2]));sync(Mode::running);
    sync(Mode::muted);
    CHECK(!VoiceProbe::active && p.paused);
    sync(Mode::running);
    CHECK(!VoiceProbe::active && !p.paused && p.starts==1);
    CHECK(bus.play(hits[2]));sync(Mode::running);
    VoiceProbe::last->ended=true;
    sync(Mode::suspended);
    CHECK(!VoiceProbe::active && p.paused);
    sync(Mode::running);
    CHECK(!p.paused);

    // A restart drops any outstanding voice. A fast-completing intro must
    // also release a background that has not finished decoding yet.
    CHECK(bus.play(hits[0]));sync(Mode::running);
    bus.stop();bed.stop();
    CHECK(!VoiceProbe::active && !p.running);
    p.entered=false;p.block=true;
    CHECK(bed.start(Track::normal,mounted,1,true));
    waitFor([&]{return p.entered.load();});
    CHECK(bus.play(hits[0]));sync(Mode::running);
    VoiceProbe::last->ended=true;
    sync(Mode::running);
    p.block=false;
    waitReady(bed,MusicState::playing);
    CHECK(!VoiceProbe::active && p.starts==2 && !p.paused);
    CHECK(bed.start(Track::normal,mounted,1,true));
    waitReady(bed,MusicState::paused);
    sync(Mode::awaitingFirstTick);
    CHECK(!bus.play(metadataOnly));
    sync(Mode::running);
    CHECK(!p.paused && bed.state()==MusicState::playing);
    std::cout<<"JINGLE_GATE_OK held=1 late_decode=1 pause_resume=1 muted=1 failed=1 restart=1\n";
}

void exercise(const std::filesystem::path& data,const std::filesystem::path& sound,
              const nfh::bnd::Archive* mounted) {
    auto probe=std::make_unique<Probe>();
    auto& p=*probe;
    BackgroundMusic bus(std::move(probe));
    CHECK(!bus.pause() && !bus.resume());
    p.block=true;
    CHECK(bus.start(MusicTrack::title,data,sound));
    waitFor([&]{return p.entered.load();});
    CHECK(bus.state()==MusicState::loading && bus.pause());
    p.block=false;
    waitReady(bus,MusicState::paused);
    CHECK(p.running && p.paused && p.starts==1 && p.pauses==0);
    CHECK(bus.resume() && bus.resume() && !p.paused && p.resumes==1);
    CHECK(bus.pause() && bus.pause() && p.pauses==1 && p.starts==1 && p.stops==0);
    CHECK(bus.start(MusicTrack::menu,mounted,1,true));
    waitReady(bus,MusicState::paused);
    CHECK(p.starts==2 && p.stops==1 && p.paused);
    CHECK(bus.resume() && p.resumes==2 && bus.state()==MusicState::playing);
    for (unsigned bank=0;bank<2;++bank) {
        for (auto track:{MusicTrack::normal,MusicTrack::fast,MusicTrack::slow}) {
            CHECK(bus.start(track,mounted,bank));
            waitReady(bus,MusicState::playing);
            CHECK(p.starts==p.stops+1);
        }
    }
    CHECK(p.starts==8 && p.stops==7);
    CHECK(!bus.start(MusicTrack::title,nullptr));
    CHECK(bus.state()==MusicState::missing_archive && !p.running && p.stops==8);
    // A canceled decode cannot publish an old voice into the new scene.
    p.entered=false;
    p.block=true;
    CHECK(bus.start(MusicTrack::normal,mounted));
    waitFor([&]{return p.entered.load();});
    CHECK(bus.pause() && bus.resume());
    bus.stop();
    CHECK(p.starts==8 && p.cancels==1 && bus.state()==MusicState::stopped);
    p.block=false;
    p.badDecode=true;
    CHECK(bus.start(MusicTrack::menu,mounted));
    waitReady(bus,MusicState::decoder_error);
    p.badDecode=false;
    p.badDevice=true;
    CHECK(bus.start(MusicTrack::title,mounted));
    waitReady(bus,MusicState::output_error);
    p.badDevice=false;
    CHECK(bus.start(MusicTrack::normal,mounted));
    waitReady(bus,MusicState::playing);
    p.badPause=true;
    CHECK(!bus.pause() && !p.running && bus.state()==MusicState::output_error);
    bus.stop();
    bus.stop();
    CHECK(p.stops==p.starts && bus.state()==MusicState::stopped);
}

void hardware(const std::filesystem::path& data,const nfh::bnd::Archive* mounted) {
    BackgroundMusic device;
#ifdef _WIN32
    const auto game=nfh::bnd::Archive::open(data/"gamedata.bnd");
    struct Request {std::uint32_t logicFrame;std::optional<std::uint32_t> event;std::string exactMusic;std::uint32_t roll=0;};
    EventAudio events;
    const auto hits=events.drain(42,std::vector<Request>{{1,5u,{}}},game,mounted,true);
    CHECK(hits.size()==1 && hits[0].pcm);
    auto wav=std::make_shared<MusicBackend::Cue>(*hits[0].pcm);
    auto& p=wav->pcm;
    const auto stride=p.channels*(p.bits/8u);
    p.frames=std::min<std::size_t>(p.frames,p.frames_per_second/2u);
    p.sample_bytes=p.frames*stride;
    wav->bytes.resize(p.sample_offset+p.sample_bytes);
    WaveVoice effect;
    CHECK(effect.play(std::move(wav)));
    std::this_thread::sleep_for(100ms);
    CHECK(effect.setPaused(true));
    effect.setGain(0);
    CHECK(effect.setPaused(false));
    std::this_thread::sleep_for(100ms);
    effect.setGain(10000);
    waitFor([&]{return effect.done();});
    std::cout<<"WinMM completed a real WAV through pause and live gain; audibility not measured\n";
    for(auto track:{MusicTrack::title,MusicTrack::menu,MusicTrack::normal,MusicTrack::fast,MusicTrack::slow}) {
        for(unsigned bank=0;bank<2;++bank) {
            if(bank && (track==MusicTrack::title || track==MusicTrack::menu)) continue;
            CHECK(device.start(track,mounted,bank,true));
            waitReady(device,MusicState::paused);
            CHECK(device.resume() && device.state()==MusicState::playing);
            std::this_thread::sleep_for(300ms);
            CHECK(device.pause() && device.state()==MusicState::paused);
            device.setGain(0);
            CHECK(device.resume());
            device.setGain(6144);
        }
    }
    CHECK(device.request({MusicTrack::normal,500u},mounted));
    waitFor([&]{return !device.pending();});
    CHECK(device.accepted(MusicTrack::normal));
    CHECK(device.state()==MusicState::playing && device.pause() && device.resume());
    std::this_thread::sleep_for(600ms);
    device.stop();
    CHECK(device.state()==MusicState::stopped);
    std::cout<<"WinMM accepted seven streams and menu; audibility not measured\n";
#else
    (void)data;
    CHECK(!device.start(MusicTrack::title,mounted));
    CHECK(device.state()==MusicState::unavailable);
    throw std::runtime_error("device acceptance requires Windows");
#endif
}
}

int main(int argc,char** argv) try {
    if (argc<3 || argc>4) throw std::runtime_error("usage: test_background_music DATA SOUND [device|broken]");
    const auto source=nfh::bnd::open_media(nfh::bnd::MediaRole::sound,argv[1],argv[2]);
    CHECK(source.get());
    mapping();
    if(argc==4 && std::string(argv[3])=="broken") {
        BackgroundMusic bus(std::make_unique<Probe>());
        CHECK(!bus.start(MusicTrack::title,source.get()) && bus.state()==MusicState::ambiguous_track);
        CHECK(!bus.start(MusicTrack::normal,source.get()) && bus.state()==MusicState::invalid_track);
        CHECK(!bus.start(MusicTrack::menu,source.get()) && bus.state()==MusicState::missing_track);
        std::cout<<"Background: conflict, damage and absence rejected\n";
        return 0;
    }
    world_policy();blend();world_requests(source.get());
    exercise(argv[1],argv[2],source.get());
    jingle_gate(argv[1],source.get());
    std::cout<<"Background: 7 distinct frame chains, transition/pause/cancel/error tests with probe passed\n";
    if (argc==4) {
        CHECK(std::string(argv[3])=="device");
        hardware(argv[1],source.get());
    }
    return 0;
} catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}

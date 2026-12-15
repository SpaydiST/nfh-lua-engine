#include "scene_output.hpp"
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
    bool running=false,paused=false;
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
    bool loop(Cue&& cue,bool pause) override {
        if (badDevice || running) return false;
        const auto& b=cue.bytes;
        if (b.size()!=8192 || b[0] || b[1] || b[2] || b[3] || b.back() ||
            b[4096]+256*b[4097]!=10922 || b[4098]+256*b[4099]!=65536-10922) return false;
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

void jingle_gate(const std::filesystem::path& data,const nfh::bnd::Archive* mounted) {
    using Mode=OutputMode;
    using Track=MusicTrack;
    const auto game=nfh::bnd::Archive::open(data/"gamedata.bnd");
    struct Request {std::uint32_t logicFrame;std::optional<std::uint32_t> event;std::string exactMusic;};
    const Request journal[]={{0,{},"music/jingle_levelstart.mp3"},{1,5u,{}},
                             {500,{},"music/jingle_joke.mp3"}};
    EventAudio events;
    auto hits=events.drain(42,std::vector<Request>(std::begin(journal),std::end(journal)),game,mounted,true);
    CHECK(hits.size()==3 && hits[0].music && hits[1].pcm && !hits[1].music && hits[2].music);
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
    CHECK(bus.play(hits[0]));
    auto* intro=VoiceProbe::last;
    CHECK(intro && !intro->paused);
    sync(Mode::running);
    p.block=false;
    waitReady(bed,MusicState::paused);
    for(unsigned n=0;n<8;++n) CHECK(bus.play(hits[1]));
    CHECK(!bus.play(hits[1]));
    for(int n=0;n<1000;++n)sync(Mode::running);
    CHECK(p.paused && p.resumes==0 && VoiceProbe::active==9);
    sync(Mode::suspended);
    CHECK(intro->paused && VoiceProbe::active==1);
    sync(Mode::running);
    CHECK(!intro->paused && p.paused && p.resumes==0);
    intro->ended=true;
    sync(Mode::running);sync(Mode::running);
    CHECK(!VoiceProbe::active && p.resumes==1 && p.starts==1 && !p.paused);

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

void hardware(const nfh::bnd::Archive* mounted) {
    BackgroundMusic device;
#ifdef _WIN32
    for(auto track:{MusicTrack::title,MusicTrack::menu,MusicTrack::normal,MusicTrack::fast,MusicTrack::slow}) {
        for(unsigned bank=0;bank<2;++bank) {
            if(bank && (track==MusicTrack::title || track==MusicTrack::menu)) continue;
            CHECK(device.start(track,mounted,bank,true));
            waitReady(device,MusicState::paused);
            CHECK(device.resume() && device.state()==MusicState::playing);
            std::this_thread::sleep_for(300ms);
            CHECK(device.pause() && device.state()==MusicState::paused);
            CHECK(device.resume());
        }
    }
    device.stop();
    CHECK(device.state()==MusicState::stopped);
    std::cout<<"WinMM accepted seven streams and menu; audibility not measured\n";
#else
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
    exercise(argv[1],argv[2],source.get());
    jingle_gate(argv[1],source.get());
    std::cout<<"Background: 7 distinct frame chains, transition/pause/cancel/error tests with probe passed\n";
    if (argc==4) {
        CHECK(std::string(argv[3])=="device");
        hardware(source.get());
    }
    return 0;
} catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}

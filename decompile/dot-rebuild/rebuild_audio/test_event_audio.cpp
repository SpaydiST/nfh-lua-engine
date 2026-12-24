#include "event_audio.hpp"
#include "../rebuild_host/run_session.hpp"
#include "../rebuild_bnd/media_archives.hpp"
#include <iostream>
#include <stdexcept>

namespace {
using namespace nfh::b84::audio;
using nfh::b84::scene_render::MediaError;
using Journal=std::vector<nfh::rebuild::SceneSoundRequest>;
using Archive=nfh::bnd::Archive;
#define CHECK(test) do { if (!(test)) throw std::runtime_error("check failed: " #test); } while(false)

void journal_test(const Archive& game, const Archive& sound) {
    constexpr unsigned counts[]={2,3,3,3,3,1,1};
    EventAudio audio;
    Journal journal;
    CHECK(event_variants(7)==0 && event_member(UINT32_MAX,0).empty());
    for (unsigned id=0;id<7;++id) {
        CHECK(event_variants(id)==counts[id] && event_member(id,counts[id]).empty());
        for (unsigned v=0;v<counts[id];++v) journal.push_back({id+100,id,{},counts[id]*7+v});
    }
    const auto all=audio.drain(9,journal,game,&sound,true);
    CHECK(all.size()==16);
    for (unsigned id=0,i=0;id<7;++id) {
        for (unsigned v=0;v<counts[id];++v,++i) {
            const auto& hit=all[i];
            CHECK(hit.error==MediaError::none && hit.pcm && !hit.music);
            CHECK(hit.logicFrame==id+100 && hit.member==event_member(id,v));
            CHECK(hit.pcm->pcm.frames && hit.pcm->bytes==sound.read(sound.media_member(hit.member)));
        }
    }
    CHECK(all.front().member=="sfx/install1.wav" && all.back().member=="sfx/applause.wav");
    CHECK(audio.drain(9,journal,game,&sound,true).empty());
    journal.push_back({UINT32_MAX,0u,{}});
    CHECK(audio.drain(9,journal,game,&sound,true).at(0).pcm==all.front().pcm);
    journal.push_back({0,0u,{}});
    CHECK(audio.drain(9,journal,game,&sound,false).empty());
    CHECK(audio.drain(9,journal,game,&sound,true).empty());
    journal.push_back({1,0u,{}});
    CHECK(audio.drain(9,journal,game,&sound,true).at(0).member=="sfx/install1.wav");

    // Same-frame event and jingle preserve producer order. Picking a scene
    // with an equally long journal must not suppress or leak requests.
    Journal pair{{103,3u,{}},{103,{},"music/jingle_joke.mp3"}};
    const auto reaction=audio.drain(10,pair,game,&sound,true);
    CHECK(reaction.size()==2 && reaction[0].logicFrame==reaction[1].logicFrame);
    CHECK(reaction[0].member=="sfx/big1.wav" && reaction[0].pcm);
    CHECK(reaction[1].member=="music/jingle_joke.mp3" && reaction[1].music);
    CHECK(audio.drain(11,pair,game,&sound,true).size()==2);
    CHECK(audio.drain(11,pair,game,nullptr,true).empty());
    pair.push_back({104,6u,{}});
    CHECK(audio.drain(11,pair,game,nullptr,true).at(0).error==MediaError::archive_unavailable);
    pair.push_back({105,5u,{}});
    const auto remount=audio.drain(11,pair,game,&sound,true);
    CHECK(remount.size()==1 && remount[0].member=="sfx/levelstart.wav" && remount[0].pcm);
    Journal invalid{{0,7u,{}},{0,1u,"music/jingle_joke.mp3"},{0,{},{}},
                    {0,{},"music/jingle_../joke.mp3"},{0,{},"music/titel.mp3"}};
    for (const auto& hit:audio.drain(12,invalid,game,&sound,true))
        CHECK(hit.error==MediaError::invalid_reference && !hit.pcm && !hit.music);
    Journal absent{{1,{},"music/jingle_not_here.mp3"}};
    CHECK(audio.drain(13,absent,game,&sound,true).at(0).error==MediaError::member_missing);
    CHECK(audio.drain(14,pair,sound,&sound,true).at(0).error==MediaError::no_metadata);

    Journal pointer{{105,{},"sfx/illegal.wav"},{105,{},"sfx/levelstart.wav"}};
    const auto rejected=audio.drain(15,pointer,game,&sound,true);
    CHECK(rejected.size()==2 && rejected[0].member=="sfx/illegal.wav");
    CHECK(rejected[0].logicFrame==105 && rejected[0].pcm && !rejected[0].music &&
          rejected[0].pcm->bytes==sound.read(sound.media_member("sfx/illegal.wav")));
    CHECK(rejected[1].error==MediaError::invalid_reference && !rejected[1].pcm);
    CHECK(audio.drain(15,pointer,game,&sound,true).empty());
    pointer.push_back({106,{},"sfx/illegal.wav"});
    CHECK(audio.drain(15,pointer,game,&sound,false).empty());
    CHECK(audio.drain(15,pointer,game,&sound,true).empty());
}

void music_test(const Archive& game, const Archive& sound) {
    std::size_t tracks=0;
    Journal jingles;
    for (const auto& physical:sound.names()) {
        std::string name=physical;
        for (auto& ch:name) {
            if (ch=='\\') ch='/';
            else if (ch>='A' && ch<='Z') ch=static_cast<char>(ch+'a'-'A');
        }
        if (name.substr(0,6)!="music/" || name.substr(name.size()-4)!=".mp3") continue;
        CHECK(sound.media_member(physical)==physical && sound.media_member(name)==physical);
        auto raw=sound.read(physical);
        const auto info=inspect_music(raw);
        CHECK(info && info->channels==2 && (info->rate==22050 || info->rate==44100));
        CHECK(info->frames && info->offset+info->bytes<=raw.size());
        ++tracks;
        if (name.substr(0,13)=="music/jingle_") jingles.push_back({42,{},name});
        if (name=="music/jingle_joke.mp3") {
            if(info->rate==22050) CHECK(info->frames==96 && info->samplesPerFrame==576);
            else CHECK(info->frames==141 && info->samplesPerFrame==1152 && info->offset==417);
            raw.resize(info->offset+info->bytes-1);
            CHECK(!inspect_music(raw));
        }
    }
    CHECK(tracks==13 && jingles.size()==6);
    EventAudio audio;
    const auto results=audio.drain(1,jingles,game,&sound,true);
    CHECK(results.size()==6);
    for(const auto& hit:results) {
        CHECK(hit.music && hit.logicFrame==42);
#if defined(_WIN32) || defined(__ANDROID__)
        // This is a real decoder acceptance check, not a codec-presence test.
        CHECK(hit.pcm && hit.error==MediaError::none);
        CHECK(hit.pcm->pcm.frames_per_second==hit.music->rate);
        CHECK(hit.pcm->pcm.frames>0 && hit.pcm->pcm.sample_bytes==hit.pcm->bytes.size());
#else
        CHECK(!hit.pcm && hit.error==MediaError::unsupported_payload);
#endif
    }
    CHECK(!inspect_music({}) && !inspect_music(nfh::bnd::Bytes(1024,0)));
    CHECK(!inspect_music({'I','D','3',3,0,0,255,42,3,9}));
    CHECK(!inspect_music({'I','D','3',3,0,0,127,127,127,127}));
    CHECK(!inspect_music({255,251,144,96,0,0,0,0}));
}

void broken_test(const Archive& game,const Archive& sound) {
    EventAudio audio;
    Journal journal{{21,5u,{}},{21,6u,{}},{21,0u,{}},{21,1u,{}},{21,2u,{}},
                    {21,{},"music/jingle_joke.mp3"},{21,{},"music/jingle_caught.mp3"}};
    const auto r=audio.drain(1,journal,game,&sound,true);
    CHECK(r.size()==7);
    CHECK(r[0].pcm && r[0].member=="sfx/levelstart.wav");
    CHECK(!r[1].pcm && r[1].error==MediaError::ambiguous_member);
    CHECK(!r[2].pcm && r[2].error==MediaError::unsupported_payload);
    CHECK(!r[3].pcm && r[3].error==MediaError::member_missing);
    CHECK(r[4].pcm && r[4].member=="sfx/medium1.wav");
    CHECK(!r[5].pcm && !r[5].music && r[5].error==MediaError::unsupported_payload);
    CHECK(!r[6].pcm && !r[6].music && r[6].error==MediaError::ambiguous_member);
}
}

int main(int argc,char** argv) try {
    if (argc<3 || argc>4) throw std::runtime_error("usage: test_event_audio DATA SOUND [broken]");
    const auto game=Archive::open(std::filesystem::path(argv[1])/"gamedata.bnd");
    const auto src=nfh::bnd::open_media(nfh::bnd::MediaRole::sound,argv[1],argv[2]);
    CHECK(src.get());
    if (argc==4 && std::string(argv[3])=="broken") {
        broken_test(game,*src.get());
        std::cout<<"Event audio: 7 replacement-pack checks passed\n";
    } else {
        journal_test(game,*src.get());
        music_test(game,*src.get());
        std::cout<<"Event audio: 7 events, 16 PCM choices, 13 MP3 frame chains, 6 queued jingles; "
#if defined(_WIN32) || defined(__ANDROID__)
#ifdef _WIN32
                    "Media Foundation"
#else
                    "AMediaCodec"
#endif
                    " decoded six; no hardware playback test.\n";
#else
                    "metadata only for MP3 (non-Windows).\n";
#endif
    }
    return 0;
} catch(const std::exception& e) {std::cerr<<e.what()<<'\n';return 1;}

#include "animation_clock.hpp"
#include "scene_media.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <string>

using namespace nfh::b84::scene_render;
namespace a=nfh84::assets;
namespace d=nfh::b84::tga;
namespace bnd=nfh::bnd;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#x); std::abort(); } } while(false)

static void exhaustive() {
    // Independent one-advance table: for any signed input the first frame
    // is the request only if it is in range. Check all cursor crossings and
    // explicit non-advancing renders, including one-frame loops.
    for (unsigned count=0;count<=14;++count) for (bool loop : {false,true}) {
        std::string xml="<all_objects><object name='g'><animation name='x' type='";
        xml+=loop?"loop'>":"oneshot'>";
        for (unsigned frame=0;frame<count;++frame)
            xml+="<frame sfx='sfx/cue"+std::to_string(frame)+".wav'/>";
        xml+="</animation></object></all_objects>";
        const auto media=AnimationMedia::parse(xml);
        for (int first=-3;first<=18;++first) {
            AnimationClock clock;
            CHECK(clock.activate(media,"g","x",first)==ActivationError::none);
            const auto start=first>=0 && static_cast<unsigned>(first)<count ? static_cast<unsigned>(first) : 0u;
            for (unsigned i=0;i<32;++i) {
                const auto before=clock.current();
                CHECK(!before.cue && !before.progressed && !clock.render_pass(false).cue);
                const auto frame=clock.render_pass(true);
                if (count==0) { CHECK(!frame.index && !frame.cue && !frame.progressed);continue; }
                const auto expected=loop?(start+i)%count:std::min(start+i,count-1);
                CHECK(frame.index==expected && !frame.image);
                if (loop || start+i<count) {
                    const auto cue="sfx/cue"+std::to_string(expected)+".wav";
                    CHECK(frame.progressed && frame.cue==cue);
                } else CHECK(!frame.progressed && !frame.cue);
            }
        }
    }
}

static void synthetic(const bnd::Archive& asset_archive) {
    constexpr auto animations=R"xml(<?xml version="1.0"?>
<all_objects><object name="g&#114;aphic">
<animation name='main' type='oneshot'>
  <region name="ignored"><frame gfx="DONT_USE.tga" sfx="sfx/do_not_use.wav"/></region>
  <!-- <frame sfx="sfx/not_a_cue.wav"/> -->
  <frame sfx="sfx/c&#117;e.wav" gfx='A.tga'/>
  <frame sfx='sfx/cue.wav'/>
  <frame gfx='A.tga'/>
</animation>
<animation name="empty" type="loop"><region name="empty"/></animation>
</object></all_objects>)xml";
    const auto media=AnimationMedia::parse(animations);
    const auto defs=a::parseObjectsXml("<actor name='second' gfx='graphic'/><object name='noimg'/>");
    const auto offsets=a::parseNativeGfxDataXml("<object name='graphic'><gfxdata><file image='A.tga' offset='-4/10'/></gfxdata></object>");
    const auto registered=parse_sound_filenames(
        "<sfxdata><sfx file='sfx/cue.wav'/><sfx file='sfx/cue.wav' volume='90'/></sfxdata>");
    CHECK(registered.size()==1 && registered.count("sfx/cue.wav"));
    AnimationClock clock;
    CHECK(clock.activate_object(media,defs,"second","main",0)==ActivationError::none);
    CHECK(!clock.render_pass(false).index); // pre-roll has no image.
    const auto first=clock.render_pass(true);
    CHECK(first.index==0 && first.image=="A.tga" && first.cue=="sfx/cue.wav" && first.progressed);
    CHECK(!clock.render_pass(false).cue);
    const auto bound=bind_frame(defs,media.animations(),offsets,{"second","main",*first.index});
    const auto picture=load_scene_texture(bound,&asset_archive,{0,0},2,Alpha::opaque);
    CHECK(picture.texture && (picture.texture->pixels.rgba==d::Bytes{24,42,255,255}));
    const auto sound=load_scene_cue(*first.cue,registered,&asset_archive);
    CHECK(sound.cue && sound.cue->pcm.frames==3);
    const auto invisible=clock.render_pass(true);
    CHECK(invisible.index==1 && !invisible.image && invisible.cue=="sfx/cue.wav");
    CHECK(bind_frame(defs,media.animations(),offsets,{"second","main",*invisible.index}).error==FrameError::no_frame_gfx);
    CHECK(clock.render_pass(true).index==2);
    CHECK(!clock.render_pass(true).progressed && clock.current().image=="A.tga");

    CHECK(clock.activate_object(media,defs,"second","main",2)==ActivationError::none);
    CHECK(clock.current().index==1 && !clock.current().cue);
    CHECK(clock.render_pass(true).index==2);
    CHECK(clock.activate_object(media,defs,"second","empty",0)==ActivationError::none);
    CHECK(!clock.render_pass(true).index);
    CHECK(clock.activate_object(media,defs,"second","Missing",0)==ActivationError::no_animation);
    CHECK(!clock.render_pass(true).index);
    CHECK(clock.activate_object(media,defs,"unknown","main",0)==ActivationError::no_object);
    CHECK(clock.activate_object(media,defs,"noimg","main",0)==ActivationError::no_gfx_object);
    CHECK(clock.activate_object(media,defs,"second",std::nullopt,0)==ActivationError::none);
    CHECK(!clock.render_pass(true).index);
    for (const auto invalid : {std::numeric_limits<std::int32_t>::min(),-1,3,
                               std::numeric_limits<std::int32_t>::max()}) {
        CHECK(clock.activate(media,"graphic","main",invalid)==ActivationError::none);
        CHECK(!clock.current().index && clock.render_pass(true).index==0);
    }
    const auto malformed=[](auto action) {
        try { action(); } catch (const a::Error&) { return true; }
        return false;
    };
    CHECK(malformed([]{return parse_sound_filenames("<sfxdata><sfx file='sfx/../cue.wav'/></sfxdata>");}));
    CHECK(malformed([]{return parse_sound_filenames("<sfxdata/><sfxdata/>");}));
    CHECK(malformed([]{return AnimationMedia::parse("<all_objects><object name='o'><animation name='x' type='loop'>"
                                                "<frame sfx='sfx/evil.wav' sfx='sfx/cue.wav'/></animation></object></all_objects>");}));
    CHECK(malformed([]{return AnimationMedia::parse("<all_objects><object name='o'><animation name='x' type='loop'>"
                                                "<frame sfx='other/cue.wav'/></animation></object></all_objects>");}));
}

static void real(const bnd::Archive& archive) {
    const auto xml=[&](const char* path) {
        const auto b=archive.read(path); return std::string(b.begin(),b.end());
    };
    const auto generic=AnimationMedia::parse(xml("generic/anims.xml"));
    const auto peep=AnimationMedia::parse(xml("level_peep/anims.xml"));
    const auto peepObjects=a::parseObjectsXml(xml("level_peep/objects.xml"));
    const auto genGfx=a::parseNativeGfxDataXml(xml("generic/gfxdata.xml"));
    const auto genWaves=parse_sound_filenames(xml("generic/sfxdata.xml"));
    const auto peepWaves=parse_sound_filenames(xml("level_peep/sfxdata.xml"));
    AnimationClock clock;
    CHECK(clock.activate_object(generic,peepObjects,"room3/room2","woody_enter",4)==ActivationError::none);
    CHECK(clock.current().index==3 && !clock.current().cue);
    auto draw=clock.render_pass(true);
    CHECK(draw.index==4 && draw.cue=="sfx/door_open1.wav" && genWaves.count(*draw.cue));
    const auto frame=bind_frame(peepObjects,generic.animations(),genGfx,{"room3/room2","woody_enter",*draw.index});
    CHECK(frame && frame.binding->image==draw.image && load_scene_texture(frame,&archive,{0,0},2,Alpha::straight).error==MediaError::member_missing);
    CHECK(load_scene_cue(*draw.cue,genWaves,&archive).error==MediaError::member_missing);
    for (std::size_t i=5;i<19;++i) {draw=clock.render_pass(true);CHECK(draw.index==i && !draw.cue);}
    CHECK(clock.render_pass(true).index==18 && !clock.render_pass(true).progressed);

    CHECK(clock.activate_object(peep,peepObjects,"neighbor","burn",0)==ActivationError::none);
    std::array<std::optional<std::string_view>,16> cues{};
    cues[2]="sfx/na_fire2.wav"; cues[3]="sfx/na_aaa_hurt3.wav";
    cues[14]="sfx/na_step1.wav"; cues[15]="sfx/na_sup_huh2.wav";
    for (std::size_t i=0;i<30;++i) {
        draw=clock.render_pass(true);
        CHECK(draw.index==i && draw.image && draw.cue==(i<cues.size()?cues[i]:std::nullopt));
        if (draw.cue) CHECK(peepWaves.count(*draw.cue) || genWaves.count(*draw.cue));
    }
    CHECK(clock.render_pass(true).index==29 && !clock.render_pass(false).cue);
    for (auto clip : {"open","ms","empty"}) {
        CHECK(clock.activate_object(peep,peepObjects,"anc/ark",clip,0)==ActivationError::none);
        CHECK(!clock.render_pass(true).index);
    }
    CHECK(clock.activate_object(peep,peepObjects,"kit/binoculars_glue","inv",0)==ActivationError::no_animation);
    CHECK(clock.activate_object(peep,peepObjects,"kit/binoculars_glue","ms",0)==ActivationError::none);
    for (int i=0;i<5;++i){
        draw=clock.render_pass(true);CHECK(draw.index==0 && draw.image=="phonebroke.tga" && draw.progressed && !draw.cue);
    }
    std::puts("Real Peep animation clock: door frame/cue and missing member, Neighbor burn cue sequence, Ark empty and glued ms/absent inv verified.");
}
int main(int argc,char** argv) {
    if (argc!=2 && argc!=3) return 2;
    exhaustive();
    synthetic(bnd::Archive::open(argv[1]));
    if (argc==3) real(bnd::Archive::open(argv[2]));
    std::puts("Animation activation clock: portable cue indexing, advancing/repaint pulses, loop/oneshot boundaries and synthetic PCM/TGA verified.");
}

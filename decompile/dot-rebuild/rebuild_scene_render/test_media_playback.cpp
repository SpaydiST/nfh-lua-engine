#include "media_playback.hpp"
#include "../rebuild_host/peep_scene_records.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>

using namespace nfh::b84::scene_render;
namespace bnd=nfh::bnd;
namespace assets=nfh84::assets;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#x); std::abort(); } } while(false)

static SceneDrawCatalog fixture_catalog() {
    constexpr auto objects="<actor name='actor' gfx='actorpaint' hotspot='2/8'/>"
        "<object name='table' gfx='nested/prop'/>";
    constexpr auto anim="<all_objects><object name='actorpaint'><animation name='loop' type='loop'>"
        "<frame gfx='A.tga' sfx='sfx/cue.wav'/><frame gfx='B.tga' sfx='sfx/missing.wav'/>"
        "<frame sfx='sfx/cue.wav'/></animation></object>"
        "<object name='nested/prop'><animation name='ms' type='oneshot'>"
        "<frame gfx='A.tga' sfx='sfx/cue.wav'/></animation></object></all_objects>";
    constexpr auto graphics="<object name='actorpaint'><gfxdata><file image='A.tga' offset='-1/4'/>"
        "<file image='B.tga' offset='-1/4'/></gfxdata></object>"
        "<object name='nested/prop'><gfxdata><file image='A.tga' offset='0/0'/></gfxdata></object>";
    nfh84::config::Layout layout{};
    nfh84::config::Room room{};
    room.name="r";room.offset={10,6};layout.rooms.push_back(room);
    return SceneDrawCatalog::parse(layout,{objects,anim,graphics},
                                  {"<object name='stub'/>","<all_objects/>","<object name='stub'><gfxdata/></object>"});
}

struct Canvas {
    // Intentional padding, negative pitch and nonzero offset from the buffer's start.
    std::array<std::uint8_t,65> bytes;
    Canvas() { reset(); }
    void reset() {bytes.fill(0x5a);}
    PlaybackDraw pass(bool advance) {return {advance,{-7,-2},{4,3},
        {bytes.data(),bytes.size(),41,-20},{1,0,3,3}};}
    std::array<std::uint8_t,4> pixel(std::size_t x,std::size_t y) const {
        const auto i=41u-20u*y+4u*x;
        return {bytes[i],bytes[i+1],bytes[i+2],bytes[i+3]};
    }
};

static constexpr std::array<std::uint8_t,4> background{90,90,90,90};
static constexpr std::array<std::uint8_t,4> green{30,200,75,255};
static constexpr std::array<std::uint8_t,4> red{10,40,230,255};
static constexpr std::array<std::uint8_t,4> straight_blend{35,60,165,128};

static PlaybackSubject actor(std::string instance="front", std::int32_t layer=4) {
    return {std::move(instance),"actor",true,Residence::room,"r",PointI{1,1},layer,
            std::nullopt,Alpha::straight};
}
static PlaybackSubject table(std::string instance="back", std::int32_t layer=2) {
    return {std::move(instance),"table",true,Residence::global,"",PointI{8,3},layer,
            std::nullopt,Alpha::opaque};
}

static void cachedBackdrop(const bnd::Archive& archive) {
    MediaPlayback playback(fixture_catalog(),{"sfx/cue.wav"});
    CHECK(!playback.catalog().is_static_loop("table","ms"));
    CHECK(!playback.catalog().is_static_loop("actor","loop"));
    CHECK(!playback.catalog().is_static_loop("missing","ms"));
    CHECK(playback.update({table("back",0)},{{"back","table","ms",0}}));
    Canvas canvas;
    const std::uint8_t pixel[]={20,30,40,255};
    PlaybackBackdrop backdrop{{{1,1},pixel,4,Alpha::straight},{8,3}};
    auto invalid=backdrop;
    invalid.sprite.size=3;
    auto pass=playback.render(canvas.pass(true),&archive,&archive,invalid);
    CHECK(!pass && pass.error==Error::bad_sprite && pass.cues.empty() && canvas.pixel(1,1)==background);
    pass=playback.render(canvas.pass(false),&archive,&archive,backdrop);
    CHECK(pass && !pass.frames[0].frame && pass.cues.empty());
    CHECK((canvas.pixel(1,1)==std::array<std::uint8_t,4>{40,30,20,255}));
    pass=playback.render(canvas.pass(true),&archive,&archive,backdrop);
    CHECK(pass && pass.cues.size()==1 && canvas.pixel(1,1)==red); // later layer-zero draw wins
    backdrop.world_origin={INT32_MIN,INT32_MIN};
    canvas.reset();
    pass=playback.render(canvas.pass(false),nullptr,nullptr,backdrop);
    CHECK(pass && pass.cues.empty() && canvas.pixel(1,1)==background);
}

static void synthetic(const bnd::Archive& archive,const bnd::Archive& corrupt) {
    const auto registered=assets::ArchiveNames{"sfx/cue.wav","sfx/missing.wav"};
    MediaPlayback playback(fixture_catalog(),registered);
    auto front=actor(),back=table(),special=actor("lights",7),twin=table("twin",4);
    twin.active=false;
    twin.clip=RectI{1,1,2,2};
    auto hidden=actor("detached");
    hidden.residence=Residence::roomless;
    auto unknown=actor("old-room");
    unknown.room="unknown";
    auto noanchor=actor("no-anchor");
    noanchor.anchor.reset();
    auto nolayer=actor("no-layer");
    nolayer.layer.reset();
    auto noalpha=actor("no-alpha");
    noalpha.alpha.reset();
    std::vector<PlaybackSubject> all{front,twin,back,special,hidden,unknown,noanchor,nolayer,noalpha};
    const auto initial=playback.update(all,
        {{"front","actor","loop",0},{"back","table","ms",0},{"lights","actor","loop",0},
         {"detached","actor","loop",0},{"old-room","actor","loop",0},{"no-anchor","actor","loop",0},
         {"no-layer","actor","loop",0},{"no-alpha","actor","loop",0}});
    CHECK(initial && initial.journal.size()==8);
    for (const auto& status:initial.journal) CHECK(status.status==JournalStatus::applied);

    Canvas canvas;
    const auto before=playback.render(canvas.pass(false),&archive,&archive);
    CHECK(before && before.frames.size()==9 && before.cues.empty() && canvas.pixel(1,1)==background);
    CHECK(before.frames[0].binding==DrawBindError::no_frame);
    CHECK(before.frames[1].binding==DrawBindError::inactive);
    CHECK(before.frames[3].binding==DrawBindError::special_layer && !before.frames[3].frame);
    CHECK(before.frames[4].binding==DrawBindError::roomless);
    CHECK(before.frames[5].binding==DrawBindError::unknown_room);
    CHECK(before.frames[6].binding==DrawBindError::missing_anchor);
    CHECK(before.frames[7].binding==DrawBindError::missing_layer);
    auto bad=canvas.pass(true);
    bad.target_rows.size=30;
    auto pass=playback.render(bad,&archive,&archive);
    CHECK(!pass && pass.error==Error::bad_target && pass.frames.empty() && pass.cues.empty());
    pass=playback.render(canvas.pass(true),&archive,&archive);
    CHECK(pass && pass.cues.size()==3 && pass.cues[0].instance=="back" &&
          pass.cues[1].instance=="front" && pass.cues[2].instance=="no-alpha");
    CHECK(pass.frames[0].frame->index==0 && pass.frames[0].progressed);
    CHECK(pass.frames[0].member=="actorpaint/A.tga" && pass.frames[0].origin->x==1);
    CHECK(pass.frames[0].queued && pass.frames[2].queued && !pass.frames[8].queued);
    CHECK(pass.frames[8].resource==ResourceState::missing_alpha_policy);
    CHECK(pass.cues[0].pcm && pass.cues[0].pcm->pcm.frames==3 && pass.cues[0].pcm==pass.cues[1].pcm);
    CHECK(canvas.pixel(1,1)==green && canvas.pixel(0,1)==background && canvas.pixel(2,1)==background);
    CHECK(canvas.bytes[40]==90 && canvas.bytes[64]==90);

    canvas.reset();
    pass=playback.render(canvas.pass(false),&archive,&archive);
    CHECK(pass && pass.cues.empty() && pass.frames[0].frame->index==0 && !pass.frames[0].progressed);
    CHECK(canvas.pixel(1,1)==green);
    canvas.reset();
    pass=playback.render(canvas.pass(true),&archive,&archive);
    CHECK(pass && pass.cues.size()==2 && pass.cues[0].member=="sfx/missing.wav");
    CHECK(pass.cues[0].media==MediaError::member_missing && !pass.cues[0].pcm);
    CHECK(pass.frames[0].frame->index==1 && pass.frames[0].member=="actorpaint/B.tga");
    CHECK(canvas.pixel(1,1)==straight_blend);
    auto solid_second=std::array<std::uint8_t,4>{3,2,1,255};
    CHECK(canvas.pixel(2,1)==solid_second && canvas.pixel(3,1)==background);
    canvas.reset();
    pass=playback.render(canvas.pass(true),&archive,&corrupt);
    CHECK(pass && pass.frames[0].frame->index==2 && pass.frames[0].binding==DrawBindError::no_image);
    CHECK(pass.frames[0].resource==ResourceState::not_requested && canvas.pixel(1,1)==red);
    CHECK(pass.cues.size()==2 && pass.cues[0].media==MediaError::bad_archive_payload && !pass.cues[0].pcm);
    pass=playback.render(canvas.pass(true),nullptr,nullptr);
    CHECK(pass && pass.frames[0].frame->index==0 && pass.frames[0].media==MediaError::archive_unavailable);
    CHECK(pass.cues.size()==2 && pass.cues[0].media==MediaError::archive_unavailable);

    all[1].active=true;
    all[0].incarnation=2;
    const auto duplicate=playback.update({all[0],all[0]},{});
    CHECK(!duplicate && duplicate.error==SnapshotError::duplicate_instance);
    CHECK(playback.render(canvas.pass(false)).frames[0].frame->index==0);
    const auto updated=playback.update(all,
        {{"removed","table","ms",0},{"front","actor","loop",0,1},{"front","table","ms",0,2},
         {"front","actor","",0,2},{"front","actor","bad",0,2},{"front","actor","loop",1,2},
         {"twin","table","ms",-200}});
    CHECK(updated && updated.journal.size()==7);
    CHECK(updated.journal[0].status==JournalStatus::orphaned && updated.journal[1].status==JournalStatus::stale);
    CHECK(updated.journal[2].status==JournalStatus::stale && updated.journal[3].status==JournalStatus::invalid_packet);
    CHECK(updated.journal[4].status==JournalStatus::unresolved_selection &&
          updated.journal[4].selection==SelectionError::no_animation);
    CHECK(updated.journal[5].status==JournalStatus::applied && updated.journal[6].status==JournalStatus::applied);
    canvas.reset();
    pass=playback.render(canvas.pass(false),&archive,&archive);
    CHECK(pass && pass.cues.empty() && pass.frames[0].frame->index==0 && canvas.pixel(1,1)==green);
    pass=playback.render(canvas.pass(true),&archive,&archive);
    CHECK(pass && pass.frames[0].frame->index==1 && pass.frames[1].frame->index==0);
    CHECK(pass.frames[0].incarnation==2 && pass.cues[0].incarnation==2);
    CHECK(pass.cues.size()==3 && pass.cues[0].instance=="front" && pass.cues[1].instance=="twin" &&
          pass.cues[2].instance=="no-alpha");
    CHECK(canvas.pixel(1,1)==red && canvas.pixel(2,1)==solid_second); // Tie order and twin's clip.

    std::swap(all[0],all[1]);
    CHECK(playback.update(all,{}));
    canvas.reset();
    pass=playback.render(canvas.pass(false),&archive,&archive);
    CHECK(pass && pass.frames[0].instance=="twin" && pass.frames[1].frame->index==1);
    CHECK(canvas.pixel(1,1)==straight_blend); // Reordered tie did not reset either animation.
    CHECK(playback.update(all,{{"front","actor",std::nullopt,0,2}}));
    CHECK(!playback.render(canvas.pass(true),&archive,&archive).frames[1].frame);
    ++all[0].incarnation;
    CHECK(playback.update(all,{}));
    CHECK(!playback.render(canvas.pass(true),&archive,&archive).frames[0].frame);
    // Roomless actors do not invent any animation progress between placements.
    all[4].residence=Residence::room;
    CHECK(playback.update(all,{}));
    pass=playback.render(canvas.pass(true),&archive,&archive);
    CHECK(pass.frames[4].frame->index==0);
}

static void limits(const bnd::Archive& archive) {
    PlaybackLimits cap;
    cap.compose.max_visible_pixels=0;
    MediaPlayback playback(fixture_catalog(),{"sfx/cue.wav"},cap);
    CHECK(playback.update({actor()},{{"front","actor","loop",0}}));
    Canvas canvas;
    auto fail=playback.render(canvas.pass(true),&archive,&archive);
    CHECK(!fail && fail.error==Error::limit && fail.cues.empty() && canvas.pixel(1,1)==background);
    auto draw=canvas.pass(true);
    draw.viewport={0,0,1,1}; // Eligible instance but no compositable pixels.
    auto pass=playback.render(draw,&archive,&archive);
    CHECK(pass && pass.frames[0].frame->index==0 && pass.cues.size()==1);
    CHECK(canvas.pixel(1,1)==background);

    cap=PlaybackLimits{};
    cap.max_subjects=2;cap.max_journal=2;cap.max_decoded_pixels=1;cap.max_pcm_bytes=2;
    MediaPlayback budget(fixture_catalog(),{"sfx/cue.wav"},cap);
    CHECK(!budget.update({actor(),table(),actor("third")},{}));
    CHECK(!budget.update({},{{},{},{}}));
    CHECK(budget.update({actor(),table()},{{"front","actor","loop",0},{"back","table","ms",0}}));
    pass=budget.render(canvas.pass(true),&archive,&archive);
    CHECK(pass && pass.frames[1].queued && pass.frames[0].resource==ResourceState::limited);
    CHECK(pass.cues.size()==2 && pass.cues[0].resource==ResourceState::limited && !pass.cues[1].pcm);
    pass=budget.render(canvas.pass(true),&archive,&archive);
    CHECK(pass.frames[0].resource==ResourceState::limited);
    CHECK(pass.cues[0].media==MediaError::invalid_reference && !pass.cues[0].pcm);
    CHECK(budget.update({actor()},{}));
    pass=budget.render(canvas.pass(false),&archive,&archive);
    CHECK(pass.frames[0].format==nfh::b84::tga::Error::pixel_limit && pass.frames[0].resource==ResourceState::limited);
}

static void persistentTextures(const bnd::Archive& archive,const bnd::Archive& other) {
    auto front=actor(),back=table();
    auto beside=back;beside.anchor->x+=1;
    MediaPlayback p(fixture_catalog(),{"sfx/cue.wav"});
    p.cacheTexturesFrom(&archive,1,1);
    CHECK(p.update({front,beside},{{"front","actor","loop",0},{"back","table","ms",0}}));
    Canvas canvas;
    auto pass=p.render(canvas.pass(true),&archive,&archive);
    // Capacity 1: the table member is evicted before compose. It must still
    // be valid during the draw; the adjacent red pixel must survive.
    CHECK(pass && pass.cues.size()==2 && canvas.pixel(1,1)==green && canvas.pixel(2,1)==red);
    auto stats=p.textureCacheStats();
    CHECK(stats.members==1 && stats.pixels==1 && stats.hits==0);
    CHECK(p.update({front},{}));
    canvas.reset();
    pass=p.render(canvas.pass(false),&archive,&archive);
    CHECK(pass && pass.cues.empty() && canvas.pixel(1,1)==green && !pass.frames[0].progressed);
    CHECK(p.textureCacheStats().hits==1);
    // A cached source cannot be served via a different or absent archive.
    canvas.reset();
    pass=p.render(canvas.pass(false),nullptr,nullptr);
    CHECK(pass && pass.frames[0].media==MediaError::archive_unavailable && canvas.pixel(1,1)==background);
    CHECK(p.render(canvas.pass(false),&other).frames[0].media==MediaError::none);
    CHECK(p.textureCacheStats().hits==1);
    p.cacheTexturesFrom(&other,2,2);
    CHECK(!p.textureCacheStats().members && !p.textureCacheStats().hits);
    CHECK(p.render(canvas.pass(false),&other).frames[0].queued);
    CHECK(p.textureCacheStats().members==1 && !p.textureCacheStats().hits);
    CHECK(p.render(canvas.pass(false),&other).frames[0].queued && p.textureCacheStats().hits==1);
    p.cacheTexturesFrom(nullptr);
    CHECK(!p.textureCacheStats().members && !p.textureCacheStats().hits);

    PlaybackLimits cap;
    cap.max_decoded_pixels=2;
    MediaPlayback capped(fixture_catalog(),{},cap);
    capped.cacheTexturesFrom(&archive,2,2);
    CHECK(capped.update({front},{{"front","actor","loop",1}}));
    canvas.reset();
    pass=capped.render(canvas.pass(true),&archive);
    CHECK((pass && pass.frames[0].queued && canvas.pixel(1,1)==std::array<std::uint8_t,4>{75,85,95,128}));
    // Render the same decoded data with another placement alpha at no cost
    // to the cache: cached bytes do not bake opacity or position.
    front.alpha=Alpha::opaque;
    CHECK(capped.update({front},{}));
    canvas.reset();
    pass=capped.render(canvas.pass(false),&archive);
    CHECK((pass && pass.frames[0].queued && canvas.pixel(1,1)==std::array<std::uint8_t,4>{60,80,100,255}));
    CHECK(capped.textureCacheStats().hits==1);
    MediaPlayback budget(fixture_catalog(),{},cap);
    budget.cacheTexturesFrom(&archive,3,2);
    CHECK(budget.update({front},{{"front","actor","loop",1}}));
    CHECK(budget.render(canvas.pass(true),&archive).frames[0].queued);
    CHECK(budget.update({front,back},{{"back","table","ms",0}}));
    // Prime the back before the front is reactivated, then sample B.
    // Cold and warm obey the same limits.
    CHECK(budget.render(canvas.pass(true),&archive).frames[1].queued);
    CHECK(budget.update({front,back},{{"front","actor","loop",1}}));
    canvas.reset();
    pass=budget.render(canvas.pass(true),&archive);
    CHECK(pass && pass.frames[1].queued && !pass.frames[0].queued &&
          pass.frames[0].resource==ResourceState::limited &&
          pass.frames[0].media==MediaError::unsupported_payload &&
          pass.frames[0].format==nfh::b84::tga::Error::pixel_limit);
    CHECK(canvas.pixel(1,1)==red && budget.textureCacheStats().hits>=2);
    std::puts("TEXTURE_CACHE_OK cap, eviction safety, source and alpha isolation, warm budget, frozen playback");
}

static void real(const bnd::Archive& archive) {
    const auto read=[&](const char* path) {
        const auto bytes=archive.read(path);return std::string(bytes.begin(),bytes.end());
    };
    const auto layout=nfh84::config::parseLayout(read("level_peep/level.xml"));
    const auto go=read("generic/objects.xml"),lo=read("level_peep/objects.xml");
    auto scene=SceneDrawCatalog::parse(layout,{go,read("generic/anims.xml"),read("generic/gfxdata.xml")},
                 {lo,read("level_peep/anims.xml"),read("level_peep/gfxdata.xml")});
    auto registrations=parse_sound_filenames(read("generic/sfxdata.xml"));
    const auto local=parse_sound_filenames(read("level_peep/sfxdata.xml"));
    registrations.insert(local.begin(),local.end());
    MediaPlayback playback(std::move(scene),std::move(registrations));
    const auto registry=nfh::rebuild::PeepSceneRecords::build(layout,assets::parseObjectsXml(go),assets::parseObjectsXml(lo));
    CHECK(registry);
    std::vector<PlaybackSubject> snapshot;
    for (const auto& live:registry->snapshot()) {
        snapshot.push_back({live.name,live.name,live.active,live.room?Residence::room:Residence::roomless,
            live.room.value_or(""),live.point?std::optional{PointI{live.point->x,live.point->y}}:std::nullopt,
            live.layer,std::nullopt,Alpha::straight,live.incarnation});
    }
    const auto neighbor=std::find_if(snapshot.begin(),snapshot.end(),[](const auto& live) {return live.instance=="neighbor";});
    CHECK(neighbor!=snapshot.end());
    neighbor->room="room1";neighbor->anchor=PointI{1573,416};neighbor->layer=4;
    snapshot.push_back({"woody","woody",true,Residence::room,"room3",PointI{364,375},4,std::nullopt,Alpha::straight});
    const auto up=playback.update(snapshot,{{"room3/room2","room3/room2","woody_enter",0},
        {"neighbor","neighbor","burn",0},{"woody","woody","start",0},{"anc/ark","anc/ark","open",0}});
    CHECK(up);
    for (const auto& result:up.journal) CHECK(result.status==JournalStatus::applied);
    Canvas canvas;
    auto draw=canvas.pass(true);
    draw.target_adjustment={-3352,-210};
    auto rendered=playback.render(draw,nullptr,nullptr);
    const auto lookup=[&](std::string_view subject) -> const PlaybackFrame& {
        const auto found=std::find_if(rendered.frames.begin(),rendered.frames.end(),
            [subject](const auto& r){return r.instance==subject;});
        CHECK(found!=rendered.frames.end());return *found;
    };
    CHECK(rendered && rendered.frames.size()==snapshot.size() && rendered.cues.empty());
    CHECK(lookup("room3/room2").member=="doorleft/w_enter_0006.tga");
    CHECK(lookup("room3/room2").origin->x==1 && lookup("room3/room2").origin->y==1);
    CHECK(lookup("room3/room2").media==MediaError::archive_unavailable);
    CHECK(lookup("woody").member=="woody/w_triumph_0022.tga" && lookup("woody").origin->x==90);
    CHECK(lookup("neighbor").member=="neighbor/n_burn_0000.tga");
    CHECK(lookup("anc/ark").binding==DrawBindError::no_frame);
    CHECK(canvas.pixel(1,1)==background);
    for (unsigned i=1;i<=4;++i) {
        rendered=playback.render(draw,nullptr,nullptr);
        CHECK(rendered && lookup("room3/room2").frame->index==i && lookup("neighbor").frame->index==i);
        if (i==2 || i==3) {
            const auto expected=i==2?"sfx/na_fire2.wav":"sfx/na_aaa_hurt3.wav";
            const auto cue=std::find_if(rendered.cues.begin(),rendered.cues.end(),
                [expected](const auto& c){return c.instance=="neighbor" && c.member==expected;});
            CHECK(cue!=rendered.cues.end() && cue->media==MediaError::archive_unavailable && !cue->pcm);
        }
    }
    const auto cue=std::find_if(rendered.cues.begin(),rendered.cues.end(),[](const auto& c) {
        return c.instance=="room3/room2" && c.member=="sfx/door_open1.wav";});
    CHECK(cue!=rendered.cues.end() && cue->frame.index==4 &&
          cue->media==MediaError::archive_unavailable && !cue->pcm);
    draw.advance=false;
    rendered=playback.render(draw,nullptr,nullptr);
    CHECK(rendered && rendered.cues.empty() && lookup("room3/room2").frame->index==4 &&
          !lookup("room3/room2").progressed);
    rendered=playback.render(draw,&archive,&archive);
    CHECK(rendered && lookup("room3/room2").media==MediaError::member_missing &&
          !lookup("room3/room2").queued && canvas.pixel(1,1)==background);
    std::puts("Real Peep registry + activation journal: exact drawable and cue keys; media explicitly unavailable.");
}

int main(int argc,char** argv) {
    if (argc!=3 && argc!=4) return 2;
    const auto archive=bnd::Archive::open(argv[1]);
    cachedBackdrop(archive);
    synthetic(archive,bnd::Archive::open(argv[2]));
    limits(archive);
    persistentTextures(archive,bnd::Archive::open(argv[2]));
    if (argc==4) real(bnd::Archive::open(argv[3]));
    std::puts("Playback batch, camera/viewport, native order, journal/cadence, alpha, media/limits and phase diagnostics OK.");
}

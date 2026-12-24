#include "world_draw.hpp"
#include "../rebuild_host/peep_scene_records.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>

using namespace nfh::b84::scene_render;
namespace a=nfh84::assets;
namespace d=nfh::b84::tga;
namespace bnd=nfh::bnd;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#x); std::abort(); } } while(false)

static void synthetic(const bnd::Archive& archive) {
    constexpr auto objects="<actor name='actor' gfx='actorpaint' hotspot='2/8'>"
        "<hotspot name='woody' offset='999/999'/></actor><object name='table' gfx='nested/prop'/>";
    constexpr auto anim="<all_objects><object name='actorpaint'>"
        "<region position='11/13' size='0/0' type='text'/><animation name='idle' type='loop'>"
        "<frame gfx='A.tga' sfx='sfx/cue.wav'/><frame gfx='B.tga'/></animation></object></all_objects>";
    constexpr auto graphics="<object name='actorpaint'><gfxdata><file image='A.tga' offset='-1/4'/>"
        "<file image='B.tga' offset='-20/4'/></gfxdata></object>";
    constexpr auto localAnim="<all_objects><object name='nested/prop'><animation name='ms' type='oneshot'>"
        "<frame gfx='A.tga'/></animation><animation name='missing' type='oneshot'>"
        "<frame gfx='missing.tga'/></animation></object></all_objects>";
    constexpr auto localGfx="<object name='nested/prop'><gfxdata><file image='A.tga' offset='0/0'/>"
        "<file image='missing.tga' offset='0/0'/></gfxdata></object>";
    nfh84::config::Layout layout{};
    nfh84::config::Room room{};
    room.name="meeting";room.offset={-17,12};
    layout.rooms.push_back(room);
    const auto scene=SceneDrawCatalog::parse(layout,{objects,anim,graphics},{"<object name='stub'/>",localAnim,localGfx});
    const DrawSubject actor{"actor",true,Residence::room,"meeting",PointI{22,-5},4};
    const DrawSubject table{"table",true,Residence::global,"",PointI{0,0},2};

    // No loaded sprite or frame exists yet. The text region is not a
    // pick region and follows the same signed camera and parent offsets.
    const auto text=scene.text_origin(actor,{-1,-2});
    CHECK(text && text->x==13 && text->y==10);
    CHECK(!scene.hit_region(actor,"idle",{31,0}));
    CHECK(!scene.text_origin(table,{}));
    DrawableClock actorAnim,tableAnim;
    CHECK(actorAnim.activate(scene,"actor","idle",0)==SelectionError::none);
    CHECK(!actorAnim.current().frame);
    const auto first=actorAnim.render_pass(true);
    CHECK(first.frame && first.frame->index==0 && first.cue=="sfx/cue.wav");
    CHECK(actorAnim.render_pass(true).frame->index==1);
    // The frozen command must not reflect the clock's later frame.
    CHECK(actorAnim.current().frame->index==1 && !actorAnim.current().cue);
    const auto fg=scene.plan(actor,*first.frame,{-1,-2});
    CHECK(fg && fg.value->origin.x==1 && fg.value->origin.y==1);
    CHECK(fg.value->member=="actorpaint/A.tga" && fg.value->binding.image=="A.tga");
    CHECK(tableAnim.activate(scene,"table","ms",-1)==SelectionError::none);
    const auto bg=scene.plan(table,*tableAnim.render_pass(true).frame,{1,1});
    CHECK(bg && bg.value->member=="nested/prop/A.tga");
    const auto actorPaint=load_world_texture(*fg.value,&archive,Alpha::opaque);
    const auto tablePaint=load_world_texture(*bg.value,&archive,Alpha::opaque);
    CHECK(actorPaint.texture && tablePaint.texture);
    CHECK((actorPaint.texture->pixels.rgba==d::Bytes{75,200,30,255}));
    CHECK((tablePaint.texture->pixels.rgba==d::Bytes{230,40,10,255}));
    d::Bytes framebuffer(36,0);
    // Provide the upper layer first; the existing compositor chooses buckets.
    CHECK(compose({actorPaint.texture->sprite(),tablePaint.texture->sprite()},
          {actorPaint.texture->draw(0),tablePaint.texture->draw(1)},{3,3},
          {framebuffer.data(),framebuffer.size(),0,12},{0,0,3,3})==Error::none);
    const std::uint8_t expected[]{30,200,75,255};
    CHECK(std::equal(std::begin(expected),std::end(expected),framebuffer.begin()+16));

    auto hidden=actor;hidden.active=false;
    CHECK(scene.plan(hidden,*first.frame,{}).error==DrawBindError::inactive);
    CHECK(!scene.text_origin(hidden,{}));
    hidden.active=true;hidden.residence=Residence::roomless;
    CHECK(!scene.text_origin(hidden,{}));
    CHECK(scene.plan(hidden,*first.frame,{}).error==DrawBindError::roomless);
    hidden.residence=Residence::room;hidden.room="unmapped";
    CHECK(scene.plan(hidden,*first.frame,{}).error==DrawBindError::unknown_room);
    hidden.room="meeting";hidden.anchor.reset();
    CHECK(scene.plan(hidden,*first.frame,{}).error==DrawBindError::missing_anchor);
    hidden.anchor=PointI{};hidden.layer.reset();
    CHECK(scene.plan(hidden,*first.frame,{}).error==DrawBindError::missing_layer);
    hidden.layer=12;
    CHECK(scene.plan(hidden,*first.frame,{}).error==DrawBindError::special_layer);
    CHECK(scene.plan(actor,*tableAnim.current().frame,{}).error==DrawBindError::mismatched_object);
    hidden.layer=2;hidden.anchor=PointI{INT32_MAX,INT32_MIN};
    CHECK(scene.plan(hidden,*first.frame,{99,0}).error==DrawBindError::coordinate_range);
    CHECK(scene.plan(actor,{"actor","idle",99},{}).error==DrawBindError::no_frame);
    CHECK(!native_world_member({"../actorpaint","A.tga",{},OffsetScope::primary}));
    CHECK(native_world_member({"actorpaint","nested/A.tga",{},OffsetScope::primary})=="actorpaint/nested/A.tga");
    CHECK(!native_world_member({"actorpaint","../A.tga",{},OffsetScope::primary}));
    CHECK(load_world_texture(*fg.value,nullptr,Alpha::opaque).error==MediaError::archive_unavailable);
    auto impostor=*fg.value;impostor.member="A.tga";
    CHECK(load_world_texture(impostor,&archive,Alpha::opaque).error==MediaError::invalid_reference);
    auto wrongCase=*fg.value;wrongCase.binding.image="a.tga";wrongCase.member="actorpaint/a.tga";
    CHECK(load_world_texture(wrongCase,&archive,Alpha::opaque).error==MediaError::member_missing);
    auto missing=scene.plan(table,{"table","missing",0},{});
    CHECK(missing && load_world_texture(*missing.value,&archive,Alpha::opaque).error==MediaError::member_missing);
    CHECK(actorAnim.activate(scene,"actor","unknown",0)==SelectionError::no_animation && !actorAnim.current().frame);
    const auto overlap=SceneDrawCatalog::parse(layout,{objects,anim,graphics},{"<object name='stub'/>",anim,graphics});
    CHECK(actorAnim.activate(overlap,"actor","idle",0)==SelectionError::none);
    const auto mismatch=SceneDrawCatalog::parse(layout,{objects,anim,graphics},
        {"<actor name='actor' gfx='actorpaint' hotspot='3/8'/>",localAnim,localGfx});
    // The level's rows are laid over the common ones, as one object.
    CHECK(actorAnim.activate(mismatch,"actor","idle",0)==SelectionError::none);
    const auto nogfx=SceneDrawCatalog::parse(layout,{objects,anim,graphics},
        {"<actor name='actor'/>",localAnim,localGfx});
    CHECK(actorAnim.activate(nogfx,"actor","idle",0)==SelectionError::none);
}

static DrawSubject from(const nfh::rebuild::PeepSceneRecords::Record& record) {
    return {record.name,record.active,record.room?Residence::room:Residence::roomless,
            record.room?std::string_view(*record.room):std::string_view{},
            record.point?std::optional{PointI{record.point->x,record.point->y}}:std::nullopt,record.layer};
}

static void real(const bnd::Archive& archive) {
    const auto read=[&](const char* path){
        const auto bytes=archive.read(path);return std::string(bytes.begin(),bytes.end());
    };
    const auto layout=nfh84::config::parseLayout(read("level_peep/level.xml"));
    const auto go=read("generic/objects.xml"),lo=read("level_peep/objects.xml");
    const auto scene=SceneDrawCatalog::parse(layout,
        {go,read("generic/anims.xml"),read("generic/gfxdata.xml")},
        {lo,read("level_peep/anims.xml"),read("level_peep/gfxdata.xml")});
    auto registry=nfh::rebuild::PeepSceneRecords::build(layout,a::parseObjectsXml(go),a::parseObjectsXml(lo));
    CHECK(registry);
    const auto* entry=registry->find("room3/room2");
    CHECK(entry && entry->room=="room3");
    DrawableClock clock;
    CHECK(clock.activate(scene,"room3/room2","woody_enter",0)==SelectionError::none);
    auto plan=scene.plan(from(*entry),*clock.render_pass(true).frame,{0,0});
    CHECK(plan && plan.value->origin.x==3353 && plan.value->origin.y==211);
    CHECK(plan.value->member=="doorleft/w_enter_0006.tga" && plan.value->layer==2);
    CHECK(load_world_texture(*plan.value,&archive,Alpha::straight).error==MediaError::member_missing);
    // Live actor position is an explicit input, not a reconstruction from
    // raw spawn pose or a stale actor placement in the registry.
    CHECK(clock.activate(scene,"woody","start",0)==SelectionError::none);
    plan=scene.plan({"woody",true,Residence::room,"room3",PointI{364,375},4},
                    *clock.render_pass(true).frame,{0,0});
    CHECK(plan && plan.value->origin.x==3442 && plan.value->origin.y==252);
    CHECK(plan.value->member=="woody/w_triumph_0022.tga" && plan.value->layer==4);
    CHECK(clock.activate(scene,"neighbor","burn",0)==SelectionError::none);
    plan=scene.plan({"neighbor",true,Residence::room,"room1",PointI{1573,416},4},
                    *clock.render_pass(true).frame,{0,0});
    CHECK(plan && plan.value->origin.x==2878 && plan.value->origin.y==251);
    CHECK(plan.value->member=="neighbor/n_burn_0000.tga");
    CHECK(load_world_texture(*plan.value,&archive,Alpha::straight).error==MediaError::member_missing);
    const auto* ark=registry->find("anc/ark");
    CHECK(ark && clock.activate(scene,"anc/ark","open",0)==SelectionError::none);
    CHECK(!clock.render_pass(true).frame && scene.plan(from(*ark),{"anc/ark","open",0},{}).error==DrawBindError::no_frame);
    CHECK(registry->installGlue("room1",{0,0}));
    const auto* glue=registry->find("kit/binoculars_glue");
    CHECK(glue && glue->active && glue->layer==1);
    CHECK(clock.activate(scene,"kit/binoculars_glue","ms",0)==SelectionError::none);
    const auto glueFrame=clock.render_pass(true);
    CHECK(glueFrame.frame);
    plan=scene.plan(from(*glue),*glueFrame.frame,{});
    CHECK(plan && plan.value->layer==1 && plan.value->member=="kit/binoculars_glue/phonebroke.tga");
    CHECK(plan.value->origin.x==2048 && plan.value->origin.y==312);
    CHECK(scene.hit_region(from(*glue),"ms",{710,355}));
    auto background=from(*glue);
    background.layer=0;
    CHECK(!scene.hit_region(background,"ms",{710,355}));
    CHECK(!registry->find("kit/binoculars")->active);
    // The pinned combination authors layer 12, but the stock loader caps
    // combination layers at 3. This is not a raw layer-12 draw request.
    CHECK(registry->placeVariant(nfh::rebuild::PeepSceneRecords::Trap::antenna,"lir",{0,0}));
    const auto* antenna=registry->find("lir/twistedantenna");
    CHECK(antenna && antenna->active && antenna->layer==3);
    CHECK(clock.activate(scene,antenna->name,"ms",0)==SelectionError::none);
    const auto antennaFrame=clock.render_pass(true);
    CHECK(antennaFrame.frame);
    plan=scene.plan(from(*antenna),*antennaFrame.frame,{});
    CHECK(plan && plan.value->layer==3 && plan.value->member=="lir/twistedantenna/COLORDOGE.tga");
    CHECK(plan.value->origin.x==432 && plan.value->origin.y==-27);
    std::puts("Real Peep draw records: exact keys, room origins, actor/door pivots, combination layers 1/3 and layer-zero hit exclusion; empty Ark and missing payloads fail closed.");
}

int main(int argc,char** argv) {
    if (argc!=2 && argc!=3) return 2;
    synthetic(bnd::Archive::open(argv[1]));
    if (argc==3) real(bnd::Archive::open(argv[2]));
    std::puts("Frozen world drawing: exact native member construction, signed transforms, active records, scoped errors and synthetic composition OK.");
}

#include "frame_binding.hpp"
#include "../rebuild_bnd/bnd.hpp"

#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <string>

using namespace nfh::b84::scene_render;
namespace a = nfh84::assets;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x); std::abort(); } } while (false)

int main(int argc, char** argv) {
    if (argc != 2) {
        std::fputs("Usage: test_real_peep_visual <existing gamedata.bnd>\n",stderr);
        return 2;
    }
    const auto bnd = nfh::bnd::Archive::open(argv[1]);
    const auto xml = [&](const char* member) {
        const auto bytes=bnd.read(member);
        return std::string(bytes.begin(),bytes.end());
    };
    const auto genericObjects=a::parseObjectsXml(xml("generic/objects.xml"));
    const auto peepObjects=a::parseObjectsXml(xml("level_peep/objects.xml"));
    const auto genericAnims=a::parseAnimsXml(xml("generic/anims.xml"));
    const auto peepAnims=a::parseAnimsXml(xml("level_peep/anims.xml"));
    const auto genericGfx=a::parseNativeGfxDataXml(xml("generic/gfxdata.xml"));
    const auto peepGfx=a::parseNativeGfxDataXml(xml("level_peep/gfxdata.xml"));
    const auto woody=bind_frame(genericObjects,genericAnims,genericGfx,{"woody","start",0});
    CHECK(woody && woody.binding->gfx_object=="woody");
    CHECK(woody.binding->image=="w_triumph_0022.tga" && woody.binding->scope==OffsetScope::primary);
    CHECK(woody.binding->offset.x==420 && woody.binding->offset.y==336);
    const auto neighbor2=bind_frame(peepObjects,peepAnims,peepGfx,{"neighbor2","stuk",0},&genericGfx);
    CHECK(neighbor2 && neighbor2.binding->gfx_object=="neighbor");
    CHECK(neighbor2.binding->image=="N_hammer_001.tga" && neighbor2.binding->scope==OffsetScope::primary);
    CHECK(neighbor2.binding->offset.x==439 && neighbor2.binding->offset.y==309);
    const auto shared=bind_frame(peepObjects,peepAnims,peepGfx,{"neighbor","eshock",32},&genericGfx);
    CHECK(shared && shared.binding->scope==OffsetScope::supplement);
    CHECK(shared.binding->image=="n_shout_hard2_0000.tga");
    CHECK(shared.binding->offset.x==413 && shared.binding->offset.y==340);
    CHECK(bind_frame(peepObjects,peepAnims,peepGfx,{"neighbor","eshock",32}).error==FrameError::no_offset);
    CHECK(bind_frame(peepObjects,peepAnims,peepGfx,{"anc/ark","open",0}).error==FrameError::no_frame);
    const auto tga = [&](const a::ObjectIndex& defs, const a::AnimationIndex& anims,
                         const a::NativeGfxIndex& gfx, std::string_view object,
                         std::string_view clip, const char* image, PointI offset) {
        const auto bound=bind_frame(defs,anims,gfx,{object,clip,0});
        CHECK(bound && bound.binding->image==image);
        CHECK(bound.binding->offset.x==offset.x && bound.binding->offset.y==offset.y);
        return bound;
    };
    const auto firstDoor=tga(peepObjects,genericAnims,genericGfx,"room3/room2","woody_enter",
                             "w_enter_0006.tga",{350,258});
    const auto secondDoor=tga(peepObjects,genericAnims,genericGfx,"room2/room3","woody_leave",
                              "w_enter_0000.tga",{586,258});
    const auto arkActor=tga(genericObjects,genericAnims,genericGfx,"woody","take0",
                            "w_itemfound0_0000.tga",{413,332});
    const auto normalActor=tga(peepObjects,peepAnims,peepGfx,"neighbor","phone",
                               "n_phone_0000.tga",{424,310});
    const auto gluedActor=tga(peepObjects,peepAnims,peepGfx,"neighbor","burn",
                              "n_burn_0000.tga",{422,300});
    for (const char* clip : {"ms","empty","open"})
        CHECK(bind_frame(peepObjects,peepAnims,peepGfx,{"anc/ark",clip,0}).error==FrameError::no_frame);
    CHECK(bind_frame(peepObjects,peepAnims,peepGfx,{"kit/binoculars","ms",0}).error==FrameError::no_frame);
    CHECK(bind_frame(peepObjects,peepAnims,peepGfx,{"kit/binoculars_glue","inv",0}).error==FrameError::no_animation);
    CHECK(bind_frame(peepObjects,peepAnims,peepGfx,{"kit/binoculars_glue","ms2",0}).error==FrameError::no_animation);
    const auto listed=bnd.names();
    const a::ArchiveNames names(listed.begin(),listed.end());
    for (const auto* bound : {&woody,&firstDoor,&secondDoor,&arkActor,&normalActor,&gluedActor})
        CHECK(!exact_frame_member(*bound->binding,names));
    for (const char* cue : {"sfx/door_open1.wav","sfx/door_close1.wav","sfx/na_fire2.wav","sfx/install1.wav"})
        CHECK(!bnd.contains(cue));
    std::puts("Real gamedata Peep: exact door, Ark and binoculars frame metadata confirmed; missing object frames and absent asset members fail closed.");
}

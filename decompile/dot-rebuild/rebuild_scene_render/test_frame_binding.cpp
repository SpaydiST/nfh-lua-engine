#include "frame_binding.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <vector>

using namespace nfh::b84::scene_render;
namespace a = nfh84::assets;
namespace d = nfh::b84::tga;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x); std::abort(); } } while (false)

int main() {
    // All images and offsets here are intentionally synthetic. The separate
    // real-metadata check validates the supplied archive without bundling it.
    const auto defs = a::parseObjectsXml(
        "<actor name='second' gfx='shared'/><object name='invisible'/>");
    const auto anims = a::parseAnimsXml(
        "<all_objects><object name='shared'><animation name='example' type='oneshot'>"
        "<frame gfx='Frame.TGA'/><frame gfx='unique.tga'/><frame/>"
        "</animation><animation name='empty' type='oneshot'/></object></all_objects>");
    const auto primary = a::parseNativeGfxDataXml(
        "<object name='shared'><gfxdata><file image='Frame.TGA' offset='-2/-6'/></gfxdata></object>"
        "<object name='other'><gfxdata><file image='unique.tga' offset='999/999'/></gfxdata></object>");
    const auto supplement = a::parseNativeGfxDataXml(
        "<object name='shared'><gfxdata><file image='unique.tga' offset='-30/20'/>"
        "<file image='Frame.TGA' offset='-2/-6'/></gfxdata></object>");
    const auto conflict = a::parseNativeGfxDataXml(
        "<object name='shared'><gfxdata><file image='Frame.TGA' offset='1/2'/></gfxdata></object>");

    const auto visible = bind_frame(defs,anims,primary,{"second","example",0},&supplement);
    CHECK(visible && visible.error==FrameError::none);
    CHECK(visible.binding->gfx_object=="shared" && visible.binding->image=="Frame.TGA");
    CHECK(visible.binding->offset.x==-2 && visible.binding->offset.y==-6);
    CHECK(visible.binding->scope==OffsetScope::identical);
    CHECK(bind_frame(defs,anims,primary,{"second","example",0}).binding->scope==OffsetScope::primary);
    const auto use_supplement=bind_frame(defs,anims,primary,{"second","example",1},&supplement);
    CHECK(use_supplement && use_supplement.binding->scope==OffsetScope::supplement);
    CHECK(use_supplement.binding->offset.x==-30 && use_supplement.binding->offset.y==20);
    CHECK(bind_frame(defs,anims,primary,{"second","example",1}).error==FrameError::no_offset);
    CHECK(bind_frame(defs,anims,primary,{"second","example",2}).error==FrameError::no_frame_gfx);
    CHECK(bind_frame(defs,anims,primary,{"second","empty",0}).error==FrameError::no_frame);
    CHECK(bind_frame(defs,anims,primary,{"second","example",3}).error==FrameError::no_frame);
    CHECK(bind_frame(defs,anims,primary,{"second","Example",0}).error==FrameError::no_animation);
    CHECK(bind_frame(defs,anims,primary,{"SECOND","example",0}).error==FrameError::no_object);
    CHECK(bind_frame(defs,anims,primary,{"invisible","example",0}).error==FrameError::no_gfx_object);
    CHECK(bind_frame(defs,anims,primary,{"second","example",0},&conflict).error==FrameError::conflicting_offset);

    const auto pos=frame_origin(*visible.binding,{25,57},{-2,0},{20,50});
    CHECK(pos && pos->x==1 && pos->y==1);
    CHECK(!frame_origin(*visible.binding,{INT32_MAX,INT32_MIN},{7,0},{0,1}));
    const a::ArchiveNames similar{"frame.tga","shared/Frame.TGA","level/Frame.TGA"};
    const a::ArchiveNames exact{"Frame.TGA"};
    CHECK(!exact_frame_member(*visible.binding,similar));
    CHECK(exact_frame_member(*visible.binding,exact)=="Frame.TGA");

    d::Bytes tga(18,0);
    tga[2]=2; tga[12]=2; tga[14]=1; tga[16]=32; tga[17]=0x28;
    tga.insert(tga.end(),{0,0,200,255,20,180,0,128});
    CHECK(prepare_frame(*visible.binding,similar,"shared/Frame.TGA",tga,*pos,4,Alpha::straight).error==
          PrepareError::unverified_member);
    CHECK(prepare_frame(*visible.binding,exact,"Frame.TGA",tga,*pos,5,Alpha::straight).error==
          PrepareError::unsupported_layer);
    CHECK(prepare_frame(*visible.binding,exact,"Frame.TGA",tga,*pos,7,Alpha::straight).error==
          PrepareError::unsupported_layer);
    const auto bad=prepare_frame(*visible.binding,exact,"Frame.TGA",{},*pos,4,Alpha::straight);
    CHECK(bad.error==PrepareError::texture_error && bad.texture_error==d::Error::truncated);
    const auto visual=prepare_frame(*visible.binding,exact,"Frame.TGA",tga,*pos,4,Alpha::straight);
    CHECK(visual && visual.frame->bucket==Bucket::four);
    CHECK((visual.frame->pixels.rgba==d::Bytes{200,0,0,255,0,180,20,128}));

    d::Bytes actual(4*3*4,24), expected=actual;
    // At (1,1) and (2,1) in a 4-pixel-wide target.
    const std::uint8_t expected_row[]{0,0,200,255,22,102,12,128};
    std::copy(std::begin(expected_row),std::end(expected_row),expected.begin()+20);
    CHECK(compose({visual.frame->sprite()},{visual.frame->draw()},{4,3},
                  {actual.data(),actual.size(),0,16},{0,0,4,3})==Error::none);
    CHECK(actual==expected);

    std::puts("Build 84 visual binding: exact scope and frame, missing/conflicting assets, signed origin, layer guard, TGA -> scene pixels: OK");
}

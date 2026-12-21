#include "scene_assets.hpp"
#include "scene_bindings.hpp"
#include "../rebuild_scene_render/scene_render.hpp"
#include <cassert>
#include <filesystem>
#include <iostream>
int main(int argc,char** argv){
    if(argc!=2)return 2;
    const auto data=std::filesystem::path(argv[1]);
    const auto archive=nfh::bnd::Archive::open(data/"gamedata.bnd");
    const nfh::rebuild::SceneBindings binds(archive,"level_test");
    const auto first=binds.frame("woody","idle",0);
    assert(first=="room/texture.tga");
    assert(!binds.frame("woody","idle",1));
    const auto scoped=binds.frame("woody","idle",2);
    assert(scoped=="hero/w_start.tga");
    assert(!binds.frame("bad","idle",0));
    assert(!binds.frame("ambiguous","idle",0));
    assert(!binds.frame("woody","missing",0));
    nfh::rebuild::SceneAssets gfx(data);
    const auto scopedImage=gfx.sprite(*scoped);
    assert(scopedImage && scopedImage.image.rgba==std::vector<std::uint8_t>({0x02,0x04,0x08,0xff}));
    const auto decoded=gfx.sprite(*first);
    assert(decoded && decoded.image.rgba==std::vector<std::uint8_t>({0x20,0x40,0x80,0xff}));
    using namespace nfh::b84::scene_render;
    std::vector<std::uint8_t> bgra(8,11);
    const Sprite sprite{{1,1},decoded.image.rgba.data(),decoded.image.rgba.size(),Alpha::opaque};
    const Draw draw{0,Bucket::three,{1,0}};
    assert(compose({sprite},{draw},{2,1},{bgra.data(),bgra.size(),0,8},{0,0,2,1})==Error::none);
    assert(bgra[0]==11 && bgra[4]==0x80 && bgra[5]==0x40 && bgra[6]==0x20);
    std::cout<<"Explicit scoped object-animation-frame-TGA binding and conflicts OK\n";
}

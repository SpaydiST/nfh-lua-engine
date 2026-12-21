#include "scene_assets.hpp"
#include <cassert>
#include <iostream>
int main(int argc,char** argv){
    if(argc!=2)return 2;
    nfh::rebuild::SceneAssets cache{argv[1]};
    const auto image=cache.sprite("room/texture.tga");
    assert(image && image.image.width==1 && image.image.height==1);
    assert((image.image.rgba==std::vector<std::uint8_t>{0x20,0x40,0x80,0xff}));
    assert(!cache.sprite("room/broken.tga"));
    bool failed=false;
    try{(void)cache.sprite("../room/texture.tga");}catch(const std::invalid_argument&){failed=true;}
    assert(failed);
    failed=false;
    assert(cache.sprite("Room/texture.tga").image.rgba==image.image.rgba);
    try{(void)cache.sprite("texture.tga");}catch(const std::out_of_range&){failed=true;}
    assert(failed);
    failed=false;
    try{(void)cache.sprite("room/duplicate.tga");}catch(const nfh::bnd::AmbiguousMediaMember&){failed=true;}
    assert(failed);
    std::cout<<"Archive to normalized TGA resource tests passed\n";
}

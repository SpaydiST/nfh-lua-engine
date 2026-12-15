#include "scene_assets.hpp"
#include <stdexcept>
#include <string_view>

namespace nfh::rebuild {
namespace {
bool exactTga(std::string_view s) {
    if(s.size()<5 || s.size()>512 || s[s.size()-4]!='.') return false;
    const auto letter=[](char a,char b){return a==b || a==b-'a'+'A';};
    if(!letter(s[s.size()-3],'t')||!letter(s[s.size()-2],'g')||!letter(s.back(),'a'))return false;
    while(!s.empty()){
        const auto slash=s.find('/');
        const auto part=s.substr(0,slash);
        if(part.empty()||part=="."||part=="..")return false;
        for(unsigned char c:part) if(c<32 || c==127 || c=='\\'||c==':')return false;
        if(slash==std::string_view::npos)return true;
        s.remove_prefix(slash+1);
    }
    return false;
}
}
SceneAssets::SceneAssets(const std::filesystem::path& dataDirectory,
                         const std::filesystem::path& graphicsOverride)
 : graphics_(bnd::open_media(bnd::MediaRole::graphics,dataDirectory,graphicsOverride)) {
    if(!graphics_.get())throw std::runtime_error(graphics_.detail);
}
b84::tga::Result SceneAssets::sprite(const std::string& name) const {
    if(!exactTga(name))throw std::invalid_argument("sprite requires an exact relative TGA entry");
    const auto physical=graphics_.get()->media_member(name);
    if(physical.empty())throw std::out_of_range("sprite not present");
    return b84::tga::decode(graphics_.get()->read(physical));
}
}

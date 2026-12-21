// Optional full-pack check. No original executable, extraction, writes, or
// baked-in counts/fingerprints. The sibling scene probes check XML binding.
#include "../rebuild_audio/pcm_wave.hpp"
#include "../rebuild_bnd/media_archives.hpp"
#include "../rebuild_tga/tga.hpp"
#include <iostream>
#include <map>
#include <set>

namespace {
bool inspect(const std::filesystem::path& file,nfh::bnd::MediaRole role){
    const bool graphics=role==nfh::bnd::MediaRole::graphics;
    const auto source=nfh::bnd::open_media(role,{},file);
    if(!source.get()){
        std::cerr<<file.filename()<<": "<<source.detail<<'\n';
        return false;
    }
    const auto& archive=*source.get();
    std::size_t decoded=0,failed=0,mp3=0,other=0,mixed=0,collisions=0;
    std::map<unsigned,std::size_t> rates;
    std::set<std::string> seen;
    for(const auto& item:archive.names()){
        if(item.back()=='/')continue;
        std::string key=item;
        for(auto& c:key)if(c>='A' && c<='Z')c+='a'-'A';
        if(key!=item)++mixed;
        if(!seen.insert(key).second)++collisions;
        try{
            const auto bytes=archive.read(item); // Includes size, local header, deflate and CRC checks.
            const auto suffix=key.size()>=4?key.substr(key.size()-4):std::string{};
            if(graphics && suffix==".tga"){
                const auto image=nfh::b84::tga::decode(bytes);
                if(!image)throw std::runtime_error(nfh::b84::tga::error_message(image.error));
                ++decoded;
            }else if(!graphics && suffix==".wav"){
                const auto pcm=nfh::b84::audio::inspect_pcm(bytes);
                ++rates[pcm.frames_per_second];
                ++decoded;
            }else if(!graphics && suffix==".mp3")++mp3;
            else ++other;
        }catch(const std::runtime_error& error){
            if(++failed<=8)std::cerr<<item<<": "<<error.what()<<'\n';
        }
    }
    std::cout<<file.filename()<<" "<<(graphics?"tga_decoded":"wav_inspected")<<"="<<decoded
             <<" failed="<<failed<<" mp3_crc_only="<<mp3<<" other_crc_only="<<other
             <<" mixed_case="<<mixed<<" folded_collisions="<<collisions;
    for(const auto& hz:rates)std::cout<<" "<<hz.first<<"Hz="<<hz.second;
    std::cout<<'\n';
    return decoded!=0 && !failed;
}
}

int main(int argc,char** argv){
    if(argc<3){
        std::cerr<<"Usage: test_media_census GFX_BND SFX_BND [OTHER_SFX_BND ...]\n";
        return 2;
    }
    bool ok=inspect(argv[1],nfh::bnd::MediaRole::graphics);
    for(int i=2;i<argc;++i)if(!inspect(argv[i],nfh::bnd::MediaRole::sound))ok=false;
    return ok?0:1;
}

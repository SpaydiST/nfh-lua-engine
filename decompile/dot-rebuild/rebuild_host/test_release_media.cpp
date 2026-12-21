#include "host_media.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error Release media verification requires enabled assertions.
#endif

int main(int argc,char** argv){
    if(argc!=4)return 2;
    namespace fs=std::filesystem;
    namespace r=nfh::b84::scene_render;
    using namespace nfh::rebuild;
    RunSession s{fs::path(argv[1])};
    const fs::path data(argv[1]),graphics(argv[2]),sound(argv[3]);
    const bool standard=graphics=="-" && sound=="-";
    assert(s.openStage("level_peep")==OpenStage::opened);
    for(unsigned i=0;i<33;++i)s.advanceScene();
    std::string issue;
    auto media=standard ? HostMedia::bind(s,data,{},{},&issue):HostMedia::bind(s,data,graphics,sound,&issue);
    if(!media){std::cerr<<"HostMedia could not bind: "<<issue<<"\n";return 1;}
    if(!media->hasGraphicsArchive() || !media->hasSoundArchive()){
        std::cerr<<"Graphics: "<<media->graphicsSource().detail<<"; sound: "<<media->soundSource().detail<<"\n";
        return 1;
    }
    const auto activated=media->synchronize(r::Alpha::straight);
    assert(activated && *activated);
    std::vector<std::uint8_t> pixels(512u*512u*4u,0x3c);
    const r::PlaybackDraw pass{true,{-3200,0},{512,512},{pixels.data(),pixels.size(),0,512*4},{0,0,512,512}};
    const auto rendered=media->draw(pass);
    assert(rendered && *rendered);
    const auto woody=std::find_if(rendered->frames.begin(),rendered->frames.end(),[](const auto& frame){return frame.instance=="woody";});
    assert(woody!=rendered->frames.end() && woody->frame && woody->member=="woody/w_triumph_0022.tga");
    if(woody->media!=r::MediaError::none || !woody->queued){
        std::cerr<<"Woody media="<<static_cast<int>(woody->media)<<" format="<<static_cast<int>(woody->format)<<"\n";
        return 1;
    }
    const auto& arc=s.data().levelData();
    const auto meta=arc.read("generic/sfxdata.xml");
    const auto names=r::parse_sound_filenames(std::string(meta.begin(),meta.end()));
    std::size_t present=0,decoded=0;
    for(const auto& key:names){
        if(media->soundSource().get()->media_member(key).empty())continue;
        ++present;
        const auto candidate=r::load_scene_cue(key,names,media->soundSource().get());
        if(candidate.cue){assert(!candidate.cue->bytes.empty());++decoded;}
        if(decoded>=8)break; // validate representative registered samples, not all sounds
    }
    if(!decoded){std::cerr<<"Registered sound samples found="<<present<<" decoded=0\n";return 1;}
    const auto changed=[&]{return std::any_of(pixels.begin(),pixels.end(),[](auto n){return n!=0x3c;});};
    bool visible=changed();
    if(!visible && woody->origin){
        // Rendering can be tested independently of choosing the game's camera.
        auto repaint=pass;
        repaint.advance=false;
        repaint.target_adjustment={pass.target_adjustment.x-woody->origin->x+100,pass.target_adjustment.y-woody->origin->y+100};
        const auto reframed=media->draw(repaint);
        assert(reframed && *reframed && reframed->cues.empty());
        visible=changed();
    }
    if(!visible){std::cerr<<"Decoded and queued, but no pixels inside the test viewport\n";return 1;}
    std::cout<<"RELEASE_MEDIA_OK layout="<<(standard?"data":"explicit")
             <<" frame="<<woody->member<<" pixels=changed registered_pcm_samples="<<decoded<<"\n";
}

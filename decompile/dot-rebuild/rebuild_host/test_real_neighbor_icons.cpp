#include "episode_snapshot.hpp"
#include <cassert>
#include <iostream>

using namespace nfh::rebuild;
int main(int argc,char** argv){
    if(argc!=2 && argc!=3)return 2;
    const std::filesystem::path data=argv[1], pack=argc==3?argv[2]:"";
    const SceneAssets art(data,pack);
    RunSession s(data,true);
    ui::Screen screen(s.data().levelData(),art);
    constexpr auto bytes=ui::width*ui::worldHeight*4;
    const std::vector<std::uint8_t> world(bytes,40);
    for(const auto* name:{"level_peep","level_mail","level_sofa"}){
        assert(s.openStage(name)==OpenStage::opened);
        ui::State u;u.open();
        assert(s.neighborTopic().empty());
        auto sample=ui::snapshot(u,s,"");
        for(unsigned n=0;n<1600 && sample.neighborTopic.empty() && !s.terminalReport();++n){
            s.advanceScene();
            sample=ui::snapshot(u,s,"");
        }
        assert(!sample.neighborTopic.empty());
        const auto* def=s.bindings()->cursorObject(sample.neighborTopic);
        assert(def && def->kind==nfh84::assets::DefKind::icon && def->gfxKey);
        const auto sprite=art.sprite(*def->gfxKey);
        assert(sprite && sprite.image.width>0 && sprite.image.height>0);
        const auto& painted=screen.render(u,s.data().catalog(),sample,world);
        const auto point=ui::Point{30,494};const auto click=painted.hit(point);
        const auto with=painted.pixels;
        const auto topic=sample.neighborTopic;
        sample.neighborTopic.clear();
        const auto& clear=screen.render(u,s.data().catalog(),sample,world);
        assert(clear.hit(point)==click); // an icon is decorative, not a control
        unsigned changed=0;
        for(int y=0;y<ui::height;++y)for(int x=0;x<ui::width;++x){
            const auto i=(y*ui::width+x)*4;
            if(std::equal(with.begin()+i,with.begin()+i+4,clear.pixels.begin()+i))continue;
            assert(x<sprite.image.width && y>=466 && y<466+sprite.image.height);
            ++changed;
        }
        assert(changed>50);
        std::cout<<"NATIVE_TOPIC_ICON_OK "<<name<<" topic="<<topic<<" "<<*def->gfxKey<<" "<<changed<<" pixels\n";
    }
}

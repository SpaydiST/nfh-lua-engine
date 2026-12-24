// Draws every page of the menu for every level of a data folder and reports
// what cannot be drawn: test_menu_pages DATA
#include "episode_ui.hpp"
#include "run_session.hpp"
#include "episode_snapshot.hpp"
#include "../rebuild_scene_render/scene_camera.hpp"
#include <iostream>
using namespace nfh::rebuild;
int main(int argc,char** argv){
    if(argc<2)return 2;
    const std::filesystem::path data=argv[1];
    HostSession session(data);
    const auto& catalog=session.catalog();
    const SceneAssets art(data);
    ui::Screen screen(session.levelData(),art);
    const std::vector<std::uint8_t> world(ui::width*ui::worldHeight*4,30);
    int bad=0;
    const auto draw=[&](const char* what,const ui::State& s,const ui::Snapshot& run){
        try{(void)screen.render(s,catalog,run,world);}
        catch(const std::exception& e){++bad;std::cout<<"  "<<what<<' '<<run.stage<<": "<<e.what()<<'\n';}
    };
    ui::State s;
    ui::Snapshot none;
    using ui::Page;
    for(const auto& [name,page]:{std::pair{"splash",Page::splash},std::pair{"title",Page::title},std::pair{"credits",Page::credits},
                                 std::pair{"options",Page::options},std::pair{"loading",Page::loading}}){s.page=page;draw(name,s,none);}
    for(std::size_t i=0;i<catalog.levels.size();++i){
        ui::Snapshot run;run.stage=catalog.levels[i].name;
        s.selected=i;
        for(const auto& [name,page]:{std::pair{"selection",Page::selection},std::pair{"pause",Page::pause},std::pair{"play",Page::play}}){
            s.page=page;draw(name,s,run);
        }
        s.page=Page::result;
        for(const char* outcome:{"won","lost"}){run.outcome=outcome;draw(outcome,s,run);}
        if(!screen.prepareEpisodeIntro(run.stage))std::cout<<"  no title card for "<<run.stage<<'\n';
    }
    // The same, in a run opened the way the game opens it.
    for(const auto& level:catalog.levels){
        RunSession run(data,true);
        const auto opened=run.openStage(level.name,true,RunSession::IntroGate::waitForPresentation);
        if(opened==OpenStage::locked)continue;
        if(opened!=OpenStage::opened){++bad;std::cout<<"  open "<<level.name<<": "<<run.data().lastError()<<'\n';continue;}
        ui::State now;now.page=ui::Page::play;
        // Its very first picture, before the title card, as in refreshLiveMedia.
        std::string issue;
        const auto media=HostMedia::bind(run,data,{},{},&issue);
        const auto say=[&](const std::string& what){++bad;std::cout<<"  picture "<<level.name<<": "<<what<<'\n';};
        if(!media){if(level.name.rfind("tutorial",0)!=0)say("no media, "+issue);}
        else{
            nfh::b84::scene_render::SceneCamera camera;
            const auto* room=run.data().observedRoom();
            if(!room)say("no room");
            else if(!camera.bindScene({ui::width,ui::worldHeight},run.data().active()->layout,*room))say("no camera");
            const auto ready=media->synchronize(nfh::b84::scene_render::Alpha::straight);
            if(!ready || !*ready)say("not in step "+(ready?std::to_string(static_cast<int>(ready->error)):"at all"));
            auto pixels=world;
            const auto drawn=media->draw({false,camera.adjustment(),{ui::width,ui::worldHeight},
                {pixels.data(),pixels.size(),0,ui::width*4},{0,0,ui::width,ui::worldHeight}});
            if(!drawn || !*drawn)say("not drawn "+(drawn?std::to_string(static_cast<int>(drawn->error)):"at all"));
            if(!media->hasHouseBackground())say("no house "+std::string(media->houseMember())+" "+
                std::to_string(static_cast<int>(media->houseError())));
        }
        (void)run.acknowledgeEpisodeIntro(run.sceneSerial());
        for(int i=0;i<120;++i)run.advanceScene();
        draw("live",now,ui::snapshot(now,run,""));
    }
    std::cout<<(bad?"MENU_BAD ":"MENU_OK ")<<catalog.levels.size()<<" levels\n";
    return bad?1:0;
}

#include "episode_snapshot.hpp"
#include "diagnostic_pointer.hpp"
#include "../rebuild_scene_render/scene_camera.hpp"
#include "../rebuild_integration/campaign_catalog.hpp"
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error UI verification requires assertions.
#endif
namespace ui=nfh::rebuild::ui;
using namespace nfh::rebuild;
using ui::Command;
using ui::Page;
using ui::Target;
namespace {
bool has(const ui::Frame& f,const std::string& value) {
    return std::any_of(f.labels.begin(),f.labels.end(),[&](const auto& row){return row.text==value;});
}
void geometry(){
    assert(!ui::fit(0,200).map(0,0));
    assert(!ui::fit(3,2).map(0,0));
    const auto native=ui::fit(800,600);
    assert(native.left==0 && native.top==0 && native.right==800 && native.bottom==600);
    for(int y=0;y<600;++y)
        for(int x=0;x<800;++x){
            const auto mapped=native.map(x,y);
            assert(mapped && mapped->x==x && mapped->y==y);
        }
    for(const auto w:{800,801,980,1200,1600,1920,3840}){
        const auto v=ui::fit(w,900);
        assert(v.right-v.left==800 && v.bottom-v.top==600);
        assert(!v.map(v.left-1,v.top) && !v.map(v.right,v.top) && !v.map(v.left,v.bottom));
        assert(v.map(v.right-1,v.bottom-1)->x==799 && v.map(v.right-1,v.bottom-1)->y==599);
        assert(v.map(v.left+320,v.top+512)->y==512 && v.map(v.left+320,v.top+511)->y==511);
    }
    const auto small=ui::fit(800,566);
    assert(small.left==24 && small.right==776 && small.top==1 && small.bottom==565);
    assert(small.map(400,283)->x==400 && small.map(400,283)->y==300);
    assert(ui::fit(600,1200).map(300,600)->x==400);
    assert(ui::timer(0,3600)=="5:00" && ui::timer(12,3600)=="4:59");
    assert(ui::timer(0,0)=="--:--" && ui::timer(3601,3600)=="0:00");
    assert(ui::timer(3599,3600)=="0:01");
    ui::State state;
    state.open();state.pause(true);assert(state.resume());assert(!state.resume());
    state.pause(false);assert(!state.resume() && state.page==Page::play);
    state.mouse.pressed={Command::item,"egg"};
    assert(state.mouse.release({Command::item,"soap"}).command==Command::none);
}
void launchBoundary(ui::Screen& screen,ui::Catalog catalog){
    ui::State u;
    const auto paint=[&]() -> const ui::Frame& {return screen.render(u,catalog,{},{});};
    const auto peep=paint().hit({35,208}),sofa=paint().hit({124,208});
    const auto arrow=paint().hit({729,543});
    assert(peep.command==Command::stage && sofa.command==Command::stage);
    assert(arrow.command==Command::start && arrow.name==peep.name);
    const auto click=[&](const Target& hit,bool twice){
        u.mouse.press(hit,twice);
        return u.mouse.release(hit);
    };
    assert(click(peep,false)==peep);
    assert(click(sofa,true)==sofa); // neighbouring tile is not a double activation
    u.mouse.press(sofa,true);
    assert(u.mouse.release(peep).command==Command::none);
    assert(click(peep,true)==peep);
    u.cancelInput(); // application loses focus in the middle of the sequence
    assert(click(peep,true)==peep && click(peep,true)==arrow);
    assert(click({Command::world,"level_peep"},true).command==Command::world);
    assert(click({Command::item,"egg"},true).command==Command::item);
    assert(!u.requestOpen({Command::restart},catalog,"level_peep",0));
    assert(!u.requestOpen({Command::start,sofa.name},catalog,"",0));
    assert(u.requestOpen(arrow,catalog,"",0) && !u.requestOpen(arrow,catalog,"",0));
    u.selected=1;
    assert(!u.takeOpen(catalog,"",0));
    u.selected=0;
    assert(u.requestOpen(arrow,catalog,"",0));
    catalog.sets.at(1).state=nfh::b84::rebuild::SetState::locked;
    assert(!u.takeOpen(catalog,"",0));
    assert(!u.requestOpen(arrow,catalog,"",0));
    assert(click(paint().hit({35,208}),true).command==Command::none);
    catalog.sets.at(1).state=nfh::b84::rebuild::SetState::playable;
    assert(u.requestOpen(arrow,catalog,"",0));
    assert(u.optionsCommand(Command::options) && u.optionsCommand(Command::cancelOptions));
    assert(!u.takeOpen(catalog,"",0));
    assert(u.requestOpen(arrow,catalog,"",0));
    u.cancelInput();
    assert(!u.takeOpen(catalog,"",0));
    u.open();u.pause(true);
    assert(!u.requestOpen(arrow,catalog,"level_peep",1));
    assert(u.requestOpen({Command::restart},catalog,"level_peep",1));
    assert(!u.takeOpen(catalog,"level_peep",2));
    assert(u.requestOpen({Command::restart},catalog,"level_peep",2));
    assert(!u.takeOpen(catalog,"level_sofa",2));
    assert(u.requestOpen({Command::restart},catalog,"level_peep",2));
    assert(u.takeOpen(catalog,"level_peep",2)=="level_peep");
    assert(!u.takeOpen(catalog,"level_peep",2));
    std::cout<<"UI_REQUESTS_OK double click, one-shot launch, focus, locks and stale scenes\n";
}
void preferences(ui::Screen& screen,const ui::Catalog& catalog){
    ui::Settings draft;
    assert(!draft.editing() && !draft.committed().masterMute && draft.committed().timeLimit);
    assert(!draft.apply() && !draft.toggleTimeLimit());
    draft.toggleMasterMute();assert(draft.committed().masterMute);
    assert(draft.begin() && !draft.begin());
    draft.toggleMasterMute();assert(draft.toggleTimeLimit());
    assert(!draft.preview().masterMute && !draft.preview().timeLimit);
    assert(draft.committed().masterMute && draft.committed().timeLimit);
    draft.cancel();
    assert(draft.preview().masterMute && draft.preview().timeLimit && !draft.apply());

    ui::State u;
    ui::Snapshot run;
    run.stage="level_mail";
    const auto paint=[&]() -> const ui::Frame& {return screen.render(u,catalog,run,{});};
    const auto click=[&](ui::Point p,Command cmd) {
        const auto hit=paint().hit(p);assert(hit.command==cmd);
        u.mouse.press(hit);
        assert(u.optionsCommand(u.mouse.release(paint().hit(p)).command));
    };
    assert(!u.optionsCommand(Command::acceptOptions));
    assert(u.optionsCommand(Command::options) && u.page==Page::options);
    const auto& original=paint();
    const auto originalPixels=original.pixels;
    assert(has(original,"Time Limit") && has(original,"Overall Volume"));
    assert(has(original,"OK") && has(original,"Cancel"));
    assert(!has(original,"High Sound Quality") && !has(original,"Music Volume"));
    assert(original.hit({295,388}).command==Command::none);
    assert(original.hit({296,388}).command==Command::toggleTime);
    assert(original.hit({545,404}).command==Command::toggleTime);
    assert(original.hit({546,404}).command==Command::none);
    assert(original.hit({296,405}).command==Command::none);
    assert(original.hit({257,293}).command==Command::none); // unsupported music
    assert(original.hit({283,342}).command==Command::none); // no reset
    assert(original.hit({322,419}).command==Command::none); // no trick camera
    u.mouse.hot={Command::toggleTime};
    assert(has(paint(),"The time limit makes the game more challenging."));
    click({340,396},Command::toggleTime);
    click({269,260},Command::toggleMute);
    assert(paint().pixels!=originalPixels);
    assert(!u.settings.preview().timeLimit && u.settings.preview().masterMute);
    assert(u.settings.committed().timeLimit && !u.settings.committed().masterMute);
    click({311,467},Command::cancelOptions);
    assert(u.page==Page::selection && has(paint(),"5:00"));
    assert(!u.settings.editing() && !u.settings.committed().masterMute);
    u.open();u.selectedItem="marker";u.first=1;
    assert(!u.optionsCommand(Command::options));
    u.pause(true);
    click({88,354},Command::options);
    assert(u.page==Page::options && u.settings.editing());
    assert(!u.optionsCommand(Command::options));
    click({298,389},Command::toggleTime);
    click({283,253},Command::toggleMute);
    click({412,460},Command::acceptOptions);
    assert(u.settings.committed().masterMute && !u.settings.committed().timeLimit);
    assert(u.page==Page::pause && u.startedWithLimit && has(paint(),"5:00"));
    assert(u.resume() && u.selectedItem=="marker" && u.first==1);
    u.change(Page::selection);assert(has(paint(),"--:--"));
    u.open();assert(!u.startedWithLimit);
    u.pause(false);click({60,353},Command::options);
    click({300,390},Command::toggleTime);
    u.change(Page::selection); // forcing navigation discards the draft
    assert(!u.settings.editing() && !u.settings.committed().timeLimit);
    assert(!u.optionsCommand(Command::acceptOptions));
    std::cout<<"UI_OPTIONS_OK native XML, hover, mute, limit next launch, apply/cancel and pause ownership\n";
}
// Exercise the portable presentation boundary against a real session, not
// injected scores/items. The remaining typed actions use the host's secondary
// named-action menu, at the same clock positions as the existing Mail replay.
void live(const std::filesystem::path& data,const std::filesystem::path& graphics,const SceneAssets& art){
    RunSession s(data,true);
    ui::Screen screen(s.data().levelData(),art);
    ui::State u;
    const auto& catalog=s.data().catalog();
    std::vector<std::uint8_t> world(ui::width*ui::worldHeight*4,24);
    std::unique_ptr<HostMedia> media;
    ui::draw::SceneCamera camera;
    const auto paint=[&]() -> const ui::Frame& {
        return screen.render(u,catalog,ui::snapshot(u,s,""),world);
    };
    const auto press=[&](ui::Point p,Command expected){
        const auto hit=paint().hit(p);
        assert(hit.command==expected);
        u.mouse.press(hit);
        const auto sent=u.mouse.release(paint().hit(p));
        assert(sent==hit);
        return sent.name;
    };
    const auto scene=[&](std::optional<ui::draw::PointI> point={}){
        const auto* room=s.data().observedRoom();
        const auto* level=s.data().active();
        assert(room && level && media && media->boundTo(s) && media->hasGraphicsArchive() && media->hasHouseBackground());
        assert(camera.updateScene({ui::width,ui::worldHeight},level->layout,*room,point,s.startupPending(),s.sceneFrame(),false));
        if(point){
            const auto a=camera.adjustment();
            camera.pan({a.x+room->offset.x+point->x-ui::width/2,a.y+room->offset.y+point->y-ui::worldHeight/2});
        }
        const auto ready=media->synchronize(ui::draw::Alpha::straight);assert(ready&&*ready);
        const auto composition=media->draw({false,camera.adjustment(),{ui::width,ui::worldHeight},
            {world.data(),world.size(),0,ui::width*4},{0,0,ui::width,ui::worldHeight}});
        assert(composition && *composition);
        const auto& frame=paint();
        assert(std::equal(world.begin(),world.begin()+ui::width*456*4,frame.pixels.begin()));
    };
    const auto open=[&](const std::string& id){
        assert(s.openStage(id,u.settings.committed().timeLimit)==OpenStage::opened);
        u.open();
        media=HostMedia::bind(s,data,graphics);
        camera={};
        scene();
        assert(ui::snapshot(u,s,"").items.empty());
        assert(!s.sceneFrame() && ui::snapshot(u,s,"").time==(u.startedWithLimit?"5:00":"--:--"));
    };
    for(std::size_t n=0;n<catalog.levels.size();++n){
        u.change(Page::selection);
        const ui::Point tile{35+87*static_cast<int>(n),208};
        const auto name=press(tile,Command::stage);
        assert(name==catalog.levels[n].name);
        u.selected=n;
        const auto serial=s.sceneSerial();
        Target start;
        if(n==1){
            u.mouse.press(paint().hit(tile),true);
            start=u.mouse.release(paint().hit(tile));
        }else start={Command::start,press({729,543},Command::start)};
        assert(start.command==Command::start && name==start.name);
        assert(u.requestOpen(start,catalog,s.data().activeId(),serial));
        start.name.clear(); // the request must own the name
        assert(u.page==Page::selection && s.sceneSerial()==serial);
        const auto posted=u.takeOpen(catalog,s.data().activeId(),s.sceneSerial());
        assert(posted && name==*posted && !u.takeOpen(catalog,s.data().activeId(),s.sceneSerial()));
        open(*posted);
    }
    assert(s.data().activeId()=="level_mail");
    const auto until=[&](unsigned frame){
        while(s.sceneFrame()<frame){
            const auto before=s.sceneFrame();
            assert(!s.terminalReport());s.advanceScene();assert(s.sceneFrame()==before+1);
        }
        assert(s.sceneFrame()==frame);
    };
    until(56);
    s.enableWalkPacer(1000);
    press({757,505},Command::pause);u.pause(s.walkPacerEnabled());s.disableWalkPacer();
    assert(!s.pollWalk(4000) && s.sceneFrame()==56 && !s.walkPacerEnabled());
    press({75,190},Command::resume);assert(u.resume());s.enableWalkPacer(4000);
    assert(!s.pollWalk(4001) && s.sceneFrame()==56);
    s.disableWalkPacer();
    const auto drain=[&]{
        const auto busy=[&]{return s.doorCommandPending() || s.arkCommandPending() || s.hideCommandPending() ||
            s.combineCommandPending() || (s.actor() && s.actor()->target().has_value());};
        assert(busy());
        for(unsigned i=0;i<800 && busy();++i)until(s.sceneFrame()+1);
        assert(!busy() && !s.terminalReport());
    };
    const auto pointAction=[&](ui::draw::PointI p) {
        scene(p);
        const auto* room=s.data().observedRoom();
        const auto adjustment=camera.adjustment();
        const ui::Point client{p.x+room->offset.x+adjustment.x,p.y+room->offset.y+adjustment.y};
        assert(press(client,Command::world)==s.data().activeId());
        const auto projected=camera.roomPoint({client.x,client.y},room->name);
        assert(projected && projected->x==p.x && projected->y==p.y);
        assert(dispatchDiagnosticPointer(s,*media,*projected,u.selectedItem).result==DiagnosticPointerResult::action);
        drain();
    };
    pointAction({660,340});
    const auto select=[&](std::string_view item){
        const auto snapshot=ui::snapshot(u,s,"");
        const auto it=std::find(snapshot.items.begin(),snapshot.items.end(),item);
        assert(it!=snapshot.items.end());
        const auto clicked=press({178+75*static_cast<int>(it-snapshot.items.begin()),554},Command::item);
        assert(clicked==item);
        u.inventory({Command::item,clicked},snapshot.items);
        assert(u.selectedItem==item && s.heldItem(item)>0);
    };
    select("mousetrap");pointAction({880,330});paint();
    assert(!s.heldItem("mousetrap") && u.selectedItem.empty());
    using Kind=DiagnosticActionKind;
    const auto choose=[&](Kind kind,std::string_view target,std::string_view item={}){
        if(!item.empty())select(item);
        const auto rows=diagnosticActions(s);
        const auto row=std::find_if(rows.begin(),rows.end(),[&](const auto& r){
            return r.kind==kind && r.item==item && (kind==Kind::route?r.destination:r.target)==target;
        });
        assert(row!=rows.end() && dispatchDiagnosticAction(s,*row));
        drain();paint();
    };
    choose(Kind::combine,"anc/mum","marker");choose(Kind::hide,"anc/wardrobe");
    until(513);choose(Kind::leave,"anc/wardrobe");choose(Kind::route,"kit");
    choose(Kind::take,"kit/fridge");choose(Kind::combine,"kit/microwave","egg");
    choose(Kind::combine,"kit/candlebox","boom");choose(Kind::route,"lir");
    until(1079);
    assert(s.terminalReport() && s.terminalReport()->notice.won);
    const auto& cue=s.terminalReport()->notice.musicCue;
    assert(cue=="music/jingle_success_normal.mp3");
    assert(std::count_if(s.soundRequests().begin(),s.soundRequests().end(),[cue](const auto& event){
        return !event.event && event.exactMusic==cue;
    })==1);
    const auto soundCount=s.soundRequests().size();
    s.advanceScene();
    assert(s.soundRequests().size()==soundCount);
    u.change(Page::result);
    const auto& result=paint();
    assert(has(result,"SUCCESS!") && has(result,"71") && has(result,"4"));
    const auto serial=s.sceneSerial();
    press({355,395},Command::restart);
    assert(u.requestOpen({Command::restart},catalog,s.data().activeId(),serial));
    assert(s.terminalReport() && s.sceneSerial()==serial);
    const auto restart=u.takeOpen(catalog,s.data().activeId(),s.sceneSerial());
    assert(restart && *restart=="level_mail");
    open(*restart);
    assert(s.sceneSerial()>serial && !s.terminalReport() && u.selectedItem.empty());
    for(const auto& level:catalog.levels){
        u.change(Page::selection);
        if(!u.settings.committed().timeLimit){
            assert(u.optionsCommand(Command::options) && u.optionsCommand(Command::toggleTime) &&
                   u.optionsCommand(Command::acceptOptions));
        }
        open(level.name);
        for(int i=0;i<14;++i)s.advanceScene();
        const auto elapsed=s.sceneTimers().elapsed;
        assert(elapsed>0 && s.sceneTimers().limit==3600);
        u.pause(true);
        assert(u.optionsCommand(Command::options) && u.optionsCommand(Command::toggleTime) &&
               u.optionsCommand(Command::acceptOptions));
        assert(s.sceneTimers().elapsed==elapsed && s.sceneTimers().limit==3600 && u.startedWithLimit);
        open(level.name);
        assert(s.sceneTimers().limit==0 && !u.startedWithLimit);
        for(int i=0;i<14;++i)s.advanceScene();
        assert(s.sceneFrame()==14 && s.sceneTimers().elapsed==0 && ui::snapshot(u,s,"").time=="--:--");
    }
    std::cout<<"UI_LIVE_OK three starts, pause/resume, actual 800x512 scene, HUD pickup/use, Mail 71% x4, restart\n";
}
}
int main(int argc,char** argv){
    if(argc!=2 && argc!=3)return 2;
    geometry();
    const std::filesystem::path dir=argv[1];
    const auto bnd=nfh::bnd::Archive::open(dir/"gamedata.bnd");
    const auto data=bnd.read("leveldata.xml");
    auto catalog=readCampaignCatalog({reinterpret_cast<const char*>(data.data()),data.size()});
    const SceneAssets art(dir,argc==3?argv[2]:"");
    ui::Screen screen(bnd,art);
    launchBoundary(screen,catalog);
    ui::State state;
    ui::Snapshot run;
    const std::vector<std::uint8_t> world(ui::width*ui::worldHeight*4,84);
    const auto paint=[&]() -> const ui::Frame& {return screen.render(state,catalog,run,world);};
    const auto& menu=paint();
    assert(menu.hit({35,208}).name=="level_peep" && menu.hit({124,208}).name=="level_sofa");
    assert(menu.hit({248,218}).name=="level_mail" && menu.hit({313,218}).command==Command::none);
    assert(menu.hit({729,543}).command==Command::start && menu.hit({41,542}).command==Command::quit);
    assert(has(menu,"Job Effect") && has(menu,"5:00") && has(menu,"Episode Selection"));
    assert(std::count(menu.pixels.begin(),menu.pixels.end(),20)<static_cast<int>(menu.pixels.size()/2));
    catalog.sets.at(1).state=nfh::b84::rebuild::SetState::locked;
    assert(paint().hit({35,208}).command==Command::none);
    assert(screen.frame().hit({729,543}).command==Command::none);
    catalog.sets.at(1).state=nfh::b84::rebuild::SetState::playable;
    state.selected=1;assert(has(paint(),"TV afternoon"));
    state.selected=2;assert(has(paint(),"Birthday surprises"));
    const SceneBindings peep(bnd,"level_peep"),mail(bnd,"level_mail");
    assert(peep.inventoryImage("egg",nfh84::assets::State::normal)=="gui/inv/i_cable_norm.tga");
    assert(mail.inventoryImage("egg",nfh84::assets::State::normal)!=peep.inventoryImage("egg",nfh84::assets::State::normal));
    state.open();
    run.stage="level_mail";run.bindings=&mail;
    run.items={"mousetrap","marker","egg","soap","toiletpaper","boom"};
    run.time="3:53";run.points=42;run.tricks=2;
    const auto& hud=paint();
    assert(hud.hit({500,311}).command==Command::world && hud.pixels[0]==84);
    assert(hud.hit({739,499}).command==Command::none && hud.hit({764,500}).command==Command::pause);
    assert(hud.hit({165,540}).name=="mousetrap" && hud.hit({315,540}).name=="egg");
    assert(hud.hit({260,524}).command==Command::none && hud.hit({220,598}).command==Command::none);
    assert(has(hud,"3:53")&&has(hud,"42")&&has(hud,"2"));
    const auto pixels=hud.pixels;
    state.inventory(hud.hit({315,540}),run.items);
    assert(state.selectedItem=="egg" && paint().pixels!=pixels);
    state.inventory(hud.hit({556,558}),run.items);
    assert(state.first==1 && paint().hit({473,562}).name=="boom");
    state.inventory(hud.hit({133,558}),run.items);
    assert(!state.first);state.selectedItem="boom";state.reconcile(run.items,true);assert(state.first==1);
    run.items.pop_back();state.reconcile(run.items);assert(!state.first && state.selectedItem.empty());
    state.pause(true);const auto& pause=paint();
    assert(pause.hit({65,180}).command==Command::resume && pause.hit({69,240}).command==Command::restart);
    assert(pause.hit({75,300}).command==Command::episodes && pause.hit({78,399}).command==Command::quit);
    assert(pause.hit({315,540}).command==Command::none && has(pause,"Birthday surprises"));
    assert(state.resume());
    state.change(Page::result);run.outcome="timeover";const auto& end=paint();
    assert(has(end,"TIME'S UP!") && has(end,"42") && end.hit({764,500}).command==Command::none);
    assert(end.hit({355,395}).command==Command::restart && end.hit({487,398}).command==Command::episodes);
    bool rejected=false;
    try{screen.render(state,catalog,run,{});}catch(const std::runtime_error&){rejected=true;}
    assert(rejected);
    preferences(screen,catalog);
    live(dir,argc==3?argv[2]:"",art);
    std::cout<<"Episode UI: 3 real briefings; authored HUD, selection, inventory scrolling, timing, pause and terminal controls OK\n";
}

#include "text_layout.hpp"
#include "display_options.hpp"
#include "settings_file.hpp"
#include "native_cursor.hpp"
#include "episode_snapshot.hpp"
#include "diagnostic_pointer.hpp"
#include "world_pointer.hpp"
#include "../rebuild_scene_render/scene_camera.hpp"
#include "../rebuild_integration/campaign_catalog.hpp"
#include <cassert>
#include <iostream>
#include "camera_input.hpp"

#ifdef NDEBUG
#error UI verification requires assertions.
#endif
namespace ui=nfh::rebuild::ui;
using namespace nfh::rebuild;
using ui::Command;
using ui::Page;
using ui::Target;
namespace {
void dialogDiagnostics(){
    constexpr std::string_view path="dialogs/levelintro.xml";
    assert(ui::requireDialogRoot(path,"dialog","<dialog/>").tag=="dialog");
    const auto error=[&](std::string_view xml){
        try {
            (void)ui::requireDialogRoot(path,"dialog",xml);
        } catch(const std::runtime_error& e){return std::string(e.what());}
        return std::string{};
    };
    assert(error("<layout/>")=="dialogs/levelintro.xml: expected <dialog>, found <layout>");
    // GFXEngine hangs every element on the dialog, wherever its tag stands.
    const auto loose=ui::requireDialogRoot(path,"dialog",
        "<animation name='a'/><dialog gfx='x.tga'><text name='t'><button name='b'/></text></dialog><frame name='f'/>");
    assert(loose.children.size()==4 && ui::attr(loose,"gfx")=="x.tga" && ui::find(loose,"button","b") &&
           ui::find(loose,"frame","f") && !ui::find(loose,"text","none") && ui::child(loose,"text","t").children.empty());
    assert(ui::number("")==0 && ui::number("-12x")==-12 && ui::position(ui::child(loose,"text","none")).x==0);
    assert(error("<dialog>").find("dialogs/levelintro.xml: invalid XML:")==0);
    std::cout<<"UI_DIALOG_ERROR_OK archive member, expected/actual root, malformed XML\n";
}
void persistentSettings(){
    namespace fs=std::filesystem;
    const auto folder=fs::current_path()/"settings-roundtrip-test";
    assert(fs::create_directory(folder));
    struct Cleanup {
        fs::path directory;
        ~Cleanup(){std::error_code e;fs::remove_all(directory,e);}
    } cleanup{folder};
    const auto original=folder/"gameoptions.xml";
    const auto rebuilt=folder/ui::SettingsFile::filename;
    const auto write=[](const fs::path& path,std::string_view text){
        std::ofstream out(path,std::ios::binary);
        out<<text;
        out.close();
        assert(out);
    };
    const auto read=[](const fs::path& path){
        std::ifstream in(path,std::ios::binary);
        assert(in);
        return std::string(std::istreambuf_iterator<char>(in),{});
    };
    write(original,"<gameoptions><screen fullscreen=\"false\"/></gameoptions>");
    const auto originalBytes=read(original);
    assert(!ui::SettingsFile::load(folder));
    ui::State u;
    u.cursorBanksReady=true;
    u.change(Page::play);
    assert(!u.optionsCommand(Command::options));
    for(auto page:{Page::title,Page::selection,Page::pause}){
        u.change(page);
        assert(u.optionsCommand(Command::options));
        assert(u.optionsVolume(Command::masterVolume,27) && u.optionsCommand(Command::toggleTime) &&
               u.optionsCommand(Command::toggleColoredCursors));
        assert(u.optionsCommand(Command::cancelOptions) && u.page==page);
        assert(u.settings.committed().timeLimit && u.settings.committed().masterVolume==96 &&
               !ui::SettingsFile::load(folder));
    }
    assert(u.optionsCommand(Command::options) && u.optionsVolume(Command::masterVolume,27) &&
           u.optionsVolume(Command::musicVolume,58) && u.optionsCommand(Command::toggleMute) &&
           u.optionsCommand(Command::toggleMusicMute) && u.optionsCommand(Command::toggleTime) &&
           u.optionsCommand(Command::toggleColoredCursors) && u.optionsCommand(Command::toggleTrickCamera) &&
           u.optionsCommand(Command::acceptOptions));
    ui::SettingsFile::save(folder,u.settings.committed());
    const auto saved=ui::SettingsFile::load(folder);
    assert(saved && saved->trickCamera && !saved->timeLimit && !saved->coloredCursors && saved->masterMute && saved->musicMute &&
           saved->masterVolume==27 && saved->musicVolume==58);
    ui::State next;
    next.settings.initialize(*saved);
    next.change(Page::selection);
    assert(next.optionsCommand(Command::options) && next.optionsVolume(Command::masterVolume,81) &&
           next.optionsCommand(Command::acceptOptions));
    ui::SettingsFile::save(folder,next.settings.committed());
    const auto latest=ui::SettingsFile::load(folder);
    assert(latest && latest->masterVolume==81 && !latest->masterMute &&
           latest->musicVolume==58 && latest->musicMute && !latest->timeLimit && !latest->coloredCursors);
    assert(read(original)==originalBytes && !fs::exists(folder/"userdata.rebuild.xml"));
    assert(std::distance(fs::directory_iterator(folder),fs::directory_iterator{})==2);
    const auto validBytes=read(rebuilt);
    {
        // Profiles written before the trick camera have no such attribute.
        auto old=validBytes;
        const std::string added=" trick_camera=\"1\"";
        const auto at=old.find(added);
        assert(at!=std::string::npos);
        old.erase(at,added.size());
        write(rebuilt,old);
        const auto loaded=ui::SettingsFile::load(folder);
        assert(loaded && !loaded->trickCamera && loaded->masterVolume==81);
        write(rebuilt,validBytes);
    }
    auto invalid=validBytes;
    const auto value=invalid.find("master_volume=\"81\"");
    assert(value!=std::string::npos);
    invalid.replace(value,18,"master_volume=\"101\"");
    write(rebuilt,invalid);
    const auto rejects=[](const auto& operation){
        try {operation();}catch(const std::runtime_error&){return true;}
        return false;
    };
    assert(rejects([&]{(void)ui::SettingsFile::load(folder);}) &&
           rejects([&]{ui::SettingsFile::save(folder,*latest);}) &&
           read(rebuilt)==invalid && read(original)==originalBytes);
    assert(fs::remove(rebuilt) && fs::create_directory(rebuilt));
    assert(rejects([&]{ui::SettingsFile::save(folder,*latest);}) && fs::is_directory(rebuilt));
    std::cout<<"UI_SETTINGS_FILE_OK separate profile, legal states, cancel/accept, reopen, invalid unchanged\n";
}
bool has(const ui::Frame& f,const std::string& value) {
    return std::any_of(f.labels.begin(),f.labels.end(),[&](const auto& row){return row.text==value;});
}
void cursorMedia(const nfh::bnd::Archive& data,const SceneAssets& art){
    using namespace nfh::rebuild::cursor;
    static_assert(hud(false,false)==Shape::arrow && hud(false,true)==Shape::use &&
                  hud(true,false)==Shape::noCombine && hud(true,true)==Shape::use);
    static_assert(entries[0].x==17 && entries[0].y==25 && entries[1].x==3 && entries[1].y==4);
    static_assert(entries[static_cast<unsigned>(Shape::move)].x==1 &&
                  entries[static_cast<unsigned>(Shape::noCombine)].x==0);
    for(const auto& entry:entries){
        const auto image=read(art,entry);
        assert(image && entry.x<Pixels::side && entry.y<Pixels::side);
        bool visible=false,transparent=false;
        for(std::size_t i=0;i<image->bgra.size();i+=4) {
            const auto alpha=image->bgra[i+3];
            visible=visible || alpha!=0;
            transparent=transparent || alpha==0;
            for(unsigned c=0;c<3;++c)assert(image->bgra[i+c]<=alpha);
        }
        assert(visible && transparent);
    }
    assert(!read(art,{"cursor/absent.tga",0,0}));
    nfh::b84::tga::Image synthetic{32,32,nfh::b84::tga::Bytes(32*32*4,0)};
    assert(!pixels(synthetic));
    synthetic.rgba[0]=255;synthetic.rgba[1]=100;synthetic.rgba[2]=50;synthetic.rgba[3]=128;
    const auto pixel=pixels(synthetic);
    assert(pixel && pixel->bgra[0]==25 && pixel->bgra[1]==50 && pixel->bgra[2]==128 && pixel->bgra[3]==128);
    synthetic.rgba.pop_back();assert(!pixels(synthetic));
    const SceneBindings scope(data,"level_peep");
    using Hit=HostMedia::WorldTarget;
    using S=Hit::Status;
    for(const auto& pair:std::array<std::pair<std::string,Shape>,7>{{
        {"room3/room2",Shape::doorLeft},{"room2/room3",Shape::doorRight},
        {"room4/room1",Shape::doorUp},{"room1/room4",Shape::doorDown},
        {"anc/wardrobe",Shape::hide},{"anc/ark",Shape::use},{"kit/microwave",Shape::look}}}){
        const Hit target{S::object,{},pair.first};
        assert(world(&scope,target,false)==pair.second);
        assert(world(&scope,target,true)==Shape::useWith);
    }
    assert(world(&scope,Hit{S::floor,{}},false)==Shape::move);
    assert(world(&scope,Hit{S::floor,{}},true)==Shape::useWith);
    assert(world(&scope,Hit{S::roomGoto,{}},false)==Shape::move);
    assert(world(&scope,Hit{S::illegal,{}},true)==Shape::noCombine);
    assert(world(&scope,Hit{S::ambiguous,{}},false)==Shape::arrow);
    assert(world(&scope,Hit{S::none,{}},true)==Shape::arrow);
    assert(world(nullptr,Hit{S::object,{},"room3/room2"},false)==Shape::arrow);
    std::cout<<"CURSOR_MEDIA_OK 12 native sprites, alpha, HUD, four doors, hide/look/use and held precedence\n";
}

void textBubble(ui::Screen& screen,const ui::Catalog& catalog){
    ui::State u;
    u.change(Page::play);
    ui::Snapshot run;
    run.stage="level_mail";
    const std::vector<std::uint8_t> world(ui::width*ui::worldHeight*4,84);
    const auto bare=screen.render(u,catalog,run,world).pixels;
    int measured=0,painted=0;
    std::string expected="My neighbour often rummages through his letter box to find his bills.";
    ui::Box glyph{};
    const ui::SpeechText speech{
        [&](const ui::Label& l){
            assert(l.text==expected);
            assert(l.family=="A.C.M.E. Secret Agent" && l.size==12 &&
                   !l.bold && !l.italic && l.align==ui::Label::wrapCenter);
            assert(l.bounds.w==190 && l.bounds.h==400);
            ++measured;return 30;
        },
        [&](auto&,const ui::Label& l){glyph=l.bounds;++painted;}
    };
    run.lookTarget="anc/mailbox";
    run.lookAnchor=ui::Point{410,250};
    const auto active=screen.render(u,catalog,run,world,speech).pixels;
    // 30px native text: 3 centre strips, height 21+3*4+21+24=78,
    // a 12px vertical inset and 5px horizontal padding.
    assert(measured==1 && painted==1 && glyph.x==415 && glyph.y==184 && glyph.w==190 && glyph.h==30);
    assert(active!=bare);
    const auto before=ui::width*4u*172u;
    assert(std::equal(active.begin(),active.begin()+before,bare.begin()));
    const auto after=ui::width*4u*250u;
    assert(std::equal(active.begin()+after,active.end(),bare.begin()+after));
    assert(screen.frame().hit({500,205}).command==Command::world);
    // Edge clipping keeps the tail fixed, without moving the label into
    // the field or letting speech affect the HUD or eat pointer presses.
    run.lookAnchor=ui::Point{-32,34};
    const auto cropped=screen.render(u,catalog,run,world,speech).pixels;
    assert(cropped!=bare && painted==2 && glyph.x==-27 && glyph.y==-32);
    run.lookTarget="kit/microwave"; // Generic strings, not defined by Mail.
    expected="A microwave. I've heard that eggs explode when they are cooked in it.";
    assert(screen.render(u,catalog,run,world,speech).pixels!=bare && painted==3);
    run.lookTarget="missing/no_authored_description";
    assert(screen.render(u,catalog,run,world,speech).pixels==bare && painted==3);
    run.lookTarget.clear(); // End Use emits the empty packet.
    assert(screen.render(u,catalog,run,world,speech).pixels==bare && painted==3);
    std::cout<<"B84_WORLD_TEXT_BUBBLES_OK Mail/generic descriptions, font, 4-piece art, clip, missing/end\n";
}
// Inventory is a GUI-layer tooltip, not another LookAt job. Use the actual
// Mail pickup before exercising fixture-only cases for long/replaced lists.
void inventoryBubble(ui::Screen& screen,RunSession& session,const std::vector<std::uint8_t>& world){
    ui::State u;
    u.open();
    const auto serial=session.sceneSerial();
    const auto before=session.sceneFrame();
    const auto items=diagnosticItems(session);
    const auto trap=std::find(items.begin(),items.end(),"mousetrap");
    const auto pen=std::find(items.begin(),items.end(),"marker");
    assert(trap!=items.end() && pen!=items.end());
    const int dx=75*static_cast<int>(trap-items.begin());
    const ui::Point first{178+dx,554},other{178+75*static_cast<int>(pen-items.begin()),554};
    auto model=ui::snapshot(u,session,"");
    std::vector<ui::Label> labels;
    std::string order;
    const ui::SpeechText speech{
        [](const ui::Label& l){
            assert(l.family=="A.C.M.E. Secret Agent" && l.size==12 && l.bounds.w==190);
            return 30;
        },
        [&](auto&,const ui::Label& l){labels.push_back(l);order+=l.hudBubble?'I':'W';},
        [&](auto&,const auto& hud){assert(!hud.empty());order+='H';}
    };
    const auto paint=[&]() -> const ui::Frame& {
        labels.clear();order.clear();
        return screen.render(u,session.data().catalog(),model,world,speech);
    };
    const auto hover=[&](ui::Point p,std::uint32_t t){
        u.mouse.hot=screen.frame().hit(p);
        u.inventoryHint.sample(screen.frame(),p,u.first,serial,t);
    };
    assert(paint().hit(first).name=="mousetrap" && screen.frame().hit(other).name=="marker");
    hover(first,100);
    const auto bare=paint();
    hover({first.x+1,first.y+1},1080); // moving within a slot doesn't reset dwell
    assert(!u.inventoryHint.poll(1100) && paint().pixels==bare.pixels && order.empty());
    assert(u.inventoryHint.poll(1101) && !u.inventoryHint.poll(1102));
    const auto visible=paint();
    assert(order=="HI" && labels.size()==1 && labels.front().text=="This is quite a powerful mousetrap.");
    // menu(123,511)+button(41+75n,26)+(-60,0) = (104+75n,537).
    assert(labels.front().bounds.x==109+dx && labels.front().bounds.y==471);
    assert(visible.controls.size()==bare.controls.size() && visible.hit(first)==bare.hit(first));
    assert(visible.hit({first.x,479})==bare.hit({first.x,479}));
    const auto row=[](int y){return 4*ui::width*y;};
    assert(std::equal(visible.pixels.begin(),visible.pixels.begin()+row(459),bare.pixels.begin()));
    assert(!std::equal(visible.pixels.begin()+row(512),visible.pixels.begin()+row(537),bare.pixels.begin()+row(512)));
    assert(std::equal(visible.pixels.begin()+row(537),visible.pixels.end(),bare.pixels.begin()+row(537)));
    assert(!session.lookCommandPending() && u.selectedItem.empty());
    model.lookTarget="anc/mailbox";model.lookAnchor=ui::Point{180,258};
    paint();
    assert(order=="WHI" && labels.at(0).text.find("letter box")!=std::string::npos &&
           labels.at(1).text.find("powerful mousetrap")!=std::string::npos);
    model.lookAnchor.reset();
    hover(other,1200);paint();
    assert(order.empty() && !u.inventoryHint.poll(2200) && u.inventoryHint.poll(2201));
    paint();
    assert(order=="HI" && labels.front().text=="A black marker pen."); // generic fallback
    // A changed hit map suppresses old text even before the next WM_MOUSEMOVE.
    model.items.clear();paint();assert(order.empty());
    u.inventoryHint.sample(screen.frame(),other,u.first,serial,2300);
    model.items=items;paint();assert(order.empty());
    hover(first,2400);assert(u.inventoryHint.poll(3401));
    u.inventoryHint.sample(screen.frame(),first,u.first,serial+1,3402);
    paint();assert(order.empty()); // same map, new scene
    hover(first,3500);assert(u.inventoryHint.poll(4501));
    u.inventoryHint.sample(screen.frame(),std::nullopt,u.first,serial,4502);
    paint();assert(order.empty());
    assert(diagnosticItems(session)==items && session.sceneFrame()==before && !session.lookCommandPending());
    model.items={"egg","mousetrap","marker","boom","cable","missing_description"};
    paint();hover({478,554},4600);assert(u.inventoryHint.poll(5601));
    paint();assert(order=="HI" && labels.front().bounds.x==409);
    u.inventory({Command::next},model.items);
    paint();assert(u.first==1 && order.empty());
    hover({478,554},5700);assert(u.inventoryHint.poll(6701));
    paint();assert(order.empty()); // no fabricated name when the description is missing
    hover({178,554},6800);assert(u.inventoryHint.poll(7801));
    u.pause(true);assert(u.resume());paint();assert(order.empty());
    std::cout<<"B84_INVENTORY_BUBBLE_OK real Mail pickup, >1000ms, stage/generic, HUD tail, Look overlap, leave/scroll/restart\n";
}
void liveTextBubble(const std::filesystem::path& data,const std::filesystem::path& gfx,ui::Screen& screen){
    RunSession s(data,false);
    assert(s.openStage("level_mail")==OpenStage::opened);
    auto media=HostMedia::bind(s,data,gfx);
    assert(media && media->hasGraphicsArchive());
    const auto ticks=[&](unsigned n){while(n--)s.advanceScene();};
    ticks(56);
    const auto r=dispatchWorldPointer(s,*media,{1205,507},{},WorldButton::right);
    assert(r.result==DiagnosticPointerResult::action && s.activeLookDescription().empty());
    for(unsigned n=0;n<150 && s.activeLookDescription().empty();++n)ticks(1);
    assert(s.activeLookDescription()=="anc/mailbox");
    const auto start=s.sceneFrame();
    namespace draw=nfh::b84::scene_render;
    std::vector<std::uint8_t> bgra(ui::width*ui::worldHeight*4,84);
    ui::State u;
    u.change(Page::play);
    std::vector<ui::Box> captions;
    const ui::SpeechText speech{
        [](const ui::Label& l){assert(l.text.find("letter box")!=std::string::npos);return 30;},
        [&](auto&,const ui::Label& l){captions.push_back(l.bounds);}
    };
    const auto paint=[&](draw::PointI adjustment,bool advance){
        const auto bound=media->synchronize(draw::Alpha::straight);
        assert(bound && *bound);
        const auto p=media->draw({advance,adjustment,{ui::width,ui::worldHeight},
            {bgra.data(),bgra.size(),0,ui::width*4},{0,0,ui::width,ui::worldHeight}});
        assert(p && *p);
        auto model=ui::snapshot(u,s,"");
        const auto a=std::find_if(p->frames.begin(),p->frames.end(),[](const auto& f){
            return f.instance=="woody" && f.queued && f.origin.has_value();
        });
        assert(a!=p->frames.end());
        model.lookTarget=s.activeLookDescription();
        const auto text=media->worldTextOrigin("woody",adjustment);
        const auto at=s.actor()->actor()->location.position;
        const auto& rooms=s.data().active()->layout.rooms;
        const auto room=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){
            return r.name==s.actor()->room();
        });
        assert(room!=rooms.end() && text);
        assert(text->x==at.x+room->offset.x+adjustment.x+358-463 &&
               text->y==at.y+room->offset.y+adjustment.y+330-419);
        assert(text->x!=a->origin->x || text->y!=a->origin->y);
        model.lookAnchor=ui::Point{text->x,text->y};
        screen.render(u,s.data().catalog(),model,bgra,speech);
        return *model.lookAnchor;
    };
    const auto base=paint({-850,-200},true);
    assert(captions.size()==1 && captions.back().x==base.x+5 && captions.back().y==base.y-66);
    const auto moved=paint({-810,-190},false);
    assert(captions.size()==2 && captions.back().x==moved.x+5 &&
        captions.back().x-captions.front().x==40 && captions.back().y-captions.front().y==10);
    assert(s.sceneFrame()==start); // Camera-only output cannot expire the bubble.
    ticks(121); // Use exits and dispatches the same actor with no text.
    assert(s.activeLookDescription().empty());
    paint({-810,-190},true);
    assert(captions.size()==2);
    std::cout<<"B84_LOOK_TEXT_LIVE_OK right mouse -> stock Approach -> authored Use text -> pan -> close\n";
}
void liveWrongFloor(const std::filesystem::path& data,const std::filesystem::path& gfx,ui::Screen& screen){
    using Status=HostMedia::WorldTarget::Status;
    using Result=DiagnosticPointerResult;
    using Point=scene_media::PointI;
    RunSession s(data,true);
    assert(s.openStage("level_mail")==OpenStage::opened);
    auto media=HostMedia::bind(s,data,gfx);
    assert(media && media->hasGraphicsArchive());
    const auto ticks=[&](unsigned n){while(n--){assert(!s.terminalReport());s.advanceScene();}};
    ticks(56);
    const auto click=[&](Point p,std::string_view item={},WorldButton b=WorldButton::right){
        return dispatchWorldPointer(s,*media,p,item,b).result;
    };
    constexpr Point dish{86,546},hall{362,538},living{146,266},bath{126,558},kitchen{886,286};
    assert(media->worldPointerTarget(dish).object=="toi/soapbracket");
    for(auto p:{hall,living,bath,kitchen})assert(media->worldPointerTarget(p,true).status==Status::floor);
    assert(click(hall,"soap")==Result::no_action); // not acquired yet
    assert(click(dish)==Result::action);
    for(unsigned n=0;n<200 && (s.doorCommandPending() || s.arkCommandPending());++n)ticks(1);
    assert(s.actor()->room()=="toi" && s.heldItem("soap")==1);
    // Explicit positive recipes are tested separately. The wrong-key
    // branch cannot match arbitrary or unowned items on an authored floor.
    assert(click(bath,"egg")==Result::no_action && click(kitchen,"egg")==Result::no_action);
    // Owned soap on the mailbox is a real, silent refusal: see world_pointer.
    assert(click({1205,507},"egg")==Result::no_action && !s.lookCommandPending());
    ui::State u;
    u.open();
    std::vector<std::uint8_t> bgra(ui::width*ui::worldHeight*4,84);
    const auto model=ui::snapshot(u,s,"");
    const ui::Point slot{178,554};
    const auto selected=screen.render(u,s.data().catalog(),model,bgra).hit(slot);
    assert(selected.command==Command::item && selected.name=="soap");
    u.inventory(selected,model.items);
    const auto item=takeWorldSelection(s,u.selectedItem);
    assert(u.selectedItem.empty() && item=="soap");
    assert(click(living,item)==Result::action && s.doorCommandPending());
    for(unsigned n=0;n<220 && s.activeWrongThought().empty();++n){
        assert(s.heldItem(item)==1 && s.activeLookDescription().empty());
        ticks(1);
    }
    assert(s.activeWrongThought()=="wrong_soap" && s.actor()->room()=="lir" &&
           s.playerSneaking() && !s.actor()->target() && s.actor()->actor()->animation=="decline");
    const auto at=s.actor()->actor()->location.position;
    assert(at.x!=184); // no extra GoToPos to the leftmost clamped pixel
    const auto start=s.sceneFrame();
    namespace draw=nfh::b84::scene_render;
    const auto bound=media->synchronize(draw::Alpha::straight);
    assert(bound && *bound);
    auto pass=media->draw({true,{0,0},{ui::width,ui::worldHeight},
        {bgra.data(),bgra.size(),0,ui::width*4},{0,0,ui::width,ui::worldHeight}});
    assert(pass && *pass);
    const auto woody=std::find_if(pass->frames.begin(),pass->frames.end(),[](const auto& f){
        return f.instance=="woody" && f.queued && f.origin.has_value();
    });
    assert(woody!=pass->frames.end());
    auto live=ui::snapshot(u,s,"");
    assert(live.lookTarget=="wrong_soap" && live.wrongThought);
    const auto origin=media->worldTextOrigin("woody",{});
    assert(origin && (origin->x!=woody->origin->x || origin->y!=woody->origin->y));
    live.lookAnchor=ui::Point{origin->x,origin->y};
    std::vector<ui::Label> labels;
    const ui::SpeechText speech{[](const auto&){return 30;},
        [&](auto&,const auto& label){labels.push_back(label);}};
    u.mouse.hot=selected;
    u.inventoryHint.sample(screen.frame(),slot,u.first,s.sceneSerial(),100);
    assert(u.inventoryHint.poll(1101));
    screen.render(u,s.data().catalog(),live,bgra,speech);
    assert(labels.size()==2 && !labels[0].hudBubble && labels[1].hudBubble);
    assert(labels[0].text=="This soap will only make tiled floors slippery.");
    assert(labels[1].text=="This soap is a slippery bugger.");
    // The words never hold Woody: a second release starts over at once, the
    // local WalkToRoom sequence still without moving to a floor hotspot.
    ticks(5);
    assert(s.sceneFrame()==start+5 && click(living,item,WorldButton::left)==Result::action);
    assert(s.activeWrongThought().empty() && s.lookCommandPending() && s.heldItem(item)==1);
    ticks(10);
    assert(s.activeWrongThought()=="wrong_soap" && !s.actor()->target() && s.actor()->actor()->location.position==at);
    // And a plain click walks away from them.
    assert(click(living,{},WorldButton::left)==Result::walk);
    assert(s.activeWrongThought().empty() && !s.lookCommandPending() && s.heldItem(item)==1);
    ticks(3);
    assert(s.actor()->actor()->location.position!=at);
    assert(s.openStage("level_mail")==OpenStage::opened);
    assert(s.activeWrongThought().empty() && !s.lookCommandPending() && s.heldItem(item)==0);
    std::cout<<"B84_WRONG_FLOOR_OK Mail live soap, room walk, Use+HUD thoughts, wait, queued retry, restart\n";
}
void episodeIntro(const std::filesystem::path& data,ui::Screen& screen){
    using Intro=ui::EpisodeIntro;
    using Phase=ui::IntroClock::Phase;
    // Exact native integer interpolation, not floating-point lerp or easing.
    const auto at=[](unsigned t){return Intro::sample(t,510,283,358,207);};
    assert(at(0).publisher.x==145 && at(0).publisher.y==50 && at(0).presents.y==333);
    assert(at(2500).logo.x==-358 && at(2750).logo.x==-69 && at(3000).logo.x==221);
    assert(at(2750).publisher.y==-141 && at(3000).publisher.y==-333 && at(3000).presents.y==-50);
    assert(at(5000).title.x==-800 && at(5250).title.x==-400 && at(5250).in.x==400);
    assert(at(5500).title.x==0 && at(7000).in.x==0 && at(7250).in.x==-400);
    assert(at(7500).title.x==800 && at(7500).in.x==-800 && at(7750).logo.y==-53);
    assert(at(8000).logo.y==-207 && at(10000).logo.y==-207);
    for(auto key:{9,0x12,0x11,0xa2,0xa3,0xa0,0xa1,0x10,0x5b,0x5c,0x14,0xa4,0xa5,0x90})
        assert(!Intro::skipKey(key));
    assert(Intro::skipKey(13) && Intro::skipKey(27) && Intro::skipKey(32));
    assert(!Intro::skipMouse(1,1) && !Intro::skipMouse(0,2) && Intro::skipMouse(0,1));
    RunSession session(data,true);
    const auto& catalog=session.data().catalog();
    ui::State u;
    const std::vector<std::uint8_t> world(ui::width*ui::worldHeight*4,84);
    const auto paint=[&]() -> const ui::Frame& {
        return screen.render(u,catalog,ui::snapshot(u,session,""),world);
    };
    assert(!screen.prepareEpisodeIntro("../bad"));
    for(const auto& row:std::array<std::pair<std::string,std::string>,3>{{
            {"level_peep","Job Effect"},{"level_mail","Birthday surprises"},{"level_sofa","TV afternoon"}}}){
        assert(screen.prepareEpisodeIntro(row.first));
        u.intro={};u.change(Page::loading);
        const auto& analyse=paint();
        assert(has(analyse,"Analysing data...") && analyse.controls.empty());
        const auto back=analyse.pixels;
        assert(session.openStage(row.first,true,RunSession::IntroGate::waitForPresentation)==OpenStage::opened);
        u.intro.phase=Phase::loading;
        assert(has(paint(),"Loading data...") && paint().pixels!=back);
        const auto bar=paint().pixels;
        const auto serial=session.sceneSerial();
        u.intro.loaded(serial,1000);
        assert(!u.intro.readyToPresent(1249) && u.intro.readyToPresent(1250));
        assert(paint().pixels!=bar && !u.intro.acknowledge(serial,1250,true));
        assert(!session.pollEpisodeIntro(serial-1,1250));
        assert(session.episodeIntroPending() && !session.walkPacerEnabled());
        const auto poses=session.activations().size();
        assert(session.sceneFrame()==0 && session.startupPending());
        assert(session.pollEpisodeIntro(serial,1250));
        u.intro.present(1250);u.change(Page::episodeIntro);
        assert(!session.pollEpisodeIntro(serial,1251));
        // A live opening HUD is the underlying artwork, never the active
        // control set. The title must shade all six panels, not just the
        // upper 512 scene lines. A blank y=512..599 fails this comparison.
        ui::State live;
        live.change(Page::play);
        const auto under=screen.render(live,catalog,ui::snapshot(live,session,""),world).pixels;
        const auto checkHud=[&](const ui::Frame& frame){
            assert(frame.controls.empty());
            assert(frame.hit({20,550}).command==Command::none && frame.hit({764,500}).command==Command::none);
            const auto& time=frame.labels[0];
            assert(time.text=="--:--" && time.bounds.x==665 && time.bounds.y==491 && time.rgb==0x4e6c6b);
            assert(time.family=="Blue Highway Condensed" && time.size==38 && time.bold);
            const auto& bonus=frame.labels.at(frame.labels.size()-7);
            assert(bonus.text=="0" && bonus.bounds.x==744 && bonus.bounds.y==567 && bonus.rgb==0x906111);
            constexpr unsigned shade[]={0x21,0x23,0x22};
            for(std::size_t n=ui::width*466u*4u;n<under.size();n+=4)
                for(int c=0;c<3;++c)
                    assert(frame.pixels[n+c]==(under[n+c]*127u+shade[c]*128u+127u)/255u);
        };
        const auto& first=paint();
        checkHud(first);
        assert(first.labels.size()==10 && has(first,"presents") && first.labels[5].rgb==0xffffff);
        assert(first.labels[1].text=="%" && first.labels[1].rgb==0x909190);
        assert(first.labels[2].text=="0/4" && first.labels[2].rgb==0x898911);
        assert(first.labels[5].size==18 && first.labels[5].italic && first.labels[5].bold);
        assert(first.labels[5].bounds.y==333 && first.labels[7].bounds.x==-800);
        const auto firstPixels=first.pixels;
        // The widget advances on GUI passes, never on a repaint. Equality
        // does not toggle the blinking counter or release its queue.
        const auto update=[&](unsigned now,bool show){
            assert(!u.intro.acknowledge(serial,now,false));
            const auto& f=paint();
            checkHud(f);
            assert(has(f,"0/4")==show && has(paint(),"0/4")==show);
            assert(f.labels[1].text=="%" && f.labels[1].rgb==0x909190);
        };
        update(1266,false);
        update(1433,false);
        update(1434,true);
        update(2250,false);
        assert(u.intro.score.phase==ui::IntroScore::Phase::blink);
        update(2251,false);
        assert(u.intro.score.phase==ui::IntroScore::Phase::quotaPending);
        assert(!u.intro.acknowledge(serial,6750,false));
        const auto& title=paint();
        checkHud(title);
        assert(title.labels.size()==11 && has(title,row.second) && has(title,"in"));
        assert(title.labels[1].text=="0" && title.labels[1].rgb==0x536947);
        assert(title.labels[2].text=="%" && title.labels[2].rgb==0x536947);
        assert(title.labels[1].align==ui::Label::bottomRight && title.labels[2].align==ui::Label::bottomRight);
        assert(title.labels[3].text=="0/4" && title.labels[3].rgb==0x898911);
        assert(title.pixels!=firstPixels && title.labels[8].bounds.x==0 && title.labels[8].bounds.y==350);
        assert(title.labels[7].bounds.x==4 && title.labels[7].bounds.y==356);
        assert(title.labels[8].size==36 && title.labels[8].bold && !title.labels[8].italic);
        assert(title.labels[8].family=="A.C.M.E. Secret Agent" && title.labels[8].rgb==0xffffff);
        (void)session.advanceScene();
        assert(session.sceneFrame()==1 && !session.acknowledgeEpisodeIntro(serial-1));
        assert(session.pollEpisodeIntro(serial,6750) && session.sceneFrame()==2);
        assert(session.sceneTimers().elapsed==0 && session.activations().size()==poses);
        assert(session.startupPending() && !session.terminalReport());
        assert(session.soundRequests().size()==1 && session.soundRequests().front().logicFrame==0 &&
               session.soundRequests().front().exactMusic=="music/jingle_levelstart.mp3");
        assert(!u.intro.acknowledge(serial-1,9000,true));
        if(row.first=="level_peep"){
            assert(!u.intro.acknowledge(serial,9250,false));
            assert(u.intro.acknowledge(serial,9251,false));
        }else assert(u.intro.acknowledge(serial,6751,true));
        assert(!u.intro.acknowledge(serial,9999,true));
        assert(session.acknowledgeEpisodeIntro(serial) && !session.episodeIntroPending());
        assert(!session.acknowledgeEpisodeIntro(serial) && !session.pollEpisodeIntro(serial,9999));
        checkHud(paint());
        u.change(Page::play);
        (void)session.advanceScene();
        assert(session.sceneFrame()==3 && session.sceneTimers().elapsed==1);
        assert(paint().hit({764,500}).command==Command::pause);
        // This first enabled logic tick may now publish a real neighbor
        // topic. Compare the static HUD chrome separately from the icon;
        // test_real_neighbor_icons checks the live icon and its hit region.
        auto restored=ui::snapshot(u,session,"");
        restored.neighborTopic.clear();
        assert(screen.render(u,catalog,restored,world).pixels==under);
        assert(std::count_if(session.soundRequests().begin(),session.soundRequests().end(),
          [](const auto& event){return event.exactMusic=="music/jingle_levelstart.mp3";})==1);
    }
    std::cout<<"UI_INTRO_OK: loader, three titles, shaded inert HUD, restore, animation, skip, gate, one-shot jingle\n";
}
void displayOptions(){
    using ui::Presentation;
    assert(ui::parsePresentation("<gameoptions><ingame timelimit='true'/>"
        "<screen fullscreen='false' coloredcursors='true' bitdepth='16' backbuffer='0'/>"
        "<sfx mastermute='false'/></gameoptions>")==Presentation::windowed);
    const std::string fullscreen="<gameoptions><screen fullscreen='true' bitdepth='8'/></gameoptions>";
    assert(ui::parsePresentation(fullscreen)==Presentation::borderless);
    std::string little="\xff\xfe",big="\xfe\xff";
    for(char c:fullscreen){little+=c;little+='\0';big+='\0';big+=c;}
    assert(ui::parsePresentation(little)==Presentation::borderless);
    assert(ui::parsePresentation(big)==Presentation::borderless);
    for(const auto* xml:{"<gameoptions/>","<screen fullscreen='true'/>",
        "<gameoptions><screen fullscreen='TRUE'/></gameoptions>",
        "<gameoptions><screen fullscreen='1'/></gameoptions>",
        "<gameoptions><screen/></gameoptions>",
        "<gameoptions><video><screen fullscreen='true'/></video></gameoptions>",
        "<gameoptions><screen fullscreen='true'/><screen fullscreen='false'/></gameoptions>",
        "<gameoptions><screen fullscreen='true' fullscreen='false'/></gameoptions>",
        "<gameoptions><screen fullscreen='true'/></gameoptions><gameoptions/>",
        "<gameoptions><screen fullscreen='true'/></gameoptions",
        "<!DOCTYPE gameoptions><gameoptions><screen fullscreen='true'/></gameoptions>"}){
        bool rejected=false;
        try{(void)ui::parsePresentation(xml);}catch(const std::runtime_error&){rejected=true;}
        assert(rejected);
    }
    // Center the client (not the outer frame or work area); support negative
    // monitor origins and keep an undersized usable area reachable.
    assert(ui::centeredFrameOrigin(0,1080,600,-31,0,405)==209);
    assert(ui::centeredFrameOrigin(-1920,0,800,-8,-1920,-816)==-1368);
    assert(ui::centeredFrameOrigin(0,640,600,-31,0,1)==0);
    assert(ui::centeredFrameOrigin(0,768,600,-31,0,40)==40);
    const auto wide=ui::fit(1920,1080,true);
    assert(wide.left==240 && wide.top==0 && wide.right==1680 && wide.bottom==1080);
    assert(!wide.map(239,0) && !wide.map(1680,0) && !wide.map(240,1080));
    assert(wide.map(1679,1079)->x==799 && wide.map(1679,1079)->y==599);
    assert(wide.map(960,921)->y==511 && wide.map(960,922)->y==512);
    const auto portrait=ui::fit(1080,1920,true);
    assert(portrait.left==0 && portrait.top==555 && portrait.right==1080 && portrait.bottom==1365);
    assert(!portrait.map(0,554) && !portrait.map(0,1365));
    const auto odd=ui::fit(1365,767,true);
    assert(odd.left==172 && odd.right==1192 && odd.top==1 && odd.bottom==766);
    assert(!ui::fit(3,2,true).map(0,0));
    assert(ui::fit(640,480,true).map(320,240)->x==400);
}
void geometry(){
    displayOptions();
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
    const auto viewport=ui::fit(1920,1080,true);
    const auto tile=viewport.map(303,375),launch=viewport.map(1553,978);
    assert(tile && launch && paint().hit(*tile)==peep && paint().hit(*launch)==arrow);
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
void confirmations(ui::Screen& screen,const ui::Catalog& catalog){
    ui::State u;
    ui::Snapshot run;
    run.stage="level_mail";
    const auto paint=[&]() -> const ui::Frame& {return screen.render(u,catalog,run,{});};
    const auto click=[&](ui::Point p) {
        u.mouse.press(paint().hit(p));
        return u.gate(u.mouse.release(paint().hit(p)),run.stage,7);
    };
    u.open();u.pause(true);
    u.selectedItem="marker";
    assert(click({69,240}).command==Command::none && u.confirmation);
    const auto& modal=paint();
    assert(modal.modal && modal.controls.size()==2 && modal.belowModal>0);
    assert(has(modal,"Do you really want to restart the current episode?"));
    assert(modal.hit({70,180}).command==Command::none && modal.hit({729,543}).command==Command::none);
    assert(modal.hit({215,375}).command==Command::confirmYes);
    assert(modal.hit({575,375}).command==Command::confirmNo);
    assert(!u.requestOpen({Command::restart},catalog,run.stage,7));
    assert(!u.resume() && !u.optionsCommand(Command::options));
    assert(click({75,300}).command==Command::none && u.confirmation);
    const auto normal=paint().pixels;
    u.mouse.hot={Command::confirmYes};
    const auto hover=paint().pixels;assert(hover!=normal);
    u.mouse.press(paint().hit({215,375}));assert(hover!=paint().pixels);
    assert(u.gate(u.mouse.release(paint().hit({575,375})),run.stage,7).command==Command::none);
    assert(u.confirmation && click({575,375}).command==Command::none && !u.confirmation);
    assert(!paint().modal && u.page==Page::pause && u.wasRunning && u.selectedItem=="marker");
    assert(click({75,300}).command==Command::none && u.confirmation);
    assert(has(paint(),"Do you really want to end the current episode?"));
    assert(click({215,375}).command==Command::episodes && !u.confirmation);
    assert(u.gate({Command::confirmYes},run.stage,7).command==Command::none);
    for(const auto stale:{0,1,2,3}){
        assert(click({69,240}).command==Command::none && u.confirmation);
        if(stale==0)u.cancelInput();
        if(stale==1)u.change(Page::pause);
        assert(u.gate({Command::confirmYes},stale==2?"level_peep":run.stage,
                      stale==3?8:7).command==Command::none && !u.confirmation);
    }
    assert(click({69,240}).command==Command::none && u.confirmation);
    const auto restart=click({215,375});
    assert(restart.command==Command::restart && !u.confirmation);
    assert(u.requestOpen(restart,catalog,run.stage,7));
    assert(u.takeOpen(catalog,run.stage,7)==run.stage && !u.takeOpen(catalog,run.stage,7));
    u.change(Page::result);
    assert(u.gate({Command::restart},run.stage,7).command==Command::restart && !u.confirmation);
    std::cout<<"UI_CONFIRM_OK authored prompt, hover, drag, modal capture, no, yes, stale scene and one-shot restart\n";
}
void preferences(ui::Screen& screen,const ui::Catalog& catalog,const SceneAssets& art){
    ui::Settings draft;
    assert(!draft.editing() && !draft.committed().masterMute && draft.committed().timeLimit);
    assert(!draft.apply() && !draft.toggleTimeLimit() && !draft.toggleColoredCursors());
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
    {
        // GFX 1001c8a0: best tricks as dots and "4/N", best rating beside "%".
        auto saved=catalog;
        const auto mail=std::find_if(saved.levels.begin(),saved.levels.end(),[](const auto& l){return l.name=="level_mail";});
        assert(mail!=saved.levels.end() && mail->reachable>=4 && mail->reachable<=10);
        u.selected=static_cast<std::size_t>(mail-saved.levels.begin());
        const auto view=[&]{return screen.render(u,saved,run,{});};
        const auto total="/"+std::to_string(mail->reachable);
        const auto fresh=view();
        assert(has(fresh,"Record:") && has(fresh,"Tricks Played") && has(fresh,"Rating") && has(fresh,"0"+total));
        for(const auto& l:fresh.labels)assert(l.text.find("Enter: play")==std::string::npos);
        mail->score=3;mail->quota=71;
        const auto won=view();
        assert(has(won,"3"+total) && has(won,"71") && !has(won,"0"+total));
        for(int i=0;i<10;++i){
            bool changed=false;
            for(int y=529;y<537;++y)for(int x=435+9*i;x<443+9*i;++x)for(int c=0;c<3;++c){
                const auto at=4u*(unsigned(y)*ui::width+unsigned(x))+unsigned(c);
                changed=changed || fresh.pixels.at(at)!=won.pixels.at(at);
            }
            assert(changed==(i<3));
        }
        run.status="Could not load scene";
        const auto failed=view();
        assert(has(failed,run.status) && !has(failed,"Record:"));
        run.status.clear();
        u.selected=0;
        std::cout<<"UI_RECORD_OK dots, tricks, rating, failure text\n";
    }
    assert(u.optionsCommand(Command::options) && u.page==Page::options);
    const auto& original=paint();
    const auto originalPixels=original.pixels;
    assert(has(original,"Time Limit") && has(original,"Overall Volume"));
    assert(has(original,"OK") && has(original,"Cancel"));
    // Real XML rectangles plus the same overhang/height checks used by GDI.
    const auto row=[&](const std::string& value)->const ui::Label& {
        const auto it=std::find_if(original.labels.begin(),original.labels.end(),
                                   [&](const auto& l){return l.text==value;});
        assert(it!=original.labels.end());return *it;
    };
    for(const auto* name:{"Time Limit","Overall Volume","Cancel","OK"}){
        const auto& line=row(name);
        assert(line.fitCell && line.size==14 && !line.bold && line.family=="A.C.M.E. Secret Agent");
        const auto& b=line.bounds;
        assert(b.x>=0 && b.y>=0 && b.x+b.w<=800 && b.y+b.h<=600);
        const auto point=line.cellOrigin(b.w-6,14,2,2);
        assert(point && point->x==b.x+3 && point->y>=b.y+1 && point->y+14<b.y+b.h);
        assert(!line.cellOrigin(b.w-5,14,2,2) && !line.cellOrigin(45,b.h,0,0));
    }
    const auto& limit=row("Time Limit");
    assert(limit.bounds.x==320 && limit.bounds.y==388 && limit.bounds.h==17 && limit.bounds.w==221);
    assert(limit.align==ui::Label::left && limit.cellOrigin(120,15,0,0)->y==389);
    assert(!limit.cellOrigin(120,16,0,0));
    assert(row("Overall Volume").bounds.x==410 && row("Overall Volume").bounds.y==249);
    assert(row("Cancel").bounds.w==137 && row("OK").bounds.h==24);
    std::cout<<"UI_TEXT_CELLS_OK authored option fonts, button sizes, ink overhang, 17px row\n";
    assert(!has(original,"M: sound    T: time limit    Enter: apply    Esc: cancel"));
    const auto exactLabel=[&](const char* value,int x,int y,int w,int h,unsigned rgb){
        const auto& l=row(value);
        assert(l.fitCell && l.size==14 && !l.bold && l.rgb==rgb);
        assert(l.bounds.x==x && l.bounds.y==y && l.bounds.w==w && l.bounds.h==h);
    };
    exactLabel("Music Volume",410,287,237,44,0x4bff00u);
    exactLabel("High Sound Quality",320,367,221,17,0x4bff00u);
    exactLabel("Trick Camera",320,409,221,17,0x4bff00u);
    exactLabel("Coloured Mouse Pointers",321,430,221,17,0x4bff00u);
    exactLabel("Reset saved games",262,335,277,24,0x0b4a00u);
    const auto background=art.sprite("gui/main/optionsback.tga");
    assert(background && background.image.width==ui::width && background.image.height==ui::height);
    const auto mountedPixel=[&](const char* path,int x,int y,int atX,int atY){
        const auto decoded=art.sprite(path);
        assert(decoded);
        const auto& img=decoded.image;
        const auto rgba=4u*(unsigned(y)*img.width+unsigned(x));
        const auto bgra=4u*(unsigned(atY+y)*ui::width+unsigned(atX+x));
        const unsigned alpha=img.rgba.at(rgba+3);
        assert(alpha>=240);
        for(unsigned i=0;i<3;++i){
            const unsigned ink=img.rgba.at(rgba+i),back=background.image.rgba.at(bgra+i);
            const auto rgb=alpha==255?ink:(ink*alpha+127u)/255u+(((256u-alpha)*back)>>8);
            assert(rgb==original.pixels.at(bgra+2-i));
        }
    };
    mountedPixel("gui/main/box_links.tga",110,150,0,281);
    mountedPixel("gui/main/box_rechts.tga",110,150,543,281);
    mountedPixel("gui/volume_norm.tga",35,30,295,252);
    mountedPixel("gui/volume_norm.tga",35,30,295,290);
    mountedPixel("gui/volume_dark.tga",75,30,295,290);
    for(const auto point:{ui::Point{283,342},ui::Point{322,373},ui::Point{323,440}}){
        const auto passive=original.hit(point);
        assert(passive.command==Command::none && !passive.name.empty());
        u.mouse.press(passive);
        assert(!u.optionsCommand(u.mouse.release(passive).command));
    }
    assert(u.settings.preview().masterVolume==96 && u.settings.preview().musicVolume==64);
    assert(original.hit({295,252}).command==Command::masterVolume);
    assert(original.hit({399,287}).command==Command::masterVolume);
    assert(original.hit({400,287}).command==Command::none);
    assert(original.hit({295,290}).command==Command::musicVolume);
    assert(original.volumeAt(Command::masterVolume,{295,252})==0);
    assert(original.volumeAt(Command::musicVolume,{347,300})==50);
    assert(original.volumeAt(Command::musicVolume,{398,300})==99);
    assert(original.volumeAt(Command::musicVolume,{399,300})==100);
    assert(original.volumeAt(Command::musicVolume,{-30,25})==0);
    assert(original.volumeAt(Command::musicVolume,{600,425})==100);
    assert(!original.volumeAt(Command::none,{347,300}));
    click({257,293},Command::toggleMusicMute);
    assert(u.settings.preview().musicMute && !u.settings.committed().musicMute);
    const auto adjust=[&](Command bar,ui::Point at){
        const auto volume=paint().volumeAt(bar,at);
        assert(volume && u.optionsVolume(bar,*volume));
    };
    adjust(Command::musicVolume,{347,301});
    assert(u.settings.preview().musicVolume==50 && !u.settings.preview().musicMute);
    adjust(Command::masterVolume,{321,260});
    assert(u.settings.preview().masterVolume==25 && u.settings.committed().masterVolume==96);
    u.mouse.hot={Command::musicVolume};
    assert(has(paint(),"Music volume."));
    u.mouse.hot={Command::acceptOptions};
    assert(has(paint(),"Save changed settings."));
    u.mouse.hot={Command::cancelOptions};
    assert(has(paint(),"Reject changed settings."));
    assert(original.hit({295,388}).command==Command::none);
    assert(original.hit({296,388}).command==Command::toggleTime);
    assert(original.hit({545,404}).command==Command::toggleTime);
    assert(original.hit({546,404}).command==Command::none);
    assert(original.hit({296,405}).command==Command::none);
    assert(original.hit({283,342}).command==Command::none); // no reset
    assert(original.hit({322,419}).command==Command::toggleTrickCamera);
    assert(!u.settings.preview().trickCamera); // GameOptions default
    u.mouse.hot={Command::toggleTrickCamera};
    assert(has(paint(),"When the neighbour walks into a trap, the trick camera will pan to him."));
    u.mouse.hot={};
    const auto unticked=paint().pixels;
    click({322,419},Command::toggleTrickCamera);
    assert(u.settings.preview().trickCamera && !u.settings.committed().trickCamera && paint().pixels!=unticked);
    click({322,419},Command::toggleTrickCamera);
    assert(!u.settings.preview().trickCamera);
    assert(!u.optionsCommand(Command::toggleColoredCursors) && u.settings.preview().coloredCursors);
    u.cursorBanksReady=true; // simulated complete handle installation; PE bank checked separately
    u.mouse.hot={};
    const auto checked=paint().pixels;
    assert(paint().hit({295,430}).command==Command::none);
    assert(paint().hit({296,430}).command==Command::toggleColoredCursors);
    assert(paint().hit({545,446}).command==Command::toggleColoredCursors);
    assert(paint().hit({546,446}).command==Command::none);
    assert(paint().hit({296,447}).command==Command::none);
    u.mouse.hot={Command::toggleColoredCursors};
    assert(has(paint(),"Coloured mouse pointers may slow down the game. "));
    click({323,440},Command::toggleColoredCursors);
    u.mouse.hot={};
    assert(!u.settings.preview().coloredCursors && u.settings.committed().coloredCursors);
    assert(paint().pixels!=checked);
    u.mouse.hot={Command::toggleTime};
    assert(has(paint(),"The time limit makes the game more challenging."));
    click({340,396},Command::toggleTime);
    click({269,260},Command::toggleMute);
    assert(paint().pixels!=originalPixels);
    assert(!u.settings.preview().timeLimit && u.settings.preview().masterMute);
    assert(u.settings.committed().timeLimit && !u.settings.committed().masterMute);
    click({311,467},Command::cancelOptions);
    assert(u.page==Page::selection && has(paint(),"5:00"));
    assert(u.settings.preview().coloredCursors && u.settings.committed().coloredCursors);
    assert(u.settings.committed().masterVolume==96 && u.settings.committed().musicVolume==64);
    assert(!u.settings.committed().musicMute && !u.optionsVolume(Command::musicVolume,0));
    assert(!u.settings.editing() && !u.settings.committed().masterMute);
    u.open();u.selectedItem="marker";u.first=1;
    assert(!u.optionsCommand(Command::options));
    u.pause(true);
    click({88,354},Command::options);
    assert(u.page==Page::options && u.settings.editing());
    assert(!u.optionsCommand(Command::options));
    click({298,389},Command::toggleTime);
    click({299,435},Command::toggleColoredCursors);
    click({283,253},Command::toggleMute);
    adjust(Command::musicVolume,{399,301});
    click({257,293},Command::toggleMusicMute);
    click({412,460},Command::acceptOptions);
    assert(u.settings.committed().musicVolume==100 && u.settings.committed().musicMute);
    assert(u.settings.committed().masterMute && !u.settings.committed().timeLimit);
    assert(!u.settings.preview().coloredCursors && !u.settings.committed().coloredCursors);
    assert(u.page==Page::pause && u.startedWithLimit && has(paint(),"5:00"));
    assert(u.resume() && u.selectedItem=="marker" && u.first==1);
    u.change(Page::selection);assert(has(paint(),"--:--"));
    u.open();assert(!u.startedWithLimit);
    u.pause(false);click({60,353},Command::options);
    click({300,390},Command::toggleTime);
    click({300,435},Command::toggleColoredCursors);
    assert(u.settings.preview().coloredCursors && !u.settings.committed().coloredCursors);
    u.change(Page::selection); // forcing navigation discards the draft
    assert(!u.settings.editing() && !u.settings.committed().timeLimit);
    assert(!u.settings.preview().coloredCursors);
    std::cout<<"UI_CURSOR_OPTION_OK XML hit, hover, draft, accept, cancel, no-bank guard\n";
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
        assert(camera.bindScene({ui::width,ui::worldHeight},level->layout,*room));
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
    // Approach the Neighbor, finish the real caught animation, then use
    // the same terminal snapshot/render path as Win32. The 550x400 result
    // panel ends at y=470; the lower HUD must be identical and noninteractive.
    open("level_mail");
    for(unsigned i=0;i<100 && s.startupPending();++i)s.advanceScene();
    assert(s.edgeWalk(false));
    for(unsigned i=0;i<2000 && !s.terminalReport();++i)s.advanceScene();
    assert(s.terminalReport() && !s.resultReady() && ui::snapshot(u,s,"").outcome.empty());
    for(unsigned i=0;i<600 && !s.resultReady();++i)s.advanceScene();
    assert(s.resultReady() && s.terminalReport()->notice.mode==nfh84::rules::Mode::caught);
    scene();
    const auto beforeResult=paint().pixels;
    const auto frozenFrame=s.sceneFrame();
    u.change(Page::result);
    const auto ended=ui::snapshot(u,s,"");
    assert(ended.outcome=="failed" && ended.bindings==s.bindings() && ended.items==diagnosticItems(s));
    assert(ended.time==ui::timer(s.sceneTimers().elapsed,s.sceneTimers().limit) && ended.time!="--:--");
    const auto& failed=paint();
    assert(has(failed,"FAILED!") && has(failed,ended.time));
    assert(failed.pixels!=beforeResult && std::equal(beforeResult.begin()+470*ui::width*4,
        beforeResult.end(),failed.pixels.begin()+470*ui::width*4));
    for(const auto pos:{ui::Point{30,560},ui::Point{164,555},ui::Point{764,500},ui::Point{80,250}})
        assert(failed.hit(pos).command==Command::none);
    assert(failed.hit({355,395}).command==Command::restart && failed.hit({487,398}).command==Command::episodes);
    assert(s.sceneFrame()==frozenFrame);
    std::cout<<"UI_FAILED_HUD_OK actual caught, preserved HUD, blocked pointer and live result buttons\n";
    // Pan between rooms without moving the client pointer. Hover must be
    // resolved against the current frame and must not queue movement.
    open("level_peep");
    for(int i=0;i<33;++i)s.advanceScene();
    const auto at=[&](ui::draw::PointI pixel,bool selected){
        const auto point=camera.worldPoint(pixel);
        assert(point);
        return cursor::world(s.bindings(),media->worldPointerTarget(*point,selected),selected);
    };
    using Shape=cursor::Shape;
    camera.inspect({2726,0});
    assert(at({645,290},false)==Shape::doorLeft);
    assert(at({645,290},true)==Shape::useWith);
    camera.inspect({87,200});
    assert(at({645,290},false)==Shape::move);
    assert(at({645,290},true)==Shape::noCombine);
    assert(at({380,350},false)==Shape::use);
    assert(at({380,350},true)==Shape::useWith);
    assert(s.sceneFrame()==33 && s.actor()->room()=="room3" && !s.actor()->target());
    std::cout<<"CURSOR_WORLD_OK same pixel, camera pan, held wall, remote object, no movement\n";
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
        // Left portrait: distinct controls and pixels, bounded to the real HUD.
        const auto normal=paint().pixels;
        const auto head=screen.frame().hit({40,560});
        assert(head.command==Command::neighborPortrait);
        assert(screen.frame().hit({0,530})==head && screen.frame().hit({84,599})==head);
        assert(!(screen.frame().hit({85,557})==head) && !(screen.frame().hit({5,529})==head));
        u.mouse.hot=head;
        const auto hover=paint().pixels;
        assert(hover!=normal);
        u.mouse.press(head);
        assert(paint().pixels!=hover);
        assert(u.mouse.release(paint().hit({500,311})).command==Command::none);
        assert(u.mouse.release(head).command==Command::none);
        press({40,560},Command::neighborPortrait);
        // Native bind snaps to the neighbor. Move away, click, then let just
        // the graphics clock run. Matching the snap is an independent oracle.
        const auto original=camera.adjustment();
        camera.inspect({original.x==0?500:0,original.y==0?300:0});
        const auto away=camera.adjustment();
        assert(original.x!=away.x || original.y!=away.y);
        PortraitCamera portrait;
        assert(portrait.release(camera,s,1000,500) && camera.targeting());
        assert(camera.adjustment().x==away.x && camera.adjustment().y==away.y);
        assert(camera.target().x==original.x && camera.target().y==original.y);
        for(unsigned i=0;i<100 && camera.targeting();++i)(void)camera.advance(32);
        assert(!camera.targeting() && s.sceneFrame()==0);
        assert(camera.adjustment().x==original.x && camera.adjustment().y==original.y);
        assert(!portrait.release(camera,s,1500,500) && !camera.targeting());
        assert(portrait.release(camera,s,1501,500));
        assert(portrait.release(camera,s,0xfffffff0u,500));
        assert(!portrait.release(camera,s,20,500)); // unsigned system tick rollover
    }
    std::cout<<"UI_PORTRAIT_OK: three stock scenes, hit, hover, down, drag, smooth center, double click, wrap\n";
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
    inventoryBubble(screen,s,world);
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
void textBlocks(){
    namespace t=nfh::rebuild::text;
    // Ten pixels a glyph, twelve a line.
    const auto measure=[](std::wstring_view s){return t::Size{static_cast<int>(s.size())*10,12};};
    const auto rows=[&](std::wstring_view s,int w,bool wrap){return t::layout(s,w,wrap,measure);};
    assert(rows(L"one two three",60,false).lines.size()==1); // no soft break unless asked for
    const auto soft=rows(L"one two three",90,true);
    assert(soft.lines.size()==2 && soft.lines[0].text==L"one two" && soft.lines[1].text==L"three" && soft.h==24);
    // Two blanks stay free, so the seven glyphs need 90 pixels, not 70.
    assert(rows(L"one two three",89,true).lines[0].text==L"one");
    const auto gap=rows(L"a\n\nb",200,true);
    assert(gap.lines.size()==3 && gap.lines[1].text.empty() && gap.lines[2].y==18 && gap.h==30);
    assert(rows(L"abcdefgh",60,true).lines[0].text==L"abcde"); // a word longer than the box is cut
    assert(rows(L"",60,true).h==6);
    std::cout<<"TEXT_BLOCK_OK soft breaks, half-height gaps\n";
}
int main(int argc,char** argv){
    textBlocks();
    if(argc!=2 && argc!=3)return 2;
    dialogDiagnostics();
    persistentSettings();
    geometry();
    const std::filesystem::path dir=argv[1];
    const auto bnd=nfh::bnd::Archive::open(dir/"gamedata.bnd");
    const auto data=bnd.read("leveldata.xml");
    auto catalog=readCampaignCatalog({reinterpret_cast<const char*>(data.data()),data.size()});
    const SceneAssets art(dir,argc==3?argv[2]:"");
    cursorMedia(bnd,art);
    ui::Screen screen(bnd,art);
    textBubble(screen,catalog);
    liveTextBubble(dir,argc==3?argv[2]:"",screen);
    liveWrongFloor(dir,argc==3?argv[2]:"",screen);
    launchBoundary(screen,catalog);
    confirmations(screen,catalog);
    ui::State state;
    ui::Snapshot run;
    const std::vector<std::uint8_t> world(ui::width*ui::worldHeight*4,84);
    const auto paint=[&]() -> const ui::Frame& {return screen.render(state,catalog,run,world);};
    state.change(Page::splash);
    assert(state.closeTheater(true,0,0) && !state.closeTheater(false,0,0));
    for(auto button:{1u,2u,4u})assert(state.closeTheater(false,button,button));
    const auto publisher=paint().pixels;
    assert(has(paint(),"presents") && has(paint(),"Version 1.00 (Build #0084) "));
    assert(paint().theater && paint().theater->x==139 && paint().theater->h==342);
    state.menuMs=3000;assert(publisher==paint().pixels);
    state.menuMs=3001;assert(publisher!=paint().pixels && has(paint(),"Revenge is a sweet game"));
    assert(!has(paint(),"Click to continue"));
    state.menuMs=4500;assert(has(paint(),"Click to continue") && paint().labels.back().bounds.y==380);
    assert(state.navigate(Command::home) && state.menuMs==0);
    const auto& title=paint();
    assert(state.page==Page::title && has(title,"Start game") && has(title,"Credits") &&
           has(title,"Options") && has(title,"Quit game") && !title.theater);
    assert(title.hit({350,310}).command==Command::episodes && title.hit({350,370}).command==Command::credits);
    assert(title.hit({350,425}).command==Command::options && title.hit({350,485}).command==Command::quit);
    assert(state.gate({Command::quit},"",0).command==Command::none && state.confirmation);
    assert(has(paint(),"Do you really want to quit this game?") && !state.navigate(Command::episodes));
    assert(state.gate({Command::confirmNo},"",0).command==Command::none && !state.confirmation);
    assert(state.gate({Command::quit},"",0).command==Command::none && state.confirmation);
    assert(state.gate({Command::confirmYes},"",0).command==Command::quit);
    assert(state.optionsCommand(Command::options) && state.optionsCommand(Command::cancelOptions));
    assert(state.page==Page::title && state.navigate(Command::credits));
    assert(state.closeTheater(true,0,0) && state.closeTheater(false,0,1));
    assert(!state.closeTheater(false,1,1) && !state.closeTheater(false,0,2));
    const auto logo=paint().pixels;
    assert(has(paint(),"a JoWooD Vienna Production"));
    state.menuMs=1500;assert(logo==paint().pixels);
    state.menuMs=4500;assert(logo!=paint().pixels);
    for(state.menuMs=0;state.menuMs<=200000;state.menuMs+=4000)assert(paint().theater);
    assert(state.navigate(Command::home) && state.menuMs==0);
    assert(state.navigate(Command::episodes) && state.navigate(Command::home));
    assert(state.navigate(Command::episodes));
    std::cout<<"UI_TITLE_OK stock splash transition, title/credits, guarded quit, options, picker return\n";
    const auto& menu=paint();
    assert(menu.hit({35,208}).name=="level_peep" && menu.hit({124,208}).name=="level_sofa");
    assert(menu.hit({248,218}).name=="level_mail" && menu.hit({313,218}).command==Command::none);
    assert(menu.hit({729,543}).command==Command::start && menu.hit({41,542}).command==Command::home);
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
    const auto checkHudFields=[](const ui::Frame& frame){
        const auto check=[&](const char* value,int x,int y,const char* face,int size,ui::Label::Align align){
            const auto it=std::find_if(frame.labels.begin(),frame.labels.end(),[&](const auto& line){
                return line.bounds.x==x && line.bounds.y==y;
            });
            assert(it!=frame.labels.end() && it->text==value && it->family==face);
            assert(it->size==size && it->bold && !it->italic && it->align==align);
        };
        check("3:53",665,491,"Blue Highway Condensed",38,ui::Label::center);
        check("42",646,556,"Blue Highway Condensed",38,ui::Label::bottomRight);
        check("%",699,556,"Blue Highway",26,ui::Label::bottomRight);
        check("2",744,533,"Blue Highway Condensed",22,ui::Label::center);
    };
    checkHudFields(hud);
    using Tip=HostMedia::WorldTarget::Status;
    run.status="No verified target here."; // Deliberately inject a developer notice.
    assert(!has(paint(),run.status));
    run.hoverWorld={Tip::object,"anc","anc/ark"};
    assert(has(paint(),"Open chest of drawers"));
    run.hoverWorld={Tip::roomGoto,"kit"};
    assert(has(paint(),"Go to kitchen"));
    run.hoverWorld={Tip::floor,"kit"};
    assert(has(paint(),"Go to"));
    state.selectedItem="egg";
    run.hoverWorld={Tip::object,"kit","kit/microwavedirty"};
    assert(has(paint(),"Use egg with dirty microwave"));
    run.hoverWorld={Tip::none};
    assert(has(paint(),"Use egg with ..."));
    run.stage="level_peep";run.bindings=&peep;
    assert(has(paint(),"Use cable with ..."));
    run.stage="level_mail";run.bindings=&mail;
    state.selectedItem.clear();run.status.clear();
    paint();
    std::cout<<"UI_HUD_TEXT_OK no debug status, XML action, floor, room, held name and with modifier\n";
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
    assert(pause.hit({75,300}).command==Command::episodes && pause.hit({78,399}).command==Command::home);
    assert(pause.hit({315,540}).command==Command::none && has(pause,"Birthday surprises"));
    assert(has(pause,"Return to main menu"));
    assert(state.gate({Command::home},run.stage,1).command==Command::none && state.confirmation);
    assert(state.gate({Command::confirmNo},run.stage,1).command==Command::none && state.page==Page::pause);
    assert(state.resume());
    const auto occupied=paint().pixels;
    state.change(Page::result);run.outcome="timeover";const auto& end=paint();
    assert(std::equal(occupied.begin()+470*ui::width*4,occupied.end(),end.pixels.begin()+470*ui::width*4));
    assert(has(end,"3:53") && end.hit({165,540}).command==Command::none);
    checkHudFields(end);
    assert(has(end,"TIME'S UP!") && has(end,"42") && end.hit({764,500}).command==Command::none);
    assert(end.hit({355,395}).command==Command::restart && end.hit({487,398}).command==Command::episodes);
    bool rejected=false;
    try{screen.render(state,catalog,run,{});}catch(const std::runtime_error&){rejected=true;}
    assert(rejected);
    preferences(screen,catalog,art);
    episodeIntro(dir,screen);
    live(dir,argc==3?argv[2]:"",art);
    std::cout<<"Episode UI: 3 real briefings; authored HUD, selection, inventory scrolling, timing, pause and terminal controls OK\n";
}

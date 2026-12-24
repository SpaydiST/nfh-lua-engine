// Fingers against the real shared host, without a window: also prints a hash
// of the picture, so that two platforms can be compared.
#ifdef __ANDROID__
#include <dlfcn.h>
#endif
#include "touch_input.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <set>

#ifdef NDEBUG
#error This test needs enabled assertions.
#endif

namespace {
using namespace nfh::rebuild;
struct Quiet final: host::Shell {
    std::uint32_t now=1000;
    void invalidate() override {}
    void presentNow() override {}
    void quit() override {}
    bool visible() const override {return true;}
    bool active() const override {return true;}
    std::uint32_t tickMs() const override {return now;}
    std::uint32_t doubleClickMs() const override {return 300;}
};
struct NoText final: host::Canvas {
    int measure(const ui::Label& l) override {return l.size;}
    void speech(std::vector<std::uint8_t>&,const ui::Label&) override {}
    void bakeHud(std::vector<std::uint8_t>&,const std::vector<ui::Label>&) override {}
    void begin(const std::vector<std::uint8_t>&) override {}
    bool clipOut(const ui::Box&) override {return true;}
    bool clipIn(const ui::Box&) override {return true;}
    void unclip() override {}
    void label(const ui::Label&) override {}
};
struct Table {
    Quiet shell;
    NoText text;
    host::Core core;
    host::Touch touch{core,300};
    Table(const std::filesystem::path& data,const std::string& id){
        core.shell=&shell;
        core.data=data;
        core.session=std::make_unique<RunSession>(data,true);
        auto quiet=core.ui.settings.committed();
        quiet.masterMute=true;
        core.ui.settings.initialize(quiet);
        core.art=std::make_unique<SceneAssets>(data,core.graphics);
        core.screen=std::make_unique<ui::Screen>(core.session->data().levelData(),*core.art);
        core.openEpisode(id);
        if(!core.inPresentation() || !core.scenePixels)std::cout<<id<<" did not open (the data must list all levels: make_campaign_data.py): "<<host::narrow(core.notice)<<std::endl;
        assert(core.inPresentation() && core.scenePixels);
        // Android gives no archive paths: both are found beside the data.
        assert(core.media->hasGraphicsArchive() && core.media->hasSoundArchive());
        if(core.session->episodeIntroPending()){core.disarmEpisodeGate();(void)core.run();}
        assert(core.ui.page==ui::Page::play);
        for(int i=0;i<600 && core.session->startupPending();++i)tick();
        assert(!core.session->startupPending());
        draw();
    }
    void tick(int count=1){
        while(count--){
            core.session->advanceScene();
            core.refreshLiveMedia(true);
            shell.now+=83;
        }
    }
    const ui::Frame& draw(){return core.compose(text,touch.pointer());}
    void tap(ui::Point p){touch.down(p,shell.now);touch.up(p,shell.now+30);shell.now+=60;}
    std::string pose() const {return core.session->actor()->actor()->animation;}
    // A logical pixel whose world target passes the filter.
    template<class F> std::optional<ui::Point> find(const F& wanted) {
        for(int y=20;y<500;y+=6)for(int x=20;x<780;x+=6){
            if(core.screen->frame().hit({x,y}).command!=ui::Command::world)continue;
            const auto world=core.camera.worldPoint({x,y});
            if(world && wanted(core.media->worldPointerTarget(*world,false),ui::Point{x,y}))return ui::Point{x,y};
        }
        return std::nullopt;
    }
    std::uint64_t hash(){
        std::uint64_t h=1469598103934665603ull;
        for(const auto b:draw().pixels){h^=b;h*=1099511628211ull;}
        return h;
    }
};
using Status=HostMedia::WorldTarget::Status;
using Kind=DiagnosticActionKind;

bool starts(const std::string& pose,const char* with){return pose.rfind(with,0)==0;}
// Woody is nobody while he is between two rooms.
bool busy(const RunSession& s){return !s.actor() || s.orderPending() || s.actor()->target() || s.hideCommandPending();}
// Walk about, taking what there is, until `done` likes the place.
template<class F> bool roam(Table& t,const F& done){
    auto& s=*t.core.session;
    std::set<std::string> tried;
    std::map<std::string,int> seen;
    for(int round=0;round<120 && !s.terminalReport();++round){
        for(int i=0;i<300 && busy(s);++i)t.tick();
        if(!s.actor())return false;
        (void)s.inspectRoom(std::string(s.actor()->room()));
        t.tick();
        if(done())return true;
        const auto actions=diagnosticActions(s);
        bool gone=false;
        for(const auto& a:actions)if(a.kind==Kind::take && tried.insert(a.target).second &&
                                     dispatchDiagnosticAction(s,a)){gone=true;break;}
        if(gone)continue;
        std::vector<DiagnosticAction> routes;
        for(const auto& a:actions)if(a.kind==Kind::route)routes.push_back(a);
        std::string feared;
        for(const auto& r:s.drawRecords())if(r.name=="neighbor" && r.active && r.room)feared=*r.room;
        const auto cost=[&](const DiagnosticAction& a){return seen[a.destination]+(a.destination==feared?1000:0);};
        std::stable_sort(routes.begin(),routes.end(),[&](const auto& l,const auto& r){return cost(l)<cost(r);});
        if(!routes.empty() && routes.front().destination!=feared){
            ++seen[routes.front().destination];
            (void)dispatchDiagnosticAction(s,routes.front());
        }
        else t.tick(20);
    }
    return false;
}
// The screen place of one of Woody's room objects, with the camera on him.
std::optional<ui::Point> place(Table& t,const std::string& object){
    (void)cameraKey(t.core.camera,t.core.cameraFocus,*t.core.session,0x24,false,true);
    t.tick(30);t.draw();
    return t.find([&](const auto& hit,ui::Point){return hit.status==Status::object && hit.object==object;});
}
ui::Point slot(Table& t,const std::string& item){
    // The panel shows a few items at a time.
    for(int page=0;page<12;++page){
        for(const auto& z:t.draw().controls)if(z.target==ui::Target{ui::Command::item,item})
            return {z.bounds.x+z.bounds.w/2,z.bounds.y+z.bounds.h/2};
        t.core.transition({page<6?ui::Command::next:ui::Command::prev});
    }
    assert(false);return {};
}

// A floor point far from Woody in his room, with the camera on him.
ui::Point farFloor(Table& t){
    const auto* s=t.core.session.get();
    (void)cameraKey(t.core.camera,t.core.cameraFocus,*t.core.session,0x24,false,true);
    t.tick(30);t.draw();
    assert(!s->terminalReport());
    const std::string home{s->actor()->room()};
    const auto x=s->actor()->actor()->location.position.x;
    std::optional<ui::Point> best;
    int by=90;
    (void)t.find([&](const auto& hit,ui::Point p){
        if(hit.status==Status::floor && hit.room==home && std::abs(hit.local.x-x)>by){by=std::abs(hit.local.x-x);best=p;}
        return false;
    });
    assert(best);
    return *best;
}
// Late and third taps, and a drag. A fresh level: the neighbor comes by later.
void timing(const std::filesystem::path& data,const std::string& id){
    Table t(data,id);
    const auto* s=t.core.session.get();
    // Too late a second tap is a new order, upright.
    auto next=farFloor(t);
    t.tap(next);
    t.shell.now+=2000;
    t.tap(next);
    t.tick();
    assert(starts(t.pose(),"mg"));
    t.tick(20);
    // A third quick tap starts over: upright.
    next=farFloor(t);
    t.tap(next);t.tap(next);t.tap(next);
    t.tick();
    assert(starts(t.pose(),"mg"));
    for(int i=0;i<200 && s->actor()->target();++i)t.tick();
    t.draw();
    assert(!s->actor()->target() && !s->terminalReport());
    // A finger moves the world with it and gives no order.
    const auto spot=s->actor()->actor()->location.position;
    const auto before=t.core.camera.adjustment();
    const ui::Point a{400,250};
    t.touch.down(a,t.shell.now);
    for(int i=1;i<=20;++i)t.touch.move({a.x-i*10,a.y-i*3});
    for(int i=1;i<=40;++i)t.touch.move({a.x-200+i*10,a.y-60+i*3});
    const auto after=t.core.camera.adjustment();
    t.touch.up({a.x+200,a.y+60},t.shell.now+900);
    assert((after.x!=before.x || after.y!=before.y));
    assert(!s->actor()->target() && !t.touch.pointer());
    t.tick(30);
    const auto later=t.core.camera.adjustment();
    assert(later.x==after.x && later.y==after.y); // nothing keeps scrolling
    assert(s->actor()->actor()->location.position==spot);
}
void walking(const std::filesystem::path& data,const std::string& id){
    Table t(data,id);
    std::cout<<id<<" picture "<<std::hex<<t.hash()<<std::dec<<'\n';
    (void)cameraKey(t.core.camera,t.core.cameraFocus,*t.core.session,0x24,false,true);
    t.tick(40);t.draw();
    const auto* s=t.core.session.get();
    const std::string home{s->actor()->room()};
    const auto from=s->actor()->actor()->location.position;
    const auto floor=t.find([&](const auto& hit,ui::Point){
        return hit.status==Status::floor && hit.room==home && std::abs(hit.local.x-from.x)>90;
    });
    assert(floor);
    // One tap acts at once and walks upright.
    t.tap(*floor);
    const auto order=s->actor()->target();
    assert(order);
    t.tick(3);
    const auto upright=t.pose();
    // The same place again, in time: the order goes on, sneaking.
    t.shell.now-=100; // three ticks took longer than two quick taps do
    t.touch.down(*floor,t.shell.now-60);t.touch.up(*floor,t.shell.now-60);
    const auto again=s->actor()->target();
    t.tick(3);
    const auto low=t.pose();
    std::cout<<id<<" tap "<<upright<<", double tap "<<low<<'\n';
    assert(starts(upright,"mg") && starts(low,"sn"));
    assert(again && again->x==order->x && again->y==order->y);
}
// A quick second tap on a hideout must not send Woody in and out again.
void hiding(const std::filesystem::path& data){
    Table t(data,"level_hunter");
    auto& s=*t.core.session;
    std::string object;
    std::optional<ui::Point> at;
    assert(roam(t,[&]{
        for(const auto& a:diagnosticActions(s))if(a.kind==Kind::hide && (at=place(t,a.target))){object=a.target;return true;}
        return false;
    }));
    using Phase=nfh::b84::motion::HidePhase;
    t.tap(*at);t.tap(*at);
    for(int i=0;i<300;++i)t.tick();
    std::cout<<"level_hunter double tap on "<<object<<", phase "<<int(s.hidePhase())<<'\n';
    assert(s.hidePhase()==Phase::inside);
    // Out again; now beside it, the second tap comes while he climbs in.
    for(const auto& a:diagnosticActions(s))if(a.kind==Kind::leave && dispatchDiagnosticAction(s,a))break;
    for(int i=0;i<300;++i)t.tick();
    assert(s.hidePhase()!=Phase::inside);
    at=place(t,object);
    assert(at);
    t.shell.now+=2000;
    const auto first=t.shell.now;
    t.tap(*at);
    // The second tap must find him already climbing in.
    for(int i=0;i<60 && s.hidePhase()==Phase::free;++i)t.tick();
    std::cout<<"level_hunter second tap in phase "<<int(s.hidePhase())<<'\n';
    assert(s.hidePhase()!=Phase::free && s.hidePhase()!=Phase::inside);
    t.shell.now=first+150; // still a quick second tap, however long that took
    t.tap(*at);
    for(int i=0;i<300;++i)t.tick();
    assert(s.hidePhase()==Phase::inside);
}
// Take something, then carry it out of the pocket.
void carrying(const std::filesystem::path& data){
    Table t(data,"level_hunter");
    auto& core=t.core;
    auto& s=*core.session;
    std::string item,object;
    std::optional<ui::Point> target;
    assert(roam(t,[&]{
        for(const auto& a:diagnosticActions(s))if(a.kind==Kind::combine && !s.directItem(a.item) && (target=place(t,a.target))){
            item=a.item;object=a.target;return true;
        }
        return false;
    }));
    const int had=s.heldItem(item);
    // Dropped on the panel again: nothing happens.
    auto from=slot(t,item);
    t.touch.down(from,t.shell.now);
    t.touch.move({from.x+30,from.y});
    assert(t.touch.carried()==item && core.ui.selectedItem==item);
    t.touch.move({from.x+40,from.y});
    t.touch.up({from.x+40,from.y},t.shell.now);
    assert(core.ui.selectedItem.empty() && t.touch.carried().empty() && s.heldItem(item)==had && !s.orderPending() && !s.actor()->target());
    // A system gesture takes the finger away.
    from=slot(t,item);
    t.touch.down(from,t.shell.now);
    t.touch.move({from.x,from.y-60});
    t.touch.cancel();
    assert(core.ui.selectedItem.empty() && t.touch.carried().empty() && !t.touch.pointer() && !s.orderPending() && s.heldItem(item)==had);
    // Dropped on an object: it is used there.
    from=slot(t,item);
    t.touch.down(from,t.shell.now);
    t.touch.move({from.x,from.y-60});
    t.touch.move(*target);
    t.touch.up(*target,t.shell.now);
    assert(core.ui.selectedItem.empty() && t.touch.carried().empty());
    for(int i=0;i<600 && s.heldItem(item)==had;++i)t.tick();
    std::cout<<"level_hunter dropped "<<item<<" on "<<object<<", held "<<had<<" -> "<<s.heldItem(item)<<'\n';
    assert(s.heldItem(item)<had);
}
// Go room by room, waiting while the neighbor is in the next one.
void walkThrough(Table& t,std::initializer_list<const char*> rooms){
    auto& s=*t.core.session;
    for(const auto* next:rooms){
        for(int i=0;i<1500 && !(s.actor() && s.actor()->room()==next) && !s.terminalReport();++i){
            if(!s.actor()){t.tick();continue;}
            (void)s.inspectRoom(std::string(s.actor()->room()));
            bool waiting=false;
            for(const auto& r:s.drawRecords())if(r.name=="neighbor" && r.active && r.room && *r.room==next)waiting=true;
            if(!waiting && !busy(s))
                for(const auto& a:diagnosticActions(s))if(a.kind==Kind::route && a.destination==next &&
                                                         dispatchDiagnosticAction(s,a))break;
            t.tick();
        }
        assert(s.actor() && s.actor()->room()==next && !s.terminalReport());
    }
}
// One tap on a single-use item uses it.
void whistling(const std::filesystem::path& data){
    Table t(data,"level_hunter");
    auto& s=*t.core.session;
    const std::string item="dogwhistle"; // in the chest upstairs
    walkThrough(t,{"lir","bed","wor"});
    for(int i=0;i<600 && s.heldItem(item)<=0;++i){
        (void)s.inspectRoom("wor");
        for(const auto& a:diagnosticActions(s))if(a.kind==Kind::take && a.target=="wor/ark" &&
                                                 dispatchDiagnosticAction(s,a))break;
        t.tick();
    }
    assert(s.directItem(item));
    for(int i=0;i<300 && busy(s);++i)t.tick();
    const int had=s.heldItem(item);
    assert(had>0);
    assert(!s.combineCommandPending());
    t.tap(slot(t,item));
    assert(t.core.ui.selectedItem.empty() && s.combineCommandPending());
    const auto drawn=[&](std::string_view name){
        for(const auto& r:s.drawRecords())if(r.name==name && r.animation)return std::string(r.animation->begin(),r.animation->end());
        return std::string{};
    };
    bool whistled=false,barked=false;
    for(int i=0;i<600 && !(barked && !s.combineCommandPending());++i){
        t.tick();
        whistled=whistled || starts(drawn("woody"),"whistle");
        barked=barked || starts(drawn("dog"),"bark");
    }
    std::cout<<"level_hunter tapped "<<item<<", whistled "<<whistled<<", dog barked "<<barked<<'\n';
    assert(whistled && barked && !s.combineCommandPending() && s.heldItem(item)==had); // it is not used up
}
void pages(const std::filesystem::path& data){
    Table t(data,"level_hunter");
    auto& core=t.core;
    core.back();
    assert(core.ui.page==ui::Page::pause && !core.session->walkPacerEnabled());
    core.back();
    assert(core.ui.page==ui::Page::play && core.session->walkPacerEnabled());
    core.background(true);
    assert(core.ui.page==ui::Page::pause && !core.session->walkPacerEnabled() && !core.nextDeadline());
    core.background(false);
    assert(core.ui.page==ui::Page::pause);
}
}
int main(int argc,char** argv){
    std::cout<<std::unitbuf;
#ifdef __ANDROID__
    // An app has binder threads; a bare adb program has none, and the music
    // decoder then waits for its codec service forever.
    if(void* lib=dlopen("libbinder_ndk.so",RTLD_NOW))
        if(auto start=reinterpret_cast<void(*)()>(dlsym(lib,"ABinderProcess_startThreadPool")))start();
#endif
    assert(argc>=2);
    const std::string part=argc>2?argv[2]:"";
    if(part.empty() || part=="walk"){for(const char* id:{"level_pie","level_hunter"}){walking(argv[1],id);timing(argv[1],id);}}
    if(part.empty() || part=="hide")hiding(argv[1]);
    if(part.empty() || part=="carry")carrying(argv[1]);
    if(part.empty() || part=="whistle")whistling(argv[1]);
    if(part.empty() || part=="pages")pages(argv[1]);
    std::cout<<"TOUCH_OK\n";
}

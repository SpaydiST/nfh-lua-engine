#include "host_media.hpp"
#include "run_session.hpp"
#include "diagnostic_actions.hpp"
#include "world_pointer.hpp"
#include "route_wins.hpp"
#include <algorithm>
#include <chrono>
#include <map>
#include <random>
#include <set>
#include <sstream>
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error This test needs enabled assertions.
#endif

// The eleven stages without a host of their own, on the route files.
namespace {
using namespace nfh::rebuild;
namespace fs=std::filesystem;
constexpr const char* levels[]{"level_pie","level_bath","level_piano","level_art","level_suntan","level_pig",
    "level_barbecue","level_laundry","level_fitness","level_DIY","level_hunter"};

// Clips started on things that do not stand in the house: nobody sees them.
struct Unseen {
    std::uint64_t next=0;
    std::set<std::string> found;
    void look(const RunSession& s){
        const auto& all=s.activations();
        const auto dropped=s.activationsDropped();
        for(std::uint64_t i=std::max<std::uint64_t>(next,dropped);i<dropped+all.size();++i){
            const auto& packet=all[std::size_t(i-dropped)].packet;
            if(!packet.object || !packet.animation)continue;
            const std::string name(packet.object->begin(),packet.object->end()),clip(packet.animation->begin(),packet.animation->end());
            const auto* r=s.routeStage()->record(name);
            if(r && !r->active && r->name!="woody")found.insert(name+' '+clip);
        }
        next=dropped+all.size();
    }
    void tell() const {for(const auto& what:found)std::cout<<"  UNSEEN "<<what<<'\n';}
};
bool patrol(const fs::path& data,const std::string& id,bool verbose){
    RunSession s(data,false);
    const auto opened=s.openStage(id);
    if(opened!=OpenStage::opened || !s.routeStage()){
        std::cout<<"FAIL "<<id<<" open "<<int(opened)<<' '<<s.data().lastError()<<'\n';
        return false;
    }
    std::string trouble;
    auto media=HostMedia::bind(s,data,{},{},&trouble);
    if(!trouble.empty())std::cout<<"  MEDIA "<<trouble<<'\n';
    const bool drawn=media && media->hasGraphicsArchive() && media->hasHouseBackground() &&
                     media->synchronize(nfh::b84::scene_render::Alpha::straight);
    std::string path;
    unsigned frame=0,still=0,missing=0;
    int woody=-1,points=0;
    nfh::b84::routing::Point last{};
    Unseen unseen;
    for(;frame<9000 && s.routeStage()->observation().loops==0;++frame){
        s.advanceScene();
        unseen.look(s);
        if(woody<0 && !s.startupPending())woody=int(frame);
        const auto now=s.routeStage()->observation();
        if(verbose && now.path!=path)std::cout<<"  "<<frame<<' '<<(path=now.path)<<" ("<<now.state<<") "<<now.actor.room.value_or("-")<<'\n';
        if(verbose && now.points!=points)std::cout<<"  "<<frame<<" points "<<(points=now.points)<<" in "<<now.path<<'\n';
        still=now.actor.position==last?still+1:0;
        last=now.actor.position;
        if(still>1500){std::cout<<"  stuck in "<<now.path<<'\n';break;}
    }
    unseen.tell();
    const auto now=s.routeStage()->observation();
    const bool good=drawn && woody>=0 && now.loops>0 && s.routeStage()->notes().empty();
    std::cout<<(good?"ok   ":"FAIL ")<<id<<" picture="<<drawn<<" woody="<<woody<<" loop-frame="<<frame<<" loops="<<now.loops
             <<" points="<<now.points<<" missing="<<missing<<'\n';
    for(const auto& note:s.routeStage()->notes())std::cout<<"  NOTE "<<note<<'\n';
    return good;
}

// Woody empties every container and sets every trap the level offers, then the
// neighbor walks until he has met them. Nobody catches anybody in this run.
struct Player {
    RunSession& s;
    HostMedia& media;
    std::string path{};
    bool verbose=false;
    unsigned scares=0; // a pet has startled Woody
    bool scared=false;
    Unseen unseen{};
    void tick(){
        s.advanceScene();
        unseen.look(s);
        const bool fear=s.actor() && s.actor()->actor() && s.actor()->actor()->animation.rfind("fear",0)==0;
        if(fear && !scared)++scares;
        scared=fear;
        const auto now=s.routeStage()->observation();
        if(verbose && now.path!=path)
            std::cout<<"  "<<s.sceneFrame()<<"   "<<(path=now.path)<<" ("<<now.state<<") "<<now.actor.room.value_or("-")<<" points "<<now.points<<'\n';
    }
    bool drain(unsigned limit=1500){
        for(;limit && (s.orderPending() || s.actor()->target());--limit)tick();
        if(!limit && verbose)std::cout<<"  "<<s.sceneFrame()<<" Woody is stuck in "<<s.actor()->room()<<" order="<<s.orderPending()
            <<" pose="<<(s.actor()->actor()?s.actor()->actor()->animation:"-")<<" x="<<(s.actor()->actor()?s.actor()->actor()->location.position.x:-1)
            <<" walking="<<s.actor()->target().has_value()<<'\n';
        return limit!=0;
    }
    std::vector<std::string> rooms(const std::string& to) const {
        std::map<std::string,std::string> from{{std::string(s.actor()->room()),{}}};
        std::vector<std::string> queue{std::string(s.actor()->room())};
        for(std::size_t i=0;i<queue.size() && !from.count(to);++i)
            for(const auto& r:s.data().active()->layout.rooms)if(r.name==queue[i])
                for(const auto& e:r.edges)if(e.target!="fro" && s.doorStands(e.doorIn,r.name) && s.doorStands(e.doorOut,e.target) && from.emplace(e.target,r.name).second)queue.push_back(e.target);
        std::vector<std::string> out;
        for(auto at=to;from.count(at) && !from[at].empty();at=from[at])out.insert(out.begin(),at);
        return out;
    }
    bool go(const std::string& room){
        for(const auto& next:rooms(room)){
            for(unsigned tries=0;tries<400 && s.actor()->room()!=next;++tries){
                if(!s.inspectRoom(std::string(s.actor()->room())))return false;
                if(s.routeToAdjacentRoom(next)){if(!drain())return false;}else tick();
            }
            if(s.actor()->room()!=next){
                if(verbose)std::cout<<"  "<<s.sceneFrame()<<" no way "<<s.actor()->room()<<" -> "<<next<<" jobs="<<s.doorBusy(std::string(s.actor()->room())+"/"+next)
                    <<" order="<<s.orderPending()<<" pose="<<(s.actor()->actor()?s.actor()->actor()->animation:"-")<<" ended="<<bool(s.terminalReport())
                    <<" hide="<<int(s.hidePhase())<<'\n';
                return false;
            }
        }
        return s.actor()->room()==room && s.inspectRoom(room);
    }
};
bool pranks(const fs::path& data,const std::string& id,bool verbose){
    using Kind=DiagnosticActionKind;
    RunSession s(data,false);
    if(s.openStage(id)!=OpenStage::opened || !s.routeStage())return false;
    auto media=HostMedia::bind(s,data);
    if(!media)return false;
    Player p{s,*media,{},verbose};
    while(s.startupPending())p.tick();
    const auto* route=s.routeStage();
    std::set<std::string> set;
    std::string bad;
    std::set<std::string> laidOut; // traps that really stood in the house
    const auto done=[&](const std::string& what,bool ok){
        if(verbose)std::cout<<"  "<<s.sceneFrame()<<(ok?" did ":" FAILED ")<<what<<" in "<<s.actor()->room()<<'\n';
        if(ok)set.insert(what);else bad+=' '+what;
        for(const auto& r:route->recipes())if(r.trick)if(const auto* o=route->record(r.product);o && o->active)laidOut.insert(r.product);
    };
    const auto visit=[&](const nfh84::config::Room& room){
        std::set<std::string> tried;
        for(bool more=true;more;){
            more=false;
            for(const auto& a:diagnosticActions(s))if(a.kind==Kind::take || a.kind==Kind::combine || a.kind==Kind::singleUse){
                const auto what=a.target+(a.item.empty()?"":"+"+a.item);
                if(set.count(what) || !tried.insert(what).second)continue;
                const auto recipe=std::find_if(route->recipes().begin(),route->recipes().end(),[&](const auto& r){
                    return a.kind!=Kind::take && !r.floor && r.target==a.target && r.item==a.item;
                });
                const bool taken=dispatchDiagnosticAction(s,a);
                if(!taken && verbose)std::cout<<"  refused "<<what<<" order="<<s.orderPending()<<" pose="<<s.actor()->actor()->animation<<'\n';
                const bool ok=taken && p.drain();
                // The neighbor may take the thing away while Woody reaches for it.
                if(ok && recipe!=route->recipes().end() && recipe->product!=recipe->target && route->canInstall(*recipe,room.name)){
                    if(verbose)std::cout<<"  "<<s.sceneFrame()<<" too late for "<<what<<'\n';
                    continue;
                }
                const auto* made=recipe==route->recipes().end()?nullptr:route->record(recipe->product);
                if(ok && made && !made->active){more=true;break;}
                done(what,ok);
                more=true;
                break;
            }
        }
        for(const auto& r:route->recipes())if(r.floor && (r.target==room.name || !r.call.empty()) &&
                                              !set.count(r.product) && route->canInstall(r,room.name)){
            // A click that lands on an object is Woody's refusal; try the next spot.
            const auto laid=[&]{return r.call.empty()?route->record(r.product)->active:!route->canInstall(r,room.name);};
            bool settled=true;
            for(const auto& floor:room.floors)if(!floor.wall.value_or(false))
                for(int x=15;x<floor.size.x && settled && !laid();x+=30){
                    assert(media->synchronize(nfh::b84::scene_render::Alpha::straight));
                    (void)dispatchWorldPointer(s,*media,{room.offset.x+floor.offset.x+x,room.offset.y+floor.offset.y+floor.size.y/2},r.item);
                    settled=p.drain();
                    if(!r.call.empty())break;
                }
            done(r.product,settled && (laid() || !r.call.empty()));
        }
    };
    const auto& rooms=s.data().active()->layout.rooms;
    for(const auto& room:rooms)if(room.name!="fro"){
        if(p.go(room.name))visit(room);else bad+=" room:"+room.name;
    }
    // Then wait for what only stands somewhere for a while: the full tub, the
    // clothes on the line, the football.
    std::map<std::string,unsigned> waited; // no second try in the same room at once
    const auto chance=[&]()->const nfh84::config::Room* {
        for(const auto& room:rooms){
            if(room.name=="fro" || waited[room.name]>s.sceneFrame())continue;
            for(const auto& r:route->drawRecords())if(r.active && r.room==room.name && route->isContainer(r.name) && !set.count(r.name)){
                const auto all=route->contents(r.name);
                if(std::any_of(all.begin(),all.end(),[](const auto& x){return x.second>0;}))return &room;
            }
            for(const auto& r:route->recipes())
                if(route->canInstall(r,room.name) && r.call.empty() && !set.count(r.floor?r.product:r.target+(r.item.empty()?"":"+"+r.item))){
                    if(verbose)std::cout<<"  "<<s.sceneFrame()<<" chance "<<r.product<<" in "<<room.name<<'\n';
                    return &room;
                }
        }
        return nullptr;
    };
    // An awake pet barks for as long as it sees Woody, so he waits elsewhere.
    const auto rest=[&]{
        const auto pet=[&](std::string_view room){
            const auto all=route->drawRecords();
            return std::any_of(all.begin(),all.end(),[&](const auto& r){return r.active && (r.name=="dog" || r.name=="chili") && r.room==std::string(room);});
        };
        if(!pet(s.actor()->room()))return;
        for(const auto& room:rooms)if(room.name!="fro" && !pet(room.name) && p.go(room.name))return;
    };
    while(s.sceneFrame()<10000){
        const auto* room=chance();
        if(room){
            if(p.go(room->name))visit(*room);
            waited[room->name]=unsigned(s.sceneFrame())+60;
        } else rest();
        for(int i=0;i<10;++i)p.tick();
    }
    rest();
    for(unsigned i=0;i<4000;++i)p.tick();
    std::string never;
    std::string missed;
    for(const auto& r:route->recipes())if(r.trick){
        if(laidOut.count(r.product) && !route->tricksPlayed().count(r.product))missed+=' '+r.product;
        if(!laidOut.count(r.product) && r.product.find("marbles")==std::string::npos && r.product.find("ground")==std::string::npos)
            never+=' '+r.product;
    }
    p.unseen.tell();
    const auto now=route->observation();
    // In these two the dog wakes up while Woody stands next to it.
    if((id=="level_laundry" || id=="level_hunter") && !p.scares)bad+=" no-scare";
    std::cout<<(bad.empty()?"ok   ":"FAIL ")<<id<<" scares="<<p.scares<<" tricks="<<now.count<<" of "<<s.data().active()->tricks.size()
             <<" points="<<now.points<<" frames="<<s.sceneFrame()<<" path="<<now.path<<"\n";
    if(!missed.empty())std::cout<<"  not met:"<<missed<<'\n';
    if(!never.empty())std::cout<<"  never set:"<<never<<'\n';
    if(!bad.empty())std::cout<<"  failed:"<<bad<<'\n';
    std::cout<<"  played:";
    for(const auto& m:route->tricksPlayed())std::cout<<' '<<m;
    std::cout<<'\n';
    bool clean=true;
    for(const auto& note:route->notes()){
        // Art's own route asks for it; the object has no such action. The mod skips the step too.
        if(note=="no action take on kit/potterswheel_fast")continue;
        clean=false;
        std::cout<<"  NOTE "<<note<<'\n';
    }
    return bad.empty() && clean;
}

// The same house with the referee on. A run is a list of orders and the frames
// they were given at, so it can be played again exactly.
using Order=std::pair<unsigned,std::string>; // "room:kit", "act:kit/stool+pins", "lay:banana@45", "hide"
struct Careful {
    using Kind=DiagnosticActionKind;
    RunSession s;
    fs::path files;
    std::unique_ptr<HostMedia> media; // only a floor click needs the picture
    explicit Careful(const fs::path& data,const fs::path& profile,bool enforce=true):s(data,enforce,profile),files(data){}
    bool open(const std::string& id){
        if(s.openStage(id)!=OpenStage::opened || !s.routeStage())return false;
        while(s.startupPending())s.advanceScene();
        return true;
    }
    bool over() const {return s.terminalReport()!=nullptr;}
    bool free() const {return !over() && !s.orderPending() && !s.actor()->target();}
    bool hidden() const {return s.hidePhase()==nfh::b84::motion::HidePhase::inside;}
    std::string here() const {return std::string(s.actor()->room());}
    std::string neighbor() const {return s.routeStage()->observation().actor.room.value_or("");}
    // Where he would catch Woody: nowhere while he is asleep in bed.
    std::string danger() const {return s.routeStage()->actorFlags()&4u?"":neighbor();}
    const std::vector<nfh84::config::Room>& rooms() const {return s.data().active()->layout.rooms;}
    bool linked(const std::string& a,const std::string& b) const {
        for(const auto& r:rooms())if(r.name==a)for(const auto& e:r.edges)if(e.target==b)return true;
        return false;
    }
    static std::string key(const DiagnosticAction& a){return a.target+(a.item.empty()?"":"+"+a.item);}
    bool work(const DiagnosticAction& a) const {return a.kind==Kind::take || a.kind==Kind::combine || a.kind==Kind::singleUse;}
    // "~" in front: on tiptoe, the only way past somebody asleep.
    bool give(std::string order){
        const auto pace=order[0]=='~'?FloorPace::sneak:FloorPace::walk;
        if(order[0]=='~')order.erase(0,1);
        if(order=="hide"){
            if(hidden())return s.useNamedHideout();
            for(const auto& a:diagnosticActions(s))if(a.kind==Kind::hide)return dispatchDiagnosticAction(s,a,pace);
            return false;
        }
        const auto what=order.substr(order.find(':')+1);
        if(order[0]=='l'){
            const auto at=what.find('@');
            if(!media)media=HostMedia::bind(s,files);
            if(!media || !media->synchronize(nfh::b84::scene_render::Alpha::straight))return false;
            for(const auto& room:rooms())if(room.name==here())for(const auto& floor:room.floors)if(!floor.wall.value_or(false)){
                (void)dispatchWorldPointer(s,*media,{room.offset.x+floor.offset.x+std::stoi(what.substr(at+1)),
                                                     room.offset.y+floor.offset.y+floor.size.y/2},what.substr(0,at));
                return true;
            }
            return false;
        }
        if(order[0]=='r')return s.inspectRoom(here()) && s.routeToAdjacentRoom(what,pace);
        for(const auto& a:diagnosticActions(s))if(work(a) && key(a)==what)return dispatchDiagnosticAction(s,a,pace);
        return false;
    }
    void play(const std::vector<Order>& orders){
        for(const auto& [frame,order]:orders){
            while(!over() && s.sceneFrame()<frame)tick();
            if(over())return;
            (void)s.inspectRoom(here());
            assert(give(order));
        }
    }
    void finish(){while(!over() && s.sceneFrame()<9000)tick();}
    // While `camera` is on, every thing in the house has to have a picture.
    bool camera=false;
    std::map<std::string,unsigned> missing,longest; // in ticks
    std::vector<std::uint8_t> canvas;
    struct Art { nfh84::assets::ObjectIndex objects; nfh::b84::scene_render::AnimationMedia clips; };
    std::vector<Art> art;
    bool pictured(const std::string& object,const std::string& clip){
        if(art.empty())for(const auto& scope:{std::string("generic/"),s.data().activeId()+"/"}){
            const auto text=[&](const char* file){const auto raw=s.data().levelData().read(scope+file);return std::string(raw.begin(),raw.end());};
            art.push_back({nfh84::assets::parseObjectsXml(text("objects.xml")),nfh::b84::scene_render::AnimationMedia::parse(text("anims.xml"))});
        }
        for(const auto& a:art)if(const auto* def=a.objects.object(object);def && def->gfxKey)
            for(const auto& b:art)if(const auto* found=b.clips.animations().find(*def->gfxKey,clip))
                return std::all_of(found->frames.begin(),found->frames.end(),[](const auto& x){return x.gfx.has_value();}) && !found->frames.empty();
        return false;
    }
    void tick(){
        namespace render=nfh::b84::scene_render;
        s.advanceScene();
        if(!camera)return;
        if(!media)media=HostMedia::bind(s,files);
        canvas.resize(800*600*4);
        const render::PlaybackDraw pass{1,{0,0},{800,600},{canvas.data(),canvas.size(),0,800*4},{0,0,800,600}};
        const auto synced=media?media->synchronize(render::Alpha::straight):std::nullopt;
        const auto drawn=synced && *synced?media->draw(pass):std::nullopt;
        if(!drawn || !*drawn){++longest["nothing drawn"];return;}
        std::map<std::string,unsigned> now;
        const auto records=s.drawRecords();
        for(const auto& f:drawn->frames){
            if((f.binding==render::DrawBindError::none || f.binding==render::DrawBindError::inactive || f.binding==render::DrawBindError::roomless) &&
               f.media==render::MediaError::none)continue;
            std::string clip;
            for(const auto& r:records)if(r.name==f.instance && r.animation)clip.assign(r.animation->begin(),r.animation->end());
            // Many authored clips are empty on purpose: the thing is painted on the house.
            if(f.media==render::MediaError::none && !pictured(f.instance,clip))continue;
            const auto what=f.instance+" "+clip+" binding "+std::to_string(int(f.binding))+" media "+std::to_string(int(f.media));
            if((now[what]=missing[what]+1)>=3)longest[what]=std::max(longest[what],now[what]);
        }
        missing=std::move(now);
    }
    // First room on the shortest way that avoids the neighbor.
    std::optional<std::string> toward(const std::string& to) const {
        const auto he=danger();
        std::map<std::string,std::string> from{{here(),{}}};
        std::vector<std::string> queue{here()};
        for(std::size_t i=0;i<queue.size() && !from.count(to);++i)for(const auto& r:rooms())if(r.name==queue[i])
            for(const auto& e:r.edges)if(e.target!="fro" && e.target!=he && from.emplace(e.target,r.name).second)queue.push_back(e.target);
        if(to==here() || !from.count(to))return {};
        auto at=to;
        while(from[at]!=here())at=from[at];
        return at;
    }
};
std::string written(const std::vector<Order>& orders){
    std::string out;
    for(const auto& [frame,what]:orders)out+=(out.empty()?"":" ")+std::to_string(frame)+'='+what;
    return out;
}
std::vector<Order> parsed(std::string_view text){
    std::vector<Order> out;
    std::istringstream in{std::string(text)};
    for(std::string word;in>>word;){
        const auto at=word.find('=');
        out.push_back({unsigned(std::stoul(word.substr(0,at))),word.substr(at+1)});
    }
    return out;
}
// Tries, gets caught, goes back a little and tries something else.
std::vector<Order> search(const fs::path& data,const fs::path& profile,const std::string& id,unsigned seed,unsigned seconds){
    std::mt19937 random(seed);
    const auto dice=[&](unsigned n){return unsigned(random()%n);};
    const auto stop=std::chrono::steady_clock::now()+std::chrono::seconds(seconds);
    struct Game {std::vector<Order> orders;int value=-1;unsigned end=0,tried=0;bool lived=false;};
    std::vector<Game> kept{{}}; // the best few, so one dead end does not trap it
    // Orders on standard input, one game a line, are where it starts from.
    for(std::string line;std::getline(std::cin,line);)if(!line.empty()){
        Game game{parsed(line)};
        Careful run(data,profile);
        if(!run.open(id))return {};
        run.play(game.orders);
        run.finish();
        game.end=run.s.terminalReport()->notice.frame;
        game.lived=run.s.terminalReport()->notice.mode!=nfh84::rules::Mode::caught;
        game.value=run.s.terminalReport()->notice.quota*60+int(game.orders.size())*50;
        kept.insert(kept.begin(),game);
    }
    unsigned runs=0;
    while(std::chrono::steady_clock::now()<stop){
        ++runs;
        auto& parent=kept[std::min(dice(unsigned(kept.size())),dice(unsigned(kept.size())))];
        auto orders=parent.orders;
        const unsigned back=60+dice(200+40*std::min(++parent.tried,80u)),from=parent.lived?dice(parent.end):parent.end,
                       cut=from>back?from-back:0;
        while(!orders.empty() && orders.back().first>=cut)orders.pop_back();
        Careful run(data,profile);
        if(!run.open(id))return {};
        run.play(orders);
        const auto& s=run.s;
        std::set<std::string> done;
        for(const auto& [f,o]:orders)if(o[0]=='a')done.insert(o.substr(4));
        const auto* route=s.routeStage();
        unsigned wait=0;
        const unsigned patience=10+dice(150);
        while(!run.over() && s.sceneFrame()<9000){
            if(!run.free() && !(run.hidden() && !s.hideCommandPending())){run.s.advanceScene();continue;}
            if(wait){--wait;run.s.advanceScene();continue;}
            (void)run.s.inspectRoom(run.here());
            const auto he=run.danger(),here=run.here();
            const auto order=[&](const std::string& what){
                if(!run.give(what))return false;
                orders.push_back({unsigned(s.sceneFrame()),what});
                if(what[0]=='a')done.insert(what.substr(4));
                return true;
            };
            std::vector<std::string> goals;
            for(const auto& room:run.rooms()){
                if(room.name=="fro" || room.name==here)continue;
                bool some=false;
                for(const auto& r:route->drawRecords())if(r.active && r.room==room.name && route->isContainer(r.name) && !done.count(r.name))
                    for(const auto& x:route->contents(r.name))some=some || x.second>0;
                for(const auto& r:route->recipes())
                    some=some || (!r.floor && route->canInstall(r,room.name) && !done.count(r.target+(r.item.empty()?"":"+"+r.item)));
                // Some things stand there only for a while: go and lie in wait.
                for(const auto& r:route->recipes())
                    some=some || (!r.floor && !r.item.empty() && s.heldItem(r.item)>0 && r.target.rfind(room.name+"/",0)==0 &&
                                  !done.count(r.target+"+"+r.item) && dice(8)==0);
                if(some && run.toward(room.name))goals.push_back(room.name);
            }
            bool acted=false;
            if(run.hidden()){
                if(he!=here && !goals.empty() && (!run.linked(he,here) || dice(6)==0))acted=order("hide");
                if(!acted)wait=5+dice(20);
            } else {
                if(he!=here && dice(12)){
                    std::vector<std::string> can;
                    for(const auto& a:diagnosticActions(s))if(run.work(a) && !done.count(Careful::key(a)))can.push_back(Careful::key(a));
                    if(!can.empty())acted=order("act:"+can[dice(4)?0:dice(unsigned(can.size()))]);
                }
                if(!acted && he!=here && dice(4)==0)for(const auto& r:route->recipes())
                    if(!acted && r.floor && (r.target==here || (!r.call.empty() && dice(12)==0)) && s.heldItem(r.item)>0 && route->canInstall(r,here))
                        for(const auto& room:run.rooms())if(!acted && room.name==here)for(const auto& floor:room.floors)
                            if(!acted && !floor.wall.value_or(false) && floor.size.x>30)
                                acted=order("lay:"+r.item+"@"+std::to_string(15+dice(unsigned(floor.size.x-30))));
                if(!acted && !goals.empty() && dice(5)){
                    const auto next=run.toward(goals[dice(unsigned(goals.size()))]);
                    if(next && (!run.linked(he,*next) || dice(4)==0))acted=order("room:"+*next);
                }
                if(!acted && dice(3))acted=order("hide");
                if(!acted){
                    std::vector<std::string> away;
                    for(const auto& r:run.rooms())if(r.name==here)for(const auto& e:r.edges)if(e.target!="fro" && e.target!=he)away.push_back(e.target);
                    if(!away.empty() && dice(2))acted=order("room:"+away[dice(unsigned(away.size()))]);
                }
                if(!acted)wait=1+dice(patience);
            }
            run.s.advanceScene();
        }
        const auto* r=s.terminalReport();
        if(!r)continue;
        if(r->notice.won){std::cout<<"  won after "<<runs<<" runs\n";return orders;}
        const bool caught=r->notice.mode==nfh84::rules::Mode::caught;
        // Progress is what he has done; a run that merely lasted is worth little.
        const int value=r->notice.quota*60+int(done.size())*100+int(r->notice.frame)/60;
        Game game{orders,value,unsigned(r->notice.frame),0,!caught};
        const auto same=std::find_if(kept.begin(),kept.end(),[&](const Game& k){return k.value==value;});
        if(same!=kept.end())*same=std::move(game);
        else kept.push_back(std::move(game));
        std::sort(kept.begin(),kept.end(),[](const Game& a,const Game& b){return a.value>b.value;});
        if(kept.size()>10)kept.pop_back();
    }
    std::cout<<"  no win in "<<runs<<" runs, best value "<<kept[0].value<<" ended "<<kept[0].end<<": ";
    for(const auto& [f,o]:kept[0].orders)std::cout<<f<<'='<<o<<' ';
    std::cout<<'\n';
    return {};
}
// Plays a PLAN line from standard input and tells what happens in the house.
void watch(const fs::path& data,const std::string& id){
    std::string line;
    std::getline(std::cin,line);
    Careful run(data,fs::current_path());
    if(!run.open(id))return;
    const auto orders=parsed(line);
    std::vector<Order> given;
    std::size_t next=0;
    std::string last;
    int points=0;
    while(!run.over() && run.s.sceneFrame()<9000){
        // An early frame means "as soon as he is free".
        if(next<orders.size() && run.s.sceneFrame()>=orders[next].first && (run.free() || (run.hidden() && !run.s.hideCommandPending()))){
            (void)run.s.inspectRoom(run.here());
            const bool ok=run.give(orders[next].second);
            std::cout<<run.s.sceneFrame()<<"   "<<orders[next].second<<(ok?"":" REFUSED")<<'\n';
            if(ok)given.push_back({unsigned(run.s.sceneFrame()),orders[next].second});
            ++next;
        }
        run.s.advanceScene();
        const auto seen=run.s.routeStage()->observation();
        const auto now=run.neighbor()+(run.s.routeStage()->actorFlags()&4u?"(asleep)":"");
        if(now!=last || seen.points!=points)std::cout<<run.s.sceneFrame()<<" neighbor "<<now<<" points "<<seen.points<<" woody "<<(run.s.actor() && run.s.actor()->actor()?run.here():std::string("door"))<<(run.hidden()?" hidden":"")<<'\n';
        last=now;points=seen.points;
    }
    if(run.over())std::cout<<"mode "<<int(run.s.terminalReport()->notice.mode)<<" frame "<<run.s.sceneFrame()<<'\n';
    std::cout<<"PLAN "<<id<<' '<<written(given)<<'\n';
    const auto* route=run.s.routeStage();
    std::cout<<"played:";
    for(const auto& t:route->tricksPlayed())std::cout<<' '<<t;
    std::cout<<"\nwaiting:";
    for(const auto& r:route->recipes())if(r.trick && route->record(r.product) && route->record(r.product)->active)std::cout<<' '<<r.product;
    std::cout<<"\nheld:";
    for(const auto& i:route->itemNames())if(run.s.heldItem(i)>0)std::cout<<' '<<i;
    std::cout<<'\n';
}
// A singleuse item is used from the inventory: Woody does it where he stands.
bool direct(const fs::path& data,const std::string& id){
    using Phase=nfh::b84::motion::HidePhase;
    const bool piano=id=="level_piano";
    const std::string item=piano?"handy":"dogwhistle",changed=piano?"anc/phoneringing":"dog";
    bool good=true;
    for(const std::string how:{"standing","walking","hidden","entering","door","replaced","clicked"}){
        RunSession s(data,false);
        if(s.openStage(id)!=OpenStage::opened || !s.routeStage())return false;
        auto media=HostMedia::bind(s,data);
        if(!media)return false;
        Player p{s,*media};
        while(s.startupPending())p.tick();
        const auto* route=s.routeStage();
        const auto pose=[&](const std::string& name){
            for(const auto& r:s.drawRecords())if(r.name==name && r.animation)return std::string(r.animation->begin(),r.animation->end());
            return std::string{};
        };
        const auto effect=[&]{
            if(!piano){
                return pose("dog").rfind("bark",0)==0; // a whistle always ends in one
            }
            const auto* made=route->record(changed);
            return made && made->active && made->room=="anc";
        };
        const auto here=[&]{return std::string(s.actor()->room());};
        const auto at=[&]{return s.actor()->actor()->location.position;};
        const auto take=[&](const std::string& thing){
            for(const auto& r:route->drawRecords())if(r.active && r.room && route->isContainer(r.name)){
                const auto all=route->contents(r.name);
                if(std::none_of(all.begin(),all.end(),[&](const auto& x){return x.first==thing && x.second>0;}))continue;
                if(!p.go(*r.room))return false;
                for(const auto& a:diagnosticActions(s))if(a.kind==DiagnosticActionKind::take && a.target==r.name)
                    return dispatchDiagnosticAction(s,a) && p.drain() && s.heldItem(thing)>0;
            }
            return false;
        };
        const auto fail=[&](const char* what){
            std::cout<<"FAIL "<<id<<" direct "<<how<<": "<<what<<'\n';
            good=false;
        };
        if(!s.directItem(item) || s.useItem(item)){fail("usable before it is held");continue;}
        if(!take(item)){fail("cannot take the item");continue;}
        const bool hides=how=="hidden" || how=="entering" || how=="replaced";
        std::optional<DiagnosticAction> wardrobe;
        for(const auto& room:s.data().active()->layout.rooms){
            if(room.name=="fro" || (!hides && room.name=="anc"))continue;
            if(!p.go(room.name))continue;
            if(!hides)break;
            for(const auto& a:diagnosticActions(s))if(a.kind==DiagnosticActionKind::hide)wardrobe=a;
            if(wardrobe)break;
        }
        if(effect()){fail("the effect is there already");continue;}
        const auto neighbourRoom=[&]{
            for(const auto& r:s.data().active()->layout.rooms)if(r.name==here())
                for(const auto& e:r.edges)if(e.target!="fro" && e.target!="anc" && (piano || route->record("dog")->room!=e.target))return std::string(e.target);
            return std::string{};
        };
        std::string where=here();
        const auto stands=at();
        if(how=="walking"){
            const auto& rooms=s.data().active()->layout.rooms;
            const auto room=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){return r.name==where;});
            const auto x=at().x<(room->path1.x+room->path2.x)/2?room->path2.x:room->path1.x;
            const auto from=at();
            if(!s.clickWalk({x,0})){fail("no walk");continue;}
            for(int i=0;i<3;++i)p.tick();
            if(at()==from || !s.actor()->target()){fail("not walking");continue;}
        }else if(how=="door"){
            where=neighbourRoom();
            if(!s.inspectRoom(here()) || !s.routeToAdjacentRoom(where)){fail("no route");continue;}
            for(int i=0;i<600 && !s.inDoorPair();++i)p.tick();
            if(!s.inDoorPair()){fail("no door pair");continue;}
        }else if(hides){
            if(!wardrobe || !dispatchDiagnosticAction(s,*wardrobe)){fail("no wardrobe");continue;}
            if(how=="entering"){
                for(int i=0;i<600 && s.hidePhase()==Phase::free;++i)p.tick();
                if(s.hidePhase()==Phase::inside){fail("no entering");continue;}
            }else{
                for(int i=0;i<600 && (s.hidePhase()!=Phase::inside || s.hideCommandPending());++i)p.tick();
                if(s.hidePhase()!=Phase::inside){fail("not hidden");continue;}
            }
        }
        const auto stood=how=="door"?stands:at();
        if(!s.useItem(item)){fail("refused");continue;}
        if((how=="door" || how=="entering") && s.combineCommandPending()){fail("not deferred");continue;}
        if(how=="clicked"){
            // The click right behind the use must not get lost.
            p.tick();
            assert(s.combineCommandPending() && !s.actor()->target());
            // A spot of bare floor well away from him.
            bool taken=false;
            for(const auto& r:s.data().active()->layout.rooms)if(r.name==here())
                for(const auto& floor:r.floors)if(!floor.wall.value_or(false))for(int x=30;x<floor.size.x && !taken;x+=30){
                    if(std::abs(r.offset.x+floor.offset.x+x-(r.offset.x+at().x))<100)continue;
                    assert(media->synchronize(nfh::b84::scene_render::Alpha::straight));
                    taken=dispatchWorldPointer(s,*media,{r.offset.x+floor.offset.x+x,r.offset.y+floor.offset.y+floor.size.y/2}).result==
                          DiagnosticPointerResult::walk;
                }
            if(!taken)fail("the click was dropped");
        }
        if(how=="replaced"){
            p.tick();
            assert(s.combineCommandPending() && s.hidePhase()==Phase::inside);
            // A newer click waits for the use, then Woody leaves the wardrobe.
            for(const auto& r:s.data().active()->layout.rooms)if(r.name==here())
                for(const auto& floor:r.floors)if(!floor.wall.value_or(false) && s.hidePhase()==Phase::inside){
                    assert(media->synchronize(nfh::b84::scene_render::Alpha::straight));
                    (void)dispatchWorldPointer(s,*media,{r.offset.x+floor.offset.x+floor.size.x/2,r.offset.y+floor.offset.y+floor.size.y/2});
                }
        }
        bool seen=false,visible=false,moved=false;
        for(int i=0;i<600 && !(seen && !s.combineCommandPending() && !s.hideCommandPending());++i){
            const bool using_=s.combineCommandPending();
            p.tick();
            if(using_ && hides && how!="replaced")visible=visible || s.hidePhase()!=Phase::inside || pose("woody")!="inv";
            if(how=="standing" || how=="walking")moved=moved || at()!=stood;
            seen=seen || effect();
        }
        if(!seen)fail("no effect");
        // A dog that sees him barks without any whistle.
        if(!piano && route->record("dog")->room==here())fail(("he stands with the dog in "+here()).c_str());
        if(visible)fail("Woody showed himself");
        if(moved)fail("Woody walked");
        if(here()!=where)fail("another room");
        if(s.heldItem(item)<=0)fail("the item is gone");
        if(s.combineCommandPending())fail("never finished");
        if(how=="walking" && (s.actor()->target() || pose("woody").rfind("mg",0)==0))fail("still walking");
        if((how=="hidden" || how=="entering") && s.hidePhase()!=Phase::inside)fail("left the wardrobe");
        if(how=="clicked"){
            for(int i=0;i<600 && (s.orderPending() || s.actor()->target());++i)p.tick();
            if(at()==stood)fail("the click was lost");
        }
        if(how=="replaced"){
            for(int i=0;i<600 && s.orderPending();++i)p.tick();
            if(s.hidePhase()!=Phase::free)fail("the click was lost");
        }
    }
    std::cout<<(good?"ok   ":"FAIL ")<<id<<" direct\n";
    return good;
}
// Hours into one level the pictures, and with them the dog's voice, still have
// to follow the house: a clip the renderer never hears about loops for ever.
bool longSession(const fs::path& data){
    Careful run(data,fs::current_path(),false);
    if(!run.open("level_hunter"))return false;
    auto& s=run.s;
    const auto* route=s.routeStage();
    const auto tick=[&](unsigned n){for(unsigned i=0;i<n;++i)s.advanceScene();};
    for(const auto& r:route->drawRecords())if(s.heldItem("dogwhistle")<=0 && r.active && r.room && route->isContainer(r.name)){
        const auto all=route->contents(r.name);
        if(std::none_of(all.begin(),all.end(),[](const auto& x){return x.first=="dogwhistle" && x.second>0;}))continue;
        for(unsigned i=0;i<3000 && s.heldItem("dogwhistle")<=0;++i){
            if(!s.inDoorPair() && s.actor() && run.free()){
                (void)s.inspectRoom(run.here());
                if(run.here()==*r.room)(void)run.give("act:"+r.name);
                else if(const auto next=run.toward(*r.room))(void)run.give("room:"+*next);
            }
            tick(1);
        }
    }
    const auto shown=[&]{
        const auto& journal=s.activations();
        for(auto it=journal.rbegin();it!=journal.rend();++it)
            if(it->packet.object==u"dog" && it->packet.animation)
                return std::string(it->packet.animation->begin(),it->packet.animation->end());
        return std::string{};
    };
    // The renderer reads the journal as it goes, also across the point where the
    // oldest entries are dropped.
    auto media=HostMedia::bind(s,data);
    std::size_t fed=0;
    bool follows=bool(media);
    const auto feed=[&]{
        const auto synced=follows?media->synchronize(nfh::b84::scene_render::Alpha::straight):std::nullopt;
        follows=synced && *synced;
        if(follows)fed+=synced->journal.size();
    };
    for(unsigned n=0;n<2000;++n){tick(100);feed();}
    (void)s.inspectRoom(run.here());
    bool good=s.useItem("dogwhistle"),barked=false;
    for(unsigned i=0;i<60;++i){tick(1);barked=barked || shown().rfind("bark",0)==0;}
    tick(100);
    feed();
    good=good && barked && shown().rfind("bark",0)!=0;
    good=good && follows && s.activationsDropped()>0 && fed==s.activationsDropped()+s.activations().size();
    std::cout<<(good?"ok   ":"FAIL ")<<"level_hunter long session, dog shows "<<shown()<<'\n';
    return good;
}
// 0x45bfa0 reads Woody's hide bit: in the wardrobe beside the dog he is gone,
// and a whistle from there gets one answer, not barking for as long as he stays.
bool hiddenFromDog(const fs::path& data){
    Careful run(data,fs::current_path(),false);
    if(!run.open("level_hunter"))return false;
    auto& s=run.s;
    const auto* route=s.routeStage();
    const auto home=route->record("dog")->room.value_or("");
    const auto tick=[&](unsigned n){for(unsigned i=0;i<n;++i)s.advanceScene();};
    const auto barking=[&]{
        for(const auto& r:s.drawRecords())if(r.name=="dog" && r.animation)return r.animation->rfind(u"bark",0)==0;
        return false;
    };
    const auto go=[&](const std::string& room){
        for(unsigned i=0;i<3000;++i){
            if(!s.inDoorPair() && s.actor() && run.free()){
                if(run.here()==room)return true;
                (void)s.inspectRoom(run.here());
                if(const auto next=run.toward(room))(void)run.give("room:"+*next);
            }
            tick(1);
        }
        return false;
    };
    for(const auto& r:route->drawRecords())if(s.heldItem("dogwhistle")<=0 && r.active && r.room && route->isContainer(r.name)){
        const auto all=route->contents(r.name);
        if(std::none_of(all.begin(),all.end(),[](const auto& x){return x.first=="dogwhistle" && x.second>0;}))continue;
        if(go(*r.room))(void)run.give("act:"+r.name);
        for(unsigned i=0;i<600 && s.heldItem("dogwhistle")<=0;++i)tick(1);
    }
    const auto whistle=[&]{(void)s.inspectRoom(run.here());return s.useItem("dogwhistle");};
    bool good=go(home) && whistle();
    for(unsigned i=0;i<60 && !barking();++i)tick(1);
    good=good && barking();
    (void)s.inspectRoom(run.here());
    for(unsigned i=0;i<600 && (s.combineCommandPending() || !run.free());++i)tick(1);
    good=good && run.give("hide");
    for(unsigned i=0;i<600 && !run.hidden();++i)tick(1);
    good=good && run.hidden() && run.here()==home;
    const auto quiet=[&]{
        tick(60);
        for(unsigned i=0;i<100;++i){tick(1);if(barking())return false;}
        return run.hidden();
    };
    good=good && quiet();
    bool answered=false;
    good=good && whistle();
    for(unsigned i=0;i<60;++i){tick(1);answered=answered || barking();}
    good=good && answered && quiet();
    std::cout<<(good?"ok   ":"FAIL ")<<"level_hunter hidden from the dog\n";
    return good;
}
bool finish(const fs::path& data,const std::string& id,bool look,unsigned seconds,unsigned seed){
    using Mode=nfh84::rules::Mode;
    const auto fresh=[&](const char* what){
        const auto dir=fs::current_path()/("routes-"+id+"-"+what);
        fs::remove_all(dir);
        fs::create_directory(dir);
        return dir;
    };
    bool good=true;
    const auto say=[&](const char* what,bool ok,const nfh::b84::rebuild::PeepTerminalReport* r){
        std::cout<<(ok?"ok   ":"FAIL ")<<id<<' '<<what;
        if(r)std::cout<<" mode="<<int(r->notice.mode)<<" frame="<<r->notice.frame<<" points="<<r->notice.quota<<" tricks="<<r->notice.distinctTricks;
        std::cout<<'\n';
        good=good && ok;
    };
    std::string plan;
    for(const auto& [level,orders]:routeWins)if(id==level)plan=orders;
    if(look){
        plan=written(search(data,fresh("search"),id,seed,seconds));
        std::cout<<"PLAN "<<id<<' '<<plan<<'\n';
    } else {
        { // He walks up to the neighbor.
            Careful run(data,fresh("caught"));
            auto& s=run.s;
            if(!run.open(id)){say("open",false,nullptr);return false;}
            while(!run.over() && s.sceneFrame()<4000){
                if(run.free()){
                    const auto he=run.neighbor();
                    if(run.linked(run.here(),he))(void)run.give("room:"+he);
                    else for(const char* e:{"anc","lir","kit","bed"})if(const auto next=run.toward(e)){(void)run.give("room:"+*next);break;}
                }
                s.advanceScene();
            }
            const auto* r=s.terminalReport();
            // The beating has to be seen to its end, whatever a pet does meanwhile.
            namespace render=nfh::b84::scene_render;
            const auto media=HostMedia::bind(s,data);
            std::vector<std::uint8_t> canvas(800*600*4);
            unsigned shown=0,empty=0;
            for(unsigned n=0;media && !s.resultReady() && n<400;++n){
                s.advanceScene();
                (void)media->synchronize(render::Alpha::straight);
                const auto drawn=media->draw({1,{0,0},{800,600},{canvas.data(),canvas.size(),0,800*4},{0,0,800,600}});
                if(!s.caughtPresentationActive())continue;
                const bool seen=drawn && std::any_of(drawn->frames.begin(),drawn->frames.end(),[](const auto& f){
                    return f.queued && (f.instance=="woody" || f.instance=="neighbor");
                });
                ++(seen?shown:empty);
            }
            say("caught",r && r->notice.mode==Mode::caught && !r->notice.won && !r->profileResult && s.resultReady() && shown>40 && !empty,r);
        }
        { // In the wardrobe until the clock runs out: never seen, nothing won.
            Careful run(data,fresh("timeout"));
            if(!run.open(id))return false;
            const bool hidden=run.give("hide");
            run.finish();
            const auto* r=run.s.terminalReport();
            say("timeout",hidden && r && r->notice.mode!=Mode::caught && !r->notice.won,r);
        }
    }
    const auto profile=fresh("won");
    Careful run(data,profile);
    if(!run.open(id))return false;
    run.camera=!look;
    run.play(parsed(plan));
    run.finish();
    for(const auto& [what,ticks]:run.longest)std::cout<<"  BLANK "<<what<<" for "<<ticks<<" ticks\n";
    const auto* r=run.s.terminalReport();
    nfh::b84::rebuild::UserData reopened(run.s.data().catalog());
    const bool kept=r && r->notice.won && r->save==nfh::b84::rebuild::StageSaveStatus::written && reopened.load(profile) &&
                    reopened.findLevel(id)->quota==r->notice.quota && reopened.findLevel(id)->score==r->notice.distinctTricks;
    say("won-and-saved",kept && run.longest.empty(),r);
    return good;
}
}
// Diagnostic: what the pet shows and sounds like, tick by tick.
void petbark(const fs::path& data,const std::string& id){
    namespace render=nfh::b84::scene_render;
    std::cout<<std::unitbuf;
    for(const std::string how:{"leave","hide","whistle_asleep","whistle_barking","whistle_walk","neighbor","caught0","caught1","caught2","caught3","caught4","soak"}){
        const bool catching=how.rfind("caught",0)==0;
        Careful run(data,fs::current_path(),catching);
        if(!run.open(id))return;
        auto& s=run.s;
        const auto* route=s.routeStage();
        const std::string pet=route->record("chili") && route->record("chili")->active?"chili":"dog";
        const auto home=route->record(pet)->room.value_or("");
        const auto raw=s.data().levelData().read("generic/anims.xml");
        const auto media=render::AnimationMedia::parse(std::string(raw.begin(),raw.end()));
        render::AnimationClock clock;
        std::size_t next=0;
        std::string shown,last,lastClip;
        unsigned away=0,worst=0,mismatch=0,whistled=1000,heard=0;
        const auto pose=[&]{
            for(const auto& r:s.drawRecords())if(r.name==pet && r.animation)return std::string(r.animation->begin(),r.animation->end());
            return std::string{};
        };
        const auto tick=[&]{
            s.advanceScene();
            const auto& journal=s.activations();
            for(;next<journal.size();++next){
                const auto& p=journal[next].packet;
                if(!p.object || std::string(p.object->begin(),p.object->end())!=pet || !p.animation)continue;
                shown.assign(p.animation->begin(),p.animation->end());
                (void)clock.activate(media,pet,shown,p.frame);
            }
            const auto sample=clock.render_pass(true);
            const std::string cue=sample.cue?std::string(*sample.cue):std::string{};
            const auto now=pose();
            mismatch+=now!=shown;
            const bool with=!s.inDoorPair() && s.actor() && s.actor()->actor() && run.here()==home;
            ++whistled;
            away=with || whistled<60?0:away+1;
            const bool barks=shown.rfind("bark",0)==0 || cue.find("bark")!=std::string::npos;
            if(barks)worst=std::max(worst,away);
            heard+=cue.find("bark")!=std::string::npos;
            const auto line=now+(now!=shown?" SHOWN="+shown:"")+(with?" woody-here":" woody-away")+
                (run.neighbor()==home?" neighbor-here":"")+(run.hidden()?" hidden":"")+(run.over()?" over":"");
            if(line!=last || (!cue.empty() && !with))std::cout<<"  "<<s.sceneFrame()<<' '<<line<<(cue.empty()?"":" cue="+cue)<<'\n';
            last=line;
        };
        const auto barking=[&]{return pose().rfind("bark",0)==0;};
        const auto wait=[&](unsigned n){for(unsigned i=0;i<n;++i)tick();};
        const auto go=[&](const std::string& room){
            for(unsigned i=0;i<3000 && !run.over() && (s.inDoorPair() || !s.actor() || run.here()!=room || !run.free());++i){
                if(s.inDoorPair() || !s.actor()){tick();continue;}
                if(run.free() && run.here()!=room)if(const auto n=run.toward(room))(void)run.give("room:"+*n);
                tick();
            }
            return s.actor() && run.here()==room;
        };
        const auto outside=[&]{
            for(const auto& r:run.rooms())if(r.name==home)for(const auto& e:r.edges)
                if(e.target!="fro" && e.target!="anc" && e.target!=run.danger())return go(e.target);
            return false;
        };
        std::cout<<id<<' '<<how<<" pet "<<pet<<" home "<<home<<'\n';
        bool ready=true;
        const bool whistled_=pet=="dog" && [&]{
            for(const auto& r:route->drawRecords())if(route->isContainer(r.name))
                for(const auto& x:route->contents(r.name))if(x.first=="dogwhistle")return true;
            return false;
        }();
        if(how.rfind("whistle",0)==0 && !whistled_)continue;
        if(whistled_ && how!="neighbor" && how!="soak"){
            ready=false;
            for(const auto& r:route->drawRecords())if(!ready && r.active && r.room && route->isContainer(r.name)){
                const auto all=route->contents(r.name);
                if(std::none_of(all.begin(),all.end(),[](const auto& x){return x.first=="dogwhistle" && x.second>0;}))continue;
                if(!go(*r.room))continue;
                ready=run.give("act:"+r.name);
                for(unsigned i=0;i<600 && s.heldItem("dogwhistle")<=0;++i)tick();
                ready=s.heldItem("dogwhistle")>0;
            }
        }
        const auto whistle=[&]{
            (void)s.inspectRoom(run.here());
            const bool ok=s.useItem("dogwhistle");
            whistled=0;
            std::cout<<"  "<<s.sceneFrame()<<" WHISTLE "<<(ok?"ok":"refused")<<'\n';
            wait(30);
        };
        const auto untilBark=[&]{
            if(whistled_ && !barking())whistle();
            // No whistle: deliver the "wakeup" that a noise in its room would.
            if(!whistled_ && !barking()){
                (void)const_cast<RouteStockHost*>(route)->routeBehavior(route->record(pet)->id,u"wakeup",u"woody",0);
                std::cout<<"  "<<s.sceneFrame()<<" WAKEUP"<<'\n';
            }
            for(unsigned i=0;i<600 && !barking();++i)tick();
            return barking();
        };
        if(ready){
            if(how=="leave"){
                for(int n=0;n<3;++n){ready=go(home) && untilBark();if(!ready)break;(void)outside();wait(200);}
            }else if(how=="hide"){
                ready=go(home) && untilBark() && run.give("hide");
                if(ready){wait(150);(void)run.give("hide");wait(40);(void)outside();wait(200);}
            }else if(how=="whistle_asleep"){
                if(run.here()==home)(void)outside();
                wait(300);whistle();wait(400);whistle();wait(400);
            }else if(how=="whistle_barking"){
                ready=go(home) && untilBark();
                if(ready){whistle();(void)outside();wait(200);ready=go(home) && untilBark();whistle();wait(1);(void)outside();wait(300);}
            }else if(how=="whistle_walk"){
                if(run.here()==home)(void)outside();
                wait(200);whistle();(void)go(home);(void)outside();wait(300);
            }else if(how=="neighbor"){
                if(run.here()==home)(void)outside();
                for(unsigned i=0;i<6000 && run.neighbor()!=home;++i)tick();
                wait(400);
            }else if(catching){
                (void)go(home);wait(unsigned(how.back()-'0')*45);
                ready=go(home) && untilBark();
                std::cout<<"  barking in "<<run.here()<<" over "<<run.over()<<'\n';
                for(unsigned i=0;i<6000 && !run.over();++i){
                    if(!s.inDoorPair() && s.actor() && run.free() && run.here()!=home)if(const auto n=run.toward(home))(void)run.give("room:"+*n);
                    tick();
                }
                std::cout<<"  CAUGHT in "<<run.here()<<" over "<<run.over()<<'\n';
                for(unsigned i=0;i<600 && !s.resultReady();++i)tick();
                std::cout<<"  RESULT ready "<<s.resultReady()<<" heard "<<heard<<'\n';
                wait(100);
            }else{
                wait(20000);
                std::cout<<"  activations "<<s.activations().size()<<" after "<<s.sceneFrame()<<'\n';
            }
        }
        std::cout<<id<<' '<<how<<(ready?"":" NOT-REACHED")<<" RESULT worst-bark-away "<<worst<<" mismatch "<<mismatch
                 <<" barks "<<heard<<" activations "<<s.activations().size()<<" frame "<<s.sceneFrame()<<'\n';
    }
}
// The children kick their ball through the kitchen window while the neighbor
// plays: it must be drawn and heard, not only exist.
bool football(const fs::path& data,bool verbose){
    namespace draw=nfh::b84::scene_render;
    RunSession s(data,false);
    if(s.openStage("level_piano")!=OpenStage::opened || !s.routeStage())return false;
    auto media=HostMedia::bind(s,data);
    if(!media || !media->hasGraphicsArchive())return false;
    std::vector<std::uint8_t> bgra(800*600*4);
    std::set<std::string> members;
    std::string last;
    unsigned drawn=0;
    for(unsigned n=0;n<9000 && s.routeStage()->observation().loops==0;++n){
        s.advanceScene();
        const auto synced=media->synchronize(draw::Alpha::straight);
        if(!synced || !*synced)return false;
        const auto pass=media->draw({true,{0,0},{800,600},{bgra.data(),bgra.size(),0,800*4},{0,0,800,600}});
        if(!pass || !*pass)return false;
        const auto* ball=s.routeStage()->record("kit/football");
        const std::string pose=ball->animation?std::string(ball->animation->begin(),ball->animation->end()):"-";
        const auto frame=std::find_if(pass->frames.begin(),pass->frames.end(),[](const auto& f){return f.instance=="kit/football";});
        const auto now=std::to_string(ball->active)+' '+pose+' '+(frame==pass->frames.end()?"no-frame":std::to_string(int(frame->binding))+' '+frame->member+(frame->queued?" queued":""));
        if(verbose && now!=last)std::cout<<"  ball "<<s.sceneFrame()<<' '<<(last=now)<<'\n';
        if(frame!=pass->frames.end() && frame->queued){++drawn;members.insert(frame->member);}
    }
    std::cout<<"FOOTBALL frames "<<members.size()<<" passes "<<drawn<<'\n';
    return members.size()>=17;
}
// A whole lesson, by clicks on the picture: each one names what is clicked and
// the line of text that asks for it.
bool lesson(const fs::path& data,const std::string& id,bool verbose){
    namespace draw=nfh::b84::scene_render;
    using Hit=HostMedia::WorldTarget;
    struct Click { const char *text,*target,*item; };
    static const std::map<std::string,std::vector<Click>> plays{
        {"tutorial_1",{{"tut_target1","kit/sign",""},{"tut_door","kit/lir",""},{"tut_target2","lir/sign",""},
                       {"tut_target3","anc/sign",""},{"tut_exit","anc/fro",""}}},
        {"tutorial_2",{{"tut_lookat_plant","anc/flower",""},{"tut_take_objects","anc/ark",""},{"tut_use_marker","lir/mum","marker"},
                       {"tut_hallway1","lir/anc",""},{"tut_laugh1","@kit","marbles"},{"tut_hallway2","kit/anc",""}}},
        {"tutorial_3",{{"tut_take_marbles","anc/ark",""},{"tut_put_marbles","@kit","marbles"},{"tut_hiding","kit/anc",""},
                       {"tut_hiding2","anc/wardrobe",""}}}};
    const auto dir=fs::current_path()/("routes-"+id);
    fs::remove_all(dir);
    fs::create_directory(dir);
    RunSession s(data,true,dir);
    if(s.openStage(id)!=OpenStage::opened || !s.routeStage()){
        std::cout<<"FAIL "<<id<<" open: "<<s.data().lastError()<<'\n';
        return false;
    }
    auto media=HostMedia::bind(s,data);
    if(!media)return false;
    std::vector<std::uint8_t> bgra(800*600*4);
    std::string text;
    std::vector<std::string> said;
    const auto tick=[&]{
        s.advanceScene();
        if(verbose && s.sceneFrame()%40==0){
            const auto now=s.routeStage()->observation();
            std::cout<<"  "<<s.sceneFrame()<<" he is at "<<now.actor.room.value_or("-")<<' '<<now.actor.position.x<<'/'<<now.actor.position.y<<' '<<now.path<<'\n';
        }
        if(s.routeStage()->lesson().text!=text){
            text=s.routeStage()->lesson().text;
            if(!text.empty())said.push_back(text);
            if(verbose)std::cout<<"  "<<s.sceneFrame()<<" says '"<<text<<"' woody "<<s.actor()->room()
                                <<" neighbor "<<s.routeStage()->observation().actor.room.value_or("-")<<'\n';
        }
        (void)media->synchronize(draw::Alpha::straight);
        (void)media->draw({true,{0,0},{800,600},{bgra.data(),bgra.size(),0,800*4},{0,0,800,600}});
    };
    std::set<std::string> seen;
    const auto click=[&](const Click& c){
        const std::string target=c.target;
        seen.clear();
        // The safe way to the kitchen opens once he has wiped the picture.
        if(text==std::string("tut_laugh1") && !s.routeStage()->record("anc/kit")->active)return false;
        for(int y=0;y<1000;y+=7)for(int x=0;x<1800;x+=7){
            const auto hit=media->worldPointerTarget({x,y},*c.item!=0);
            const bool on=target[0]=='@'?hit.status==Hit::Status::floor && hit.room==target.substr(1) && hit.local.x>150:
                          hit.status==Hit::Status::object && hit.object==target;
            if(!hit.object.empty())seen.insert(hit.object);
            if(!on)continue;
            const auto got=dispatchWorldPointer(s,*media,{x,y},c.item,id=="tutorial_3" && target!="anc/wardrobe"?WorldButton::right:WorldButton::left);
            if(got.result!=DiagnosticPointerResult::no_action)return true;
        }
        return false;
    };
    for(const auto& c:plays.at(id)){
        unsigned n=0;
        while((text!=c.text || s.startupPending() || s.orderPending() || s.actor()->target()) && ++n<1500 && !s.terminalReport())tick();
        bool done=false;
        for(n=0;n<40 && !(done=text==c.text && click(c));++n)for(int i=0;i<12;++i)tick();
        if(verbose || !done)std::cout<<(done?"  ":"FAIL ")<<id<<' '<<s.sceneFrame()<<" click "<<c.target<<' '<<c.item<<" at '"<<text<<"'\n";
        if(!done){
            const auto now=s.routeStage()->observation();
            std::cout<<"  neighbor path "<<now.path<<" room "<<now.actor.room.value_or("-")<<"\n";
            for(const auto& r:s.routeStage()->drawRecords())if(r.active)std::cout<<"  stands "<<r.name<<" in "<<r.room.value_or("-")<<'\n';
            for(const auto& note:s.routeStage()->notes())std::cout<<"  NOTE "<<note<<'\n';
            for(const auto& name:seen)std::cout<<"  on the picture: "<<name<<'\n';
            return false;
        }
        tick();
    }
    while(!s.terminalReport() && s.sceneFrame()<6000)tick();
    for(unsigned n=0;n<400 && !s.resultReady();++n)tick();
    const auto* r=s.terminalReport();
    const bool won=r && r->notice.won && s.resultReady();
    std::cout<<(won?"ok   ":"FAIL ")<<id<<" lesson frame "<<s.sceneFrame()<<" points "<<(r?r->notice.quota:-1)<<" said";
    for(const auto& line:said)std::cout<<' '<<line;
    std::cout<<'\n';
    for(const auto& note:s.routeStage()->notes())std::cout<<"  NOTE "<<note<<'\n';
    return won && s.routeStage()->notes().empty();
}
int main(int argc,char** argv){
    assert(argc>=2);
    bool good=true;
    std::cout<<std::unitbuf;
    const std::string only=argc>2?argv[2]:"",part=argc>3?argv[3]:"";
    // The shipped Peep walks a route too, but the supplied archive holds an
    // edited one, so it only runs when named.
    std::vector<std::string> chosen(std::begin(levels),std::end(levels));
    if(!only.empty())chosen={only};
    for(const auto& id:chosen){
        if(part=="watch"){watch(argv[1],id);return 0;}
        if(id.rfind("tutorial_",0)==0){good=lesson(argv[1],id,!part.empty())&&good;continue;}
        if(part=="petbark"){petbark(argv[1],id);return 0;}
        if(part.empty() || part=="patrol")good=patrol(argv[1],id,!only.empty())&&good;
        if(part.empty() || part=="pranks")good=pranks(argv[1],id,!only.empty())&&good;
        if(part.empty() || part=="finish" || part=="search")good=finish(argv[1],id,part=="search",argc>4?std::stoul(argv[4]):50,argc>5?std::stoul(argv[5]):7)&&good;
        if((part.empty() || part=="finish" || part=="football") && id=="level_piano")
            good=football(argv[1],!only.empty())&&good;
        if((part.empty() || part=="finish") && (id=="level_piano" || id=="level_hunter"))
            good=direct(argv[1],id)&&good;
        if((part.empty() || part=="finish") && id=="level_hunter")
            good=longSession(argv[1])&&good;
        if((part.empty() || part=="finish") && id=="level_hunter")
            good=hiddenFromDog(argv[1])&&good;
    }
    std::cout<<(good?"ROUTES_OK\n":"ROUTES_BAD\n");
    return good?0:1;
}

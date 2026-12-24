#include "route_stock_host.hpp"
#include "../rebuild_jobs/generic_noise.hpp"
#include "../rebuild_modpath/authored_routes.hpp"
#include <algorithm>
#include <cstdlib>
#include <set>

namespace nfh::rebuild {
namespace jt=door_timing;
namespace nm=b84::motion;
using Phase=nm::StockNeighborPhase;
using Failure=nm::StockNeighborFailure;
namespace {
constexpr std::string_view neighbor="neighbor";
// Phases of one instruction, numbered as in NeighborPathProgram.h.
enum : int { idle=0, waiting=11, arriving=24, entering=25, flushed=30 };

// Level_Tutorial2 and 3 script the neighbor in code (0x45acd0, 0x459b10); the
// same walks as a route. No modloader.bnd has one, and a mod may replace it.
std::string_view lessonRoute(std::string_view id){
    if(id=="tutorial_2")return R"({"version":1,"level":"tutorial_2","actors":[{"actor":"neighbor","start":"stand","loop":true,"paths":[
{"name":"stand","state":1,"steps":[{"do":"wait","time":12}],"next":{"go":"stand"}},
{"name":"started","state":2,"steps":[{"do":"activity","name":"sign1"},{"do":"approach","object":"lir/sign1"},{"do":"wait","time":96}],
 "next":{"go":"second_sign","checkpoint":4,"resume":4}},
{"name":"second_sign","state":4,"steps":[{"do":"activity","name":"sign2"},{"do":"approach","object":"kit/sign2"}],
 "next":{"go":"started","checkpoint":2,"resume":2}}]}]})";
    if(id=="tutorial_3")return R"({"version":1,"level":"tutorial_3","actors":[{"actor":"neighbor","start":"stand","loop":true,"paths":[
{"name":"stand","state":1,"steps":[{"do":"wait","time":12}],"next":{"go":"stand"}},
{"name":"run_to_noise_source","state":2,"steps":[{"do":"activity","name":"noise"},{"do":"event","type":"motion","object":"","value":"true"},
 {"do":"speed","value":2},{"do":"walk","room":"$stored_room"}],"next":{"go":"inspect","checkpoint":2,"resume":2}},
{"name":"inspect","state":3,"steps":[{"do":"speed","value":"walk"},{"do":"select_pet","variable":"noise_pet","room":"$stored_room"},
 {"if":{"variable":"noise_pet","equals":"","compare":"ne"},"then":[
  {"do":"event","type":"notification","name":"wakeup","source":"$noise_pet","target":"self"},{"do":"activity","name":"dog_shout"},
  {"do":"sequence","option":true,"steps":[{"do":"use","object":"self","actions":["search"]},{"do":"approach","object":"$noise_pet","enter":true},
   {"do":"use","object":"self","actions":["shout0_light"]}]}],
  "else":[{"do":"activity","name":""},{"do":"sequence","option":true,"steps":[{"do":"use","object":"self","actions":["search","shout2"]}]}]}],
 "next":{"go":"back","checkpoint":5,"resume":5}},
{"name":"back","state":5,"steps":[{"do":"event","type":"camera"},{"do":"activity","name":"sign1"},{"do":"approach","object":"lir/sign1"},
 {"do":"event","type":"notification","name":"target","source":"HAL","target":"self"}],"next":{"go":"stand","checkpoint":1,"resume":1}},
{"name":"started","state":7,"steps":[{"do":"activity","name":"sign2"},{"do":"approach","object":"kit/sign2"}],
 "next":{"go":"stand","checkpoint":1,"resume":1}}]}]})";
    return {};
}
std::string text(const bnd::Bytes& bytes){return {bytes.begin(),bytes.end()};}
jt::Name wide(std::string_view s){return std::u16string(s.begin(),s.end());}
std::string narrow(const jt::Name& s){return s?std::string(s->begin(),s->end()):std::string{};}
std::optional<int> integer(std::string_view s){
    if(s.empty())return std::nullopt;
    const std::string copy(s);
    char* end=nullptr;
    const auto v=std::strtol(copy.c_str(),&end,10);
    return end && !*end?std::optional<int>{static_cast<int>(v)}:std::nullopt;
}
class Body final:public jt::ActorJob {
public:
    using Run=std::function<jt::Step(jt::ActorJobQueue&,jt::TimingHost&)>;
    explicit Body(Run run,bool interruptible=false)
        :ActorJob({static_cast<std::uint8_t>(interruptible?1:0),2}),run_(std::move(run)){}
    jt::Step run(jt::ActorJobQueue& q,jt::TimingHost& h) override {return run_(q,h);}
private: Run run_;
};
}

// ---------------------------------------------------------------- binding

std::unique_ptr<RouteStockHost> RouteStockHost::bind(const HostSession& session,LiveDoors& doors,
        b84::rebuild::tick::WorldTick& world,Audio audio,Animation visuals,
        b84::rebuild::ReactionScorer* campaign,std::string& why){
    if(!session.active()){why="no level is open";return {};}
    try {
        const auto& arc=session.levelData();
        const auto id=session.activeId(),prefix=id+"/";
        auto mover=nm::ClassicStockMover::bindGeneral(arc,id,&why);
        if(!mover)return {};
        const auto generic=nfh84::assets::parseObjectsXml(text(arc.read("generic/objects.xml")));
        const auto local=nfh84::assets::parseObjectsXml(text(arc.read(prefix+"objects.xml")));
        auto objects=nfh84::assets::overlay(generic,local);
        const auto& layout=session.active()->layout;
        auto records=ClassicSceneRegistry::build(layout,generic,local);
        if(!records){why="objects.xml and level.xml do not agree";return {};}
        if(!records->find(neighbor) || (!records->find(neighbor)->active && id.rfind("tutorial_",0)!=0)){why="the neighbor is not placed";return {};}
        records->allowAuthoredMoves();
        const auto tricks=nfh84::config::parseTricks(text(arc.read(prefix+"tricks.xml")));
        auto host=std::unique_ptr<RouteStockHost>(new RouteStockHost(std::move(*mover),std::move(*records),doors,world,
                                                                    b84::rebuild::ReactionScorer(tricks)));
        host->campaign_=campaign;
        host->audio_=std::move(audio);
        host->visuals_=std::move(visuals);
        host->layout_=layout;
        host->levelId_=id;
        // Native tables are one map: the level's row wins over the generic one.
        host->anims_=nfh84::assets::parseAnimsXml(text(arc.read("generic/anims.xml")));
        for(auto& [key,set]:nfh84::assets::parseAnimsXml(text(arc.read(prefix+"anims.xml"))).objects)
            for(auto& [clip,value]:set)host->anims_.objects[key].insert_or_assign(clip,value);
        for(const auto& [name,def]:objects.objects)for(const auto& [item,count]:def.contents){
            host->contents_[name][item]+=count;
            host->items_.push_back(item);
        }
        for(const auto& row:objects.inventory)host->items_.push_back(row.first);
        std::sort(host->items_.begin(),host->items_.end());
        host->items_.erase(std::unique(host->items_.begin(),host->items_.end()),host->items_.end());
        host->objects_=std::move(objects);
        if(!b84::rebuild::attachAuthoredGenericNoiseWatches(world.scripts(),text(arc.read("generic/trigger.xml")))){
            why="generic/trigger.xml is not readable";return {};
        }
        host->loadRules(text(arc.read(prefix+"combine.xml")),text(arc.read(prefix+"trigger.xml")));
        // The object index keeps no inventory flags.
        for(const auto& path:{std::string("generic/objects.xml"),prefix+"objects.xml"}){
            std::vector<nfh84::assets::AttributeNode> open=nfh84::assets::parseAttributeXml(text(arc.read(path)));
            while(!open.empty()){
                auto node=std::move(open.back());
                open.pop_back();
                if(node.tag=="inventar")for(const auto& part:node.children){
                    const auto flag=part.attrs.find("name");
                    if(part.tag=="flag" && flag!=part.attrs.end() && flag->second=="singleuse")
                        host->singleUse_.push_back(node.attrs["name"]);
                }
                for(auto& child:node.children)open.push_back(std::move(child));
            }
        }
        auto json=session.modText(prefix+"neighbor_path.json");
        if(json)host->program_=b84::route::load(id,*json,neighbor);
        if(host->program_.code.empty())if(auto shipped=b84::route::authored(id);!shipped.empty())
            host->program_=b84::route::load(id,shipped,neighbor);
        if(const auto lesson=lessonRoute(id);host->program_.code.empty() && !lesson.empty())
            host->program_=b84::route::load(id,std::string(lesson),neighbor);
        // Gate words of the original scripts, as they read in an ordinary run.
        // Any other value sends the route to its finish_level path.
        host->variables_={{"mode_gate","9000"},{"world_mode","-1"}};
        // Bath and Piano read this word as 0 in an ordinary run, Peep as 9000.
        if(id=="level_peep")host->variables_["native_mode_gate"]="9000";
        if(id=="level_mail")host->variables_["mode_gate"]="0"; // the same word, asked the other way round
        // 0x439fe0 lists the stages and has no script for any other name: the
        // neighbor of such a level stands where he is.
        if(host->program_.code.empty())host->program_=b84::route::load(id,R"({"version":1,"level":")"+id+
            R"(","actors":[{"actor":"neighbor","start":"stand","loop":true,"paths":[{"name":"stand","state":0,)"
            R"("steps":[{"do":"wait","time":24}],"next":{"go":"stand"}}]}]})",neighbor);
        if(host->program_.code.empty()){why="no neighbor_path.json route for the neighbor";return {};}
        return host;
    } catch(const std::exception& e) {why=e.what();return {};}
}

void RouteStockHost::loadRules(std::string_view combine,std::string_view trigger){
    using Node=nfh84::assets::AttributeNode;
    const auto get=[](const Node& n,std::string_view key){
        const auto i=n.attrs.find(key);return i==n.attrs.end()?std::string{}:i->second;
    };
    const auto room=[&](const std::string& name){
        return std::any_of(layout_.rooms.begin(),layout_.rooms.end(),[&](const auto& r){return r.name==name;});
    };
    // Pie, Bath and Piano list their rows without an outer element.
    const auto rows=[](std::string_view xml,std::string_view tag){
        std::vector<nfh84::assets::AttributeNode> out;
        for(auto& root:nfh84::assets::parseAttributeXml(xml))
            if(root.tag==tag)out.push_back(std::move(root));
            else for(auto& row:root.children)out.push_back(std::move(row));
        return out;
    };
    for(const auto& row:rows(combine,"combination")){
        if(row.tag!="combination" || get(row,"wrong")=="true")continue;
        Recipe out;
        out.product=get(row,"name");
        out.trick=get(row,"trick")=="true";
        if(const auto layer=integer(get(row,"layer")))out.layer=*layer;
        if(const auto pose=get(row,"animation");!pose.empty())out.pose=pose;
        std::vector<std::string> items;
        bool dead=false;
        for(const auto& part:row.children)if(part.tag=="ingredient"){
            const auto name=get(part,"name");
            const bool gone=get(part,"remove")=="true";
            if(room(name)){out.target=name;out.floor=true;}
            else if(records_.find(name)){
                if(out.target.empty())out.target=name;
                if(gone)out.consumed.push_back(name);
            } else {
                if(std::find(items.begin(),items.end(),name)==items.end())items.push_back(name);
                if(gone)out.spent.push_back(name);
            }
            // Hunter's clothes_food needs a bal/clothes nobody defines.
            if(name.find('/')!=std::string::npos && !records_.find(name))dead=true;
        }
        if(dead)continue;
        if(!items.empty())out.item=items.front();
        if(items.size()<2 && out.target.empty() && definition(out.product,out.item,"woody")){
            out.call=out.product;out.floor=true;
            recipes_.push_back(std::move(out));
            continue;
        }
        if(out.target.empty() || out.product.empty()){
            note("combine.xml: "+out.product+" is not supported");
            continue;
        }
        if(!out.floor && !out.consumed.empty() && records_.find(out.product))bases_.emplace(out.product,out.consumed.front());
        // 0x43c2c0 asks only whether the target and the held item are both in
        // the recipe, so any one of several items sets it off; 0x449f80 then
        // takes all that are marked, held or not.
        for(const auto& item:items.empty()?std::vector<std::string>{std::string{}}:items){
            out.item=item;
            recipes_.push_back(out);
        }
    }
    for(const auto& actor:rows(trigger,"actor"))if(actor.tag=="actor")
        for(const auto& behavior:actor.children)for(const auto& t:behavior.children){
            const auto recipient=get(actor,"name"),message=get(behavior,"name"),object=get(t,"object"),
                       at=get(t,"position"),probe=get(t,"actor").empty()?recipient:get(t,"actor");
            std::uint32_t flags=get(t,"type")=="once"?0x1000u:0x2000u;
            flags|=at=="room"?0x1u:at=="nearobj"?0x2u:at=="house"?0x4u:0u;
            if(!(flags&7u)){note("trigger.xml: "+message+" is not supported");continue;}
            if(const auto noise=integer(get(t,"noise")))
                world_.scripts().watch_sorted(wide(message),wide(recipient),wide(probe),*noise,flags);
            else world_.scripts().watch_target(wide(message),wide(recipient),wide(probe),wide(object),flags);
        }
}
void RouteStockHost::note(std::string text){
    if(notes_.size()<64 && std::find(notes_.begin(),notes_.end(),text)==notes_.end())notes_.push_back(std::move(text));
}

// ----------------------------------------------------------- other actors

class RouteStockHost::Script final:public jt::ActorJob {
public:
    explicit Script(RouteStockHost& host):ActorJob({0,1}),host_(host){}
    jt::Step run(Queue& q,Host& h) override {return host_.step(q,h);}
private: RouteStockHost& host_;
};
// PetScript, 0x45bfa0: asleep, wake up, bark at Woody, whine at the neighbor.
class RouteStockHost::Pet final:public jt::ActorJob {
public:
    Pet(RouteStockHost& host,std::string name):ActorJob({0,1}),host_(host),name_(std::move(name)){}
    void receive(const std::string& message){
        if(paused_){if(message=="resume")paused_=false;return;}
        if(message=="pause")paused_=true;
        if(message=="wakeup" && state_==2)state_=3;
        if(message=="whistle"){called_=true;state_=state_==2?3:4;}
    }
    jt::Step run(Queue& q,Host& h) override {
        const auto* self=host_.records_.find(name_);
        if(paused_ || !self || !self->active || !self->room)return jt::Step::running;
        const auto woody=host_.woody_?host_.woody_():Woody{};
        const auto guy=host_.actor_.snapshot();
        // 0x45bfa0: a hidden Woody (flag 4) is not there for the pet.
        const bool seesWoody=woody.room==self->room && !woody.hidden,seesNeighbor=guy.room==self->room;
        if(!seesWoody)startled_=false;
        const auto side=[&](int x){return x<self->point.value_or(b84::routing::Point{}).x?3:1;};
        const auto play=[&](const char* action){q.push(host_.use(self->id,name_,action));};
        switch(state_){
        case 0:state_=2;break;
        case 1:play("fallasleep");state_=2;break;
        case 2:jt::play_animation_if_changed(h,self->id,u"sleep",0);break;
        case 3:play("wakeup");left_=0x48;state_=4;break;
        default:
            if(seesWoody){
                facing_=side(woody.point.x);
                play(facing_==1?"bark1":"bark3");
                // Once per meeting; a busy Woody gets it when he is done.
                if(!startled_ && host_.startle_ && host_.startle_(woody.point.x>self->point.value_or(b84::routing::Point{}).x?u"fear3":u"fear1")){
                    h.send_behavior(u"startle_woody",u"woody",wide(name_));
                    startled_=true;
                }
            } else if(called_)play(facing_==1?"bark1":"bark3");
            else if(seesNeighbor){facing_=side(guy.position.x);play(facing_==1?"whine1":"whine3");}
            else {
                jt::play_animation_if_changed(h,self->id,facing_==1?u"ms1":u"ms3",0);
                if(left_<1)state_=1;else --left_;
            }
            called_=false;
        }
        return jt::Step::running;
    }
private:
    RouteStockHost& host_;
    std::string name_;
    int state_=0,left_=0,facing_=1;
    bool paused_=false,startled_=false,called_=false;
};
// `aux`: the dove of Art and Laundry, the boiler and the tap of DIY.
class RouteStockHost::Aux final:public jt::ActorJob {
public:
    explicit Aux(RouteStockHost& host):ActorJob({0,1}),host_(host){}
    void receive(const std::string& message){
        if(message=="heater_on")heater_=true;
        if(message=="heater_off")heater_=false;
        if(message=="water_on")water_=true;
        if(message=="water_off")water_=false;
        if(message=="change_outlet"){host_.remove("bas/outlet_no_water");host_.place("bas/outlet","bas",1);}
        if(message=="made_electrotrap")host_.remove("bas/water");
    }
    jt::Step run(Queue& q,Host&) override {
        const auto* self=host_.records_.find("aux");
        const auto swap=[&](bool on,const char* cold,const char* hot,const char* room){
            const char* now=host_.active(hot)?hot:cold;
            const char* want=on?hot:cold;
            if(std::string_view(now)==want || !host_.records_.find(cold) || !host_.records_.find(hot) ||
               host_.atObject(now))return;
            host_.remove(now);
            host_.place(want,room,1);
        };
        swap(heater_,"kit/heater","kit/heater_hot","kit");
        swap(water_,"toi/basin","toi/basin_flooded","toi");
        const char* away=host_.definition("aux","flyout","aux")?"flyout":"try_to_flee";
        const char* back=host_.definition("aux","flyin","aux")?"flyin":"return";
        if(self && self->active && host_.definition("aux",away,"aux")){
            const auto woody=host_.woody_?host_.woody_():Woody{};
            const bool company=woody.room=="bal" || host_.actor_.snapshot().room=="bal";
            if(company!=company_){company_=company;q.push(host_.use(self->id,"aux",company?away:back));}
        }
        return jt::Step::running;
    }
private:
    RouteStockHost& host_;
    bool heater_=false,water_=false,company_=false;
};

// `HAL`, the director of the three lessons: Level_Tutorial1..3_HAL (0x45b600,
// 0x45a550, 0x459520). He opens the doors one by one and says what to do next.
class RouteStockHost::Director final:public jt::ActorJob {
public:
    explicit Director(RouteStockHost& host):ActorJob({0,1}),host_(host),lesson_(host.levelId_.back()-'0'){}
    void receive(const std::string& message){
        if(lesson_==1){
            if(message=="target" && state_==hold)state_=next_;
            return;
        }
        // Each step has its own sign; `asked_` is the step that waits for it.
        const auto is=[&](const char* what,int step){return message==what && state_==hold && asked_==step;};
        if(lesson_==2?is("take",4) || is("marker",5) || is("anc",6) || is("anc",10) || is("marbles",9):
                      is("take",5) || is("marbles",6) || is("anc",7) || is("hide",8))state_=next_;
        if(lesson_==3 && message=="target" && state_==3)state_=4;
    }
    jt::Step run(Queue&,Host& h) override {
        if(wait_>0){--wait_;return jt::Step::running;}
        if(lesson_==1)first();
        else if(lesson_==2)second(h);
        else third(h);
        return jt::Step::running;
    }
private:
    static constexpr int hold=-1;
    using Look=Lesson::Look;
    void ask(int next){asked_=state_;next_=next;state_=hold;}
    void say(const char* name){host_.lesson_.text=name;}
    void look(Look::Who who,bool keep=true){host_.lesson_.looks.push_back({who,keep});}
    void show(const char* object){
        const auto room=std::string_view(object).substr(0,3);
        (void)host_.place(object,room,layer(object));
    }
    int layer(std::string_view object) const {
        const auto* r=host_.records_.find(object);
        return r && r->layer && *r->layer?*r->layer:1;
    }
    // Both sides of a door: the painted dummies make way for the real ones.
    void door(const std::string& a,const std::string& b,bool open=true){
        for(const auto& side:{a,b}){
            (void)host_.remove(open?side+"_dummy":side);
            (void)host_.place(open?side:side+"_dummy",side.substr(0,3),layer(side));
        }
    }
    void mark(const char* object){
        auto& at=host_.lesson_.mark;
        at.reset();
        const auto* r=object?host_.records_.find(object):nullptr;
        const auto* def=object?host_.objects_.object(object):nullptr;
        if(!r || !r->room || !r->point || !def)return;
        for(const auto& room:host_.layout_.rooms)if(room.name==*r->room)
            for(const auto& [name,spot]:def->hotspots)if(name=="marker" && spot)
                at=b84::routing::Point{room.offset.x+r->point->x+spot->x,room.offset.y+r->point->y+spot->y};
    }
    void first(){
        switch(state_){
        case 0:wait_=12;state_=2;break;
        case 2:show("kit/sign");say("tut_target1");ask(3);break;
        case 3:host_.remove("kit/sign");door("lir/kit","kit/lir");say("tut_door");ask(4);break;
        case 4:show("lir/sign");say("tut_target2");ask(5);break;
        case 5:host_.remove("lir/sign");door("lir/anc","anc/lir");show("anc/sign");say("tut_target3");ask(6);break;
        case 6:ask(7);break;
        case 7:host_.remove("anc/sign");door("fro/anc","anc/fro");say("tut_exit");ask(8);break;
        case 8:
            say("");
            if(!host_.scorer().recordReaction({"trick",false}))host_.note("tricks.xml has no trick");
            host_.played_.insert("trick");
            host_.scorer().markResultDirty();
            state_=9;
        }
    }
    void second(Host& h){
        switch(state_){
        case 0:wait_=12;state_=2;break;
        case 2:mark("anc/flower");say("tut_lookat_plant");state_=3;break;
        case 3:{
            const auto at=host_.reach("anc/flower","woody");
            const auto woody=host_.woody_?host_.woody_():Woody{};
            if(at && at->approach && woody.room==at->approach->room && woody.point==at->approach->contact)state_=4;
            break;
        }
        case 4:host_.remove("anc/ark_dummy");show("anc/ark");mark("anc/ark");say("tut_take_objects");ask(5);break;
        case 5:door("lir/anc","anc/lir");mark("lir/mum");say("tut_use_marker");ask(6);break;
        case 6:mark(nullptr);say("tut_hallway1");ask(7);break;
        case 7:
            look(Look::neighbor);
            door("lir/kit","kit/lir");
            h.send_behavior(u"start",u"neighbor",u"aux");
            say("tut_watch2");
            state_=8;
            break;
        case 8:if(host_.active("lir/mum"))state_=9;break;
        case 9:look(Look::none);door("anc/kit","kit/anc");ask(10);break;
        case 10:say("tut_hallway2");ask(11);break;
        case 11:look(Look::neighbor);say("tut_watch3");state_=12;
        }
    }
    void third(Host& h){
        switch(state_){
        case 0:wait_=12;state_=2;break;
        case 2:say("introduction");h.send_behavior(u"whistle",u"dog",u"neighbor");state_=3;break;
        case 4:look(Look::woody,false);state_=5;break;
        case 5:host_.remove("anc/ark_dummy");show("anc/ark");say("tut_take_marbles");ask(6);break;
        case 6:door("anc/kit","kit/anc");say("tut_put_marbles");ask(7);break;
        case 7:say("tut_hiding");ask(8);break;
        case 8:say("tut_hiding2");ask(9);break;
        case 9:if(host_.actor_.snapshot().room=="lir")state_=10;break;
        case 10:
            look(Look::neighbor);
            door("lir/anc","anc/lir");
            door("lir/kit","kit/lir",false);
            h.send_behavior(u"start",u"neighbor",u"aux");
            say("tut_watch");
            state_=12;
        }
    }
    RouteStockHost& host_;
    int lesson_,state_=0,next_=0,asked_=0,wait_=0;
};

std::vector<b84::rebuild::tick::WorldTick::ActorRef> RouteStockHost::schedule(){
    std::vector<b84::rebuild::tick::WorldTick::ActorRef> out;
    if(!script_.expired())return out;
    const auto add=[&](Id id,Job job){
        auto actor=std::make_shared<b84::rebuild::tick::TickActor>(id);
        if(job)actor->jobs.push(std::move(job));
        out.push_back(std::move(actor));
    };
    auto script=std::make_shared<Script>(*this);
    script_=script;
    if(hasNeighbor())add(actorId(),std::move(script));
    else unused_=std::move(script);
    for(const auto& [name,def]:objects_.objects){
        if(def.kind!=nfh84::assets::DefKind::actor || name=="woody" || name==neighbor)continue;
        const auto* self=records_.find(name);
        if(!self || std::any_of(out.begin(),out.end(),[&](const auto& a){return a->id==self->id;}))continue;
        if((name=="dog" || name=="chili") && self->active){
            auto pet=std::make_shared<Pet>(*this,name);
            pets_[self->id]=pet;
            add(self->id,std::move(pet));
        } else if(name=="aux" && self->room){
            auto aux=std::make_shared<Aux>(*this);
            aux_=aux;
            add(self->id,std::move(aux));
        } else if(name=="HAL" && self->room && levelId_.rfind("tutorial_",0)==0){
            auto director=std::make_shared<Director>(*this);
            director_=director;
            add(self->id,std::move(director));
        } else add(self->id,{}); // only runs jobs a route sequence gives it
    }
    return out;
}

// ------------------------------------------------------- world boundary

jt::Name RouteStockHost::name(Id id) const {
    const auto* r=records_.get(id);
    return r?wide(r->name):Name{};
}
jt::Name RouteStockHost::animation(Id id) const {
    if(id==actorId())return actor_.snapshot().animation;
    const auto* r=records_.get(id);
    return r?r->animation:Name{};
}
void RouteStockHost::setAnimation(Id id,const Name& pose){
    if(id==actorId())(void)actor_.setScheduledPose(pose);
    else records_.setPose(id,pose);
}
RouteStockHost::Observation RouteStockHost::observation() const {
    return {actor_.snapshot(),path_,number("state"),loops_,scorer().score().progress,scorer().distinctCount()};
}
std::uint32_t RouteStockHost::actorFlags() const {
    if(!used_)return 0;
    const auto* def=objects_.object(*used_);
    return def && std::find(def->flags.begin(),def->flags.end(),"neighbor_hideout")!=def->flags.end()?4u:0u;
}
std::vector<PeepSceneRecords::Record> RouteStockHost::drawRecords() const {
    auto all=records_.snapshot();
    const auto at=actor_.snapshot();
    for(auto& record:all)if(record.id==actorId()){
        record.room=at.room;record.point=at.position;record.animation=at.animation;
    }
    return all;
}
std::uint64_t RouteStockHost::generation(std::string_view name) const noexcept {
    const auto* r=records_.find(name);
    return r?r->incarnation:0;
}
std::optional<b84::rebuild::GateObject> RouteStockHost::scriptObject(const Name& key) const {
    const auto id=narrow(key);
    b84::rebuild::GateObject result;
    std::optional<std::string> room;
    if(id=="woody"){
        if(!woody_)return {};
        const auto at=woody_();
        if(!at.room)return {};
        result={1u,{},0x20u,at.point.x};
        room=at.room;
    } else if(id==neighbor){
        const auto at=actor_.snapshot();
        result={actorId(),{},0x20u,at.position.x};
        room=at.room;
    } else {
        const auto* r=records_.find(id);
        if(!r)return {};
        const auto point=target(id);
        const auto contact=point?actor_.liveContact(*point):std::nullopt;
        result={r->id,{},r->active?0x20u:0u,contact?contact->contact.x:0};
        room=r->room;
    }
    if(room){
        const auto at=std::find_if(layout_.rooms.begin(),layout_.rooms.end(),[&](const auto& r){return r.name==*room;});
        if(at!=layout_.rooms.end())result.room=static_cast<b84::rebuild::RoomId>(1+(at-layout_.rooms.begin()));
    }
    return result;
}
// The place `actor` uses an object from, as the triggers near it measure it.
std::int32_t RouteStockHost::hotspotX(const b84::rebuild::GateObject& of,const Name& actor) const {
    const auto* r=records_.get(of.id);
    const auto at=r?reach(r->name,narrow(actor)):std::nullopt;
    return at && at->approach?at->approach->contact.x:r && r->point?r->point->x:of.x;
}
bool RouteStockHost::routeBehavior(Id recipient,const Name& message,const Name& about,std::uint32_t flags){
    if(recipient==actorId())return neighborEvent(narrow(message),narrow(about),flags);
    if(const auto i=pets_.find(recipient);i!=pets_.end())
        if(const auto pet=std::static_pointer_cast<Pet>(i->second.lock()))pet->receive(narrow(message));
    if(const auto* aux=records_.find("aux");aux && aux->id==recipient)
        if(const auto job=std::static_pointer_cast<Aux>(aux_.lock()))job->receive(narrow(message));
    if(const auto* hal=records_.find("HAL");hal && hal->id==recipient)
        if(const auto job=std::static_pointer_cast<Director>(director_.lock()))job->receive(narrow(message));
    return true;
}

// ---------------------------------------------------------- world changes

bool RouteStockHost::active(std::string_view name) const {
    const auto* r=records_.find(name);
    return r && r->active;
}
std::optional<nm::ClassicStockTarget> RouteStockHost::target(std::string_view name) const {
    const auto* r=records_.find(name);
    if(!r || !r->room || !r->point)return std::nullopt;
    return nm::ClassicStockTarget{r->name,*r->room,*r->point};
}
bool RouteStockHost::atObject(std::string_view name) const {
    const auto where=target(name);
    const auto contact=where?actor_.liveContact(*where):std::nullopt;
    const auto at=actor_.snapshot();
    return contact && at.room==contact->room && at.position==contact->contact;
}
bool RouteStockHost::replace(std::string_view from,std::string_view to,int layer){
    const auto* old=records_.find(from),*fresh=records_.find(to);
    if(!old || !fresh || !old->active || fresh->active)return false;
    const auto point=fresh->point && fresh->room==old->room?std::optional<b84::routing::Point>{}:old->point;
    if(!records_.replace(old->id,old->incarnation,fresh->id,fresh->incarnation,point,layer,u"ms"))return false;
    if(visuals_)visuals_({wide(to),u"ms",0});
    syncDoor(from);
    syncDoor(to);
    return true;
}
void RouteStockHost::syncDoor(std::string_view name){
    if(const auto* r=records_.find(name);r && r->room)doors_.setActive(name,*r->room,r->active);
}
bool RouteStockHost::remove(std::string_view name){
    const auto* r=records_.find(name);
    if(!r || !records_.remove(r->id,r->incarnation))return false;
    syncDoor(name);
    return true;
}
bool RouteStockHost::place(std::string_view name,std::string_view room,int layer){
    const auto* r=records_.find(name);
    if(!r || r->active)return false;
    const auto point=r->point?std::optional<b84::routing::Point>{}:std::optional{b84::routing::Point{0,0}};
    if(!records_.place(r->id,r->incarnation,room,layer,point))return false;
    if(visuals_)visuals_({wide(name),u"ms",0});
    syncDoor(name);
    return true;
}
int RouteStockHost::motionClass() const {
    // 0x473bf0's four rows; anything else reads as class 1.
    const auto pose=narrow(actor_.snapshot().animation);
    for(const char* row:{"mg","ms","mr","mrwc","piewalk"}){
        const std::string_view key(row);
        if(pose.size()==key.size()+1 && pose.compare(0,key.size(),key)==0 && pose.back()>='0' && pose.back()<='3')
            return pose.back()-'0';
    }
    return 1;
}
std::string RouteStockHost::findPet(std::string_view room) const {
    for(const char* pet:{"dog","chili"})if(const auto* r=records_.find(pet);r && r->active && r->room==std::string(room))return pet;
    return {};
}
const nfh84::assets::ActionDef* RouteStockHost::definition(std::string_view object,std::string_view action,
                                                          std::string_view actor) const {
    const auto* def=objects_.object(object);
    return def?def->uniqueAction(action,actor):nullptr;
}
std::string RouteStockHost::gfx(std::string_view object) const {
    const auto* def=objects_.object(object);
    return def?def->gfxKey.value_or(std::string{}):std::string{};
}
std::optional<jt::ResolvedAction> RouteStockHost::action(std::string_view object,std::string_view action,
                                                         std::string_view actor) const {
    const auto* a=definition(object,action,actor);
    const auto* self=records_.find(object);
    if(!a || (!self && object!="woody"))return std::nullopt;
    static const nfh84::assets::AnimationIndex none;
    const auto name=[](const std::optional<std::string>& s){return s?wide(*s):Name{};};
    jt::ResolvedAction out;
    if(self)out.object=self->id;
    out.actor_begin=name(a->actorBegin);out.actor_after=name(a->actorAfter);
    out.object_begin=name(a->objectBegin);out.object_after=name(a->objectAfter);
    out.behavior=name(a->behavior);out.behavior_recipient=name(a->behaviorActor);
    out.sorted_key=a->noise.value_or(0);
    // A looping or missing clip contributes no delay (native -1).
    out.duration=b84::rebuild::startup::resolve_live_action_duration(*a,gfx(actor),gfx(object),anims_,none).value_or(0);
    return out;
}

// ------------------------------------------------------------------ jobs

RouteStockHost::Job RouteStockHost::effect(std::function<void(Host&)> body){
    return std::make_shared<Body>([body=std::move(body)](Queue&,Host& h){body(h);return jt::Step::complete;});
}
// 0x476530: hands over one child per visit, completes on an empty list.
RouteStockHost::Job RouteStockHost::sequence(std::vector<Job> jobs,bool interruptible){
    jobs.erase(std::remove(jobs.begin(),jobs.end(),Job{}),jobs.end());
    return std::make_shared<Body>([jobs=std::move(jobs),at=std::size_t{0}](Queue& q,Host&) mutable {
        if(at==jobs.size())return jt::Step::complete;
        q.push(std::move(jobs[at++]));
        return jt::Step::running;
    },interruptible);
}
RouteStockHost::Job RouteStockHost::moveTo(nm::StockNeighborGoal goal){
    auto job=actor_.makeApproach(std::move(goal),actorId(),[this](auto door,auto room){return doors_.flags(door,room);},
        [this](const nm::AuthoredDoorLeg& edge,Id actor)->std::optional<nm::NeighborDoorLease>{
            const auto* a=records_.find(edge.departure.name),*b=records_.find(edge.arrival.name);
            if(!a || !b || !doors_.reserve(a->name,b->name,actor))return std::nullopt;
            auto release=[this,a,b,actor](void*){(void)doors_.release(a->name,b->name,actor);};
            return nm::NeighborDoorLease{a->id,b->id,std::shared_ptr<void>(this,std::move(release))};
        });
    walkLeaf_=job;
    return job;
}
RouteStockHost::Job RouteStockHost::leave(std::string object){
    return std::make_shared<Body>([this,object=std::move(object),started=false](Queue& q,Host& h) mutable {
        if(started)return jt::Step::complete;
        started=true;
        const auto seat=object.empty()?used_.value_or(std::string{}):object;
        const auto where=target(seat);
        if(used_ && where)(void)actor_.leaveAt(*where);
        used_.reset();
        if(!where || !definition(seat,"leave",neighbor))return jt::Step::complete;
        q.queue_and_run_immediately(use(actorId(),seat,"leave"),h);
        return jt::Step::running;
    });
}
RouteStockHost::Job RouteStockHost::walk(std::string room){
    return std::make_shared<Body>([this,room=std::move(room),stage=0](Queue& q,Host& h) mutable {
        if(stage==0){
            stage=1;
            if(used_){q.queue_and_run_immediately(leave({}),h);return jt::Step::running;}
        }
        if(stage==1){
            stage=2;
            if(auto job=moveTo({room,std::nullopt})){q.push(std::move(job));return jt::Step::running;}
        }
        if(actor_.snapshot().failure!=Failure::none)note("the neighbor could not reach room "+room);
        return jt::Step::complete;
    },true);
}
RouteStockHost::Job RouteStockHost::approach(std::string object,bool interruptible,std::vector<Job> then,std::string room){
    return std::make_shared<Body>([this,object=std::move(object),then=std::move(then),room=std::move(room),stage=0](Queue& q,Host& h) mutable {
        if(stage==0){
            stage=1;
            if(used_){q.queue_and_run_immediately(leave({}),h);return jt::Step::running;}
        }
        if(stage==1){
            stage=2;
            auto where=target(object);
            // Hunter walks to the place of a box that is in his hand.
            if(!where && !room.empty() && records_.find(object))where=nm::ClassicStockTarget{object,room,{0,0}};
            const auto contact=where?actor_.liveContact(*where):std::nullopt;
            if(!contact)note("approach: "+object+" was never placed");
            else if(auto job=moveTo({contact->room,contact->contact})){q.push(std::move(job));return jt::Step::running;}
        }
        if(stage==2){
            stage=3;
            if(actor_.snapshot().failure!=Failure::none)
                note("the neighbor could not reach "+object+" from "+actor_.snapshot().room.value_or("?"));
            if(!then.empty()){q.push(sequence(std::move(then)));return jt::Step::running;}
        }
        return jt::Step::complete;
    },interruptible);
}
RouteStockHost::Job RouteStockHost::align(std::string object){
    return std::make_shared<Body>([this,object=std::move(object),done=false](Queue& q,Host&) mutable {
        if(done)return jt::Step::complete;
        done=true;
        const auto where=target(object);
        const auto goal=where?actor_.goToObjectX(*where):std::nullopt;
        auto job=goal?moveTo(*goal):Job{};
        if(!job)return jt::Step::complete;
        q.push(std::move(job));
        return jt::Step::running;
    });
}
RouteStockHost::Job RouteStockHost::use(Id executor,std::string object,std::string key,bool interruptible){
    // The action is looked up when the job starts, like native 0x4772f0: an
    // earlier job of the same batch may just have put the object there.
    auto found=std::make_shared<jt::ResolvedUsePhase>();
    return std::make_shared<jt::UseTimingJob>(executor,0,false,jt::JobTraits{static_cast<std::uint8_t>(interruptible?1:0),2},
        [this,executor,object=std::move(object),key=std::move(key),found](bool resuming){
            if(!resuming){
                const auto* who=records_.get(executor);
                const auto now=who?action(object,key,who->name):std::nullopt;
                if(now)found->entries={*now};
                else note("no action "+key+" on "+object);
            }
            return *found;
        });
}
RouteStockHost::Job RouteStockHost::enter(std::string object,std::string alternative){
    return std::make_shared<Body>([this,object=std::move(object),alternative=std::move(alternative),started=false](Queue& q,Host& h) mutable {
        if(started)return jt::Step::complete;
        started=true;
        const auto seat=active(object) || alternative.empty()?object:alternative;
        if(!active(seat))return jt::Step::complete;
        used_=seat;
        if(!definition(seat,"enter",neighbor))return jt::Step::complete;
        q.queue_and_run_immediately(use(actorId(),seat,"enter"),h);
        return jt::Step::running;
    });
}
RouteStockHost::Job RouteStockHost::prelude(){return effect([this](Host&){++preludes_;});}
RouteStockHost::Job RouteStockHost::replaceJob(std::string from,std::string to,int layer){
    return effect([this,from=std::move(from),to=std::move(to),layer](Host&){
        if(used_==from && replace(from,to,layer))used_=to;
        else (void)replace(from,to,layer);
    });
}
// 0x47bd00.
RouteStockHost::Job RouteStockHost::react(std::string trick,int anger,int mode,std::vector<Job> first){
    return std::make_shared<Body>([this,trick=std::move(trick),anger,mode,first=std::move(first),started=false](Queue& q,Host&) mutable {
        if(started)return jt::Step::complete;
        started=true;
        auto& timer=world_.timers();
        const bool combo=timer.combo_remaining!=0;
        const auto quote=scorer().quoteReaction({trick,combo});
        const auto award=scorer().recordReaction({trick,combo});
        if(!award){note("tricks.xml has no "+trick);return jt::Step::complete;}
        played_.insert(trick);
        auto jobs=std::move(first);
        if(award->base!=0){
            timer.combo_remaining=std::max(timer.combo_remaining,
                static_cast<std::uint32_t>(quote->angryTime==-1?layout_.angryTime:quote->angryTime));
            timer.combo_baseline=layout_.angryTime;
            timer.combo_pause=60;
            timer.combo_flag=combo?1:0;
            if(audio_)audio_(combo?4u:award->base>10?3u:2u,{});
            if(audio_)audio_(std::nullopt,"music/jingle_joke.mp3");
            if(!(mode&2)){
                jobs.push_back(effect([this](Host&){topic_="shout";}));
                const char* shout=combo?"shout2_extra":anger?"shout2":award->base<6?"shout0_light":
                                  award->base<11?"shout0_medium":"shout0";
                jobs.push_back(use(actorId(),std::string(neighbor),shout));
            }
            if(!(mode&1))jobs.push_back(effect([this](Host&){scorer().markResultDirty();}));
        }
        if(jobs.empty())return jt::Step::complete;
        q.push(sequence(std::move(jobs)));
        return jt::Step::running;
    });
}
// 0x47ae70.
void RouteStockHost::repair(std::vector<Job>& to,const std::string& object,const std::string& base){
    if(!atObject(object))to.push_back(approach(object,false));
    for(const char* key:{"repair","clean"})if(definition(object,key,neighbor)){
        to.push_back(use(actorId(),object,key));
        break;
    }
    if(base.empty())to.push_back(effect([this,object](Host&){(void)remove(object);}));
    else to.push_back(replaceJob(object,base,1));
}

// ----------------------------------------------------------- interpreter

std::string RouteStockHost::value(std::string_view text) const {
    if(text=="self")return std::string(neighbor);
    if(text.empty() || text[0]!='$')return std::string(text);
    const auto i=variables_.find(text.substr(1));
    return i==variables_.end()?std::string{}:i->second;
}
int RouteStockHost::number(std::string_view variable) const {
    const auto i=variables_.find(variable);
    return i==variables_.end()?0:integer(i->second).value_or(0);
}
bool RouteStockHost::needsCompletedJobs(const Instruction& s){
    static const std::set<std::string_view> always{"visit","wait","complete","test","select","select_pet","inventory","align"};
    const bool alternative=!s.get("alternative").empty();
    if(s.has("ifvar") || always.count(s.op))return true;
    if(s.op=="activity" || s.op=="speed")return !s.flag("deferred");
    if(s.op=="move" || s.op=="leave")return s.get("object").empty();
    if(s.op=="approach")return alternative || (s.children.size()==1 && s.children[0].op=="enter" &&
                                              !s.children[0].get("alternative").empty());
    if(s.op=="use" || s.op=="enter")return alternative;
    if(s.op=="event")return s.get("type")!="prank-start" && s.get("type")!="sick";
    return false;
}
bool RouteStockHost::variantEnter(const Instruction& s) const {
    return s.op=="approach" && s.children.size()==1 && s.children[0].op=="enter" &&
           !s.children[0].get("alternative").empty() && value(s.children[0].get("object"))==value(s.get("object"));
}
std::string RouteStockHost::approachObject(const Instruction& s) const {
    const auto object=value(s.get("object"));
    const auto other=value(variantEnter(s)?s.children[0].get("alternative"):s.get("alternative"));
    if(other.empty() || active(object))return object;
    return variantEnter(s) && !active(other)?object:other;
}
void RouteStockHost::collect(Job job){if(job)batch_.push_back(std::move(job));}
bool RouteStockHost::flush(Queue& q,int resume){
    if(batch_.empty())return false;
    phase_=flushed;
    resume_=resume;
    auto job=batch_.size()==1?std::move(batch_.front()):sequence(std::move(batch_));
    batch_.clear();
    q.push(std::move(job));
    return true;
}
bool RouteStockHost::runNow(Queue& q,Job job,int phase){
    if(!job){next();return false;}
    batch_.push_back(std::move(job));
    return flush(q,phase);
}
RouteStockHost::Job RouteStockHost::make(const Instruction& s,Id executor){
    const auto object=value(s.get("object"));
    if(s.op=="approach"){
        std::vector<Job> then;
        for(const auto& child:s.children)then.push_back(make(child,executor));
        return approach(approachObject(s),s.flag("enter",true),std::move(then));
    }
    if(s.op=="use")return use(executor,object,value(s.get("action")),s.flag("repeat"));
    if(s.op=="enter")return enter(object,value(s.get("alternative")));
    if(s.op=="leave")return leave(object);
    if(s.op=="replace"){
        const auto layer=integer(s.get("flags")).value_or(s.flag("activate",true)?1:0);
        return replaceJob(value(s.get("from")),value(s.get("to")),layer);
    }
    if(s.op=="remove")return effect([this,object](Host&){(void)remove(object);});
    if(s.op=="place")return effect([this,object,room=value(s.get("room")),layer=s.flag("activate",true)?1:0](Host&){
        (void)place(object,room,layer);
    });
    if(s.op=="object_state")return effect([this,object,pose=value(s.get("value"))](Host& h){
        if(const auto* r=records_.find(object))jt::play_animation_if_changed(h,r->id,wide(pose),0);
    });
    if(s.op=="transfer")return effect([this,object,item=value(s.get("item")),
            give=s.get("direction")=="give" || s.get("type")=="give"](Host&){
        auto& from=contents_[give?std::string(neighbor):object][item];
        if(from<=0)return;
        --from;
        ++contents_[give?object:std::string(neighbor)][item];
    });
    if(s.op=="activity")return effect([this,topic=value(s.get("name"))](Host&){topic_=topic;});
    if(s.op=="speed")return effect([this,mode=integer(s.get("value")).value_or(0)](Host&){
        if(!actor_.setNativeMotionMode(static_cast<std::uint32_t>(mode)))note("no walking speeds for mode "+std::to_string(mode));
    });
    // Art starts with no stored room: WalkToRoom(null) has nothing to do.
    if(s.op=="walk"){const auto room=value(s.get("room"));return room.empty()?Job{}:walk(room);}
    if(s.op=="move" && !object.empty())return approach(object,true,{},value(s.get("room")));
    if(s.op=="align")return align(object);
    if(s.op=="event" && s.get("type")=="prank-start")return prelude();
    if(s.op=="event" && s.get("type")=="sick")return {};
    note("step '"+s.op+"' is not supported by the rebuild yet");
    return {};
}
void RouteStockHost::test(const Instruction& s){
    const auto& type=s.get("type");
    const auto object=value(s.get("object"));
    std::string result;
    if(type=="active")result=active(object)?"1":"0";
    else if(type=="variant"){
        // The scripts choose the variant once. A route that has already taken
        // the chosen object out of the house still asks about that choice.
        const auto other=value(s.get("alternative"));
        const auto chosen=chosen_.find(object);
        result=active(object)?"0":active(other) || other.empty() || chosen==chosen_.end()?"1":chosen->second==other?"1":"0";
    }
    else if(type=="action")result=definition(object,value(s.get("action")),neighbor)?"1":"0";
    else if(type=="at-object")result=atObject(object)?"1":"0";
    else if(type=="object-state"){
        const auto* r=records_.find(object);
        result=r && r->animation==wide(value(s.get("value")))?"1":"0";
    } else if(type=="behavior-active"){
        const auto& waiting=world_.scripts().pending();
        result=std::any_of(waiting.begin(),waiting.end(),[&](const auto& b){return b.message==wide(object);})?"1":"0";
    } else if(type=="motion-class")result=std::to_string(motionClass());
    else if(type=="used-object")result=used_.value_or(std::string{});
    else if(type=="world-mode")result=variables_.at("world_mode");
    else if(type=="inventory"){
        const auto owner=s.get("actor").empty()?std::string(neighbor):value(s.get("actor"));
        const auto all=contents(owner);
        const auto i=all.find(object);
        result=std::to_string(i==all.end()?0:i->second);
    } else if(type=="has-jobs"){
        const auto* r=records_.find(object);
        const auto actor=r?world_.find_actor(r->id):nullptr;
        result=actor && actor->jobs.size()!=0?"1":"0";
    } else {note("test '"+type+"' is not supported by the rebuild yet");result="0";}
    variables_[s.get("variable")]=std::move(result);
}
void RouteStockHost::enterLabel(std::size_t at){
    const auto& label=program_.code[at];
    if(!label.has("boundary"))return;
    path_=label.get("name");
    if(label.has("entry")){
        expected_=integer(label.get("entry")).value_or(0);
        variables_["state"]=std::to_string(expected_);
    }
    if(++visits_[path_]>1 && path_!=entering_)++loops_;
    entering_=path_;
}
// One instruction; true while it holds the script (phase_ says for what).
bool RouteStockHost::perform(const Instruction& s,Queue& q){
    if(variantEnter(s)){
        const auto object=approachObject(s);
        if(phase_==idle){waitUntil_=world_.frame()+48;return runNow(q,approach(object,s.flag("enter",true)),arriving);}
        if(phase_==arriving){
            if(!active(object)){note("approach: neither "+object+" nor its variant is placed");next();return false;}
            if(!atObject(object)){
                if(world_.frame()<waitUntil_)return true;
                waitUntil_=world_.frame()+48;
                return runNow(q,approach(object,s.flag("enter",true)),arriving);
            }
            return runNow(q,make(s.children[0],actorId()),entering);
        }
        next();
        return false;
    }
    if(phase_==waiting){
        if(world_.frame()<waitUntil_)return true;
        next();
        return false;
    }
    if(s.has("ifvar") && s.op!="goto"){next();return false;}
    if(s.op=="label")enterLabel(cursor_);
    else if(s.op=="goto"){
        if(s.has("ifvar")){
            const auto i=variables_.find(s.get("ifvar"));
            const auto left=i==variables_.end()?std::string("0"):i->second,right=value(s.get("equals"));
            const auto& op=s.get("compare");
            bool yes=left==right;
            if(op=="ne")yes=!yes;
            else if(!op.empty() && op!="eq"){
                const auto a=integer(left),b=integer(right);
                yes=a && b && (op=="lt"?*a<*b:op=="le"?*a<=*b:op=="gt"?*a>*b:*a>=*b);
            }
            if(!yes){next();return false;}
        }
        auto name=value(s.get("label"));
        auto found=program_.labels.find(name);
        if(s.get("label")[0]=='$'){
            // A stored state number names the path that carries it.
            const auto i=std::find_if(program_.code.begin(),program_.code.end(),[&](const auto& c){
                return c.op=="label" && c.has("entry") && c.get("entry")==name;
            });
            if(i!=program_.code.end())found=program_.labels.find(i->get("name"));
        }
        if(found==program_.labels.end()){note("the route has no path "+name);next();return false;}
        const auto& destination=program_.code[found->second];
        if(destination.has("entry")){
            // Read both operands before `state` itself moves on.
            const auto checkpoint=s.has("checkpoint")?value(s.get("checkpoint")):std::to_string(number("checkpoint"));
            const auto resume=s.has("resume")?value(s.get("resume")):std::to_string(number("resume_state"));
            variables_["checkpoint"]=checkpoint;
            variables_["resume_state"]=resume;
            variables_["state"]=destination.get("entry");
            expected_=integer(destination.get("entry")).value_or(0);
        }
        cursor_=found->second;
        return false;
    } else if(s.op=="set")variables_[s.get("variable")]=value(s.get("value"));
    else if(s.op=="add"){
        const auto sum=number(s.get("variable"))+integer(s.get("value")).value_or(0);
        variables_[s.get("variable")]=std::to_string(std::clamp(sum,-1000000,1000000));
    } else if(s.op=="select"){
        const auto object=value(s.get("object"));
        variables_[s.get("variable")]=chosen_[object]=active(object)?object:value(s.get("alternative"));
    }
    else if(s.op=="select_pet")variables_[s.get("variable")]=findPet(value(s.get("room")));
    else if(s.op=="test")test(s);
    else if(s.op=="inventory")contents_[value(s.get("actor"))][value(s.get("object"))]+=integer(s.get("value")).value_or(0);
    else if(s.op=="wait"){
        phase_=waiting;
        waitUntil_=world_.frame()+static_cast<std::uint32_t>(std::max(0,integer(s.get("time")).value_or(0)));
        return true;
    } else if(s.op=="complete"){finished_=true;return true;}
    else if(s.op=="event" && s.get("type")!="prank-start" && s.get("type")!="sick"){
        const auto& type=s.get("type");
        if(type=="finish")scorer().markResultDirty();
        if(type=="camera" && lesson_.looks.size()==1){ // 0x459b10 follows only the first alarm
            lesson_.looks.push_back({});
        }
        if(type=="notification")world_.scripts().send_behavior(wide(value(s.get("name"))),wide(value(s.get("source"))),
                                                              wide(value(s.get("target"))));
    } else if(s.op=="react" || s.op=="sequence"){
        auto executor=actorId();
        if(s.op=="sequence" && !s.get("actor").empty()){
            const auto* other=records_.find(value(s.get("actor")));
            if(!other){next();return false;}
            executor=other->id;
        }
        std::vector<Job> jobs;
        for(const auto& child:s.children)jobs.push_back(make(child,executor));
        if(s.op=="sequence"){
            auto job=sequence(std::move(jobs),s.flag("option"));
            if(executor==actorId())collect(std::move(job));
            else if(const auto actor=world_.find_actor(executor))actor->jobs.push(std::move(job));
        } else {
            if(!s.get("action").empty()){
                const auto about=value(s.get("target").empty()?s.get("source"):s.get("target"));
                jobs.push_back(use(actorId(),about.empty()?std::string(neighbor):about,value(s.get("action"))));
            }
            collect(react(value(s.get("object")),integer(s.get("anger")).value_or(0),
                          integer(s.get("mode")).value_or(0),std::move(jobs)));
        }
    } else if((s.op=="activity" || s.op=="speed") && !s.flag("deferred")){
        // Undeferred writes happen now, not in the actor's queue.
        if(s.op=="activity")topic_=value(s.get("name"));
        else {
            const auto mode=integer(s.get("value")).value_or(0);
            if(!actor_.setNativeMotionMode(static_cast<std::uint32_t>(mode)))note("no walking speeds for mode "+std::to_string(mode));
        }
    } else if(const auto* def=s.op=="place" || s.op=="object_state"?objects_.object(value(s.get("object"))):nullptr;
              def && def->kind==nfh84::assets::DefKind::actor){
        // 0x46d6a0 puts the football down at once: it has a queue of its own
        // and flies in while the neighbor still plays.
        const auto object=value(s.get("object"));
        if(s.op=="place")(void)place(object,value(s.get("room")),s.flag("activate",true)?1:0);
        else setPose(object,wide(value(s.get("value"))));
    } else if(s.op=="move" && s.get("object").empty())note("step 'move' to a point is not supported by the rebuild yet");
    else collect(make(s,actorId()));
    next();
    return false;
}
jt::Step RouteStockHost::step(Queue& q,Host&){
    if(finished_)return jt::Step::running;
    if(fresh_ || number("state")!=expected_){
        const auto entry=number("state");
        if(fresh_)cursor_=program_.labels.at(program_.start);
        else for(std::size_t i=0;i<program_.code.size();++i)
            if(program_.code[i].op=="label" && program_.code[i].has("entry") && integer(program_.code[i].get("entry"))==entry){cursor_=i;break;}
        fresh_=false;
        expected_=entry;
        phase_=idle;
        batch_.clear();
        const auto resume=variables_.find("resume_state");
        variables_["activity_origin"]=resume==variables_.end()?std::to_string(entry):resume->second;
    }
    if(phase_==flushed){phase_=resume_;resume_=0;}
    // Bound control-only loops, so an authored goto cannot freeze a frame.
    for(unsigned budget=0;budget<128;++budget){
        if(cursor_>=program_.code.size()){
            if(flush(q))return jt::Step::running;
            if(!program_.loop){finished_=true;return jt::Step::running;}
            cursor_=0;
        }
        const auto& s=program_.code[cursor_];
        if(phase_==idle && needsCompletedJobs(s) && flush(q))return jt::Step::running;
        if(perform(s,q))return jt::Step::running;
        if(cursor_<program_.code.size() && program_.code[cursor_].has("boundary") && phase_==idle && &program_.code[cursor_]!=&s){
            (void)flush(q);
            return jt::Step::running;
        }
    }
    (void)flush(q);
    return jt::Step::running;
}

// -------------------------------------------------------- neighbor events

std::optional<int> RouteStockHost::pathState(std::string_view path) const {
    const auto i=program_.labels.find(path);
    return i==program_.labels.end()?std::nullopt:integer(program_.code[i->second].get("entry"));
}
std::string RouteStockHost::roomOf(const std::string& about,std::uint32_t flags) const {
    if(flags&0x100u)return about;
    if(about=="woody")return woody_?woody_().room.value_or(std::string{}):std::string{};
    const auto* r=records_.find(about);
    return r?r->room.value_or(std::string{}):std::string{};
}
// 0x447d90: every job above the script must allow it. The mover adds its own
// condition, because a neighbor between two doors owns their reservation.
bool RouteStockHost::interrupt(){
    const auto actor=world_.find_actor(actorId());
    const auto script=script_.lock();
    if(!actor || !script || !actor->jobs.contains(script))return false;
    auto& q=actor->jobs;
    const auto above=q.size()-1;
    if(!q.has_interruptible_prefix(script,above))return false;
    const auto leaf=walkLeaf_.lock();
    if(leaf && q.contains(leaf) && (q.head()!=leaf || !actor_.interruptLocalWalk(leaf)))return false;
    return q.discard_interruptible_prefix(script,above);
}
void RouteStockHost::jump(int state,int checkpoint,std::string resume){
    variables_["state"]=std::to_string(state);
    variables_["checkpoint"]=std::to_string(checkpoint);
    variables_["resume_state"]=std::move(resume);
    expected_=state-1; // always re-enter, even the path that was interrupted
}
bool RouteStockHost::neighborEvent(const std::string& message,const std::string& about,std::uint32_t flags){
    const auto actor=world_.find_actor(actorId());
    if(!actor || finished_)return true;
    const auto state=number("state");
    const auto push=[&](std::vector<Job> jobs){actor->jobs.push(sequence(std::move(jobs)));};
    const auto resume=std::to_string(number("resume_state"));
    const auto errand=[&](std::string_view path,int before){
        const auto entry=pathState(path);
        const auto room=roomOf(about,flags);
        // Already on the way there: the native acceptor drops the message.
        if(!entry || room.empty() || (state>=*entry-before && state<=*entry+(message=="dirtycarpet"?3:2)))return true;
        if(!interrupt())return false;
        variables_["noise_target"]=variables_["stored_room"]=room;
        jump(*entry,*entry,resume);
        return true;
    };
    const auto sleeping=pathState("sleep_in_bed");
    if(message=="alarm"){
        if(sleeping && (state==*sleeping || state==*sleeping+1))return true;
        const auto before=variables_["state"];
        const bool done=errand("run_to_noise_source",0);
        if(levelId_=="tutorial_3" && lesson_.looks.empty() && variables_["state"]!=before)
            lesson_.looks.push_back({Lesson::Look::neighbor,true});
        return done;
    }
    if(message=="dirtycarpet"){
        if(const auto noise=pathState("run_to_noise_source");noise && state>=*noise && state<=*noise+2)return true;
        return errand("search_for_vacuum",0);
    }
    if(message=="phone")return errand("answer_ringing_phone",3);
    if(message=="wakeup"){
        if(!sleeping || (state!=*sleeping && state!=*sleeping+1))return true;
        if(!interrupt())return false;
        push({leave({}),replaceJob("bed/bed_sleep","bed/bed",2)});
        jump(10,10,"10");
        return true;
    }
    if(message=="start" && levelId_.rfind("tutorial_",0)==0){
        const auto go=pathState("started");
        if(!go || !interrupt())return !go;
        jump(*go,*go,std::to_string(*go));
        return true;
    }
    static const std::set<std::string_view> traps{"mum_smeared","dirty_microwave","soap_on_floor","stuffed_toilet",
        "banana_on_floor","electrotrap","marbles","ironing","skate"};
    if(!traps.count(message)){note("behavior '"+message+"' is not supported by the rebuild yet");return true;}
    if(!active(about))return true;
    if(used_ || !interrupt())return false;
    const auto facing=motionClass()==1;
    std::vector<Job> jobs{prelude()};
    const auto self=[&](const char* key){return use(actorId(),std::string(neighbor),key);};
    const auto base=bases_.find(about);
    const auto say=[&](const char* line){return effect([this,line](Host&){lesson_.text=line;});};
    if(message=="skate"){
        jobs.push_back(effect([this,about](Host&){(void)remove(about);(void)actor_.setNativeMotionMode(5);}));
        jobs.push_back(effect([](Host& h){h.send_behavior(u"wakeup",u"dog",u"neighbor");}));
        jobs.push_back(approach("kit/window",false,{use(actorId(),"kit/window","fallout")}));
        jobs.push_back(std::make_shared<jt::TimedWaitJob>(12,jt::JobTraits{0,2}));
        jobs.push_back(effect([this](Host& h){
            const auto door=target("fro/outside");
            const auto contact=door?actor_.liveContact(*door):std::nullopt;
            if(!contact || !actor_.relocate(contact->room,contact->contact))note("skate: no way back from the window");
            (void)actor_.setNativeMotionMode(2);
            jt::play_animation_if_changed(h,actorId(),u"ms3",0);
        }));
        jobs.push_back(react(about,0,2));
        jobs.push_back(walk("anc"));
        jobs.push_back(effect([this](Host&){(void)actor_.setNativeMotionMode(0);}));
        jobs.push_back(self("wheeze"));
        jobs.push_back(self("shout2"));
        jobs.push_back(effect([this](Host&){scorer().markResultDirty();}));
        push(std::move(jobs));
        jump(number("resume_state"),number("resume_state"),resume);
        return true;
    }
    if(message=="soap_on_floor" || message=="banana_on_floor" || message=="marbles"){
        // tricks.xml scores the marbles once for the whole house, not per room.
        std::vector<Job> fall{self(facing?"slip1":"slip3")};
        if(levelId_=="tutorial_3" && message=="marbles"){
            jobs.push_back(say("tut_laugh"));
            fall.push_back(say(""));
        }
        jobs.push_back(react(message=="marbles"?message:about,0,0,std::move(fall)));
        if(definition(about,"clean",neighbor))jobs.push_back(use(actorId(),about,"clean"));
        jobs.push_back(effect([this,about](Host&){(void)remove(about);}));
    } else if(message=="electrotrap"){
        jobs.push_back(react(about,0,0,{self("electroshock")}));
        repair(jobs,about,base==bases_.end()?std::string{}:base->second);
    } else {
        if(!atObject(about)){
            jobs.push_back(align(about));
            jobs.push_back(self(facing?"doubletake1":"doubletake3"));
        }
        if(levelId_=="tutorial_2")jobs.push_back(say("tut_laugh1"));
        jobs.push_back(react(about,0,0));
        repair(jobs,about,base==bases_.end()?std::string{}:base->second);
    }
    push(std::move(jobs));
    jump(number("checkpoint"),number("checkpoint"),resume);
    return true;
}

// ------------------------------------------------------------ Woody's side

RouteStockHost::Items RouteStockHost::contents(std::string_view owner) const {
    const auto i=contents_.find(owner);
    return i==contents_.end()?Items{}:i->second;
}
std::int32_t RouteStockHost::held(std::string_view item) const {
    const auto all=contents("woody");
    const auto i=all.find(item);
    return i==all.end()?0:i->second;
}
bool RouteStockHost::isContainer(std::string_view name) const {
    const auto* def=objects_.object(name);
    return def && active(name) && std::find(def->flags.begin(),def->flags.end(),"container")!=def->flags.end();
}
void RouteStockHost::takeAll(std::string_view container){
    // 0x47ef50 takes one of every item that is still inside.
    const auto box=contents_.find(container);
    if(box==contents_.end())return;
    for(auto& [item,count]:box->second)if(count>0){
        --count;
        ++contents_["woody"][item];
    }
}
void RouteStockHost::setPose(std::string_view object,const Name& pose){
    const auto* r=records_.find(object);
    if(!r)return;
    records_.setPose(r->id,pose);
    if(visuals_)visuals_({wide(object),pose,0}); // the picture follows the record
}
std::optional<b84::motion::StaticReach> RouteStockHost::reach(std::string_view object,std::string_view actor) const {
    const auto* r=records_.find(object);
    const auto* index=&objects_;
    if(!index->object(object))return std::nullopt;
    if(!r || !r->active || !r->room)return b84::motion::StaticReach{};
    nfh84::config::Layout only;
    for(const auto& room:layout_.rooms)if(room.name==*r->room){
        only.rooms.push_back(room);
        auto& places=only.rooms.back().placements;
        const auto at=r->point.value_or(b84::routing::Point{});
        const auto kind=index->object(object)->kind;
        using Kind=nfh84::config::Placement::Kind;
        places.clear();
        places.push_back({kind==nfh84::assets::DefKind::door?Kind::door:kind==nfh84::assets::DefKind::actor?Kind::actor:Kind::object,
                          std::string(object),0,nfh84::config::Point{at.x,at.y},std::string("ms")});
    }
    return b84::motion::resolveAuthoredApproach(only,*index,object,actor);
}
const RouteStockHost::Recipe* RouteStockHost::directRecipe(std::string_view item) const noexcept {
    if(std::find(singleUse_.begin(),singleUse_.end(),item)==singleUse_.end())return nullptr;
    for(const auto& r:recipes_)if(r.item==item)return &r;
    return nullptr;
}
bool RouteStockHost::canInstall(const Recipe& r,std::string_view room) const {
    const auto* product=records_.find(r.product);
    if(!r.item.empty() && held(r.item)<=0)return false;
    if(!r.call.empty())return true;
    if(r.floor){
        // A trap made for the inventory (a filled bottle) has no record.
        return r.target==room && product && !product->active;
    }
    const auto* base=records_.find(r.target);
    return base && base->active && base->room==std::string(room) && used_!=r.target &&
           (product?!product->active || r.product==r.target:std::binary_search(items_.begin(),items_.end(),r.product));
}
bool RouteStockHost::install(const Recipe& r,std::string_view room,std::optional<b84::routing::Point> floor){
    if(!canInstall(r,room) || (r.floor && !floor))return false;
    if(!r.call.empty())return true; // the action's own behavior did the work
    const auto* product=records_.find(r.product);
    const auto spend=[&]{
        for(const auto& item:r.spent)if(auto& left=contents_["woody"][item];left>0)--left;
    };
    if(!product){
        spend();
        ++contents_["woody"][r.product];
        return true;
    }
    if(r.floor){
        if(!records_.place(product->id,product->incarnation,room,r.layer,floor))return false;
    } else {
        const auto* base=records_.find(r.target);
        // 0x44b41f puts a used item's product at (0,0); a bare use keeps the place.
        const auto point=r.item.empty()?*base->point:b84::routing::Point{0,0};
        const auto uses=[&](const std::string& name){return std::find(r.consumed.begin(),r.consumed.end(),name)!=r.consumed.end();};
        if(r.product==r.target){
            // Taken away and put back: only its pose starts again.
            for(const auto& extra:r.consumed)if(extra!=r.target)(void)remove(extra);
        } else if(!uses(r.target)){
            if(!records_.place(product->id,product->incarnation,room,r.layer,point))return false;
            for(const auto& extra:r.consumed)(void)remove(extra);
        } else {
            if(!records_.replace(base->id,base->incarnation,product->id,product->incarnation,point,r.layer,wide(r.pose)))return false;
            for(const auto& extra:r.consumed)if(extra!=r.target)(void)remove(extra);
        }
    }
    setPose(r.product,wide(r.pose));
    syncDoor(r.target);
    syncDoor(r.product);
    spend();
    return true;
}
}

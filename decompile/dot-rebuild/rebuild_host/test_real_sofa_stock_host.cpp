#include "sofa_stock_host.hpp"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>

using namespace nfh::rebuild;
namespace jt=door_timing;
using nfh::b84::rebuild::GateObject;
using nfh::b84::rebuild::RoomId;
#define CHECK(expr) do { \
    if (!(expr)) { std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
                  std::exit(EXIT_FAILURE); } \
} while (false)

struct Bridge final:shtick::TickHost {
    explicit Bridge(SofaStockHost& host):host(host){}
    SofaStockHost& host;
    unsigned frame=0;
    std::vector<std::tuple<unsigned,jt::Name,jt::Name>> animations{};
    jt::Name name(jt::EntityId id)const override{return host.name(id);}
    jt::Name animation(jt::EntityId id)const override{return host.animation(id);}
    void set_animation(jt::EntityId id,const jt::Name& key)override{host.setAnimation(id,key);}
    void emit_animation(const jt::AnimationActivation& a)override{animations.emplace_back(frame,a.object,a.animation);}
    std::optional<GateObject> find_object(const jt::Name& key)const override {
        for(const auto& record:host.drawRecords())if(PeepSceneRecords::toName(record.name)==key)
            return GateObject{record.id,record.room?find_room(PeepSceneRecords::toName(*record.room)):std::nullopt,
                              record.active?32u:0u,record.point?record.point->x:0};
        return {};
    }
    std::optional<RoomId> find_room(const jt::Name& k)const override{
        const auto& rooms=host.profile().layout.rooms;
        for(std::size_t i=0;i<rooms.size();++i)
            if(PeepSceneRecords::toName(rooms[i].name)==k)return static_cast<RoomId>(i+1);
        return {};
    }
    std::int32_t hotspot_x(const GateObject& o,const jt::Name&)const override{return o.x;}
    jt::Point progress_anchor(jt::EntityId)const override{return {0,0};}
    void emit_progress(const jt::ProgressUpdate&)override{}
    bool route_behavior(shtick::WorldTick&,jt::EntityId,const jt::Name&,const jt::Name&,std::uint32_t)override{return false;}
    unsigned first(std::u16string object,std::u16string animation)const{
        for(const auto& [f,o,a]:animations)if(o==jt::Name{object} && a==jt::Name{animation})return f;
        return 0;
    }
    void advance(shtick::WorldTick& world){
        ++frame;
        CHECK(world.advance(*this)==shtick::TickResult::advanced);
        const auto obs=host.observation();
        if(obs.status==shs::RuntimeStatus::blocked){
            std::cerr<<"Sofa state "<<obs.state.state<<" blocked at frame "<<frame<<": "<<obs.fault
                     <<" room="<<obs.actor.room.value_or("(none)")<<" "<<obs.actor.position.x<<","<<obs.actor.position.y<<'\n';
        }
        CHECK(obs.status!=shs::RuntimeStatus::blocked);
    }
};
int main(int argc,char** argv){
    if(argc!=2)return 2;
    HostSession s{std::filesystem::path(argv[1])};
    CHECK(s.openStage("level_sofa")==OpenStage::opened);
    {
        auto doors=LiveDoors::load(s.active()->layout);
        CHECK(doors);
        shtick::WorldTick world;
        auto host=SofaStockHost::bind(s,*doors,world);
        CHECK(host);
        Bridge h(*host);
        auto actor=host->schedule();
        CHECK(actor && !host->schedule());
        world.append_actor(actor);
        world.mark_level_ready(h);
        for(unsigned i=0;i<1100 && host->observation().state.intactVisits<2;++i)h.advance(world);
        CHECK(host->observation().state.intactVisits==2 && host->observation().points==0);
        CHECK(h.first(u"lir/sofa",u"neighbor_enter") && h.first(u"lir/sofa",u"neighbor_sit_beer"));
        CHECK(h.first(u"neighbor",u"take") && h.first(u"lir/sofa",u"neighbor_leave"));
        std::cout<<"SOFA_STOCK_NORMAL_OK frame="<<h.frame<<'\n';
    }
    {
        auto doors=LiveDoors::load(s.active()->layout);
        CHECK(doors);
        shtick::WorldTick world;
        std::vector<std::pair<std::optional<std::uint32_t>,std::string>> sounds;
        auto host=SofaStockHost::bind(s,*doors,world,[&](auto n,auto a){sounds.emplace_back(n,a);});
        CHECK(host);
        auto broken=host->profile().recipes[0];
        auto bad=broken;
        ++bad.duration;
        CHECK(!host->canInstall(bad,"lir") && !host->canInstall(broken,"kit"));
        CHECK(host->install(broken,"lir") && !host->canInstall(broken,"lir"));
        CHECK(host->observation().points==0 && sounds.empty());
        const auto gen=host->generation("lir/sofa");
        Bridge h(*host);
        auto actor=host->schedule();
        world.append_actor(actor);
        world.mark_level_ready(h);
        unsigned scoredAt=0,dirtyAt=0;
        for(unsigned i=0;i<650 && host->generation("lir/sofa")==gen;++i){
            h.advance(world);
            if(!scoredAt && host->observation().points)scoredAt=h.frame;
            if(!dirtyAt && host->observation().dirty)dirtyAt=h.frame;
        }
        const auto o=host->observation();
        CHECK(o.points==25 && o.count==1 && o.dirty && o.presentationPreludes>=1);
        CHECK(sounds.size()==2 && sounds[0].first==3 && sounds[1].second=="music/jingle_joke.mp3");
        CHECK(host->generation("lir/sofa")==gen+1);
        CHECK(host->object("lir/sofa")->active && !host->object("lir/sofa_broken")->active);
        const auto fall=h.first(u"lir/sofa_broken",u"neighbor_fall");
        const auto repair=h.first(u"neighbor",u"use_low");
        CHECK(scoredAt && fall>scoredAt && dirtyAt>fall && repair>=dirtyAt && h.frame>repair);
        CHECK(h.frame-scoredAt>=125 && !h.first(u"neighbor",u"shout0"));
        std::cout<<"SOFA_STOCK_BROKEN_OK score="<<o.points<<" points_frame="<<scoredAt
                 <<" dirty_frame="<<dirtyAt<<" restore_frame="<<h.frame<<'\n';
        for(unsigned i=0;i<60 && host->observation().state.intactVisits==0;++i)h.advance(world);
        CHECK(host->observation().state.intactVisits==1);
    }
    {
        auto doors=LiveDoors::load(s.active()->layout);
        CHECK(doors);
        shtick::WorldTick world;
        auto host=SofaStockHost::bind(s,*doors,world);
        CHECK(host);
        CHECK(host->install(host->profile().recipes[4],"lir"));
        CHECK(host->observation().points==0);
        Bridge h(*host);
        world.append_actor(host->schedule());
        world.mark_level_ready(h);
        bool ran=false;
        for(unsigned i=0;i<1000 && !host->object("lir/tv")->active;++i){
            h.advance(world);
            ran=ran || host->observation().actor.mode==nfh::b84::motion::MoveMode::mr;
        }
        CHECK(ran && host->object("lir/tv")->active && !host->object("lir/twistedantenna")->active);
        CHECK(host->observation().points==15 && host->observation().count==1 && host->observation().dirty);
        const auto discover=h.first(u"neighbor",u"discover3");
        const auto shout=h.first(u"neighbor",u"shout0");
        const auto repair=h.first(u"neighbor",u"use_mid");
        CHECK(discover>0 && shout>discover && repair>shout && h.frame>repair);
        std::cout<<"SOFA_STOCK_TV_OK score=15 discover="<<discover<<" shout="<<shout
                 <<" restore_frame="<<h.frame<<'\n';
    }
    {
        auto doors=LiveDoors::load(s.active()->layout);
        CHECK(doors);
        shtick::WorldTick world;
        auto host=SofaStockHost::bind(s,*doors,world);
        CHECK(host);
        host->setPaperCountReader([]{return 0;});
        CHECK(host->install(host->profile().recipes[2],"kit"));
        CHECK(host->install(host->profile().recipes[3],"toi"));
        CHECK(host->observation().points==0);
        Bridge h(*host);
        world.append_actor(host->schedule());
        world.mark_level_ready(h);
        bool ran=false;
        for(unsigned i=0;i<1500 && !host->object("toi/toilet")->active;++i){
            h.advance(world);
            ran=ran || host->observation().actor.mode==nfh::b84::motion::MoveMode::mrwc;
        }
        CHECK(ran && host->object("toi/toilet")->active && !host->object("toi/toiletstuffed")->active);
        CHECK(host->observation().points>=38 && host->observation().count==3 && host->observation().dirty);
        CHECK(h.first(u"neighbor",u"spit") && h.first(u"toi/toiletstuffed",u"neighbor_shit"));
        std::cout<<"SOFA_STOCK_LAX_TOILET_OK score="<<host->observation().points
                 <<" count="<<host->observation().count<<" frame="<<h.frame<<'\n';
    }
}

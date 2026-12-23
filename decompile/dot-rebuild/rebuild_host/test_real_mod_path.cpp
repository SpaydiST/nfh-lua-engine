#include "world_pointer.hpp"
#include <cassert>
#include <fstream>
#include <iostream>
#include <set>

#ifdef NDEBUG
#error This test needs enabled assertions.
#endif

// The player's own route for level_peep, read from the real modloader.bnd.
namespace {
using namespace nfh::rebuild;
namespace fs=std::filesystem;
std::string bytes(const nfh::bnd::Bytes& b){return {b.begin(),b.end()};}

void walks(const fs::path& data){
    RunSession s(data,true);
    assert(s.openStage("level_peep")==OpenStage::opened);
    const auto* cast=s.modCast();
    assert(cast && cast->actors.size()==1);
    const auto& actor=*cast->actors[0];
    for(const auto& note:cast->notes)std::cerr<<"NOTE "<<note<<'\n';
    auto media=HostMedia::bind(s,data);
    assert(media && media->hasGraphicsArchive() && media->synchronize(nfh::b84::scene_render::Alpha::straight));
    const auto ids=s.drawRecords();
    assert(std::count_if(ids.begin(),ids.end(),[](const auto& r){return r.name=="neighbor2";})==1);
    // guard has a route in the file, but the level does not place him.
    assert(cast->notes.size()==1 && cast->notes[0].rfind("guard:",0)==0);
    assert(actor.name()=="neighbor2" && actor.routed() && actor.room()=="ancy");
    assert((actor.position()==nfh::b84::routing::Point{500,420}) && actor.animation()=="ms2");
    unsigned ark=0,bangs=0,frames=0,bangFrames=0;
    std::string before=actor.animation();
    std::set<std::string> hammer;
    bool moved=false;
    std::vector<std::uint8_t> pixels(512u*512u*4u,24);
    const nfh::b84::scene_render::PlaybackDraw view{true,{0,0},{512,512},
        {pixels.data(),pixels.size(),0,512*4},{0,0,512,512}};
    for(;frames<1500 && bangs<3;++frames){
        s.advanceScene();
        const auto p=actor.position();
        // mg3 speed 8 without a start pose: also pinned by test_peep_neighbor2.
        if(!moved && !(p==nfh::b84::routing::Point{500,420})){
            moved=true;
            assert((p==nfh::b84::routing::Point{492,420}));
        }
        assert(media->synchronize(nfh::b84::scene_render::Alpha::straight));
        const auto pass=media->draw(view);
        assert(pass);
        for(const auto& f:pass->frames)if(f.instance=="neighbor2"){
            assert(!f.member.empty()); // never a missing sprite
            if(actor.animation()=="stuk")hammer.insert(f.member);
        }
        assert(p.x>=100 && p.x<=840 && actor.room()=="ancy");
        const auto rows=s.drawRecords();
        unsigned drawn=0;
        for(const auto& r:rows)if(r.name=="neighbor2"){
            ++drawn;
            assert(r.active && r.point==p && r.layer==4 && r.animation==PeepSceneRecords::toName(actor.animation()));
        }
        assert(drawn==1);
        // anc/ark (-518/-8)+(640/420); room4/stuk_point (118/-8)+(350/420).
        if(actor.animation()=="ms3" || actor.animation()=="ms1" || actor.animation()=="ms0" || actor.animation()=="ms2")
            ark+=p==nfh::b84::routing::Point{122,412} && before!=actor.animation();
        if(actor.animation()=="stuk"){assert((p==nfh::b84::routing::Point{468,412}));++bangFrames;}
        bangs+=before=="stuk" && actor.animation()!="stuk";
        before=actor.animation();
    }
    std::cout<<"frames="<<frames<<" ark="<<ark<<" bangs="<<bangs<<" stukTicks="<<bangFrames<<'\n';
    for(const auto& m:hammer)std::cout<<m<<'\n';
    assert(hammer.size()==4); // N_hammer_001..004: the clip advances on screen
    assert(bangs==3 && ark>=3 && bangFrames%3==0);
    assert(s.stockNeighbor() && !s.terminalReport());
    // Reopening rebuilds the actor from the level, not from his last place.
    assert(s.openStage("level_peep")==OpenStage::opened);
    assert((s.modCast()->actors[0]->position()==nfh::b84::routing::Point{500,420}));
    assert(s.openStage("level_mail")==OpenStage::opened && !s.modCast());
}
// He is clickable exactly like the stock Neighbor and hides nothing else.
void clicks(const fs::path& data){
    using Status=HostMedia::WorldTarget::Status;
    const auto result=[&](const std::string& who){
        RunSession s(data,true);
        assert(s.openStage("level_peep")==OpenStage::opened);
        const auto media=HostMedia::bind(s,data);
        assert(media);
        for(int i=0;i<33;++i)s.advanceScene();
        assert(media->synchronize(nfh::b84::scene_render::Alpha::straight));
        for(int y=1;y<736;y+=6)for(int x=1;x<3526;x+=6){
            const auto hit=media->worldPointerTarget({x,y});
            if(hit.status!=Status::object || hit.object!=who)continue;
            const auto sent=dispatchWorldPointer(s,*media,{x,y});
            for(int i=0;i<50;++i)s.advanceScene();
            return static_cast<int>(sent.result);
        }
        return -1; // never the top hit
    };
    const int stock=result("neighbor"),mod=result("neighbor2");
    std::cout<<"click neighbor="<<stock<<" neighbor2="<<mod<<'\n';
    assert(stock==mod);
    assert(result("anc/ark")==static_cast<int>(DiagnosticPointerResult::action));
}
void refuses(const fs::path& data){
    using namespace nfh84::assets;
    // Loader.dll 0x10009bf0: a definition inside another one is its own.
    const auto nested=parseObjectsXml("<object name='a' gfx='a'><object name='b' gfx='b'><hotspot name='w' offset='1/2'/></object></object>");
    assert(nested.object("a")->hotspots.empty() && nested.object("b")->hotspots.size()==1);
    bool refused=false;
    try {parseObjectsXml("<object name='a'><object name='b'/><flag name='container'/></object>");}
    catch(const std::exception&){refused=true;}
    assert(refused);
    const HostSession session(data);
    const auto& a=session.levelData();
    const auto xml=[&](const char* p){return bytes(a.read(p));};
    const auto layout=nfh84::config::parseLayout(xml("level_peep/level.xml"));
    const auto generic=parseObjectsXml(xml("generic/objects.xml")),local=parseObjectsXml(xml("level_peep/objects.xml"));
    const auto ga=parseAnimsXml(xml("generic/anims.xml")),la=parseAnimsXml(xml("level_peep/anims.xml"));
    const auto bind=[&](const std::string& json){
        return modpath::bindCast("level_peep",json,{layout,generic,local,ga,la},nullptr,900);
    };
    const auto one=[](const std::string& steps,const std::string& next="null"){
        return R"({"version":1,"level":"level_peep","actors":[{"actor":"neighbor2","paths":[{"name":"main","steps":[)"+
               steps+R"(],"next":)"+next+"}]}]}";
    };
    const auto good=bind(one(R"({"do":"step_to","object":"anc/ark"},{"do":"act","object":"self","anim":"surprise"})"));
    assert(good.notes.empty() && good.actors.size()==1 && good.actors[0]->routed());
    for(const auto& [json,want]:std::vector<std::pair<std::string,std::string>>{
        {"{","neighbor_path.json"},
        {R"({"level":"level_mail","actors":[]})","written for level_mail"},
        {one(R"({"do":"approach","object":"kit/binoculars","enter":false})"),"another room"},
        {one(R"({"do":"approach","object":"anc/ark"})"),"entering"},
        {one(R"({"do":"approach","object":"no/such","enter":false})"),"not placed"},
        {one(R"({"do":"use","object":"lir/sofa","action":"sit"})"),"only object"},
        {one(R"({"do":"use","object":"self","action":"no_such"})"),"no action"},
        {one(R"({"do":"react","object":"gey"})"),"step 'react'"},
        {one(R"({"do":"wait","time":3})"),"step 'wait'"},
        {one(R"({"do":"act","object":"self","anim":"stuk"})",R"("nowhere")"),"no path named nowhere"}}){
        const auto cast=bind(json);
        // Refused: he stays visible where the level put him, and says why.
        assert(cast.actors.size()==1 && !cast.actors[0]->routed() && cast.actors[0]->visible());
        assert(cast.notes.size()==1 && cast.notes[0].find(want)!=std::string::npos);
    }
}
void withoutMod(const fs::path& data){
    fs::create_directory("bare");
    fs::copy_file(data/"gamedata.bnd","bare/gamedata.bnd");
    {
        RunSession s("bare",true);
        assert(s.openStage("level_peep")==OpenStage::opened);
        assert(s.modCast() && s.modCast()->actors.empty() && s.modCast()->notes.empty());
    }
    {std::ofstream broken("bare/modloader.bnd",std::ios::binary);broken<<"not an archive";}
    RunSession s("bare",true);
    assert(s.openStage("level_peep")==OpenStage::opened);
    assert(s.modCast()->actors.empty() && s.modCast()->notes.size()==1);
}
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    walks(argv[1]);
    clicks(argv[1]);
    refuses(argv[1]);
    withoutMod(argv[1]);
    std::cout<<"MOD_PATH_OK\n";
}

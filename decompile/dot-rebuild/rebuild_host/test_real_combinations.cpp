// Every <combination> of the three playable episodes, tied to the test that
// plays it, plus the branches no winning route reaches: the paperless toilet
// of Sofa and the burnt cake of Mail.
#include "run_session.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>

#ifdef NDEBUG
#error Combination coverage requires enabled assertions.
#endif

namespace fs=std::filesystem;
using namespace nfh::rebuild;
using namespace nfh::b84::rebuild;
namespace {
std::string attribute(std::string_view row,std::string_view key){
    const auto at=row.find(" "+std::string(key)+"=\"");
    if(at==row.npos)return {};
    const auto from=at+key.size()+3;
    return std::string(row.substr(from,row.find('"',from)-from));
}
std::string uncommented(const RunSession& s,const std::string& path){
    const auto raw=s.data().levelData().read(path);
    std::string text(raw.begin(),raw.end());
    for(auto a=text.find("<!--");a!=text.npos;a=text.find("<!--"))text.erase(a,text.find("-->",a)+3-a);
    return text;
}
std::vector<std::string> rows(const std::string& xml,std::string_view tag){
    std::vector<std::string> out;
    for(auto a=xml.find("<"+std::string(tag)+" ");a!=xml.npos;a=xml.find("<"+std::string(tag)+" ",a+1))
        out.push_back(xml.substr(a,xml.find('>',a)-a+1));
    return out;
}
void census(const fs::path& data){
    RunSession s(data,true);
    struct Expected { std::vector<std::string> recipes; std::map<std::string,int> scored; };
    // gey and invsg carry trick="true" but have no <trick> row: they swap the
    // object and never score (peep_singleuse). The two wrong_soap rows are
    // refusals (world_pointer). neighbor2 of level_peep belongs to the
    // supplied build, not to a recipe.
    const std::map<std::string,Expected> all{
        {"level_peep",{{"lir/sofa_fartbag","kit/microwavedirty","lir/twistedantenna","gey","invsg","kit/binoculars_glue"},
            {{"kit/microwavedirty",16},{"lir/twistedantenna",20},{"kit/binoculars_glue",30},{"lir/sofa_fartbag",25}}}},
        {"level_mail",{{"anc/mum_smeared","kit/candlebox_boom","toi/toiletstuffed","kit/microwavedirty","toi/groundsoap",
             "kit/groundsoap","wrong_soap","wrong_soap","anc/mailbox_trap"},
            {{"anc/mum_smeared",10},{"kit/microwavedirty",10},{"toi/groundsoap",10},{"toi/toiletstuffed",10},
             {"kit/groundsoap",10},{"anc/mailbox_trap",20},{"kit/candlebox_boom",25}}}},
        {"level_sofa",{{"lir/sofa_broken","toi/toiletstuffed","kit/microwavedirty","kit/laxativebeer","lir/twistedantenna"},
            {{"kit/microwavedirty",10},{"toi/toiletstuffed",10},{"kit/laxativebeer",18},{"lir/sofa_broken",25},
             {"lir/twistedantenna",15},{"toiletpaper",10}}}}};
    for(const auto& [level,want]:all){
        std::vector<std::string> recipes;
        for(const auto& r:rows(uncommented(s,level+"/combine.xml"),"combination"))recipes.push_back(attribute(r,"name"));
        std::map<std::string,int> scored;
        for(const auto& r:rows(uncommented(s,level+"/tricks.xml"),"trick"))scored[attribute(r,"name")]=std::stoi(attribute(r,"quota1"));
        assert(recipes==want.recipes && scored==want.scored);
    }
    std::cout<<"COMBINATION_CENSUS_OK peep=6 mail=9 sofa=5 scored=4+7+6\n";
}
// Every trigger of the three episodes. The engine has two kinds (4407f0 object,
// 440890 noise); a behavior outside this list would have no accepting script.
void triggers(const fs::path& data){
    RunSession s(data,true);
    const std::map<std::string,std::vector<std::string>> all{
        {"generic",{"alarm noise=2 house always","wakeup noise=1 room always","wakeup noise=1 room always"}},
        {"level_peep",{"dirty_microwave kit/microwavedirty nearobj once","investigate invsg house always",
                       "anger gey house always","stuck kit/microwavedirty nearobj always"}},
        {"level_mail",{"mum_smeared anc/mum_smeared nearobj once","dirty_microwave kit/microwavedirty nearobj once",
                       "soap_on_floor toi/groundsoap nearobj once","soap_on_floor kit/groundsoap nearobj once",
                       "stuffed_toilet toi/toiletstuffed nearobj once"}},
        {"level_sofa",{"dirty_microwave kit/microwavedirty nearobj once"}}};
    for(const auto& [level,want]:all){
        const auto xml=uncommented(s,level+"/trigger.xml");
        const auto names=rows(xml,"behavior"),when=rows(xml,"trigger");
        assert(names.size()==when.size());
        std::vector<std::string> got;
        for(std::size_t i=0;i<names.size();++i){
            const auto noise=attribute(when[i],"noise"),object=attribute(when[i],"object");
            assert(noise.empty()!=object.empty());
            got.push_back(attribute(names[i],"name")+' '+(noise.empty()?object:"noise="+noise)+' '+
                          attribute(when[i],"position")+' '+attribute(when[i],"type"));
        }
        assert(got==want);
    }
    std::cout<<"TRIGGER_CENSUS_OK generic=3 peep=4 mail=5 sofa=1\n";
}
struct Player {
    RunSession s;
    Player(const fs::path& data,const char* level):s(data,true){
        assert(s.openStage(level)==OpenStage::opened);
        while(s.startupPending())s.advanceScene();
    }
    void drain(){
        const auto busy=[&]{return s.arkCommandPending()||s.doorCommandPending()||s.combineCommandPending()||s.hideCommandPending();};
        for(unsigned n=0;n<600&&busy();++n)s.advanceScene();
        assert(!busy()&&!s.terminalReport());
    }
    void until(unsigned frame){while(s.sceneFrame()<frame)s.advanceScene();assert(!s.terminalReport());}
    void hide(){assert(s.useNamedHideout());drain();}
    void room(std::string_view to){assert(s.routeToAdjacentRoom(to));drain();assert(s.actor()->room()==to);}
    void take(std::string_view from,std::string_view item){assert(s.useClassicContainer(from));drain();assert(s.heldItem(item)==1);}
    void combine(std::string_view base,std::string_view item){assert(s.combineNamed(base,item));drain();assert(!s.heldItem(item));}
    unsigned played(std::u16string_view object,std::u16string_view animation) const {
        for(const auto& a:s.activations())
            if(a.packet.object==object && a.packet.animation && *a.packet.animation==animation)return a.logicFrame;
        return 0;
    }
};
void toilet(const fs::path& data,bool paperTaken,bool stuffed){
    Player p(data,"level_sofa");
    p.room("toi");
    p.take("toi/firstaid","laxative");
    if(paperTaken)p.take("toi/paperbracket","toiletpaper");
    if(stuffed)p.combine("toi/toilet","toiletpaper");
    p.room("anc");
    p.until(390); // the first trip to the fridge is over
    p.room("kit");
    p.combine("kit/beer","laxative");
    p.room("anc");
    p.hide();
    // Beer 18, then +10 and a combo +3 for the empty roll, the same again for
    // the clogged bowl. The roll scores with or without the bowl.
    std::vector<std::pair<unsigned,int>> gained;
    std::vector<std::pair<unsigned,std::string>> topics{{0u,p.s.neighborTopic()}};
    for(int points=0;p.s.sceneFrame()<1500;){
        p.s.advanceScene();
        const auto npc=p.s.sofaNeighbor();
        assert(npc && npc->fault.empty() && !p.s.terminalReport());
        if(npc->points!=points)gained.emplace_back(p.s.sceneFrame(),npc->points-points);
        points=npc->points;
        if(p.s.neighborTopic()!=topics.back().second)topics.emplace_back(p.s.sceneFrame(),p.s.neighborTopic());
    }
    // The reaction posts its own icon (437f70) and the next plan step replaces
    // it. No empty icon anywhere: its timer is 0 and 47a690 never runs here.
    using Topics=std::vector<std::pair<unsigned,std::string>>;
    assert(topics==(stuffed?Topics{{0,"sofa"},{621,"beer"},{764,"sofa"},{963,"toilet"},{1151,"shout"},{1295,"beer"}}:
                    Topics{{0,"sofa"},{621,"beer"},{764,"sofa"},{963,"toilet"},{paperTaken?1147u:1135u,"beer"},{paperTaken?1360u:1348u,"sofa"}}));
    using Gains=std::vector<std::pair<unsigned,int>>;
    assert(gained==(stuffed?Gains{{934,18},{1126,13},{1149,13}}:paperTaken?Gains{{934,18},{1127,13}}:Gains{{934,18}}));
    assert(p.played(u"neighbor",u"spit")==944 && bool(p.played(u"neighbor",u"shout2_extra"))==stuffed);
    // An intact roll stays in the bracket; a taken one stays with Woody.
    assert(p.s.heldItem("toiletpaper")==(paperTaken&&!stuffed?1:0) && p.s.activeSofaObject("toi/toilet")==true);
    std::cout<<"SOFA_TOILET_OK paper="<<(paperTaken?"taken":"left")<<" stuffed="<<stuffed<<" count="<<gained.size()<<'\n';
}
void cake(const fs::path& data){
    Player p(data,"level_mail");
    p.take("anc/ark","boom");
    p.room("lir");
    p.until(585); // he has just left the kitchen for the mailbox
    p.room("kit");
    p.combine("kit/candlebox","boom");
    assert(p.s.sceneFrame()==654);
    p.room("lir");
    int awards=0;
    for(int points=0;p.s.sceneFrame()<1700;){
        p.s.advanceScene();
        const auto npc=p.s.mailNeighbor();
        assert(npc && npc->fault==mail::Fault::none && !p.s.terminalReport());
        if(npc->points!=points){++awards;assert(p.s.sceneFrame()==916 && npc->points==25);}
        points=npc->points;
    }
    assert(awards==1);
    // Whole cake, the charge, then the burnt cake for the rest of the episode.
    const unsigned order[]={p.played(u"kit/cake",u"candle"),p.played(u"kit/cake",u"candle_lit"),p.played(u"kit/cake",u"candle_boom"),
        p.played(u"kit/cake",u"boom"),p.played(u"kit/cake",u"dead"),p.played(u"kit/cake",u"dead_candle"),p.played(u"kit/cake",u"dead_candle_lit")};
    assert(order[0]==92 && order[4]==915 && order[5]==1269 && std::is_sorted(std::begin(order),std::end(order)));
    std::cout<<"MAIL_BURNT_CAKE_OK boom=916 dead=915 relit=1269, one award\n";
}
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    census(argv[1]);
    triggers(argv[1]);
    toilet(argv[1],false,false);
    toilet(argv[1],true,false);
    toilet(argv[1],true,true);
    cake(argv[1]);
}

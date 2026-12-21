#include "campaign_catalog.hpp"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

namespace {
std::string bytesOf(std::string_view xml){
    std::string s="\xff\xfe";
    for(char c:xml){s.push_back(c);s.push_back('\0');}
    return s;
}
}
int checkShowcase(const nfh::b84::rebuild::Catalog& catalog){
    using nfh::b84::rebuild::LevelState;
    using nfh::b84::rebuild::SetState;
    assert(catalog.sets.size()==4 && catalog.levels.size()==3);
    const auto& groups=catalog.sets;
    assert(groups[0].name=="tutorial" && groups[0].state==SetState::playable);
    assert(groups[1].name=="set01" && groups[1].state==SetState::playable && groups[1].nextset=="set02");
    assert(groups[2].name=="set02" && groups[2].state==SetState::locked && groups[2].nextset=="set03");
    assert(groups[3].name=="set03" && groups[3].state==SetState::locked && groups[3].nextset.empty());
    const auto& levels=catalog.levels;
    assert(levels[0].name=="level_peep" && levels[1].name=="level_sofa" && levels[2].name=="level_mail");
    for(const auto& l:levels){
        assert(l.set=="set01" && l.state==LevelState::playable);
        assert(l.reachable==4 && l.minquota==50 && l.time==3600 && l.score==0 && l.quota==0);
    }
    nfh::b84::rebuild::UserData data(catalog);
    assert(data.findSet("tutorial") && data.findSet("set02"));
    assert(data.findLevel("level_peep") && !data.findLevel("tutorial_1"));
    return 0;
}
int main(int argc,char** argv){
    constexpr auto shape=R"(<?xml version="1.0"?>
<leveldata>
   <set name="tutorial" state="playable"/>
   <set name="set01" nextset="set02" state="playable">
      <level name="level_peep" state="playable" reachable="4" minquota="50" time="3600"/>
      <level name="level_sofa" state="playable" reachable="4" minquota="50" time="3600"/>
      <level name="level_mail" state="playable" reachable="4" minquota="50" time="3600"/>
   </set>
   <set name="set02" nextset="set03" state="locked"/>
   <set name="set03" state="locked"/>
</leveldata>)";
    checkShowcase(nfh::rebuild::readCampaignCatalog(bytesOf(shape)));
    for(const std::string_view malformed : {
        R"(<leveldata><set name="a" state="playable" nextset="absent"><level name="p" state="playable" reachable="1" minquota="1" time="1"/></set></leveldata>)",
        R"(<leveldata><set name="a" state="playable"><level name="p" state="playable" reachable="1" minquota="1" time="1"/></set><set name="a" state="locked"/></leveldata>)",
        R"(<leveldata><set name="a" state="playable"><level name="p" state="playable" reachable="1" minquota="1" time="1"/></set><set name="b" state="locked"><level name="p" state="locked" reachable="1" minquota="1" time="1"/></set></leveldata>)",
        R"(<leveldata><set name="a" state="playable"><level name="p" state="playable" reachable="2147483648" minquota="1" time="1"/></set></leveldata>)"
    }){
        bool rejected=false;
        try { (void)nfh::rebuild::readCampaignCatalog(malformed); }
        catch(const std::runtime_error&) { rejected=true; }
        assert(rejected);
    }
    if(argc==2){
        std::ifstream in(std::filesystem::path(argv[1]),std::ios::binary);
        if(!in)return 2;
        const std::string raw{std::istreambuf_iterator<char>(in),std::istreambuf_iterator<char>()};
        checkShowcase(nfh::rebuild::readCampaignCatalog(raw));
    } else if(argc!=1) return 2;
    std::cout<<"CATALOG_OK groups=4 levels=3 (Peep/Sofa/Mail)\n";
    return 0;
}

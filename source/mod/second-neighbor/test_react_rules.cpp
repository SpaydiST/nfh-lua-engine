#include <cstdlib>
#include <iostream>
#include <random>
#include "ReactRules.h"
#include "NeighborPathJson.h"

int main() {
    unsigned checks=0,fails=0;
    const auto check=[&](bool ok,const char* text) {
        ++checks;
        if(!ok) { ++fails;std::cerr<<"FAIL "<<text<<"\n"; }
    };
    using namespace ReactRules;
    const std::string source=R"xml(<?xml version="1.0" encoding="UTF-8"?>
      <reacts>
        <!-- The XML score is a relative weight, not a game point award. -->
        <react anger="4" mode="0">
          <action name="shout_custom" score="3"/>
          <action name="shout_custom2" score="1"/>
        </react>
        <react mode='5' anger='17'><action score='1' name='shout_other'></action></react>
      </reacts>)xml";
    Rules rules;
    std::string explanation;
    check(parse(std::string("\xef\xbb\xbf")+source,rules,explanation)&&rules.size()==2,"read optional UTF-8 BOM, declaration, comments and XML");
    const auto* four=find(rules,4,0);
    const auto* other=find(rules,17,5);
    check(four&&other&&!find(rules,2,0)&&!find(rules,4,5),"exact tuple lookup and unmatched controls");
    if(!four||!other)return 1;
    auto available=[](const std::wstring&) { return true; };
    for(unsigned i=0;i<4;++i) {
        const auto* picked=pick(*four,available,[&](unsigned total) { check(total==4,"3+1 total");return i; });
        check(picked&&picked->action==(i<3?L"shout_custom":L"shout_custom2"),"3:1 order at every exact boundary");
    }
    const auto filtered=[](const std::wstring& name) { return name==L"shout_custom2"; };
    unsigned calls=0;
    const auto* chosen=pick(*four,filtered,[&](unsigned total) { ++calls;check(total==1,"missing action weight omitted");return 0u; });
    check(chosen&&chosen->action==L"shout_custom2"&&calls==1,"only the present action plays");
    check(!pick(*four,[](const std::wstring&) { return false; },[&](unsigned) { ++calls;return 0u; })&&calls==1,"no draw when no eligible donor");
    check(!pick(*four,available,[](unsigned total) { return total; }),"out-of-range injected draw is rejected");
    // A real sampler, no assumed stdlib-specific sequence.
    std::mt19937 rng(84);
    unsigned first=0;
    for(unsigned i=0;i<400;++i) {
        const auto* selection=pick(*four,available,[&](unsigned total) { return std::uniform_int_distribution<unsigned>(0,total-1)(rng); });
        if(selection&&selection->action==L"shout_custom")++first;
    }
    check(first>=260&&first<=340,"fresh uniform draws approximating 75%");
    check(other->size()==1&&other->front().action==L"shout_other","second custom value selects its own action");

    NeighborPathXml::Config schedule;
    const std::string json=R"json({"version":1,"level":"level_peep","actors":[{"actor":"neighbor","paths":[{"name":"demo","steps":[
     {"do":"react","object":"kit/binoculars_glue","anger":4,"mode":0,"steps":[{"do":"activity","name":"binoculars"}]},
     {"do":"trick","object":"kit/binoculars_glue","shout_dir":17,"flags":5},
     {"do":"react","object":"kit/binoculars_glue","anger":2,"mode":0}],"next":null}]}]})json";
    check(NeighborPathJson::parse(json,L"level_peep",schedule,explanation),"current JSON accepts mapped values and trick aliases");
    using K=NeighborPathXml::Kind;
    std::vector<const NeighborPathXml::Step*> reactions;
    for(const auto& step:schedule.actors[0].steps)if(step.kind==K::React)reactions.push_back(&step);
    check(reactions.size()==3,"all three original reactions kept by parser");
    if(reactions.size()==3) {
        const auto& original=*reactions[0];
        NeighborPathXml::Step resolved,use;
        use.kind=K::Use;use.object=original.object;use.action=L"shout_custom2";
        project(resolved,original,use);
        check(original.anger==4&&original.mode==0&&original.children.size()==1,"projection never mutates JSON/source plan");
        check(resolved.mode==2&&resolved.container&&resolved.anger==4&&resolved.object==original.object,"retain scoring object and suppress only stock shout");
        check(resolved.children.size()==2&&resolved.children[0].kind==K::Activity&&resolved.children[1].kind==K::Use&&
              resolved.children[1].object==original.object&&resolved.children[1].action==L"shout_custom2","preserve existing order and append exactly one real Use");
        check(reactions[1]->anger==17&&reactions[1]->mode==5&&replaceShoutMode(5)==3,"preserve the old result flag for other custom pair");
        check(reactions[2]->anger==2&&reactions[2]->mode==0&&!find(rules,2,0),"unmatched pair has no projection");
    }

    for(const auto* bad:{
        "<reacts/>",
        "<reacts><react anger='4' mode='0'><action name='one' score='0'/></react></reacts>",
        "<reacts><react anger='4' mode='0'><action name='one' score='-1'/></react></reacts>",
        "<reacts><react anger='4' mode='0'><action name='one' score='1.5'/></react></reacts>",
        "<reacts><react anger='4' mode='0'><action name='one' score='10001'/></react></reacts>",
        "<reacts><react anger='101' mode='0'><action name='one' score='1'/></react></reacts>",
        "<reacts><react anger='4' mode='101'><action name='one' score='1'/></react></reacts>",
        "<reacts><react anger='4' anger='0'><action name='one' score='1'/></react></reacts>",
        "<reacts><react anger='4' mode='0'><action name='one' score='1'/><action name='one' score='2'/></react></reacts>",
        "<reacts><react anger='4' mode='0'><action name='one' score='1'/></react><react anger='04' mode='0'><action name='two' score='1'/></react></reacts>",
        "<reacts><react anger='4' mode='0'><action name='one' score='1'>junk</action></react></reacts>",
        "<reacts><react anger='4' mode='0'><action name='foo&amp;' score='1'/></react></reacts>",
        "<!DOCTYPE reacts><reacts/>",
        "<reacts/><reacts/>"
    }) {
        Rules before=rules;
        check(!parse(bad,before,explanation)&&!explanation.empty()&&before.size()==rules.size(),"malformed input refused without partial rule installation");
    }
    check(!parse(std::string(maxBytes+1,' '),rules,explanation),"size limit");
    std::cout<<(fails?"FAIL ":"PASS ")<<checks-fails<<"/"<<checks<<"; 3:1 sample "<<first<<"/400\n";
    return fails?EXIT_FAILURE:EXIT_SUCCESS;
}

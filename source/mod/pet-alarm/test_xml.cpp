#include "InvestigateXml.h"
#include "test_stuck_actions.h"
#include <iostream>
#include <cstdlib>
static unsigned checks;
static void check(bool ok,const char* what) {
    ++checks; if(!ok) { std::cerr<<"FAIL: "<<what<<"\n"; std::exit(1); }
}
int main() {
    testStuckActionsXml();
    for(const char* behavior:{"investigate","danger","anger","stuck"}) {
        const auto text=std::string("<actor name='neighbor'><behavior name='")+behavior+
            "' anims='search'><trigger noise='2' position='room' type='3'/></behavior></actor>";
        auto result=InvestigateXml::transform(text);
        check(result.valid&&result.changes==1&&result.text.find("noise='2'")!=std::string::npos
            &&result.text.find("@$noise")!=std::string::npos,"noise-only native condition supported by custom behavior");
    }

    using InvestigateXml::transform;
    const std::string source="<triggers><actor name='neighbor'><behavior name='investigate'>"
        "<trigger object='kit/bait' position='house' type='once' time='120'/>"
        "<trigger object='lir/book' position='room' type='always'/></behavior></actor></triggers>";
    auto rules=transform(source);
    check(rules.valid&&rules.changes==1,"custom object conditions transform");
    check(rules.text.find("investigate2@120@1@0@")!=rules.text.npos&&rules.text.find("@kit/bait")!=rules.text.npos,
        "deadline, once quota and exact target carried in behavior");
    check(rules.text.find("investigate2@*@-1@1@")!=rules.text.npos&&rules.text.find("@lir/book")!=rules.text.npos,
        "unlimited deadline and always room gate carried in behavior");
    check(rules.text.find("time=")==rules.text.npos,"native trigger receives no custom time attribute");
    auto aliases=SecondNeighborXml::expand(rules.text,SecondNeighborXml::Kind::Triggers);
    check(aliases.valid&&aliases.copies==0&&aliases.text==rules.text,
        "transformed rules stay on their authored actor without second-neighbor inheritance");
    auto action=transform(std::string("<object name='kit/valve'><action name='use' actor='woody' time='23' "
        "behavior='investigate' behavioractor='neighbor' investigatetime='50' investigateobject='kit/changed'/></object>"));
    check(action.valid&&action.changes==1&&action.text.find("investigate@50@kit/changed")!=action.text.npos,
        "action notification can name the resulting changed object");
    check(action.text.find("time='23'")!=action.text.npos&&action.text.find("investigatetime=")==action.text.npos,
        "action duration is separate from approach deadline");
    auto implicit=transform(std::string("<object name='custom/bait'><action behavior='investigate'/></object>"));
    check(implicit.valid&&implicit.text.find("investigate@*@custom/bait")!=implicit.text.npos,"action defaults to enclosing object");
    auto zero=transform(std::string("<behavior name='investigate'><trigger object='x' time='0'/></behavior>"));
    check(zero.valid&&zero.text.find("investigate2@0@1@0@")!=zero.text.npos,"explicit zero is not unlimited");
    for(const char* invalid:{"-1","1.5","auto","2147483648","99999999999999999999"}) {
        std::string s="<behavior name='investigate'><trigger object='x' time='"+std::string(invalid)+"'/></behavior>";
        auto bad=transform(s);check(!bad.valid&&bad.text==s,"invalid deadline preserves source without partial edits");
    }
    const std::string ordinary="<!-- investigate --><behavior name='alarm'><trigger noise='2' time='strange'/></behavior>";
    check(transform(ordinary).text==ordinary,"unrelated native behavior remains byte-identical");
    const std::string broken="<behavior name='investigate'><trigger object='x'/>";
    check(!transform(broken).valid&&transform(broken).text==broken,"malformed XML is replayed untouched");
    auto wide=transform(std::wstring(L"<behavior name='investigate'><trigger object='комната/вещь&amp;ещё' time='7'/></behavior>"));
    check(wide.valid&&wide.text.find(L"investigate2@7@1@0@")!=wide.text.npos
        &&wide.text.find(L"@комната/вещь&amp;ещё")!=wide.text.npos,"Unicode and native entity decoding preserved");
    auto quotes=transform(std::string("<object name='a\"b'><action behavior=\"investigate\"/></object>"));
    check(quotes.valid&&quotes.text.find("a&quot;b")!=quotes.text.npos,"target quotes are safe in replacement attribute");
    auto again=transform(rules.text);check(again.valid&&again.changes==0&&again.text==rules.text,"transformation is idempotent");
    auto paired=transform(std::string("<behavior name='investigate'><trigger object='x' time='9'> <!-- empty leaf --> </trigger></behavior>"));
    check(paired.valid&&paired.changes==1&&paired.text.find("investigate2@9@1@0@")!=paired.text.npos
        &&paired.text.find("</trigger>")!=paired.text.npos,"paired leaf trigger preserves valid native XML syntax");
    const std::string nested="<behavior name='investigate'><trigger object='x'><trigger object='y'/></trigger></behavior>";
    check(!transform(nested).valid&&transform(nested).text==nested,"nested trigger contents are rejected without partial edits");
    for(const char* type:{"once","always","-1","0","1","3","0003","2147483647"}) {
        const std::string s="<behavior name='investigate'><trigger object='x' position='room' type='"+std::string(type)+"' destroy='true'/></behavior>";
        const std::string count=std::string(type)=="once"?"1":std::string(type)=="always"?"-1":std::string(type)=="0003"?"3":type;
        auto r=transform(s,17);
        check(r.valid&&r.text.find("investigate2@*@"+count+"@3@17:")!=r.text.npos
            &&r.text.find("type='always'")!=r.text.npos&&r.text.find("destroy=")==r.text.npos,
            "numeric quota and destruction become native always conditions with actor-local metadata");
    }
    for(const char* type:{"-2","1.5","+1","auto","2147483648","99999999999999999999"}) {
        const std::string s="<behavior name='investigate'><trigger object='x' type='"+std::string(type)+"'/></behavior>";
        auto r=transform(s);check(!r.valid&&r.text==s,"invalid count is replayed without partial edits");
    }
    const std::string badDestroy="<behavior name='investigate'><trigger object='x' destroy='a@b'/></behavior>";
    check(!transform(badDestroy).valid&&transform(badDestroy).text==badDestroy,"invalid destruction flag preserves source");
    auto swap=transform(std::string("<behavior name='investigate'><trigger object='invsg' position='house' type='always' destroy='invsg_after'/></behavior>"));
    check(swap.valid&&swap.text.find("investigate2@*@-1@10@")!=swap.text.npos&&swap.text.find("invsg_after")==swap.text.npos
        &&swap.text.find("destroy=")==swap.text.npos,"destroy=name encodes only flags; the name stays out of the behavior string");
    const std::string longName="room2/6cc79edfcdccb61c78965abe7e6f16324ce04eb1";
    auto longSwap=transform(std::string("<behavior name='investigate'><trigger object='invsg' position='house' type='always' destroy='")+longName+"'/></behavior>",7);
    const size_t nameAt=longSwap.text.find("investigate2@");
    const size_t idAt=longSwap.text.find("@10@7:");
    const size_t idEnd=idAt==std::string::npos?idAt:longSwap.text.find('@',idAt+4);
    check(longSwap.valid&&nameAt!=std::string::npos&&idEnd!=std::string::npos&&longSwap.text.find("room2/")==std::string::npos,
        "long replacement name does not lengthen the behavior string");
    std::wstring identity;
    for(size_t i=idAt+4;i<idEnd;++i)identity.push_back(static_cast<wchar_t>(longSwap.text[i]));
    check(InvestigateXml::recallReplacement(identity)==std::wstring(longName.begin(),longName.end()),
        "replacement name is recalled by the rule identity");
    auto reactRule=transform(std::string("<behavior name='investigate'><trigger object='kit/microwavedirty' position='nearobj' type='once' reaction='dirty_react'/></behavior>"),9);
    check(reactRule.valid&&reactRule.text.find("investigate2@*@1@17@9:")!=reactRule.text.npos&&reactRule.text.find("@kit/microwavedirty")!=reactRule.text.npos
        &&reactRule.text.find("dirty_react")==reactRule.text.npos&&reactRule.text.find("reaction=")==reactRule.text.npos,"reaction attribute becomes a flag and is stripped");
    auto reactAction=transform(std::string("<object name='x'><action name='change' actor='woody' behavior='investigate' "
        "investigatereaction='dirty_react'/></object>"),4);
    check(reactAction.valid&&reactAction.text.find("investigate2@*@-1@16@4:")!=reactAction.text.npos
        &&reactAction.text.find("investigatereaction")==reactAction.text.npos,"investigatereaction becomes a flag and is stripped");
    auto dirtyRule=transform(std::string("<actor name='neighbor'><behavior name='dirty_microwave'><trigger object='kit/microwavedirty' position='nearobj' type='once' reaction='dirty_react'/></behavior></actor>"));
    check(dirtyRule.valid&&dirtyRule.text.find("name='dirty_microwave'")!=std::string::npos&&dirtyRule.text.find("reaction")==std::string::npos
        &&dirtyRule.text.find("type='once'")!=std::string::npos&&InvestigateXml::recallDirtyReaction()==L"dirty_react",
        "dirty_microwave keeps its native name and hands reaction to the DLL");
    auto dirtyPlain=transform(std::string("<actor name='neighbor'><behavior name='dirty_microwave'><trigger object='kit/microwavedirty' type='once'/></behavior></actor>"));
    check(dirtyPlain.valid&&dirtyPlain.changes==0&&InvestigateXml::recallDirtyReaction().empty(),"dirty_microwave without reaction stays stock and clears the opt-in");
    auto swapAction=transform(std::string("<object name='x'><action name='change' actor='woody' behavior='investigate' "
        "investigatedestroy='y'/></object>"),3);
    check(swapAction.valid&&swapAction.text.find("investigate2@*@-1@10@3:")!=swapAction.text.npos
        &&swapAction.text.find("@y@")==swapAction.text.npos&&swapAction.text.find("@x")!=swapAction.text.npos,
        "investigatedestroy=name encodes replacement flag only");
    auto options=transform(std::string("<object name='x'><action name='change' actor='woody' behavior='investigate' "
        "time='22' investigatetype='3' investigatedestroy='true'/></object>"),18);
    check(options.valid&&options.text.find("investigate2@*@3@2@18:")!=options.text.npos
        &&options.text.find("time='22'")!=options.text.npos&&options.text.find("investigatetype=")==options.text.npos
        &&options.text.find("investigatedestroy=")==options.text.npos,"action quotas preserve duration and remove custom attributes");
    auto otherDocument=transform(source,1);
    check(otherDocument.valid&&otherDocument.text!=rules.text,"independent documents have independent rule namespaces");
    auto two=transform(std::string("<behavior name='investigate'><trigger object='x' type='1'/><trigger object='x' type='1'/></behavior>"));
    std::vector<SecondNeighborXml::Node> nodes;SecondNeighborXml::parse(two.text,nodes);
    std::vector<std::string> names;
    for(const auto& n:nodes)if(SecondNeighborXml::tag(two.text,n,"behavior"))names.push_back(InvestigateXml::value(two.text,n,"name"));
    check(names.size()==2&&names[0]!=names[1],"two identical target conditions retain distinct quotas");
    for(const std::string actor:{"<actor name='neighbor'/>","<actor name='neighbor2'><action name='search'/></actor>"}) {
        auto fallback=transform(actor,0,true);
        check(fallback.valid&&fallback.text.find("actoranim=\"use_mid\"")!=fallback.text.npos
            &&fallback.text.find("time=\"24\"")!=fallback.text.npos
            &&transform(fallback.text,0,true).text==fallback.text,"private fallback action is actor-local and idempotent");
    }
    auto actorAction=transform(std::string("<actor name='neighbor'><action name='change' behavior='investigate' "
        "investigateobject='x' investigatetype='1'/></actor>"),0,true);
    check(actorAction.valid&&actorAction.changes==2&&actorAction.text.find("_petalarm_destroy")!=actorAction.text.npos
        &&actorAction.text.find("investigate2@*@1@0@")!=actorAction.text.npos,"fallback insertion composes with nested notification edits");
    auto nearRule=transform(std::string("<behavior name='investigate'><trigger object='x' position='nearobj' type='always'/></behavior>"));
    check(nearRule.valid&&nearRule.text.find("investigate2@*@-1@1@")!=nearRule.text.npos
        &&nearRule.text.find("position='nearobj'")!=nearRule.text.npos,"nearobj preserves native proximity and adds one-per-room-visit gate");
    auto danger=transform(std::string("<actor name='neighbor'><behavior name='danger'>"
        "<trigger object='x' position='room' type='3' time='120' destroy='true'/>"
        "</behavior></actor>"),19);
    check(danger.valid&&danger.text.find("danger2@120@3@1@19:")!=danger.text.npos
        &&danger.text.find("type='always'")!=danger.text.npos,"danger carries deadline and quota without investigate destruction");
    auto dangerAction=transform(std::string("<object name='x'><action name='change' actor='woody' time='7' "
        "behavior='danger' behavioractor='neighbor2' dangertime='180' dangertype='1' dangerobject='new'/></object>"),20);
    check(dangerAction.valid&&dangerAction.text.find("danger2@180@1@0@20:")!=dangerAction.text.npos
        &&dangerAction.text.find("@new")!=dangerAction.text.npos&&dangerAction.text.find("time='7'")!=dangerAction.text.npos
        &&dangerAction.text.find("dangertime=")==dangerAction.text.npos,"danger action notification preserves its own action duration");
    check(transform(danger.text).text==danger.text,"danger XML is idempotent");
    auto anger=transform(std::string("<actor name='neighbor2'><behavior name='anger'>"
        "<trigger object='kit/bait' position='room' type='3' time='90'/></behavior></actor>"),21);
    check(anger.valid&&anger.text.find("anger2@90@3@1@21:")!=anger.text.npos
        &&anger.text.find("name='neighbor2'")!=anger.text.npos,"anger preserves recipient, condition, deadline and quota");
    auto angerNoise=transform(std::string("<behavior name='anger'><trigger noise='3' position='house' type='once'/></behavior>"));
    check(angerNoise.valid&&angerNoise.text.find("anger2@*@1@0@")!=angerNoise.text.npos
        &&angerNoise.text.find("noise='3'")!=angerNoise.text.npos&&angerNoise.text.find("@$noise")!=angerNoise.text.npos,
        "anger can use a native noise condition without an object condition");
    auto angerAction=transform(std::string("<object name='kit/bait'><action name='touch' actor='woody' time='7' "
        "behavior='anger' behavioractor='neighbor2' angertime='150' angertype='2'/></object>"),22);
    check(angerAction.valid&&angerAction.text.find("anger2@150@2@0@22:")!=angerAction.text.npos
        &&angerAction.text.find("time='7'")!=angerAction.text.npos&&angerAction.text.find("behavioractor='neighbor2'")!=angerAction.text.npos
        &&angerAction.text.find("angertime=")==angerAction.text.npos,"anger action separates action time from pursuit time");
    check(transform(anger.text).text==anger.text,"anger transformation is idempotent");
    const std::string stuckSource="<behavior name='stuck' anims='idle' time='900'>"
        "<trigger object='kit/bait' position='nearobj' type='always' anims='carry' time='10'/>"
        "<trigger object='kit/book' position='room' type='3'/>"
        "<trigger object='kit/house' position='house' type='once'/>"
        "<trigger object='kit/zero' type='0'/>"
        "<trigger object='kit/default'/></behavior>";
    auto stuck=transform(stuckSource,23);
    check(stuck.valid&&stuck.changes==1&&stuck.text.find("stuck2@-1@4@23:")!=stuck.text.npos
        &&stuck.text.find("@carry@kit/bait")!=stuck.text.npos
        &&stuck.text.find("stuck2@3@1@23:")!=stuck.text.npos&&stuck.text.find("@idle@kit/book")!=stuck.text.npos
        &&stuck.text.find("stuck2@1@0@23:")!=stuck.text.npos&&stuck.text.find("@idle@kit/house")!=stuck.text.npos
        &&stuck.text.find("stuck2@0@0@23:")!=stuck.text.npos
        &&stuck.text.find("@idle@kit/default")!=stuck.text.npos,"stuck encodes animation, count and native position flags");
    check(stuck.text.find("position='nearobj'")!=stuck.text.npos&&stuck.text.find("position='room'")!=stuck.text.npos
        &&stuck.text.find("position='house'")!=stuck.text.npos&&stuck.text.find("object='kit/bait'")!=stuck.text.npos
        &&stuck.text.find("time=")==stuck.text.npos&&stuck.text.find("anims=")==stuck.text.npos,
        "stuck keeps native object/position matching and strips custom animation/time attrs");
    std::vector<SecondNeighborXml::Node> stuckNodes;
    check(SecondNeighborXml::parse(stuck.text,stuckNodes),"stuck conversion leaves valid XML");
    size_t stuckTriggers=0; bool stuckAlways=true;
    for(const auto& node:stuckNodes)if(SecondNeighborXml::tag(stuck.text,node,"trigger")) {
        ++stuckTriggers; if(!SecondNeighborXml::has(stuck.text,node,"type","always"))stuckAlways=false;
    }
    check(stuckTriggers==5&&stuckAlways,"stuck type is normalized to always, including a missing type");
    auto stuckAgain=transform(stuck.text);
    check(stuckAgain.valid&&stuckAgain.changes==0&&stuckAgain.text==stuck.text,"stuck transformation is idempotent");
    for(const std::string invalid: {
        "<behavior name='stuck'><trigger object='x'/></behavior>",
        "<behavior name='stuck' anims='idle'><trigger object='x' anims=''/></behavior>",
        "<behavior name='stuck'><trigger object='x' anims='walk@run'/></behavior>",
        "<behavior name='stuck'><trigger object='x' anims='walk' position='other'/></behavior>"}) {
        auto bad=transform(invalid);check(!bad.valid&&bad.text==invalid,"invalid stuck animation or position preserves source");
    }
    std::cout<<"PASS "<<checks<<" investigate XML checks\n";
}

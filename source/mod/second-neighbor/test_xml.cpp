#include "XmlAliases.h"
#include "ScriptFlags.h"
#include "ScriptXmlActions.h"
#include "ScriptXmlInfo.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>

static unsigned checks;
static void check(bool ok,const char* what) {
    ++checks; if(!ok) { std::cerr<<"FAIL: "<<what<<'\n'; std::exit(1); }
}
static size_t count(const std::string& s,const char* value) {
    size_t n=0,at=0; while((at=s.find(value,at))!=s.npos) { ++n;at+=std::char_traits<char>::length(value); } return n;
}
static void scriptActionsTest() {
    using namespace ScriptXmlActions;
    const std::wstring records=
        L"lir/sofa\tuse\twoody\tuse_mid\tsmile\t\t\t11\t0\t1\t\n"          // click use on the sofa (stdaction look)
        L"lir/sofa\tkick\tneighbor\tinv\t\tneighbor_sit\t\tauto\t5\t0\t\n"    // neighbor action with a known object anim
        L"lir/sofa\tsit\tneighbor\t\t\t\t\tauto\t0\t0\t\n"                    // already there: skipped
        L"lir/tv\tuse\twoody\tdance\t\t\t\tauto\t0\t0\t\n"                    // unknown woody anim: skipped
        L"lir/tv\tpoke\twoody\t\t\tspin\t\tauto\t0\t0\t\n"                    // unknown object anim: skipped
        L"kit/bin\tuse\twoody\ttake0\t\t\t\t23\t0\t1\t\n"                    // self-closing object, no stdaction
        L"nowhere\tuse\twoody\t\t\t\t\tauto\t0\t0\t\n"                        // not in this file: silent
        L"bad\tname\tx\n"                                                   // malformed line: dropped
        L"lir/tv\tuse\two dy\t\t\t\t\tauto\t0\t0\t\n";                        // bad name: dropped
    const auto defs=split(records);
    check(defs.size()==7&&defs[0].click&&!defs[1].click&&defs[1].noise==L"5","records are split and checked");
    std::string xml=
        "<object name=\"lir/sofa\" gfx=\"lir/sofa\">\r\n\t<stdaction name=\"look\"/>\r\n"
        "\t<action name=\"sit\" actor=\"neighbor\" actoranim=\"inv\" objanim=\"neighbor_sit\" objnextanim=\"neighbor_sit\" time=\"auto\" noise=\"0\"/>\r\n</object>\r\n"
        "<object name=\"lir/tv\" gfx=\"lir/tv\">\r\n\t<stdaction name=\"use\"/>\r\n"
        "\t<action name=\"open\" actor=\"woody\" actoranim=\"use_mid\" actornextanim=\"smile\" time=\"11\" noise=\"0\"/>\r\n</object>\r\n"
        "<object name=\"kit/bin\" gfx=\"kit/bin\"/>\r\n"
        "<object name=\"kit/fridge\"><action name=\"take\" actor=\"woody\" actoranim=\"take0\" time=\"auto\" noise=\"0\"/></object>\r\n";
    std::vector<std::string> report;
    auto result=inject(xml,defs,report);
    check(result.valid&&result.added==3,"three actions are added");
    const std::string& out=result.text;
    check(count(out,"<action name=\"use\" actor=\"woody\" actoranim=\"use_mid\" actornextanim=\"smile\" time=\"11\" noise=\"0\"/>")==1,"woody click action written with stock attribute order");
    check(count(out,"<action name=\"kick\" actor=\"neighbor\" actoranim=\"inv\" objanim=\"neighbor_sit\" time=\"auto\" noise=\"5\"/>")==1,"neighbor action with a proven object animation");
    check(count(out,"<stdaction name=\"look\"/>")==0&&count(out,"<stdaction name=\"use\"/>")==3,"click replaces look and is added to the bare object");
    check(count(out,"<object name=\"kit/bin\" gfx=\"kit/bin\">")==1&&count(out,"actoranim=\"take0\" time=\"23\"")==1&&count(out,"</object>")==4,"a self-closing object is opened and closed");
    check(count(out,"name=\"sit\" actor=\"neighbor\"")==1&&count(out,"dance")==0&&count(out,"spin")==0&&count(out,"nowhere")==0,"duplicates and unknown animations are not written");
    std::vector<SecondNeighborXml::Node> nodes;
    check(SecondNeighborXml::parse(out,nodes),"the result is well-formed");
    const auto sofaUse=out.find("name=\"use\" actor=\"woody\""),sofaEnd=out.find("</object>");
    check(sofaUse<sofaEnd,"the action lands inside its own object");
    std::string joined; for(const auto& line:report)joined+=line+"\n";
    check(report.size()==6&&count(joined,"already has")==1&&count(joined,"'dance'")==1&&count(joined,"'spin'")==1
        &&count(joined,"instead of 'look'")==1&&count(joined,"nowhere")==0,"each matched action is reported");
    report.clear();
    auto again=inject(out,defs,report);
    check(again.valid&&again.added==0&&again.text==out,"a second pass adds nothing");
    std::wstring wide=L"<object name=\"lir/sofa\"><stdaction name=\"look\"/><action name=\"x\" actor=\"woody\" actoranim=\"use_mid\" actornextanim=\"smile\" time=\"1\" noise=\"0\"/></object>";
    report.clear();
    auto wideResult=inject(wide,defs,report);
    check(wideResult.valid&&wideResult.added==2&&wideResult.text.find(L"<stdaction name=\"use\"/>")!=std::wstring::npos
        &&wideResult.text.find(L"name=\"use\" actor=\"woody\" actoranim=\"use_mid\"")!=std::wstring::npos,"wide text works");
    std::string broken="<object name=\"lir/sofa\"><stdaction name=\"look\"/>";
    report.clear();
    auto brokenResult=inject(broken,defs,report);
    check(!brokenResult.valid&&brokenResult.text==broken&&report.empty(),"malformed text is left untouched");
}
static void infoTest() {
    // Own attributes of a scripted action are written into the XML.
    const auto defs=ScriptXmlActions::split(
        L"kit/window\tsmoke\tneighbor\tuse_mid\t\t\t\t48\t0\t0\tbehavior=smoke_scare|behavioractor=woody|scare_anim=fear1\n"
        L"kit/window\tbad\tneighbor\t\t\t\t\tauto\t0\t0\ttime=3\n"                 // stock name as own attribute: dropped
        L"kit/window\tbad2\tneighbor\t\t\t\t\tauto\t0\t0\ta=\"x\"\n");             // quote in value: dropped
    check(defs.size()==1&&defs[0].extra.size()==3,"own attributes are split and checked");
    std::string objects=
        "<object name=\"kit/window\"><action name=\"peep\" actor=\"neighbor\" actoranim=\"use_mid\" time=\"auto\" noise=\"0\"/></object>\r\n"
        "<object name=\"lir/tv\"><action name=\"use\" actor=\"woody\" actoranim=\"use_mid\" time=\"11\" noise=\"0\" spooky_level=\"3\" note=\"a &amp; b\"/></object>\r\n"
        "<actor name=\"woody\"><action name=\"wave\" actoranim=\"smile\" time=\"5\" noise=\"0\"/></actor>\r\n";
    std::vector<std::string> report;
    auto injected=ScriptXmlActions::inject(objects,defs,report);
    check(injected.valid&&injected.added==1&&count(injected.text,
        "<action name=\"smoke\" actor=\"neighbor\" actoranim=\"use_mid\" time=\"48\" noise=\"0\" behavior=\"smoke_scare\" behavioractor=\"woody\" scare_anim=\"fear1\"/>")==1,
        "own attributes follow the stock ones");
    // Attributes are recorded for scripts.
    ScriptXmlInfo::scanObjects(injected.text);
    std::wstring out;
    check(ScriptXmlInfo::action(L"lir/tv",L"use",L"woody",out)&&out.find(L"spooky_level=3\n")!=std::wstring::npos
        &&out.find(L"note=a & b\n")!=std::wstring::npos&&out.find(L"name=use\n")==0,"action attributes, entities decoded");
    check(ScriptXmlInfo::action(L"lir/tv",L"use",L"",out)&&!ScriptXmlInfo::action(L"lir/tv",L"use",L"neighbor",out)
        &&!ScriptXmlInfo::action(L"lir/tv",L"kick",L"",out),"any actor or the named one; unknown actions");
    check(ScriptXmlInfo::action(L"woody",L"wave",L"woody",out)&&out.find(L"actoranim=smile")!=std::wstring::npos,"an actor's own action counts the actor as its doer");
    std::string triggers=
        "<triggers><actor name=\"woody\"><behavior name=\"smoke_scare\" scare_anim=\"fear3\" loops=\"2\">"
        "<trigger object=\"kit/window\" position=\"nearobj\" type=\"once\" scare_anim=\"fear1_loop\"/>"
        "<trigger object=\"kit/fridge\" position=\"nearobj\" type=\"once\"/></behavior></actor>"
        "<actor name=\"neighbor\"><behavior name=\"stuck\" anims=\"look1\"><trigger object=\"kit/bin\" position=\"nearobj\" type=\"always\"/></behavior></actor></triggers>";
    ScriptXmlInfo::scanTriggers(triggers);
    check(ScriptXmlInfo::behavior(L"woody",L"smoke_scare",L"kit/window",out)&&out.find(L"scare_anim=fear1_loop\n")!=std::wstring::npos
        &&out.find(L"loops=2\n")!=std::wstring::npos&&out.find(L"behavioractor=woody\n")!=std::wstring::npos&&out.find(L"position=nearobj\n")!=std::wstring::npos,
        "sending action, behavior and trigger attributes merge; the trigger wins");
    check(ScriptXmlInfo::behavior(L"woody",L"smoke_scare",L"kit/fridge",out)&&out.find(L"scare_anim=fear3\n")!=std::wstring::npos,"another source gets the behavior's own value");
    check(ScriptXmlInfo::behavior(L"neighbor",L"stuck",L"kit/bin",out)&&out.find(L"anims=look1\n")!=std::wstring::npos,"trigger.xml only");
    check(!ScriptXmlInfo::behavior(L"neighbor",L"smoke_scare",L"kit/window",out)&&!ScriptXmlInfo::behavior(L"woody",L"nothing",L"",out),
        "a behavior sent to someone else, unknown behaviors");
    std::wstring wide=L"<actor name=\"neighbor2\"><behavior name=\"fright\" anim=\"look1\"/></actor>";
    ScriptXmlInfo::scanTriggers(wide);
    check(ScriptXmlInfo::behavior(L"neighbor2",L"fright",L"lir",out)&&out==L"name=fright\nanim=look1\n","wide text works");
}
static void flagsTest() {
    std::string xml=
        "<object name=\"lir/tv\" gfx=\"lir/tv\">\r\n\t<flag name=\"singleuse\"/>\r\n\t<scriptflag name=\"spooky\"/>\r\n"
        "\t<!-- <scriptflag name=\"ghost\"/> -->\r\n\t<stdaction name=\"look\"/><scriptflag name='loud'></scriptflag>\r\n</object>\r\n"
        "<object name=\"kit/bin\"><flag name=\"container\"/></object><scriptflag name=\"orphan\"/>"
        "<actor name=\"woody\"><scriptflag name=\"a,b\"/></actor>"
        "<door name=\"lir/kit\"><action name=\"enter\"><flag name=\"nested\"/></action><flag name=\"doorleft\"/><scriptflag name=\"locked\"/></door>";
    ScriptFlags::scan(xml);
    check(ScriptFlags::list(L"lir/tv")==L"singleuse,spooky,loud","game and script flags are listed in file order");
    check(ScriptFlags::list(L"kit/bin")==L"container"&&ScriptFlags::list(L"woody").empty()&&ScriptFlags::list(L"nobody").empty(),"other objects, bad names and unknown objects");
    check(ScriptFlags::list(L"lir/kit")==L"doorleft,locked","doors have flags too; flags nested deeper are not the object's");
    check(count(xml,"scriptflag")==1&&count(xml,"<flag name=\"singleuse\"/>")==1&&count(xml,"<stdaction name=\"look\"/>")==1&&count(xml,"ghost")==1,
        "script flags are cut out of the text, everything else (and comments) stays");
    std::vector<SecondNeighborXml::Node> nodes;
    check(SecondNeighborXml::parse(xml,nodes),"the text is still well-formed after the cut");
    std::wstring wide=L"<object name=\"lir/tv\"><scriptflag name=\"night\"/></object>";
    ScriptFlags::scan(wide);
    check(ScriptFlags::list(L"lir/tv")==L"night"&&wide==L"<object name=\"lir/tv\"></object>","a later load replaces the object's list; wide text works");
    std::string broken="<object name=\"x\"><scriptflag name=\"y\"/>";
    ScriptFlags::scan(broken);
    check(ScriptFlags::list(L"x").empty()&&count(broken,"scriptflag")==1,"malformed text is left untouched");
}
static void selfTest() {
    flagsTest();
    scriptActionsTest();
    infoTest();
    using namespace SecondNeighborXml;
    const std::string actor="<actor name='neighbor' gfx='neighbor'><speed name='mg0' speed='3'/><action name='slip' actor='neighbor'/></actor>";
    const std::string source="<?xml version='1.0'?><!-- <actor name='neighbor'/> -->"+actor+
        "<object name='room/item'><hotspot name='neighbor' offset='2/3'/><hotspot name='neighbor_out' offset='4/3'/>"
        "<action name='use' actor='neighbor' note='2 > 1'/></object>";
    auto x=expand(source,Kind::Objects);
    check(x.valid&&x.copies==4,"actor, object action and two approach hotspots copied");
    check(x.text.find(actor)!=x.text.npos,"original actor definition retained exactly");
    check(count(x.text,"gfx='neighbor'")==1&&count(x.text,"gfx='neighbor2'")==1,"copied actor has an independent graphics identity");
    check(count(x.text,"<action name='slip' actor='neighbor2'/>")==1,"actor self-action copied once");
    check(x.text.find("<!-- <actor name='neighbor'/> -->")!=x.text.npos,"comment text preserved");
    check(expand(x.text,Kind::Objects).text==x.text,"repeated augmentation is idempotent");
    {
        const std::vector<std::string> names{"neighbor2","guard"};
        auto many=expand(source,Kind::Objects,true,names);
        check(many.valid&&many.copies==8,"two clones: every copy is made for each name");
        check(count(many.text,"gfx='guard'")==1&&count(many.text,"<action name='slip' actor='guard'/>")==1,"the extra clone has its own graphics identity and self-action");
        check(count(many.text,"<hotspot name='guard' offset='2/3'/>")==1&&count(many.text,"<hotspot name='guard_out' offset='4/3'/>")==1,"the extra clone gets its own approach hotspots");
        check(count(many.text,"<action name='use' actor='guard' note='2 > 1'/>")==1,"object actions are copied for the extra clone");
        check(expand(many.text,Kind::Objects,true,names).text==many.text,"several clones: repeated augmentation is idempotent");
        check(expand(source,Kind::Objects).text==x.text,"the default is still neighbor2 only");
    }
    const std::string authored=source+"<actor name='neighbor2' gfx='custom'/><object name='other'/>";
    auto y=expand(authored,Kind::Objects);
    check(y.valid&&y.copies==3,"authored neighbor2 template takes precedence");
    check(count(y.text,"name='neighbor2' gfx=")==1,"authored second actor is not duplicated");
    check(y.text.find("<actor name='neighbor2' gfx='custom'/>")!=y.text.npos,"authored graphics group name is preserved exactly");
    const std::string custom="<object><action name='use' actor='neighbor'/><action name='use' actor='neighbor2' time='20'/></object>";
    check(expand(custom,Kind::Objects).text==custom,"authored second-actor action takes precedence");
    const std::string level="<level><room name='kit'><actor name='neighbor' layer='4' position='20/30'/></room></level>";
    check(expand(level,Kind::Other).text==level,"level placement never inserted automatically");
    const std::string placed="<level><room><actor name='neighbor2' layer='4' position='30/30'/></room></level>";
    check(expand(placed,Kind::Other).text==placed,"explicit placement preserved");
    const std::string trigger="<triggers><actor name='neighbor'><behavior name='alarm'><trigger noise='2' position='house' type='always'/></behavior></actor></triggers>";
    auto t=expand(trigger,Kind::Triggers);
    check(t.valid&&t.copies==0&&t.text==trigger,"trigger conditions are never inherited from the first neighbor");
    const std::string ownTrigger=trigger+"<actor name='neighbor2'><behavior name='alarm'><trigger noise='3' position='room' type='once'/></behavior></actor>";
    check(expand(ownTrigger,Kind::Triggers).text==ownTrigger,"explicit second-neighbor conditions in game XML stay independent");
    const std::string anim="<all_objects><object name='door'><animation name='neighbor_enter'><frame gfx='original.tga'/></animation>"
        "<animation name='neighbor_leave'/><animation name='woody_enter'/></object></all_objects>";
    auto a=expand(anim,Kind::Animations);
    check(a.valid&&a.copies==2,"both door animation aliases copied");
    check(count(a.text,"gfx='original.tga'")==2&&a.text.find("neighbor2_enter")!=a.text.npos,"animation alias keeps original image path");
    const std::string doorAction="<action name='enter' actor='neighbor' actoranim='inv' objanim='neighbor_enter' objnextanim='ms' time='11'/>";
    const auto door=expand("<door name='anc/lir' gfx='doorback'>"+doorAction+
        "<action name='leave' actor='neighbor' objanim='neighbor_leave' objnextanim='neighbor_enter'/></door>",Kind::Objects);
    check(door.valid&&door.copies==2&&door.text.find(doorAction)!=door.text.npos,"door actions preserve the first neighbor exactly");
    check(door.text.find("actor='neighbor2' actoranim='inv' objanim='neighbor2_enter' objnextanim='ms'")!=door.text.npos,
        "copied door entry action uses the second neighbor's own clip");
    check(door.text.find("actor='neighbor2' objanim='neighbor2_leave' objnextanim='neighbor2_enter'")!=door.text.npos,
        "copied door exit and next-animation references use isolated clips");
    check(expand(door.text,Kind::Objects).text==door.text,"door action isolation is idempotent");
    const std::string explicitDoor="<door><action name='enter' actor='neighbor2' objanim='neighbor_enter' time='17'/>"
        "<action name='leave' actor='neighbor2' objanim='my_exit' objnextanim='my_idle'/></door>";
    const auto ownDoor=expand(explicitDoor,Kind::Objects);
    check(ownDoor.copies==0&&ownDoor.text.find("objanim='neighbor2_enter' time='17'")!=ownDoor.text.npos,
        "authored legacy second-neighbor door references are isolated without changing timing");
    check(ownDoor.text.find("objanim='my_exit' objnextanim='my_idle'")!=ownDoor.text.npos,"authored custom door clip names remain intact");
    const auto wideDoor=expand(ascii<wchar_t>(explicitDoor.c_str()),Kind::Objects);
    check(wideDoor.valid&&wideDoor.text.find(L"objanim='neighbor2_enter'")!=wideDoor.text.npos,"UTF16 door references are isolated");
    for(Kind kind:{Kind::Graphics,Kind::Animations}) {
        const std::string group="<object name='neighbor'><animation name='mg0'><frame gfx='same.tga'/></animation></object>";
        auto both=expand(group,kind);
        check(both.valid&&both.copies==1&&count(both.text,"same.tga")==2,"independent group keeps source image names");
        check(expand(both.text,kind).text==both.text,"graphics and animation groups are idempotent");
    }
    const std::string legacy="<actor name='neighbor2' gfx='neighbor'/>";
    check(expand(legacy,Kind::Objects).text=="<actor name='neighbor2' gfx='neighbor2'/>","explicit second actor cannot share the native mutable clip group");
    const std::string cdata="<object><![CDATA[<actor name='neighbor'/>]]></object>";
    check(expand(cdata,Kind::Objects).text==cdata,"CDATA is opaque");
    const std::string broken="<actor name='neighbor'><action/></wrong>";
    auto b=expand(broken,Kind::Objects);
    check(!b.valid&&b.text==broken,"unbalanced XML passes through without partial rewrite");
    const std::string duplicates="<object><action name='use' actor='neighbor' actor='neighbor'/></object>";
    check(expand(duplicates,Kind::Objects).valid,"legacy duplicate attributes preserved for native parser");
    const auto wide=expand(ascii<wchar_t>(actor.c_str()),Kind::Objects);
    check(wide.valid&&wide.copies==1&&wide.text.find(L"name='neighbor2'")!=wide.text.npos,"UTF16 code units supported");
    check(expand(std::string("<actor name='neighbor'/><actor name='woody'/>") ,Kind::Objects).copies==1,
          "multiple top-level XML fragments supported");
    const std::string stockKills="<actor name='woody'>"
        "<action name='kill1' actor='neighbor' actoranim='kill1' time='auto'/>"
        "<action name='kill2' actor='neighbor' actoranim='kill2' time='auto'/>"
        "<action name='kill3' actor='neighbor' actoranim='kill3' time='auto'/></actor>";
    const auto fallbackKills=expand(stockKills,Kind::Objects);
    check(fallbackKills.text.find("secondneighborfallback=\"1\"")!=std::string::npos,
        "generated kill fallbacks carry a transform-only provenance attribute");
    check(fallbackKills.text.find("_secondneighbor_capture_")==std::string::npos,
        "stock aliases do not count as an authored second-neighbor kill set");
    check(expand(fallbackKills.text,Kind::Objects).text==fallbackKills.text,
        "reprocessing stock kill fallbacks never promotes them to authored actions");
    const std::string ownKill="<action name='kill4' actor='neighbor2' actoranim='own_fight' time='19'/>";
    const auto customKills=expand("<actor name='woody'>"+ownKill+"</actor>",Kind::Objects);
    check(customKills.text.find(ownKill)!=std::string::npos&&customKills.text.find("_secondneighbor_capture_kill4")!=std::string::npos,
        "an explicit kill4 stays intact and receives a private capture marker");
    check(customKills.text.find("<action name='_secondneighbor_capture_kill4' actor='neighbor2' actoranim='own_fight' time='19'/>")!=std::string::npos,
        "private dispatch preserves the complete authored action payload");
    check(expand(customKills.text,Kind::Objects).text==customKills.text,
        "authored kill marker generation is idempotent");
    const auto utf16Kills=expand(ascii<wchar_t>(("<actor name='woody'>"+ownKill+"</actor>").c_str()),Kind::Objects);
    check(utf16Kills.text.find(L"_secondneighbor_capture_kill4")!=std::wstring::npos,
        "authored capture actions are recognized in UTF16 XML too");
    const std::string unrelatedKills="<actor name='neighbor2'><action name='kill4' actor='neighbor2'/></actor>"
        "<object name='table'><action name='kill5' actor='neighbor2'/></object>"
        "<actor name='woody'><action name='kill_extra' actor='neighbor2'/></actor>";
    check(expand(unrelatedKills,Kind::Objects).text==unrelatedKills,
        "only numbered actions on Woody define the capture set");
}
int main(int argc,char** argv) {
    selfTest();
    if(argc==4) {
        const std::string kind=argv[1];
        auto type=kind=="objects"?SecondNeighborXml::Kind::Objects:kind=="trigger"?
            SecondNeighborXml::Kind::Triggers:kind=="anims"?SecondNeighborXml::Kind::Animations:
            kind=="gfxdata"?SecondNeighborXml::Kind::Graphics:SecondNeighborXml::Kind::Other;
        std::ifstream input(argv[2],std::ios::binary);
        std::string source{std::istreambuf_iterator<char>(input),std::istreambuf_iterator<char>()};
        check(input.good()||input.eof(),"input file read");
        auto result=SecondNeighborXml::expand(source,type);
        check(result.valid,"actual archive XML tokenization");
        check(SecondNeighborXml::expand(result.text,type).text==result.text,"actual archive XML idempotence");
        std::ofstream output(argv[3],std::ios::binary); output.write(result.text.data(),result.text.size());
        check(output.good(),"augmented XML output written");
        std::cout<<"PASS: "<<checks<<" checks; copies="<<result.copies<<'\n';
    } else {
        check(argc==1,"usage: xml-test [objects|trigger|anims|other input output]");
        std::cout<<"PASS: "<<checks<<" XML checks\n";
    }
}

#include "level_config.hpp"

#include <algorithm>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

using namespace nfh84::config;

template<class F> void rejects(F f) {
    try { f(); }
    catch (const Error&) { return; }
    assert(false && "input should be rejected");
}
// Oddities of fan levels that game.exe reads without a word.
template<class F> void accepts(F f) { f(); }
std::string read(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Can't read " + path.string());
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

std::string utf16Bytes(std::u16string_view text, bool big, bool bom = true) {
    std::string bytes;
    const auto put = [&](char16_t u) {
        bytes.push_back(static_cast<char>(big ? (u >> 8) : (u & 0xFF)));
        bytes.push_back(static_cast<char>(big ? (u & 0xFF) : (u >> 8)));
    };
    if (bom) put(u'\uFEFF');
    for (auto v : text) put(v);
    return bytes;
}

void checkShowcase(const std::vector<Stage>& stages) {
    assert(stages.size() == 3);
    const std::array<std::string_view, 3> names{"level_peep", "level_sofa", "level_mail"};
    for (std::size_t i = 0; i < names.size(); ++i) {
        assert(stages[i].id == names[i]);
        assert(stages[i].state == "playable");
        assert(stages[i].reachable == 4 && stages[i].minQuota == 50 && stages[i].time == 3600);
    }
}

void encodings() {
    // Match the supplied showcase's shape without distributing the attachment.
    const std::u16string_view sample = uR"(<?xml version="1.0"?>
<leveldata>
  <set name="tutorial" state="playable"></set>
  <set name="set01" nextset="set02" state="playable">
    <level name="level_peep" state="playable" reachable="4" minquota="50" time="3600"/>
    <level name="level_sofa" state="playable" reachable="4" minquota="50" time="3600"/>
    <level name="level_mail" state="playable" reachable="4" minquota="50" time="3600"/>
  </set>
  <set name="set02" nextset="set03" state="locked"></set>
  <set name="set03" state="locked"/>
</leveldata>)";
    checkShowcase(parseLevelData(utf16Bytes(sample, false)));
    checkShowcase(parseLevelData(utf16Bytes(sample, true)));

    for (bool big : {false, true}) {
        assert(parseLayout("<?xml version=\"1.0\"?><level name='x' size='1/2' angrytime='0'>"
                       "<!-- The neighbor\xb4" "s data -->"
                       "<room name='a' offset='0/0' path1='0/0' path2='1/0'/>"
                       "</level>").rooms[0].name=="a");
    accepts([] { parseLayout("<?xml version=\"1.0\"?><level name='a\xb4" "b' size='1/2' angrytime='0'/>"); });
    rejects([] { parseLayout("<?xml version=\"1.0\" encoding=\"UTF-8\"?><level name='x' size='1/2' angrytime='0'>"
                             "<!-- a\xb4" "b --></level>"); });
    rejects([] { parseLayout("<?xml version=\"1.0\"?><level name='<!-- a\xb4" "b -->' size='1/2' angrytime='0'/>"); });
    accepts([] { parseLayout("<?xml version=\"1.0\"?><level name='x' size='1/2' angrytime='0'>"
                             "<!-- a\xb4" "b --><room name='a\xb4" "b' offset='0/0' path1='0/0' path2='1/0'/></level>"); });

    const auto tricks = parseTricks(utf16Bytes(
            u"<?xml version='1.0' encoding='UTF-16'?><tricks><trick name='\u042F-\U0001F40A'/></tricks>", big));
        assert(tricks.size() == 1 && tricks[0].name == "\xd0\xaf-\xf0\x9f\x90\x8a");
        const auto endian = big ? u"UTF-16BE" : u"UTF-16LE";
        const std::u16string declared = std::u16string(u"<?xml version='1.0' encoding='") + endian + u"'?><tricks/>";
        assert(parseTricks(utf16Bytes(declared, big)).empty());
        rejects([&] { parseTricks(utf16Bytes(declared, !big)); });
        rejects([&] { parseTricks(utf16Bytes(u"<tricks/>", big, false)); });
        rejects([&] { parseTricks(utf16Bytes(u"<?xml version='1.0' encoding='UTF-8'?><tricks/>", big)); });

        std::string odd = utf16Bytes(u"<tricks/>", big);
        odd.pop_back();
        rejects([&] { parseTricks(odd); });
        std::u16string prefix = u"<tricks><trick name='";
        const auto damaged = [&](char16_t invalid, std::u16string_view tail) {
            auto t = prefix;
            t += invalid;
            t += tail;
            return utf16Bytes(t, big);
        };
        rejects([&] { parseTricks(damaged(static_cast<char16_t>(0xD800), u"")); });
        rejects([&] { parseTricks(damaged(static_cast<char16_t>(0xDFFF), u"'/></tricks>")); });
        rejects([&] { parseTricks(damaged(static_cast<char16_t>(0xD800), u"'/></tricks>")); });
        rejects([&] { parseTricks(damaged(static_cast<char16_t>(0), u"'/></tricks>")); });
        rejects([&] { parseTricks(damaged(static_cast<char16_t>(0xFFFF), u"'/></tricks>")); });
    }
    assert(parseTricks("<?xml version='1.0' encoding='US-ASCII'?><tricks/>").empty());
    assert(parseTricks("<?xml version='1.0' encoding='utf-8'?><tricks><trick name='\xd0\xaf'/></tricks>")[0].name ==
                       "\xd0\xaf");
    rejects([] { parseTricks("<?xml version='1.0' encoding='US-ASCII'?><tricks><trick name='\xd0\xaf'/></tricks>"); });
    accepts([] { parseTricks("<tricks><trick name='\xed\xa0\x80'/></tricks>"); }); // surrogate in UTF-8
    accepts([] { parseTricks("<tricks><trick name='\xf0\x80\x80\x80'/></tricks>"); }); // overlong UTF-8
    accepts([] { parseTricks("<tricks><trick name='\xf4\x90\x80\x80'/></tricks>"); }); // > U+10FFFF
    rejects([] { parseTricks("<tricks><trick name='\xe2\x82"); }); // truncated UTF-8
    rejects([] { parseTricks(std::string_view("\xff\xfe\0\0",4)); }); // UTF-32LE BOM
}

void synthetic() {
    const auto house=[](const std::string& children){
        return parseLayout("<level name='sample' size='20/20' angrytime='1'>"+children+"</level>").globalHouse;
    };
    const std::string bg="<object name='house' layer='0'/>";
    const std::string room="<room name='x' offset='0/0' path1='1/2' path2='3/4'>";
    const auto placed=house(bg+"<object name='shadow' layer='5'/>"+room+"</room>");
    assert(placed && placed->layerAuthored && placed->name=="house" && placed->kind==Placement::Kind::object);
    const auto inferred=house("<object name='house'/>");
    assert(inferred && !inferred->layerAuthored && initializeRoomPlacement(*inferred).layer==0);
    const auto initial=initializeRoomPlacement(*placed);
    assert(initial.layer==0 && initial.visible && initial.animation=="ms" &&
           initial.position.x==0 && initial.position.y==0);
    assert(!house("") && !house(bg+bg) && !house(room+"</room>"+bg));
    assert(!house(room+bg+"</room>") && !house(bg+room+bg+"</room>"));
    rejects([&] { house("<object name='house' layer=''/>"); });
    const auto layerLayout=[&](const std::string& children){
        return parseLayout("<level name='sample' size='20/20' angrytime='1'>"+room+children+"</room></level>");
    };
    const auto layered=layerLayout("<!-- layer='7' -->"
        "<actor name='a'/><door name='d'/><object name='b' position='135/-37'/>"
        "<object name='c' layer='0'/><object name='s' layer=' +7 '/>");
    const auto& records=layered.rooms.at(0).placements;
    assert(records.size()==5);
    for (std::size_t i=0; i<4; ++i) {
        assert(records[i].layerAuthored==(i==3));
        assert(initializeRoomPlacement(records[i]).layer==0);
    }
    assert(records[2].position && records[2].position->y==-37);
    assert(records[4].layerAuthored && initializeRoomPlacement(records[4]).layer==7);
    for (const std::string bad : {"", " ", "+-1", "1.5", "0x2", "7x", "2147483648", "-2147483649"})
        rejects([&] { layerLayout("<object name='b' layer='"+bad+"'/>"); });
    rejects([&] { layerLayout("<object name='b' layer='0' layer='1'/>"); });
    rejects([&] { layerLayout("<door position='1/2'/>"); });
    rejects([&] { layerLayout("<actor name='a' position='12/bad'/>"); });
    const auto custom=house("<object name='house' layer='2' visible='false' position='1/-2' animation='new'/>");
    assert(custom && custom->layer==2 && custom->visible==false && custom->animation=="new" &&
           custom->position && custom->position->y==-2);
    const auto stages = parseLevelData(R"(<?xml version="1.0" encoding="UTF-8"?>
        <!-- test projection -->
        <leveldata><set name="a"><level name="tutorial_1" state="playable" reachable="1"
        minquota="100" time="0" /></set>
        <set><level name="level_custom" state="locked" reachable="+4" minquota="50" time="3600" /></set>
        </leveldata>)");
    assert(stages.size() == 2 && stages[0].time == 0 && stages[1].reachable == 4);
    assert(stages[1].state == "locked" && stages[1].minQuota == 50 && stages[1].time == 3600);

    const auto layout = parseLayout(R"(<level name="levelA" size="948/868" angrytime="280">
      <object name="global-backdrop"/>
      <room name="left" offset="10/-20" path1="30/40" path2="50/40">
        <floor offset="-1/3" size="20/30" hotspot="4/5" wall="false"/>
        <actor name='woody' layer="4" position="60/40" animation="ms"/>
        <object name="pot" layer="0"/>
        <door name="left/right" layer="1" position="-8/19" visible="false"/>
        <object name="left/right_dummy" layer="1" position="-8/19" visible="true"/>
        <neighbor name="right" doorin="left/right" doorout="dynamic" costs="1000"/>
      </room>
      <room name="right" offset="90/0" path1="11/30" path2="90/30"/>
      </level>)");
    assert(layout.alias == "levelA" && layout.size.y == 868 && layout.angryTime == 280);
    assert(layout.rooms.size() == 2 && layout.rooms[0].offset.y == -20 && layout.rooms[0].path2.x == 50);
    const auto& left = layout.rooms[0];
    assert(left.placements.size() == 4 && left.placements[0].position->x == 60);
    assert(left.placements[0].animation == "ms" && !left.placements[1].position);
    assert(left.placements[2].name == "left/right" && left.placements[2].position->x == -8);
    assert(!left.placements[0].visible && !left.placements[1].visible);
    assert(left.placements[2].visible == false && left.placements[3].visible == true);
    const auto initialActor = initializeRoomPlacement(left.placements[0]);
    const auto initialObject = initializeRoomPlacement(left.placements[1]);
    const auto initialDoor = initializeRoomPlacement(left.placements[2]);
    assert(initialActor.visible && initialActor.animation == "ms" && initialActor.position.x == 60 &&
           initialActor.position.y == 40 && initialActor.layer == 4);
    assert(initialObject.visible && initialObject.animation == "ms" && initialObject.position.x == 0 &&
           initialObject.position.y == 0);
    assert(!initialDoor.visible && initialDoor.animation == "ms" && initialDoor.position.x == -8 &&
           initialDoor.position.y == 19);
    const auto omitted = parseLayout(R"(<level name="x" size="1/2" angrytime="0">
      <room name="a" offset="0/0" path1="0/0" path2="1/0">
        <actor name="an" layer="2"/><door name="dl" layer="3"/><object name="em" layer="1" animation=""/>
      </room></level>)");
    const auto actorOmitted = initializeRoomPlacement(omitted.rooms[0].placements[0]);
    const auto doorOmitted = initializeRoomPlacement(omitted.rooms[0].placements[1]);
    const auto explicitEmpty = initializeRoomPlacement(omitted.rooms[0].placements[2]);
    assert(!omitted.rooms[0].placements[0].position && !omitted.rooms[0].placements[1].position);
    assert(actorOmitted.visible && actorOmitted.animation == "ms2" && actorOmitted.position.x == 0 &&
           actorOmitted.position.y == 0);
    assert(doorOmitted.visible && doorOmitted.animation == "ms" && doorOmitted.position.x == 0 &&
           doorOmitted.position.y == 0 && doorOmitted.layer == 3);
    assert(explicitEmpty.animation.empty());
    assert(addObjectFlagEffect(0x04, false).flags == 0x04);
    assert(addObjectFlagEffect(0x04, true).flags == 0x24 && !addObjectFlagEffect(0x04, true).appendActor);
    assert(addObjectFlagEffect(0x09, true).flags == 0x29 && addObjectFlagEffect(0x09, true).appendActor);
    assert(addObjectFlagEffect(0x21, false).flags == 0x21 && !addObjectFlagEffect(0x21, false).appendActor);
    assert(addObjectFlagEffect(0x21, true).appendActor);
    assert(left.floors.size() == 1 && left.floors[0].hotspot->y == 5 && left.floors[0].wall == false);
    assert(left.edges.size() == 1 && left.edges[0].target == "right" && left.edges[0].doorOut == "dynamic");
    assert(layout.rooms[1].edges.empty()); // directed, no synthetic reverse edge

    // Archived Art, BBQ and Suntan use an extra literal "/>" after a
    // self-closing room floor. Text between tags is nothing to the reader.
    assert(parseLayout(R"(<level name="x" size="1/2" angrytime="0"><room name="a" offset="0/0"
      path1="0/0" path2="1/0"><floor offset="0/0" size="4/5"/>/></room></level>)").rooms[0].floors.size() == 1);
    accepts([] { parseLayout(R"(<level name="x" size="1/2" angrytime="0"><room name="a" offset="0/0"
      path1="0/0" path2="1/0"><floor offset="0/0" size="4/5"></floor>/></room></level>)"); });
    accepts([] { parseLayout(R"(<level name="x" size="1/2" angrytime="0"><room name="a" offset="0/0"
      path1="0/0" path2="1/0"><object name="x" layer="0"/>/></room></level>)"); });
    accepts([] { parseTricks("<tricks><room><floor/>/></room></tricks>"); });

    const auto tricks = parseTricks("\xef\xbb\xbf"
        R"(<tricks><trick name="x&amp;y" quota1="15" quota2="0" quota3="-1" />
              <trick name="a&#47;b&#x21;&#x1F40A;" quota4="0" angrytime="252" />
           </tricks><!-- closing comment -->)");
    assert(tricks.size() == 2 && tricks[0].name == "x&y");
    assert(tricks[0].quota[0] == 15 && tricks[0].quota[1] == 0 && tricks[0].quota[2] == -1);
    assert(!tricks[0].quota[3] && !tricks[0].angryTime);
    assert(tricks[1].name == "a/b!\xf0\x9f\x90\x8a" && tricks[1].quota[3] == 0 && tricks[1].angryTime == 252);

    const auto a = initializeTrickValues(tricks[0]);
    const auto b = initializeTrickValues(tricks[1]);
    assert((a.quota == std::array<std::int32_t, 4>{15, 0, -1, 0}));
    assert(a.rewardIndex == 0 && a.angryTime == -1);
    assert((b.quota == std::array<std::int32_t, 4>{0, 0, 0, 0}));
    assert(b.rewardIndex == 0 && b.angryTime == 252);
    auto absent = parseTricks("<tricks><trick name='a'/><trick name='b' angrytime='0'/></tricks>");
    assert(initializeTrickValues(absent[0]).angryTime == -1);
    assert(initializeTrickValues(absent[1]).angryTime == 0);
    assert(!absent[0].quota[0] && initializeTrickValues(absent[0]).quota[0] == 0);

    rejects([] { parseTricks("<tricks><trick name=''/></tricks>"); });
    rejects([] { parseTricks("<tricks><trick name='a'/><trick name='a'/></tricks>"); });
    rejects([] { parseTricks("<tricks><trick name='a' name='b'/></tricks>"); });
    rejects([] { parseTricks("<tricks><trick name='a'quota1='0'/></tricks>"); });
    rejects([] { parseTricks("<tricks><trick name='a' quota2='+-5'/></tricks>"); });
    rejects([] { parseTricks("<tricks><trick name='a' quota1='2147483648'/></tricks>"); });
    rejects([] { parseTricks("<tricks><trick name='a' quota1='10x'/></tricks>"); });
    rejects([] { parseTricks("<tricks><trick name='&unknown;'/></tricks>"); });
    rejects([] { parseTricks("<tricks><trick name='&#0;'/></tricks>"); });
    rejects([] { parseTricks("<tricks><trick name='a'></tricks>"); });
    accepts([] { parseTricks("<tricks/>x"); });
    rejects([] { parseTricks("<!DOCTYPE tricks><tricks/>"); });
    rejects([] { parseTricks("<?xml version='1.0' encoding='utf-16'?><tricks/>"); });
    rejects([] { parseLayout(R"(<level name="x" size="1/no" angrytime="0"/>)"); });
    rejects([] { parseLayout(R"(<level name="x" size="1/2" angrytime="0"><room name="a" offset="0/0"
      path1="0/0" path2="1/0"><object name="x" layer="0" visible="1"/></room></level>)"); });
    rejects([] { parseLayout(R"(<level name="x" size="1/2" angrytime="0"><room name="a" offset="0/0"
      path1="0/0" path2="1/0"><door name="d" layer="0" position="1/2" visible=""/></room></level>)"); });
    accepts([] { parseLayout(R"(<level name="x" size="1/2" angrytime="0"><room name="a" offset="0/0"
      path1="0/0" path2="1/0"><neighbor name="missing" doorin="a/b" doorout="b/a" costs="1" /></room></level>)"); });
    rejects([] { parseLevelData("<leveldata/>"); });
    rejects([] { parseLevelData(R"(<leveldata><level name="x" state="playable" reachable="1"
      minquota="70" time="-1"/></leveldata>)"); });

    std::string deep = "<tricks>";
    for (unsigned i = 0; i < 40; ++i) deep += "<x>";
    for (unsigned i = 0; i < 40; ++i) deep += "</x>";
    deep += "</tricks>";
    rejects([&] { parseTricks(deep); });
}

void verifiedProjection(const std::filesystem::path& dir) {
    auto stages = parseLevelData(read(dir / "leveldata.xml"));
    std::size_t rooms = 0, edges = 0, tricks = 0, missingQuota4 = 0;
    for (const auto& s : stages) {
        const auto l = parseLayout(read(dir / s.id / "level.xml"));
        rooms += l.rooms.size();
        for (const auto& r : l.rooms) edges += r.edges.size();
        const auto t = parseTricks(read(dir / s.id / "tricks.xml"));
        tricks += t.size();
        for (const auto& trick : t) {
            assert(trick.quota[0] && trick.quota[1] && trick.quota[2]);
            if (!trick.quota[3]) {
                ++missingQuota4;
                assert(s.id == "level_barbecue" && trick.name == "bed/extinguisher_knotted");
                assert(trick.quota[0] == 15 && trick.quota[1] == 0 && trick.quota[2] == 0);
                const auto initial = initializeTrickValues(trick);
                assert((initial.quota == std::array<std::int32_t, 4>{15, 0, 0, 0}));
                assert(initial.rewardIndex == 0 && initial.angryTime == -1);
            }
        }
        if (s.id == "level_peep") {
            assert(l.alias == "level13" && l.rooms.size() == 6 && t.size() == 4);
            assert(s.reachable == 4 && s.time == 3600 && s.minQuota == 50);
        }
    }
    assert(stages.size() == 17 && rooms == 108 && edges == 213 && tricks == 124 && missingQuota4 == 1);
    std::cout << "Projection: " << stages.size() << " levels / " << rooms << " rooms / "
              << edges << " directed connections / " << tricks << " tricks\n";
}

int main(int argc, char** argv) {
    synthetic();
    encodings();
    if (argc == 2) verifiedProjection(argv[1]);
    else if (argc == 3 && std::string_view(argv[1]) == "--showcase-leveldata") {
        checkShowcase(parseLevelData(read(argv[2])));
        std::cout << "Showcase XML: Peep, Sofa, Mail\n";
    } else if (argc != 1) return 2;
    std::cout << "level_config OK\n";
}

#include "interaction_reach.hpp"
#include "../rebuild_bnd/bnd.hpp"

#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

namespace assets = nfh84::assets;
namespace config = nfh84::config;
namespace routing = nfh::b84::routing;
using namespace nfh::b84::motion;

namespace {

#define CHECK(expression) do { \
    if (!(expression)) throw std::runtime_error(std::string("failed: ") + #expression); \
} while (false)

void synthetic() {
    const auto layout = config::parseLayout(R"(
        <level name="reach" size="800/600" angrytime="280">
          <room name="one" offset="1000/800" path1="0/5" path2="10/5">
             <object name="misleading/name" layer="1" position="9/-1"/>
             <object name="zero" layer="1" position="0/0"/>
             <object name="unknown" layer="1"/>
             <object name="alias" layer="1" position="0/0"/>
             <object name="dupe" layer="1" position="7/11"/>
             <door name="one/two" layer="1" position="3/3"/>
             <neighbor name="two" costs="15" doorin="one/two" doorout="two/one"/>
          </room>
          <room name="two" offset="2000/900" path1="0/5" path2="10/5">
             <door name="two/one" layer="1" position="3/3"/>
          </room>
        </level>)");
    const auto defs = assets::parseObjectsXml(R"(
        <object name="misleading/name"><hotspot name="woody" offset="12/4"/></object>
        <object name="zero"><hotspot name="woody"/></object>
        <object name="unknown"/>
        <icon name="alias"/>
        <object name="dupe"><hotspot name="woody" offset="10/1"/><hotspot name="woody" offset="1/2"/></object>
        <door name="one/two"><hotspot name="woody" offset="1/2"/><hotspot name="woody_out" offset="3/4"/></door>
        <door name="two/one"><hotspot name="woody" offset="2/6"/></door>
    )");
    CHECK(resolveAuthoredApproach(layout, defs, "no_object", "woody").status == ReachStatus::missing_placement);
    CHECK(resolveAuthoredApproach(layout, defs, "unknown", "woody").status == ReachStatus::missing_position);
    CHECK(resolveAuthoredApproach(layout, {}, "misleading/name", "woody").status == ReachStatus::missing_definition);
    CHECK(resolveAuthoredApproach(layout, defs, "alias", "woody").status == ReachStatus::kind_mismatch);
    // 0x4475b0 keeps one place per name, the last one.
    const auto dupe = resolveAuthoredApproach(layout, defs, "dupe", "woody");
    CHECK(dupe.approach && dupe.approach->contact == (routing::Point{8,13}));
    CHECK(resolveAuthoredApproach(layout, defs, "zero", "woody").status == ReachStatus::missing_hotspot_value);
    const auto r = resolveAuthoredApproach(layout, defs, "misleading/name", "woody");
    CHECK(r.status == ReachStatus::resolved && r.approach);
    CHECK(r.approach->room == "one" && r.approach->named_offset == (routing::Point{12,4}));
    CHECK(r.approach->anchor == (routing::Point{9,-1}) && r.approach->contact == (routing::Point{21,3}));
    const auto fallback = resolveAuthoredApproach(layout, defs, "misleading/name", "Woody");
    CHECK(fallback.approach && !fallback.approach->named_offset && fallback.approach->contact == r.approach->anchor);
    CHECK(resolveAuthoredDoorGeometry(layout, defs, "two", "one", "woody").status == DoorGeometryStatus::no_link);
    CHECK(resolveAuthoredDoorGeometry(layout, defs, "one", "two", "woody").status == DoorGeometryStatus::missing_explicit_hotspots);
    try {
        (void)assets::parseObjectsXml("<object name='o'><hotspot name='woody' offset='12/23/45'/></object>");
        throw std::logic_error("accepted bad coordinate");
    } catch (const assets::Error&) {}
}

std::string xml(const nfh::bnd::Archive& archive, const std::string& path) {
    const auto bytes = archive.read(path);
    return {bytes.begin(), bytes.end()};
}

void checkDoor(const AuthoredDoorEndpoint& door, std::string_view name, std::string_view room,
               routing::Point anchor, routing::Point approach, routing::Point exit) {
    CHECK(door.name == name && door.room == room);
    CHECK(door.anchor == anchor && door.approach == approach && door.exit == exit);
    CHECK(!door.live_flags);
}

void realArchive(const char* path) {
    const auto archive = nfh::bnd::Archive::open(path);
    const auto layout = config::parseLayout(xml(archive, "level_peep/level.xml"));
    CHECK(layout.alias == "level13");
    const auto objects = assets::parseObjectsXml(xml(archive, "level_peep/objects.xml"));
    const auto common = assets::parseObjectsXml(xml(archive, "generic/objects.xml"));
    CHECK(objects.item("superglue") && !objects.item("bin") && !common.item("bin"));
    CHECK(!common.object("kit/binoculars"));
    const auto target = resolveAuthoredApproach(layout, objects, "kit/binoculars", "woody");
    CHECK(target.status == ReachStatus::resolved && target.approach);
    CHECK(target.approach->room == "room1");
    CHECK(target.approach->anchor == (routing::Point{837,-50}));
    CHECK(target.approach->named_offset == (routing::Point{736,466}));
    CHECK(target.approach->contact == (routing::Point{1573,416}));

    const auto first = resolveAuthoredDoorGeometry(layout, objects, "room3", "room2", "woody");
    const auto second = resolveAuthoredDoorGeometry(layout, objects, "room2", "room1", "woody");
    CHECK(first.status == DoorGeometryStatus::resolved && first.leg && first.leg->link_cost == 1000);
    CHECK(second.status == DoorGeometryStatus::resolved && second.leg && second.leg->link_cost == 1000);
    checkDoor(first.leg->departure, "room3/room2", "room3", {-118,-7}, {282,413}, {292,413});
    checkDoor(first.leg->arrival, "room2/room3", "room2", {-34,0}, {518,420}, {518,420});
    checkDoor(second.leg->departure, "room2/room1", "room2", {-110,-1}, {290,419}, {300,419});
    checkDoor(second.leg->arrival, "room1/room2", "room1", {1018,-5}, {1570,415}, {1570,415});
    CHECK(resolveAuthoredDoorGeometry(layout, objects, "room3", "room1", "woody").status ==
          DoorGeometryStatus::no_link);

    // Both directions use the same explicitly placed endpoints. There is no
    // direct kit/ancy doorway despite the two authored neighbor edges.
    auto verifyPair = [&](const char* from, const char* to,
                          const char* a, routing::Point anchor_a, routing::Point approach_a, routing::Point exit_a,
                          const char* b, routing::Point anchor_b, routing::Point approach_b, routing::Point exit_b) {
        const auto forward = resolveAuthoredDoorGeometry(layout, objects, from, to, "woody");
        const auto backward = resolveAuthoredDoorGeometry(layout, objects, to, from, "woody");
        CHECK(forward.status == DoorGeometryStatus::resolved && forward.leg && forward.leg->link_cost == 1000);
        CHECK(backward.status == DoorGeometryStatus::resolved && backward.leg && backward.leg->link_cost == 1000);
        checkDoor(forward.leg->departure, a, from, anchor_a, approach_a, exit_a);
        checkDoor(forward.leg->arrival, b, to, anchor_b, approach_b, exit_b);
        checkDoor(backward.leg->departure, b, to, anchor_b, approach_b, exit_b);
        checkDoor(backward.leg->arrival, a, from, anchor_a, approach_a, exit_a);
    };
    verifyPair("room1", "kit", "room1/kit", {-113,-4}, {287,416}, {297,416},
               "kit/room1", {317,-11}, {869,409}, {869,409});
    verifyPair("kit", "lir", "kit/lir", {-121,0}, {279,420}, {289,420},
               "lir/kit", {211,0}, {763,420}, {763,420});
    verifyPair("lir", "ancy", "lir/anc", {-1,-6}, {482,364}, {482,364},
               "anc/lir", {-207,6}, {276,376}, {276,376});
    CHECK(objects.object("kit/anc") && objects.object("anc/kit"));
    CHECK(resolveAuthoredDoorGeometry(layout, objects, "kit", "ancy", "woody").status ==
          DoorGeometryStatus::unresolved_placement_or_hotspot);
    CHECK(resolveAuthoredDoorGeometry(layout, objects, "ancy", "kit", "woody").status ==
          DoorGeometryStatus::unresolved_placement_or_hotspot);
    // The alternate shortcut is valid geometry; fro/anc is actually in room4.
    verifyPair("room1", "room4", "room1/room4", {461,-7}, {944,363}, {944,363},
               "room4/room1", {754,0}, {1237,370}, {1237,370});
    verifyPair("room4", "ancy", "fro/anc", {-110,-7}, {290,413}, {300,413},
               "anc/fro", {273,4}, {825,424}, {825,424});

    int placements = 0;
    for (const auto& room : layout.rooms)
        for (const auto& p : room.placements)
            if (p.name == "woody") {
                ++placements;
                CHECK(room.name == "room3" && p.position && p.position->x == 364 && p.position->y == 375);
                CHECK(!p.animation);
            }
    CHECK(placements == 1);
    std::cout << "Raw Peep reach: room1 (1573,416); room3 -> room2 -> room1;"
              << " room1 <-> kit <-> lir <-> ancy and room1 <-> room4 <-> ancy;"
              << " direct kit <-> ancy unresolved; live flags and initial actor pose unset\n";
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc > 2) throw std::runtime_error("usage: test_interaction_reach [gamedata.bnd]");
        synthetic();
        std::cout << "Synthetic interaction geometry cases passed\n";
        if (argc == 2) realArchive(argv[1]);
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }
}

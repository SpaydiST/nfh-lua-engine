#include "interaction_reach.hpp"
#include "speed_assets.hpp"
#include "../rebuild_bnd/bnd.hpp"

#ifdef NFH_VERIFY_MOD_ALIAS
#include <XmlAliases.h> // Optional, exact installed mod source; not a rebuild dependency.
#endif

#include <array>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace assets = nfh84::assets;
namespace config = nfh84::config;
using namespace nfh::b84::motion;

#define CHECK(expression) do { \
    if (!(expression)) throw std::runtime_error(std::string("failed: ") + #expression); \
} while (false)

static std::string xml(const nfh::bnd::Archive& archive, const std::string& path) {
    const auto bytes = archive.read(path);
    return {bytes.begin(), bytes.end()};
}

static void checkSpeed(const SpeedTable& table, std::string_view id, int speed, int start) {
    const auto row = table.lookup(id);
    CHECK(row && row->speed == speed && row->start == start && row->noise == 0);
}

#ifdef NFH_VERIFY_MOD_ALIAS
static void checkDoorPair(const config::Layout& layout, const assets::ObjectIndex& objects,
                          std::string_view roomA, std::string_view roomB,
                          Point a, Point b) {
    const auto f = resolveAuthoredDoorGeometry(layout, objects, roomA, roomB, "neighbor2");
    const auto r = resolveAuthoredDoorGeometry(layout, objects, roomB, roomA, "neighbor2");
    CHECK(f.status == DoorGeometryStatus::resolved && f.leg && f.leg->link_cost == 1000);
    CHECK(r.status == DoorGeometryStatus::resolved && r.leg && r.leg->link_cost == 1000);
    CHECK(f.leg->departure.approach == a && f.leg->departure.exit == a);
    CHECK(f.leg->arrival.approach == b && f.leg->arrival.exit == b);
    CHECK(r.leg->departure.approach == b && r.leg->departure.exit == b);
    CHECK(r.leg->arrival.approach == a && r.leg->arrival.exit == a);
    CHECK(!f.leg->departure.live_flags && !f.leg->arrival.live_flags);
    CHECK(!r.leg->departure.live_flags && !r.leg->arrival.live_flags);
}

static void checkModProjection(const nfh::bnd::Archive& archive, const config::Layout& layout,
                               const std::string& rawXml, const config::Room& room,
                               const SpeedTable& speeds) {
    using SecondNeighborXml::Kind;
    const auto expanded = SecondNeighborXml::expand(rawXml, Kind::Objects, false);
    CHECK(expanded.valid && expanded.copies != 0);
    const auto effective = assets::parseObjectsXml(expanded.text);
    const auto* actorDef = effective.object("neighbor2");
    CHECK(actorDef && actorDef->gfxKey == "neighbor2" && actorDef->speeds.size() == 8);

    checkDoorPair(layout, effective, "ancy", "lir", {256,376}, {462,364});
    checkDoorPair(layout, effective, "lir", "kit", {763,420}, {279,420});
    checkDoorPair(layout, effective, "kit", "room1", {869,409}, {287,416});
    auto action = [&](const char* door, const char* name, int authoredTicks, const char* facing) {
        const auto* def = effective.object(door);
        CHECK(def);
        const auto* entry = def->uniqueAction(name, "neighbor2");
        CHECK(entry && entry->explicitTicks == authoredTicks && entry->actorBegin == "inv");
        CHECK(entry->objectBegin == std::string("neighbor2_") + name);
        if (facing) CHECK(entry->actorAfter == facing);
    };
    action("anc/lir", "enter", 11, nullptr);
    action("lir/anc", "leave", 22, "ms3");
    action("lir/kit", "enter", 19, nullptr);
    action("kit/lir", "leave", 19, "ms1");
    action("kit/room1", "enter", 19, nullptr);
    action("room1/kit", "leave", 19, "ms1");
    CHECK(resolveAuthoredDoorGeometry(layout, effective, "ancy", "kit", "neighbor2").status ==
          DoorGeometryStatus::unresolved_placement_or_hotspot);
    CHECK(resolveAuthoredDoorGeometry(layout, effective, "ancy", "room4", "neighbor2").status ==
          DoorGeometryStatus::missing_explicit_hotspots);

    const auto target = resolveAuthoredApproach(layout, effective, "kit/binoculars", "neighbor2");
    CHECK(target.approach && target.approach->room == "room1");
    CHECK(target.approach->named_offset == (Point{736,466}));
    CHECK(target.approach->contact == (Point{1573,416}));
    const auto* pristine = effective.object("kit/binoculars");
    const auto* modified = effective.object("kit/binoculars_glue");
    CHECK(pristine && modified);
    CHECK(pristine->uniqueAction("peep", "neighbor2") && modified->uniqueAction("peep_glue", "neighbor2"));
    CHECK(resolveAuthoredApproach(layout, effective, "kit/binoculars_glue", "neighbor2").status ==
          ReachStatus::missing_placement); // Definition isn't a live placement.

    const auto genericAnims = SecondNeighborXml::expand(xml(archive, "generic/anims.xml"), Kind::Animations);
    const auto localAnims = SecondNeighborXml::expand(xml(archive, "level_peep/anims.xml"), Kind::Animations);
    CHECK(genericAnims.valid && localAnims.valid);
    const auto generic = assets::parseAnimsXml(genericAnims.text);
    const auto local = assets::parseAnimsXml(localAnims.text);
    CHECK(generic.find("neighbor2", "mg3") && generic.find("neighbor2", "mg0"));
    CHECK(generic.find("neighbor2", "ms0") && generic.find("neighbor2", "ms3"));
    CHECK(local.find("neighbor2", "phone") && local.find("neighbor2", "burn"));

    // One deterministic walk to a door, not a room transfer or simulated log.
    // Flags remain unknown. An empty pose is valid input to the motion core.
    Actor neighbor2{{"neighbor2", RoomId{0}, {500,420}}, MoveMode::normal, {}, false};
    WalkStep order{{256,376}};
    const RoomWalkPath path{{room.path1.x,room.path1.y}, {room.path2.x,room.path2.y}};
    const auto first = tickWalkStep(neighbor2, order, path, speeds);
    CHECK(first.status == StepStatus::moving && first.move_animation && first.move_animation->name == "mg3");
    CHECK(neighbor2.location.position == (Point{492,420})); // No `ms3` start correction.
    MotionTick last;
    unsigned updates = 1;
    do {
        last = tickWalkStep(neighbor2, order, path, speeds);
        CHECK(!last.noise);
        ++updates;
    } while (last.status == StepStatus::moving && updates < 100);
    CHECK(updates == 46 && last.status == StepStatus::arrived);
    CHECK(neighbor2.location.position == (Point{256,376}) && neighbor2.animation == "ms0");
    std::cout << "Mod source: expanded independent clips and exact clone hotspots;"
              << " three reversible door legs; first local walk takes 46 updates (no gate changes)\n";
}
#endif

int main(int argc, char** argv) {
    try {
        if (argc != 2) throw std::runtime_error("usage: test_peep_neighbor2 /path/to/gamedata.bnd");
        const auto archive = nfh::bnd::Archive::open(argv[1]);
        const auto layout = config::parseLayout(xml(archive, "level_peep/level.xml"));
        const auto objectsXml = xml(archive, "level_peep/objects.xml");
        const auto objects = assets::parseObjectsXml(objectsXml);
        const config::Room* room = nullptr;
        for (const auto& r : layout.rooms) for (const auto& p : r.placements) if (p.name == "neighbor2") {
            CHECK(!room && r.name == "ancy" && p.kind == config::Placement::Kind::actor);
            CHECK(p.position && p.position->x == 500 && p.position->y == 420 && p.layer == 4 && !p.animation);
            room = &r;
        }
        CHECK(room);
        const auto* actorDef = objects.object("neighbor2");
        CHECK(actorDef && actorDef->gfxKey == "neighbor" && actorDef->speeds.size() == 8);
        const auto speeds = bindActorSpeeds(objects, "neighbor2");
        CHECK(speeds && speeds->incomplete.empty());
        constexpr std::array<int,4> walk{3,8,3,8}, run{9,18,9,18}, start{0,8,0,10};
        for (unsigned i = 0; i < walk.size(); ++i) {
            const auto num = std::to_string(i);
            checkSpeed(speeds->table, "mg" + num, walk[i], start[i]);
            checkSpeed(speeds->table, "mr" + num, run[i], start[i]);
        }
        const auto target = resolveAuthoredApproach(layout, objects, "kit/binoculars", "neighbor2");
        CHECK(target.approach && !target.approach->named_offset && target.approach->contact == (Point{837,-50}));
        CHECK(!objects.object("kit/binoculars")->uniqueAction("peep", "neighbor2"));
        CHECK(resolveAuthoredDoorGeometry(layout, objects, "ancy", "lir", "neighbor2").status ==
              DoorGeometryStatus::missing_explicit_hotspots);
        std::cout << "Raw archive: neighbor2 is placed in ancy 500/420 with no pose;"
                  << " eight authored speeds; no clone hotspot or action at binoculars\n";
#ifdef NFH_VERIFY_MOD_ALIAS
        checkModProjection(archive, layout, objectsXml, *room, speeds->table);
#endif
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }
}

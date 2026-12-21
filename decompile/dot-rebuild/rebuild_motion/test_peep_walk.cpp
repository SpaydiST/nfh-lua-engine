#include "speed_assets.hpp"
#include "../rebuild_loader/level_config.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>

namespace motion = nfh::b84::motion;
namespace routing = nfh::b84::routing;
namespace assets = nfh84::assets;
namespace config = nfh84::config;

namespace {

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

std::string read(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("Can't read " + path.string());
    return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
}

routing::Point point(config::Point p) { return {p.x, p.y}; }

void peepClick(const std::filesystem::path& fixture) {
    const auto layout = config::parseLayout(read(fixture / "level.xml"));
    const auto definitions = assets::parseObjectsXml(read(fixture / "generic_objects.xml"));
    routing::RoomGraph graph;
    for (const auto& room : layout.rooms) graph.addRoom(room.name);

    const config::Room* room = nullptr;
    const config::Placement* spawn = nullptr;
    for (const auto& candidate : layout.rooms) {
        for (const auto& p : candidate.placements) {
            if (p.kind == config::Placement::Kind::actor && p.name == "woody") {
                require(!spawn, "Peep projection has duplicate placed Woody");
                room = &candidate;
                spawn = &p;
            }
        }
    }
    require(layout.alias == "level13" && room && room->name == "lir" &&
            spawn && spawn->position && !spawn->animation, "Peep projection identity mismatch");
    const auto actor_speed = motion::bindActorSpeeds(definitions, spawn->name);
    require(actor_speed && actor_speed->incomplete.empty(), "Peep actor speeds unexpectedly missing");
    const auto normal_right = actor_speed->table.lookup("mg1");
    require(normal_right && normal_right->speed == 8 && normal_right->start == 8 &&
            normal_right->noise == 0, "Peep Guide movement row mismatch");

    // No doors needed: the click stays in the same room. The animation test
    // starts in "ms", the name used by the native placement routine 0x43ab40;
    // this is not claimed to be a recording of Peep's actual opening animation.
    const auto id = graph.findRoom(room->name);
    require(id.has_value(), "placed room not in routing index");
    motion::Actor woody{{spawn->name, *id, point(*spawn->position)}, motion::MoveMode::normal,
                        "ms", false};
    const auto start = woody.location.position;
    require(start == (routing::Point{1043, 420}), "unexpected Peep Woody spawn point");
    const motion::RoomWalkPath walk_path{point(room->path1), point(room->path2)};
    const routing::Point click{1180, 100}; // Synthetic room-local input.
    const auto target = motion::projectRoomClick(walk_path, click);
    require(target == (routing::Point{1180, 420}), "GoToPos projection mismatch");

    const auto walk = motion::planWalk(graph, woody, {woody.location.room, target});
    require(walk.status == routing::RouteStatus::found && walk.rooms.size() == 1 &&
            walk.rooms.front() == woody.location.room && walk.final_point,
            "couldn't plan same-room Peep walk");
    motion::WalkStep step{*walk.final_point};
    unsigned updates = 0;
    for (; updates < 100; ++updates) {
        const auto result = motion::tickWalkStep(woody, step, walk_path, actor_speed->table);
        require(result.wrote_position && result.direction == motion::Direction::plus_x &&
                !result.noise && woody.location.position.y == target.y,
                "unexpected Peep walk notification or position");
        if (result.status == motion::StepStatus::arrived) {
            require(result.idle_animation && result.idle_animation->name == "ms1",
                    "unexpected idle animation at Peep destination");
            ++updates;
            break;
        }
        require(result.status == motion::StepStatus::moving, "Peep walk didn't progress");
        if (updates == 0) require(woody.location.position.x == 1051, "wrong initial movement increment");
    }
    require(woody.location.position == target && updates == 18 && woody.location.room == *id,
            "Peep click-to-position regression");
    std::cout << "Peep Guide projection: woody / lir / (1043,420), click (1180,100)"
              << " -> (1180,420) in " << updates << " logic updates; mg1=8, start=8, noise=0\n";
}

} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: test_peep_walk /path/to/fixtures/guide_peep\n";
        return 2;
    }
    try {
        peepClick(argv[1]);
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

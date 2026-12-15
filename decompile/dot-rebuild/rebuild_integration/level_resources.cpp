#include "level_resources.hpp"
#include <limits>
#include <stdexcept>

namespace nfh::rebuild {
namespace {
std::string text(const bnd::Bytes& data) { return {data.begin(), data.end()}; }
}
LevelResources readLevel(const bnd::Archive& archive, const std::string& archive_prefix) {
    if (archive_prefix.empty() || archive_prefix.back()=='/')
        throw std::invalid_argument("expected non-empty exact archive prefix without trailing slash");
    return {nfh84::config::parseLayout(text(archive.read(archive_prefix+"/level.xml"))),
            nfh84::config::parseTricks(text(archive.read(archive_prefix+"/tricks.xml")))};
}
b84::routing::RoomGraph buildRoutingGraph(const nfh84::config::Layout& layout,
                                        const std::vector<b84::routing::Door>& resolved_doors) {
    b84::routing::RoomGraph graph;
    for (const auto& room : layout.rooms) graph.addRoom(room.name);
    for (const auto& door : resolved_doors) {
        const auto id=graph.addDoor(door.name,door.position,door.flags);
        for (const auto& named : door.hotspots) graph.setHotspot(id,named.first,named.second);
    }
    for (const auto& room : layout.rooms) {
        const auto source=graph.findRoom(room.name).value();
        for (const auto& e : room.edges) {
            const auto target=graph.findRoom(e.target);
            const auto departure=graph.findDoor(e.doorIn);
            const auto arrival=graph.findDoor(e.doorOut);
            if (!(target && departure && arrival) ||
                e.cost>static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max()))
                throw std::runtime_error("unresolved or unsupported routing edge: "+room.name+" -> "+e.target);
            graph.addLink(source,{*target,*departure,*arrival,static_cast<std::int32_t>(e.cost)});
        }
    }
    return graph;
}
}

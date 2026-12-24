#include "host_session.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include "../rebuild_assetmap/asset_map.hpp"
#include <utility>

namespace nfh::rebuild {
namespace {
std::string text(const bnd::Bytes& raw){return {raw.begin(),raw.end()};}
bool usable(b84::rebuild::LevelState state) {
    using b84::rebuild::LevelState;
    return state==LevelState::playable || state==LevelState::finished||state==LevelState::perfect;
}
bool usable(b84::rebuild::SetState state) {
    using b84::rebuild::SetState;
    return state!=SetState::locked&&state!=SetState::illegal;
}
// A mod's locked door: level.xml links the rooms by a door that stands
// nowhere yet, and a recipe puts it in the place of the closed one. Keep it
// in its room, hidden, so everybody can use it from that moment.
void addLaterDoors(nfh84::config::Layout& layout,std::string_view combine){
    const auto placed=[&](std::string_view name){
        return std::any_of(layout.rooms.begin(),layout.rooms.end(),[&](const auto& room){
            return std::any_of(room.placements.begin(),room.placements.end(),[&](const auto& p){return p.name==name;});
        });
    };
    const auto add=[&](const nfh84::assets::AttributeNode& row){
        const auto name=row.attrs.find("name");
        if(row.tag!="combination" || name==row.attrs.end() || placed(name->second))return;
        for(auto& room:layout.rooms)for(const auto& edge:room.edges)if(edge.doorIn==name->second){
            room.placements.push_back({nfh84::config::Placement::Kind::door,name->second,1,
                                       nfh84::config::Point{0,0},std::nullopt,false});
            return;
        }
    };
    for(const auto& root:nfh84::assets::parseAttributeXml(combine)){
        add(root);
        for(const auto& row:root.children)add(row);
    }
}
}

HostSession::HostSession(const std::filesystem::path& dir)
 : modArchive_(dir/"modloader.bnd"),
   gamedata_(bnd::Archive::open(dir/"gamedata.bnd")),
   catalog_(readCampaignCatalog(text(gamedata_.read("leveldata.xml")))) {}
std::optional<std::string> HostSession::modText(const std::string& entry) const {
    if(!std::filesystem::is_regular_file(modArchive_))return std::nullopt;
    const auto archive=bnd::Archive::open(modArchive_);
    if(!archive.contains(entry))return std::nullopt;
    return text(archive.read(entry));
}
const LevelResources* HostSession::active() const noexcept {
    return stage_? &*stage_:nullptr;
}
const nfh84::config::Room* HostSession::observedRoom() const noexcept {
    return stage_&&room_? &stage_->layout.rooms[*room_]:nullptr;
}
OpenStage HostSession::openStage(const std::string& id) {
    last_error_.clear();
    const auto level=std::find_if(catalog_.levels.begin(),catalog_.levels.end(),[&](const auto& l){return l.name==id;});
    if(level==catalog_.levels.end()) return OpenStage::not_in_catalog;
    const auto group=std::find_if(catalog_.sets.begin(),catalog_.sets.end(),[&](const auto& s){return s.name==level->set;});
    if(group==catalog_.sets.end()||!usable(group->state)||!usable(level->state)) return OpenStage::locked;
    return openResources(id);
}
OpenStage HostSession::openResources(const std::string& id) {
    last_error_.clear();
    try {
        auto resources=readLevel(gamedata_,id);
        nfh84::config::dropRepeatedPlacements(resources.layout);
        if(const auto recipes=id+"/combine.xml";gamedata_.contains(recipes))
            addLaterDoors(resources.layout,text(gamedata_.read(recipes)));
        if(resources.layout.rooms.empty()) throw std::runtime_error("level contains no rooms");
        std::size_t first=0;
        for(std::size_t i=0;i<resources.layout.rooms.size();++i) {
            const auto& places=resources.layout.rooms[i].placements;
            if(std::any_of(places.begin(),places.end(),[](const auto& p){
                return p.kind==nfh84::config::Placement::Kind::actor&&p.name=="woody";
            })) {first=i;break;}
        }
        auto new_id=id;
        stage_=std::move(resources);
        active_id_.swap(new_id);
        room_=first;
        return OpenStage::opened;
    } catch(const std::exception& e) {
        last_error_=e.what();
        return OpenStage::invalid_resources;
    }
}
bool HostSession::inspectRoom(const std::string& name){
    if(!stage_) return false;
    const auto& rooms=stage_->layout.rooms;
    const auto room=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){return r.name==name;});
    if(room==rooms.end()) return false;
    room_=static_cast<std::size_t>(room-rooms.begin());
    return true;
}
}

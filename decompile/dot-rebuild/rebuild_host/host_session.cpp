#include "host_session.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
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
        if(id=="level_piano")nfh84::config::dropRepeatedPlacements(resources.layout);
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

#include "campaign_catalog.hpp"
#include "../rebuild_loader/level_config.hpp"
#include <algorithm>
#include <array>
#include <limits>
#include <string>
#include <utility>

namespace nfh::rebuild {
namespace {
using b84::rebuild::SetState;
using b84::rebuild::LevelState;
using b84::rebuild::UserDataError;
template<class State,std::size_t N>
State stateOf(const std::string& value,const std::array<std::string_view,N>& allowed) {
    const auto it=std::find(allowed.begin(),allowed.end(),value);
    if(it==allowed.end()) throw UserDataError("Unsupported native catalog state");
    return static_cast<State>(it-allowed.begin());
}
std::int32_t intField(std::uint32_t val) {
    if(val>static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max()))
        throw UserDataError("Native catalog value outside signed 32-bit range");
    return static_cast<std::int32_t>(val);
}
constexpr std::array<std::string_view,5> level_states{"illegal","locked","playable","finished","perfect"};
constexpr std::array<std::string_view,7> set_states{"illegal","locked","playable","finished","bronze","silver","gold"};
}
b84::rebuild::Catalog readCampaignCatalog(std::string_view xml) {
    const auto groups=nfh84::config::parseGroupedLevelData(xml);
    b84::rebuild::Catalog out;
    for(const auto& group:groups) {
        out.sets.push_back({group.id,group.next.value_or(""),stateOf<SetState>(group.state,set_states)});
        for(const auto& stage:group.stages) {
            b84::rebuild::Level l;
            l.name=stage.id;
            l.set=group.id;
            l.state=stateOf<LevelState>(stage.state,level_states);
            l.reachable=intField(stage.reachable);
            l.minquota=intField(stage.minQuota);
            l.time=intField(stage.time);
            out.levels.push_back(std::move(l));
        }
    }
    return out;
}
}

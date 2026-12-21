#pragma once
#include "../rebuild_app/UserData.hpp"
#include <string_view>

namespace nfh::rebuild {
// Convert native grouped leveldata.xml into the rebuilt application catalog.
// Does not load/update the user's save or accept the custom profile format.
b84::rebuild::Catalog readCampaignCatalog(std::string_view native_leveldata);
}

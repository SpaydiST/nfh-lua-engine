#pragma once

#include "../rebuild_assetmap/asset_map.hpp"
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace nfh::rebuild::ui {
// Build 84 requested exclusive DirectDraw. The opt-in rebuilt equivalent is
// a non-topmost popup on the existing desktop; never switch device modes.
enum class Presentation { windowed, borderless };

// Import only an explicit screen preference, not the rest of the profile.
// Reuse the bounded BND XML reader: no external entities or includes.
inline Presentation parsePresentation(std::string_view xml) {
    const auto roots=nfh84::assets::parseAttributeXml(xml);
    if(roots.size()!=1 || roots.front().tag!="gameoptions")
        throw std::runtime_error("Expected one gameoptions element");
    const nfh84::assets::AttributeNode* screen=nullptr;
    for(const auto& child:roots.front().children){
        if(child.tag!="screen")continue;
        if(screen || !child.children.empty())throw std::runtime_error("Ambiguous screen element");
        screen=&child;
    }
    if(screen){
        const auto value=screen->attrs.find("fullscreen");
        if(value!=screen->attrs.end()){
            if(value->second=="true")return Presentation::borderless;
            if(value->second=="false")return Presentation::windowed;
        }
    }
    throw std::runtime_error("Expected screen fullscreen=\"true\" or \"false\"");
}

inline Presentation readPresentation(const std::filesystem::path& file) {
    if(!std::filesystem::is_regular_file(file))
        throw std::runtime_error("Expected a regular screen options file");
    std::ifstream input(file,std::ios::binary);
    constexpr std::size_t limit=64*1024;
    std::string bytes(limit+1,'\0');
    input.read(bytes.data(),static_cast<std::streamsize>(bytes.size()));
    if(input.bad() || !input.eof() || input.gcount()<=0)
        throw std::runtime_error("Cannot read screen options (64 KiB maximum)");
    bytes.resize(static_cast<std::size_t>(input.gcount()));
    return parsePresentation(bytes);
}

// Build 84 centers the client rectangle on the screen before adjusting for
// non-client borders (0x428b39). Keep the entire frame on the work area.
inline int centeredFrameOrigin(int screenBegin,int screenEnd,int clientSize,int borderOffset,
                               int workBegin,int lastOrigin) noexcept {
    const auto pos=screenBegin+(std::int64_t{screenEnd}-screenBegin-clientSize)/2+borderOffset;
    return static_cast<int>(std::clamp<std::int64_t>(pos,workBegin,lastOrigin));
}
} // namespace nfh::rebuild::ui

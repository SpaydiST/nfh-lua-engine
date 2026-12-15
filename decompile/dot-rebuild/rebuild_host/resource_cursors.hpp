#pragma once
#include "native_cursor.hpp"
#include "../rebuild_peep/recipe_fingerprint.hpp"
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>

namespace nfh::rebuild::cursor {
// E:4059a6..405c8f, plus independent wait E:404de5. *Not* the
// TGA hotspots. Each native RT_CURSOR includes its own hotspot and masks.
struct alignas(4) ResourceImage {
    std::array<std::uint8_t,308> bytes;
};
using ResourceBank=std::array<ResourceImage,entries.size()+1>;
inline constexpr std::size_t stockImageSize=1265664;
inline std::optional<ResourceBank> verifiedResources(std::string_view bytes) noexcept {
    using nfh84::peep::fingerprint_detail::sha256Bounded;
    constexpr std::array<std::uint32_t,8> imageHash{{
        0x21f845de,0x109cb176,0x98a6b55e,0xd3b483ca,0xb2c4bcab,0x42f53b5f,0x12a7879c,0x2388560f}};
    if(bytes.size()!=stockImageSize || sha256Bounded<stockImageSize>(bytes)!=imageHash)return {};
    // Fixed file offsets only after the entire user-supplied image matches.
    // The pinned resource directory and group -> leaf edges are independently
    // checked in verify_cursor_b84.py. Group 123 is not registered here.
    constexpr std::array<unsigned,entries.size()+1> leaf{{14,11,10,13,9,12,1,3,6,2,4,8,7}};
    ResourceBank result;
    for(std::size_t i=0;i<leaf.size();++i) {
        const auto offset=0x114a98u+(leaf[i]-1)*0x150u;
        auto& dst=result[i].bytes;
        if(offset>bytes.size()-dst.size())return {};
        std::memcpy(dst.data(),bytes.data()+offset,dst.size());
    }
    return result;
}
inline std::optional<ResourceBank> adjacentResources(const std::filesystem::path& data) noexcept {
    namespace fs=std::filesystem;
    try {
        const auto path=fs::canonical(data).parent_path()/"game.exe";
        if(!fs::is_regular_file(fs::symlink_status(path)) || fs::file_size(path)!=stockImageSize)return {};
        std::ifstream in(path,std::ios::binary);
        if(!in)return {};
        std::string bytes(stockImageSize,'\0');
        if(!in.read(bytes.data(),static_cast<std::streamsize>(bytes.size())) ||
           in.peek()!=std::char_traits<char>::eof())return {};
        return verifiedResources(bytes);
    } catch(const std::exception&) {
        return {}; // optional source; never prevent a data-only launch
    }
}
// The loading cursor is a resource even in coloured mode. Never substitute
// a neighbouring slot if the requested shape or bank is unavailable.
template<class T>
inline T bankImage(Shape shape,bool colored,const std::array<T,entries.size()>& art,
                   const std::array<T,entries.size()+1>& resources) noexcept {
    const auto index=static_cast<unsigned>(shape);
    if(index>=resources.size())return {};
    return colored && shape!=Shape::wait?art[index]:resources[index];
}
} // namespace nfh::rebuild::cursor

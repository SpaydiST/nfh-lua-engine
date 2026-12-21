#pragma once
#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include <charconv>
#include <set>
#include <filesystem>
#include <optional>

namespace nfh::rebuild::font {
inline constexpr std::size_t manifestLimit=48;
inline constexpr std::uintmax_t fontLimit=8u*1024u*1024u;
struct Manifest {
    std::vector<std::string> installs;
    std::optional<unsigned> charset;
};
inline bool leaf(std::string_view name) noexcept {
    const auto dot=name.find('.');
    if(dot==0 || dot==std::string_view::npos || dot>50 || name.size()!=dot+4 ||
       name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")<dot)
        return false;
    const auto letter=[&](std::size_t i){
        const auto c=name[i];
        return c>='A'&&c<='Z'?static_cast<char>(c-'A'+'a'):c;
    };
    const auto baseIs=[&](std::string_view word){
        if(word.size()!=dot)return false;
        for(std::size_t i=0;i<dot;++i)if(letter(i)!=word[i])return false;
        return true;
    };
    // These names can map to devices even with a .ttf extension on Win32.
    if(baseIs("con")||baseIs("prn")||baseIs("aux")||baseIs("nul") ||
       (dot==4 && name[3]>='0'&&name[3]<='9' &&
        ((letter(0)=='c'&&letter(1)=='o'&&letter(2)=='m') ||
         (letter(0)=='l'&&letter(1)=='p'&&letter(2)=='t'))))return false;
    return (name[dot+1]=='t'||name[dot+1]=='T') &&
           (name[dot+2]=='t'||name[dot+2]=='T') && (name[dot+3]=='f'||name[dot+3]=='F');
}
inline std::string folded(std::string name) {
    for(char& c:name)if(c>='A'&&c<='Z')c=static_cast<char>(c-'A'+'a');
    return name;
}
inline Manifest parse(std::string_view xml) {
    if(xml.size()>512u*1024u)throw std::runtime_error("Font manifest too large");
    const auto root=nfh84::assets::parseAttributeXml(xml);
    if(root.size()!=1 || root.front().tag!="fonts")throw std::runtime_error("Unexpected font manifest root");
    Manifest out;
    std::set<std::string> seen;
    unsigned localeCount=0;
    for(const auto& row:root.front().children){
        if(row.tag=="install" && out.installs.size()<manifestLimit){
            const auto v=row.attrs.find("file");
            if(v!=row.attrs.end() && leaf(v->second) && seen.insert(folded(v->second)).second)
                out.installs.push_back(v->second);
        }else if(row.tag=="locale"){
            const auto v=row.attrs.find("charset");
            ++localeCount;
            if(v!=row.attrs.end()){
                unsigned charset{};
                const auto* begin=v->second.data();
                const auto* end=begin+v->second.size();
                const auto n=std::from_chars(begin,end,charset);
                if(n.ec==std::errc{} && n.ptr==end && charset<=255)out.charset=charset;
            }
        }
    }
    if(localeCount!=1)out.charset.reset();
    return out;
}
inline Manifest read(const bnd::Archive& game) {
    if(!game.contains("fonts.xml"))return {};
    const auto bytes=game.read("fonts.xml");
    if(bytes.empty())return {};
    return parse(std::string_view(reinterpret_cast<const char*>(bytes.data()),bytes.size()));
}
// Native path is ../data/<install file> relative to the original bin84.
// Use the selected data root instead; never probe CWD, PATH, other drives,
// BND entries, network addresses or a relative path from XML.
inline std::optional<std::filesystem::path> locate(const std::filesystem::path& data,std::string_view name) {
    namespace fs=std::filesystem;
    if(!leaf(name))return {};
    std::error_code ec;
    const auto root=fs::canonical(data,ec);
    if(ec)return {};
    const auto path=root/fs::path(name);
    if(!fs::is_regular_file(fs::symlink_status(path,ec))||ec)return {};
    const auto resolved=fs::canonical(path,ec);
    if(ec || resolved.parent_path()!=root)return {};
    const auto bytes=fs::file_size(resolved,ec);
    if(ec || bytes<12 || bytes>fontLimit)return {};
    return resolved;
}
} // namespace nfh::rebuild::font

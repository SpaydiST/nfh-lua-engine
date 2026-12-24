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
    // Mods also ship "AA Magnum.ttf", "L.G.ttf" and OpenType files. Everything
    // stays one plain component: no separators, no space or dot beside a dot.
    const auto dot=name.find('.'),last=name.rfind('.');
    if(name.size()<5 || name.size()>54 || dot==0 || last!=name.size()-4 || name.front()==' ' ||
       name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_- .")<last ||
       name.find(" .")!=name.npos || name.find("..")!=name.npos)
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
    const char kind=letter(last+1);
    return (kind=='t'||kind=='o') && letter(last+2)=='t' && letter(last+3)=='f';
}
inline std::string folded(std::string name) {
    for(char& c:name)if(c>='A'&&c<='Z')c=static_cast<char>(c-'A'+'a');
    return name;
}
// A mod's face often has the family name of the original one, and Windows may
// have that one installed: GDI would then draw boxes for the letters it lacks.
// Mark the family and full names inside the loaded copy ("A.C.M.E." becomes
// "~.C.M.E.") and return the marked names, so the host can ask for this very face.
inline constexpr char privateMark='~';
inline std::set<std::u16string> makePrivate(std::vector<std::uint8_t>& font) {
    std::set<std::u16string> out;
    const auto u16=[&](std::size_t at)->std::size_t{
        return at+2<=font.size()?font[at]*256u+font[at+1]:0u;
    };
    const auto u32=[&](std::size_t at){return u16(at)*65536u+u16(at+2);};
    const auto tables=std::min<std::size_t>(u16(4),64);
    std::size_t name=0;
    for(std::size_t i=0;i<tables;++i)if(u32(12+16*i)==0x6e616d65u)name=u32(20+16*i);
    if(!name || name+6>font.size())return out;
    const auto count=std::min<std::size_t>(u16(name+2),4096),strings=name+u16(name+4);
    std::set<std::size_t> marked; // records may share one string
    std::vector<std::pair<std::size_t,std::size_t>> wideNames;
    for(std::size_t i=0;i<count;++i){
        const auto record=name+6+12*i;
        const auto platform=u16(record),id=u16(record+6),length=u16(record+8),at=strings+u16(record+10);
        if((id!=1 && id!=4 && id!=16) || length<2 || at+length>font.size() || at<name)continue;
        const bool single=platform==1;
        if(marked.insert(at).second){
            if(!single)font[at]=0;
            font[at+(single?0:1)]=static_cast<std::uint8_t>(privateMark);
        }
        if(!single)wideNames.emplace_back(at,length);
    }
    for(const auto& [at,length]:wideNames){
        std::u16string text;
        for(std::size_t i=0;i+1<length;i+=2)text+=static_cast<char16_t>(u16(at+i));
        for(auto& c:text)if(c>=u'A'&&c<=u'Z')c=static_cast<char16_t>(c-u'A'+u'a');
        out.insert(std::move(text));
    }
    return out;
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

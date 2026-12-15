#pragma once

#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_loader/xml_text_decode.hpp"

#include <charconv>
#include <utility>

namespace nfh::b84::scene_render::metadata_detail {
namespace asset = nfh84::assets;
namespace xml = nfh84::xml_text;
[[noreturn]] inline void reject(const char* detail) { throw asset::Error(detail); }
inline bool letter(char c) { return (c>='a' && c<='z') || (c>='A' && c<='Z'); }
inline bool digit(char c) { return c>='0' && c<='9'; }
inline bool space(char c) { return c==' ' || c=='\r' || c=='\n' || c=='\t'; }
inline bool start_name(char c) { return letter(c) || c=='_'; }
inline bool end_name(char c) { return start_name(c) || digit(c) || c=='-' || c=='.'; }

// Limited metadata element scanner, no DTD, text content, namespaces or
// external entities. The visual index is parsed/validated by the project's
// existing parser first; the retained overlay below checks every row count.
struct Tag {
    std::string_view name;
    asset::MetadataFields attributes;
    const std::string* get(std::string_view key) const {
        const auto i=attributes.find(key);
        return i==attributes.end()?nullptr:&i->second;
    }
};

class MetaScan {
public:
    explicit MetaScan(std::string_view bytes) : decoded_(xml::decode(bytes,16u<<20u)), in_(decoded_.view()) {}
    template<class Visitor> void read(Visitor visit) {
        if (take("<?xml")) {
            if (in_.empty() || !space(in_.front())) reject("malformed XML declaration");
            Tag declaration;
            attrs(declaration,"?>");
            const auto* v=declaration.get("version"),*enc=declaration.get("encoding");
            if (!v || *v!="1.0" || (enc && !decoded_.agreesWithDeclaration(*enc)))
                reject("unsupported XML declaration");
        }
        misc();
        while (!in_.empty()) { element(visit); misc(); }
    }
private:
    xml::Text decoded_;
    std::string_view in_;
    std::vector<Tag> path_;
    std::size_t nodes_=0;
    bool take(std::string_view s) {
        if (in_.substr(0,s.size())!=s) return false;
        in_.remove_prefix(s.size());
        return true;
    }
    void require(std::string_view s) { if (!take(s)) reject("unexpected XML token"); }
    bool eat_space() {
        const auto old=in_.size();
        while (!in_.empty() && space(in_.front())) in_.remove_prefix(1);
        return old!=in_.size();
    }
    void misc() {
        for (;;) {
            eat_space();
            if (!take("<!--")) return;
            const auto n=in_.find("--");
            if (n==std::string_view::npos || in_.substr(n,3)!="-->") reject("malformed XML comment");
            in_.remove_prefix(n+3);
        }
    }
    std::string_view name() {
        if (in_.empty() || !start_name(in_.front())) reject("bad XML name");
        std::size_t len=1;
        while (len<in_.size() && end_name(in_[len])) ++len;
        const auto out=in_.substr(0,len); in_.remove_prefix(len); return out;
    }
    void entity(std::string& value) {
        const auto n=in_.substr(0,17).find(';');
        if (n==std::string_view::npos) reject("malformed XML entity");
        const auto e=in_.substr(0,n);in_.remove_prefix(n+1);
        if (e=="amp") value+='&';
        else if (e=="lt") value+='<';
        else if (e=="gt") value+='>';
        else if (e=="quot") value+='"';
        else if (e=="apos") value+='\'';
        else if (!e.empty() && e.front()=='#') {
            const bool hex=e.size()>1 && e[1]=='x';
            const auto number=e.substr(hex?2:1);
            std::uint32_t code=0;
            const auto conv=std::from_chars(number.data(),number.data()+number.size(),code,hex?16:10);
            if (conv.ec!=std::errc{} || conv.ptr!=number.data()+number.size() || !xml::xmlCharacter(code))
                reject("invalid numeric XML entity");
            xml::appendCodePoint(value,code);
        } else reject("unknown XML entity");
    }
    std::string value() {
        if (in_.empty() || (in_.front()!='"' && in_.front()!='\'')) reject("unquoted XML value");
        const char quote=in_.front(); in_.remove_prefix(1);
        std::string out;
        while (!in_.empty()) {
            const char c=in_.front(); in_.remove_prefix(1);
            if (c==quote) return out;
            if (c=='<') reject("invalid XML attribute");
            if (c=='&') entity(out);
            else { if (c=='\r') take("\n"); out+=space(c)?' ':c; }
        }
        reject("unclosed XML quote");
    }
    // Returns true for child-bearing element. For an XML declaration,
    // the only valid terminator is '?>'.
    bool attrs(Tag& tag, std::string_view declaration_end={}) {
        for (;;) {
            const bool sep=eat_space();
            if (!declaration_end.empty()) {
                if (take(declaration_end)) return false;
            } else {
                if (take("/>")) return false;
                if (take(">")) return true;
            }
            if (!sep) reject("missing XML attribute separator");
            const auto key=name();eat_space();require("=");eat_space();
            if (!tag.attributes.emplace(key,value()).second) reject("duplicate XML attribute");
        }
    }
    template<class Visitor> void element(Visitor& visit) {
        if (path_.size()>=32 || ++nodes_>160000) reject("animation XML limit");
        require("<");
        Tag tag{name(),{}};
        const bool children=attrs(tag);
        path_.push_back(std::move(tag));
        visit(path_);
        if (children) {
            for (;;) {
                misc();
                if (take("</")) {
                    if (name()!=path_.back().name) reject("mismatched XML closing element");
                    eat_space(); require(">"); break;
                }
                element(visit);
            }
        }
        path_.pop_back();
    }
};

inline const std::string& required(const Tag& tag,std::string_view key) {
    const auto* s=tag.get(key);
    if (!s || s->empty()) reject("missing required XML field");
    return *s;
}

template<class Visitor> void scan_xml(std::string_view bytes, Visitor visit) {
    try { MetaScan(bytes).read(std::move(visit)); }
    catch (const xml::Error& e) { throw asset::Error(e.what()); }
}

} // namespace nfh::b84::scene_render::metadata_detail

#include "asset_map.hpp"
#include "../rebuild_loader/xml_text_decode.hpp"

#include <charconv>
#include <utility>

namespace nfh84::assets {
namespace {

using nfh84::xml_text::Text;

using Node = AttributeNode;

bool space(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }
bool alpha(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
bool digit(char c) { return c >= '0' && c <= '9'; }
bool firstName(char c) { return alpha(c) || c == '_'; }
bool nameTail(char c) { return firstName(c) || digit(c) || c == '-' || c == '.'; }

// A strict element/attribute grammar for known object metadata only.
// Handles fragment sequences because several shipped indexes have no <objects> wrapper.
class Elements {
    const Text text_;
    const std::string_view text;
    std::size_t at = 0, count = 0;

    static Text decode(std::string_view input) {
        try { return nfh84::xml_text::decode(input, 16 * 1024 * 1024); }
        catch (const nfh84::xml_text::Error& e) { throw Error(e.what()); }
    }
    char peek() const { return at < text.size() ? text[at] : '\0'; }
    bool take(std::string_view s) {
        if (text.substr(at, s.size()) != s) return false;
        at += s.size();
        return true;
    }
    [[noreturn]] void error(const char* detail) const {
        throw Error(std::string(detail) + " at decoded XML byte " + std::to_string(at));
    }
    void require(std::string_view s) { if (!take(s)) error("Unexpected XML token"); }
    bool skipSpace() {
        const auto start = at;
        while (space(peek())) ++at;
        return at != start;
    }
    void skipMisc() {
        for (;;) {
            skipSpace();
            if (!take("<!--")) break;
            const auto stop = text.find("--", at);
            if (stop == std::string_view::npos || text.substr(stop, 3) != "-->") error("Invalid XML comment");
            at = stop + 3;
        }
    }
    std::string name() {
        if (!firstName(peek())) error("Expected element or attribute name");
        const auto start = at++;
        while (nameTail(peek())) ++at;
        return std::string(text.substr(start, at - start));
    }
    void entity(std::string& value) {
        const auto input = text.substr(at, 17);
        const auto stop = input.find(';');
        if (stop == std::string_view::npos) error("Unterminated entity");
        const auto t = input.substr(0, stop);
        at += stop + 1;
        if (t == "amp") value.push_back('&');
        else if (t == "lt") value.push_back('<');
        else if (t == "gt") value.push_back('>');
        else if (t == "quot") value.push_back('"');
        else if (t == "apos") value.push_back('\'');
        else if (!t.empty() && t.front() == '#') {
            const bool hex = t.size() > 1 && t[1] == 'x';
            const auto literal = t.substr(hex ? 2 : 1);
            std::uint32_t code{};
            auto r = std::from_chars(literal.data(), literal.data() + literal.size(), code, hex ? 16 : 10);
            if (r.ec != std::errc{} || r.ptr != literal.data() + literal.size() ||
                !nfh84::xml_text::xmlCharacter(code)) error("Invalid numeric entity");
            nfh84::xml_text::appendCodePoint(value, code);
        } else error("Unknown entity");
    }
    std::string attrValue() {
        const char quote = peek();
        if (quote != '\'' && quote != '"') error("Expected quoted attribute");
        ++at;
        std::string out;
        while (at < text.size() && peek() != quote) {
            const auto c = text[at++];
            if (c == '<') error("Unexpected '<' in attribute");
            if (c == '&') entity(out);
            else if (c == '\r') {
                take("\n");
                out.push_back(' ');
            } else out.push_back(space(c) ? ' ' : c);
        }
        if (at == text.size()) error("Unterminated attribute");
        ++at;
        return out;
    }
    void attr(Node& n) {
        auto key = name();
        skipSpace();
        require("=");
        skipSpace();
        if (!n.attrs.emplace(std::move(key), attrValue()).second) error("Duplicate XML attribute");
    }
    Node element(unsigned depth) {
        if (depth > 32 || ++count > 160000) error("XML tree limit");
        require("<");
        Node n{name(), {}, {}};
        for (;;) {
            const bool split = skipSpace();
            if (take("/>")) return n;
            if (take(">")) break;
            if (!split) error("Missing space before XML attribute");
            attr(n);
        }
        for (;;) {
            skipMisc();
            if (take("</")) {
                if (name() != n.tag) error("Mismatched closing tag");
                skipSpace();
                require(">");
                return n;
            }
            n.children.push_back(element(depth + 1));
        }
    }
public:
    explicit Elements(std::string_view source) : text_(decode(source)), text(text_.view()) {}
    Elements(const Elements&) = delete;
    Elements& operator=(const Elements&) = delete;
    std::vector<Node> read() {
        if (text.substr(0, 5) == "<?xml") {
            at = 5;
            if (!space(peek())) error("Expected space after XML declaration");
            Node declaration;
            for (;;) {
                const bool split = skipSpace();
                if (take("?>")) break;
                if (!split) error("Missing space in XML declaration");
                attr(declaration);
            }
            const auto v = declaration.attrs.find("version");
            if (v == declaration.attrs.end() || v->second != "1.0") error("Expected XML version 1.0");
            const auto e = declaration.attrs.find("encoding");
            if (e != declaration.attrs.end() && !text_.agreesWithDeclaration(e->second))
                error("Unsupported XML encoding or mismatch with BOM");
        }
        std::vector<Node> result;
        skipMisc();
        while (at < text.size()) {
            result.push_back(element(1));
            skipMisc();
        }
        return result;
    }
};

const std::string* value(const Node& n, std::string_view key) {
    const auto i = n.attrs.find(key);
    return i == n.attrs.end() ? nullptr : &i->second;
}
const std::string& req(const Node& n, std::string_view key) {
    const auto* v = value(n, key);
    if (!v || v->empty()) throw Error(n.tag + " missing " + std::string(key));
    return *v;
}
std::optional<std::string> optionalText(const Node& n, std::string_view key) {
    if(const auto* raw=value(n,key);raw && !raw->empty())return *raw;
    return std::nullopt;
}

std::int32_t signedDecimal(std::string_view field, std::string_view label) {
    while (!field.empty() && space(field.front())) field.remove_prefix(1);
    while (!field.empty() && space(field.back())) field.remove_suffix(1);
    bool prefixed = false;
    if (!field.empty() && field.front() == '+') {
        field.remove_prefix(1);
        prefixed = true;
    }
    const auto bad = [&] { return Error("Invalid signed decimal " + std::string(label)); };
    if (field.empty() || (prefixed && field.front() == '-')) throw bad();
    std::int32_t result{};
    const auto [end, error] = std::from_chars(field.data(), field.data() + field.size(), result);
    if (error != std::errc{} || end != field.data() + field.size()) throw bad();
    return result;
}

std::optional<std::int32_t> optionalSpeedField(const Node& n, std::string_view key) {
    if (const auto* raw = value(n, key)) return signedDecimal(*raw, "speed." + std::string(key));
    return std::nullopt;
}

std::optional<HotspotOffset> optionalHotspotOffset(const Node& n) {
    const auto* raw = value(n, "offset");
    if (!raw) return std::nullopt;
    const auto separator = raw->find('/');
    if (separator == std::string::npos) throw Error("Missing '/' in hotspot.offset");
    const std::string_view position = *raw;
    return HotspotOffset{signedDecimal(position.substr(0, separator), "hotspot.offset.x"),
                         signedDecimal(position.substr(separator + 1), "hotspot.offset.y")};
}

bool assetPath(std::string_view p) noexcept {
    if (p.size() <= 4 || p.size() > 260) return false;
    const auto tail = p.substr(p.size() - 4);
    if (tail[0] != '.' || (tail[1] != 't' && tail[1] != 'T') ||
        (tail[2] != 'g' && tail[2] != 'G') || (tail[3] != 'a' && tail[3] != 'A')) return false;
    while (true) {
        const auto slash = p.find('/');
        const auto part = p.substr(0, slash);
        if (part.empty() || part == "." || part == ".." ||
            (slash == std::string_view::npos && part.size() <= 4)) return false;
        for (auto c : part) if (!nameTail(c)) return false;
        if (slash == std::string_view::npos) return true;
        p.remove_prefix(slash + 1);
    }
}

std::string checkedPath(const std::string& p) {
    if (!assetPath(p)) throw Error("Invalid relative TGA resource name: " + p);
    return p;
}

std::optional<DefKind> kind(std::string_view tag) {
    if (tag == "object") return DefKind::object;
    if (tag == "door") return DefKind::door;
    if (tag == "actor") return DefKind::actor;
    if (tag == "icon") return DefKind::icon;
    return std::nullopt;
}

std::optional<std::size_t> state(std::string_view name) {
    if (name == "std") return 0;
    if (name == "hover") return 1;
    if (name == "down") return 2;
    return std::nullopt;
}


void indexGfxNode(const Node& n, GfxDataIndex& out, std::vector<GfxDataGroup>& ancestors) {
    const bool isObject = n.tag == "object";
    const bool isGfxData = n.tag == "gfxdata";
    const bool group = isObject || isGfxData;
    if (isObject) ++out.objects;
    if (isGfxData) ++out.gfxdataBlocks;
    if (group) ancestors.push_back({n.tag, n.attrs});
    if (n.tag == "file") {
        out.files.push_back({ancestors, n.attrs});
    }
    for (const auto& ch : n.children) indexGfxNode(ch, out, ancestors);
    if (group) ancestors.pop_back();
}

std::int32_t gfxOffsetAxis(std::string_view field) {
    std::int32_t v{};
    if (field.empty()) throw Error("Missing gfxdata offset coordinate");
    const auto [end, error] = std::from_chars(field.data(), field.data() + field.size(), v);
    if (error != std::errc{} || end != field.data() + field.size())
        throw Error("Invalid signed decimal gfxdata offset coordinate");
    return v;
}

GfxImage gfxOffset(const std::string& field) {
    const std::string_view s = field;
    const auto slash = s.find('/');
    if (slash == std::string_view::npos) throw Error("Expected gfxdata offset x/y");
    return {gfxOffsetAxis(s.substr(0, slash)), gfxOffsetAxis(s.substr(slash + 1))};
}

} // namespace

std::vector<AttributeNode> parseAttributeXml(std::string_view xml) {
    return Elements(xml).read();
}

const std::string* Inventory::image(State s) const noexcept {
    const auto i = static_cast<std::size_t>(s);
    return i < paths.size() && paths[i] ? &*paths[i] : nullptr;
}
const Object* ObjectIndex::object(std::string_view name) const noexcept {
    const auto i = objects.find(name);
    return i != objects.end() ? &i->second : nullptr;
}
const Inventory* ObjectIndex::item(std::string_view name) const noexcept {
    const auto i = inventory.find(name);
    return i != inventory.end() ? &i->second : nullptr;
}
const Animation* AnimationIndex::find(std::string_view gfxKey, std::string_view animation) const noexcept {
    const auto o = objects.find(gfxKey);
    if (o == objects.end()) return nullptr;
    const auto a = o->second.find(animation);
    return a != o->second.end() ? &a->second : nullptr;
}

ObjectIndex parseObjectsXml(std::string_view xml) {
    const auto fragments = Elements(xml).read();
    if (fragments.empty()) throw Error("No object definitions");
    const auto& source = fragments.size() == 1 && fragments.front().tag == "objects" ?
                         fragments.front().children : fragments;
    // Loader.dll startElement 0x10009bf0 -> 0x1000aecf opens a definition for
    // every object/actor/door tag and never looks at its depth. One written
    // inside another is a definition of its own.
    std::vector<const std::decay_t<decltype(source.front())>*> definitions;
    for (const auto& n : source) definitions.push_back(&n);
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        if (!kind(definitions[i]->tag)) continue;
        bool nested = false;
        for (const auto& child : definitions[i]->children) {
            if (kind(child.tag)) {
                nested = true;
                definitions.push_back(&child);
            } else if (nested) throw Error("Property after a nested definition: owner not reconstructed");
        }
    }
    ObjectIndex out;
    for (const auto* node : definitions) {
        const auto& n = *node;
        if (n.tag == "inventar") {
            Inventory item;
            for (const auto& child : n.children) {
                if (child.tag != "image") continue;
                if (auto slot = state(req(child, "name"))) {
                    if (item.paths[*slot]) throw Error("Duplicate inventory image state");
                    item.paths[*slot] = checkedPath(req(child, "gfx"));
                }
            }
            const auto& name = req(n, "name");
            if (!out.inventory.emplace(name, std::move(item)).second)
                throw Error("Duplicate inventory definition: " + name);
        } else if (const auto k = kind(n.tag)) {
            const auto& name = req(n, "name");
            Object object{*k, std::nullopt, {}, {}};
            if (const auto* gfx = value(n, "gfx"); gfx && !gfx->empty()) object.gfxKey = *gfx;
            for (const auto& child : n.children) {
                if(child.tag=="flag" || child.tag=="stdaction" || child.tag=="content") {
                    if(!child.children.empty())throw Error("Unexpected nested object property");
                    const auto& key=req(child,"name");
                    if(child.tag=="flag")object.flags.push_back(key);
                    else if(child.tag=="stdaction")object.defaultActions.push_back(key);
                    else object.contents.emplace_back(key,signedDecimal(req(child,"count"),"content.count"));
                    continue;
                }
                if(child.tag=="action") {
                    // Legacy metadata projections may use nested action
                    // stubs with neither runtime key; never bind them.
                    if(!value(child,"actor") && !value(child,"time"))continue;
                    if(!child.children.empty())throw Error("Unexpected child under action");
                    const auto& time=req(child,"time");
                    auto ticks=time=="auto"?std::nullopt:std::optional{signedDecimal(time,"action.time")};
                    if(ticks && *ticks<0)throw Error("Negative action.time");
                    const auto* rawNoise=value(child,"noise");
                    object.actions.push_back({req(child,"name"),req(child,"actor"),ticks,
                        optionalText(child,"actoranim"),optionalText(child,"actornextanim"),
                        optionalText(child,"objanim"),optionalText(child,"objnextanim"),
                        optionalText(child,"behavior"),optionalText(child,"behavioractor"),
                        rawNoise?std::optional{signedDecimal(*rawNoise,"action.noise")}:std::nullopt,
                        value(child,"always")!=nullptr});
                    continue;
                }
                if (child.tag != "hotspot") continue;
                if (!child.children.empty()) throw Error("Unexpected child under hotspot");
                object.hotspots.push_back({req(child, "name"), optionalHotspotOffset(child)});
            }
            if (*k == DefKind::actor) {
                std::set<std::string, std::less<>> named;
                for (const auto& child : n.children) {
                    if (child.tag != "speed") continue;
                    if (!child.children.empty()) throw Error("Unexpected child under actor speed");
                    const auto& animation = req(child, "name");
                    if (!named.insert(animation).second)
                        throw Error("Duplicate speed definition under " + name + "/" + animation);
                    object.speeds.push_back({animation, optionalSpeedField(child, "speed"),
                                             optionalSpeedField(child, "start"),
                                             optionalSpeedField(child, "noise")});
                }
            }
            if (!out.objects.emplace(name, std::move(object)).second)
                throw Error("Duplicate object definition; precedence not reconstructed: " + name);
        } else throw Error("Unknown object root element: " + n.tag);
    }
    return out;
}

const ActionDef* Object::uniqueAction(std::string_view action, std::string_view actor) const noexcept {
    const ActionDef* result=nullptr;
    for(const auto& item:actions)if(item.name==action && item.actor==actor) {
        if(result)return nullptr;
        result=&item;
    }
    return result;
}

AnimationIndex parseAnimsXml(std::string_view xml) {
    const auto roots = Elements(xml).read();
    if (roots.size() != 1 || roots.front().tag != "all_objects")
        throw Error("Expected one all_objects animation root");
    AnimationIndex out;
    for (const auto& object : roots.front().children) {
        if (object.tag != "object") continue;
        const auto& key = req(object, "name");
        auto [set, created] = out.objects.emplace(key, AnimationSet{});
        if (!created) throw Error("Duplicate graphics object: " + key);
        for (const auto& anim : object.children) {
            if (anim.tag != "animation") continue;
            const auto& type = req(anim, "type");
            if (type != "loop" && type != "oneshot") throw Error("Unknown animation playback type: " + type);
            Animation indexed{type == "loop" ? Playback::loop : Playback::oneshot, {}};
            for (const auto& frame : anim.children) {
                if (frame.tag != "frame") continue;
                Frame f;
                if (const auto* gfx = value(frame, "gfx")) f.gfx = checkedPath(*gfx);
                indexed.frames.push_back(std::move(f));
            }
            const auto& name = req(anim, "name");
            if (!set->second.emplace(name, std::move(indexed)).second)
                throw Error("Duplicate animation under graphics object: " + key + "/" + name);
        }
    }
    return out;
}

std::optional<std::string_view> exactArchiveSprite(std::string_view candidate,
                                                 const ArchiveNames& entries) noexcept {
    if (!assetPath(candidate)) return std::nullopt;
    const auto i = entries.find(candidate);
    return i == entries.end() ? std::nullopt : std::optional<std::string_view>{*i};
}


GfxDataIndex indexGfxDataXml(std::string_view xml) {
    const auto roots = Elements(xml).read();
    GfxDataIndex out;
    std::vector<GfxDataGroup> ancestors;
    for (const auto& root : roots) indexGfxNode(root, out, ancestors);
    if (!out.gfxdataBlocks) throw Error("No gfxdata blocks");
    return out;
}

const GfxImage* NativeGfxIndex::find(std::string_view gfxObject, std::string_view image) const noexcept {
    const auto o = objects.find(gfxObject);
    if (o == objects.end()) return nullptr;
    const auto f = o->second.find(image);
    return f == o->second.end() ? nullptr : &f->second;
}

NativeGfxIndex parseNativeGfxDataXml(std::string_view xml) {
    const auto roots = Elements(xml).read();
    if (roots.empty()) throw Error("No native gfxdata objects");
    NativeGfxIndex out;
    for (const auto& o : roots) {
        if (o.tag != "object" || o.attrs.size() != 1 || o.children.size() != 1)
            throw Error("Expected native gfxdata object containing one gfxdata block");
        const auto& key = req(o, "name");
        const auto& group = o.children.front();
        if (group.tag != "gfxdata" || !group.attrs.empty())
            throw Error("Expected native gfxdata block");
        auto [set, created] = out.objects.emplace(key, GfxImageSet{});
        if (!created) throw Error("Duplicate native gfxdata object: " + key);
        for (const auto& row : group.children) {
            if (row.tag != "file" || row.attrs.size() != 2 || !row.children.empty())
                throw Error("Expected native gfxdata file with image and offset");
            const auto& image = req(row, "image");
            if (!assetPath(image) || image.find('/') != std::string::npos)
                throw Error("Invalid native gfxdata image basename: " + image);
            const auto offsets = gfxOffset(req(row, "offset"));
            if (!set->second.emplace(image, offsets).second)
                throw Error("Duplicate native gfxdata image under " + key + ": " + image);
            ++out.fileCount;
        }
    }
    return out;
}

ExplicitGfxAliases::ExplicitGfxAliases(const std::vector<GfxDataFile>& files,
                                       std::string_view aliasAttribute,
                                       std::string_view tgaAttribute) {
    if (aliasAttribute.empty() || tgaAttribute.empty())
        throw Error("Explicit gfxdata attribute names required");
    for (const auto& row : files) {
        const auto key = row.fields.find(aliasAttribute);
        const auto path = row.fields.find(tgaAttribute);
        if (key == row.fields.end() && path == row.fields.end()) continue;
        if (key == row.fields.end() || path == row.fields.end() || key->second.empty())
            throw Error("Incomplete explicit gfxdata binding");
        if (!paths_.emplace(key->second, checkedPath(path->second)).second)
            throw Error("Duplicate explicit gfxdata alias: " + key->second);
    }
}
const std::string* ExplicitGfxAliases::path(std::string_view logical) const noexcept {
    const auto it = paths_.find(logical);
    return it != paths_.end() ? &it->second : nullptr;
}
std::optional<std::string_view> ExplicitGfxAliases::resolve(
        std::string_view logical, const ArchiveNames& entries) const noexcept {
    if (const auto* p = path(logical)) return exactArchiveSprite(*p, entries);
    return std::nullopt;
}

} // namespace nfh84::assets

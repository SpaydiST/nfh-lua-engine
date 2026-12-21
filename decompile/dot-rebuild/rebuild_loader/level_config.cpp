#include "level_config.hpp"
#include "xml_text_decode.hpp"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <map>
#include <set>
#include <utility>

namespace nfh84::config {
namespace {

struct Xml {
    std::string tag;
    std::map<std::string, std::string, std::less<>> attrs;
    std::vector<Xml> children;
};

bool space(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }
bool letter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
bool nameTail(char c) { return letter(c) || (c >= '0' && c <= '9') || c == '-' || c == '.'; }
std::string_view trim(std::string_view s) {
    while (!s.empty() && space(s.front())) s.remove_prefix(1);
    while (!s.empty() && space(s.back())) s.remove_suffix(1);
    return s;
}

template<class T> T integer(std::string_view s, const std::string& field) {
    s = trim(s);
    if (!s.empty() && s.front() == '+') {
        s.remove_prefix(1);
        if (!s.empty() && (s.front() == '+' || s.front() == '-'))
            throw Error("Invalid decimal field " + field);
    }
    T n{};
    if (!s.empty()) {
        const auto [end, ec] = std::from_chars(s.data(), s.data() + s.size(), n);
        if (ec == std::errc{} && end == s.data() + s.size()) return n;
    }
    throw Error("Invalid decimal field " + field);
}

// Actual Build 84 Peep/Sofa/Mail level.xml use one Latin-1 byte (B4)
// in ignorable comments, with no encoding declaration. Keep the document
// and attributes strict UTF-8 rather than turning on a global ANSI fallback.
nfh84::xml_text::Text decodeLevelXml(std::string_view input, std::string& rewritten,
                                   bool legacyLayoutComments) {
    try {
        return nfh84::xml_text::decode(input);
    } catch (const nfh84::xml_text::Error&) {
        constexpr std::string_view header = "<?xml version=\"1.0\"?>";
        if (!legacyLayoutComments || input.size() > 2 * 1024 * 1024 || input.substr(0, header.size()) != header)
            throw;
        bool insideTag = false, changed = false;
        char quote = 0;
        rewritten.reserve(input.size());
        for (std::size_t i = 0; i < input.size();) {
            if (!insideTag && input.substr(i, 4) == "<!--") {
                const auto end = input.find("--", i + 4);
                if (end == std::string_view::npos || input.substr(end, 3) != "-->") throw;
                rewritten.append("<!--");
                i += 4;
                for (; i < end; ++i) {
                    // In a valid UTF-8 sequence 0xB4 may be a continuation
                    // byte. The shipped legacy comment places it between ASCII.
                    if (static_cast<unsigned char>(input[i]) == 0xb4 && i>0 &&
                        static_cast<unsigned char>(input[i-1]) < 0x80 &&
                        static_cast<unsigned char>(input[i+1]) < 0x80) {
                        rewritten.append("\xc2\xb4");
                        changed = true;
                    } else rewritten.push_back(input[i]);
                }
                rewritten.append("-->");
                i += 3;
                continue;
            }
            const auto c = input[i++];
            rewritten.push_back(c);
            if (insideTag) {
                if (quote) { if (c == quote) quote = 0; }
                else if (c == '\'' || c == '"') quote = c;
                else if (c == '>') insideTag = false;
            } else if (c == '<') insideTag = true;
        }
        if (!changed) throw;
        return nfh84::xml_text::decode(rewritten);
    }
}

// Attribute-centric XML subset for the three observed file families.
// Input is validated and normalized to UTF-8 before parsing. This is not a
// general XML processor; it never handles external resources or entity declarations.
class Reader {
    std::string rewritten_;
    const nfh84::xml_text::Text text_;
    const std::string_view s_;
    const bool nativeLayout_;
    std::size_t at_ = 0, nodes_ = 0;
    bool starts(std::string_view q) const { return s_.substr(at_, q.size()) == q; }
    bool take(std::string_view q) {
        if (!starts(q)) return false;
        at_ += q.size();
        return true;
    }
    char peek() const { return at_ == s_.size() ? '\0' : s_[at_]; }
    [[noreturn]] void error(const std::string& why) const {
        throw Error(why + " at decoded XML byte " + std::to_string(at_));
    }
    void need(std::string_view q) {
        if (!take(q)) error("Expected " + std::string(q));
    }
    void skipSpace() { while (at_ < s_.size() && space(peek())) ++at_; }
    void comment() {
        need("<!--");
        const auto end = s_.find("--", at_);
        if (end == std::string_view::npos || s_.substr(end, 3) != "-->") error("Invalid comment");
        at_ = end + 3;
    }
    void misc() {
        for (;;) {
            skipSpace();
            if (!starts("<!--")) break;
            comment();
        }
    }
    std::string name() {
        if (!letter(peek())) error("Expected ASCII XML name");
        const auto start = at_++;
        while (nameTail(peek())) ++at_;
        return std::string(s_.substr(start, at_ - start));
    }
    std::string value() {
        const char quote = peek();
        if (quote != '\'' && quote != '"') error("Expected attribute quote");
        std::string out;
        ++at_;
        while (at_ < s_.size() && peek() != quote) {
            const char ch = s_[at_++];
            if (ch == '<' || (static_cast<unsigned char>(ch) < 0x20 && !space(ch)))
                error("Invalid attribute character");
            if (ch == '\r') {
                take("\n");
                out.push_back(' ');
            } else if (ch != '&') out.push_back(space(ch) ? ' ' : ch);
            else {
                // All supported named/numeric references fit within 16 bytes.
                const auto tail = s_.substr(at_, 17);
                const auto len = tail.find(';');
                if (len == std::string_view::npos) error("Unterminated entity");
                std::string_view entity = tail.substr(0, len);
                at_ += len + 1;
                if (entity == "amp") out.push_back('&');
                else if (entity == "lt") out.push_back('<');
                else if (entity == "gt") out.push_back('>');
                else if (entity == "apos") out.push_back('\'');
                else if (entity == "quot") out.push_back('"');
                else if (!entity.empty() && entity.front() == '#') {
                    entity.remove_prefix(1);
                    const bool hex = !entity.empty() && entity.front() == 'x';
                    if (hex) entity.remove_prefix(1);
                    std::uint32_t code{};
                    const auto [end, ec] = std::from_chars(entity.data(), entity.data() + entity.size(), code, hex ? 16 : 10);
                    if (ec != std::errc{} || end != entity.data() + entity.size())
                        error("Invalid numeric entity");
                    if (!nfh84::xml_text::xmlCharacter(code)) error("Invalid XML character reference");
                    nfh84::xml_text::appendCodePoint(out, code);
                } else error("Unknown entity");
            }
        }
        if (at_ == s_.size()) error("Unterminated attribute");
        ++at_;
        return out;
    }
    Xml node(std::size_t depth) {
        if (depth > 32 || ++nodes_ > 50000) error("XML tree limit");
        need("<");
        Xml n;
        n.tag = name();
        for (;;) {
            const bool separated = space(peek());
            skipSpace();
            if (take("/>")) return n;
            if (take(">")) break;
            if (!separated) error("Expected space before attribute");
            auto a = name();
            skipSpace();
            need("=");
            skipSpace();
            auto v = value();
            if (!n.attrs.emplace(std::move(a), std::move(v)).second) error("Duplicate XML attribute");
        }
        for (;;) {
            misc();
            if (take("</")) {
                if (name() != n.tag) error("Mismatched closing tag");
                skipSpace();
                need(">");
                return n;
            }
            auto child = node(depth + 1);
            // The archive stores a literal text "/>" attached directly to
            // some self-closing room floor rows (e.g. ..."/>/>). This
            // attribute-only dialect ignores just that observed suffix.
            if (nativeLayout_ && depth == 2 && n.tag == "room" && child.tag == "floor" &&
                at_ >= 2 && s_.substr(at_ - 2, 2) == "/>") take("/>");
            n.children.push_back(std::move(child));
        }
    }
public:
    explicit Reader(std::string_view xml, bool nativeLayout = false) try
        : text_(decodeLevelXml(xml, rewritten_, nativeLayout)), s_(text_.view()), nativeLayout_(nativeLayout) {}
    catch (const nfh84::xml_text::Error& e) { throw Error(e.what()); }
    Reader(const Reader&) = delete; // s_ may refer to this Reader's decoded_ string.
    Reader& operator=(const Reader&) = delete;
    Xml document(std::string_view root) {
        if (starts("<?xml ") || starts("<?xml\t") || starts("<?xml\r") || starts("<?xml\n")) {
            at_ += 5;
            std::map<std::string, std::string> declaration;
            for (;;) {
                const bool separated = space(peek());
                skipSpace();
                if (take("?>")) break;
                if (!separated) error("Expected space in declaration");
                auto a = name();
                skipSpace();
                need("=");
                skipSpace();
                auto v = value();
                if (!declaration.emplace(std::move(a), std::move(v)).second) error("Duplicate declaration field");
            }
            auto version = declaration.find("version");
            if (version == declaration.end() || version->second != "1.0") error("Expected XML version 1.0");
            if (auto enc = declaration.find("encoding"); enc != declaration.end()) {
                if (!text_.agreesWithDeclaration(enc->second))
                    error("Unsupported XML encoding or mismatch with input BOM");
            }
        }
        misc();
        auto n = node(1);
        if (n.tag != root) error("Unexpected root: " + n.tag);
        misc();
        if (at_ != s_.size()) error("Trailing XML");
        return n;
    }
};

const std::string* attr(const Xml& n, std::string_view key) {
    const auto it = n.attrs.find(key);
    return it == n.attrs.end() ? nullptr : &it->second;
}
std::string field(const Xml& n, std::string_view key) { return n.tag + "." + std::string(key); }
const std::string& required(const Xml& n, std::string_view key) {
    if (const auto* a = attr(n, key); a && !trim(*a).empty()) return *a;
    throw Error("Missing " + field(n, key));
}
template<class T> T number(const Xml& n, std::string_view key) {
    return integer<T>(required(n, key), field(n, key));
}
template<class T> std::optional<T> maybeNumber(const Xml& n, std::string_view key) {
    if (const auto* a = attr(n, key)) return integer<T>(*a, field(n, key));
    return std::nullopt;
}
Point pointValue(std::string_view s, const std::string& key) {
    const auto divide = s.find('/');
    if (divide == std::string_view::npos) throw Error("Expected x/y in " + key);
    return {integer<std::int32_t>(s.substr(0, divide), key), integer<std::int32_t>(s.substr(divide + 1), key)};
}
Point point(const Xml& n, std::string_view key) { return pointValue(required(n, key), field(n, key)); }
std::optional<Point> maybePoint(const Xml& n, std::string_view key) {
    if (const auto* a = attr(n, key)) return pointValue(*a, field(n, key));
    return std::nullopt;
}
std::optional<bool> maybeBool(const Xml& n, std::string_view key) {
    if (const auto* a = attr(n, key)) {
        if (*a == "true") return true;
        if (*a == "false") return false;
        throw Error("Expected true/false in " + field(n, key));
    }
    return std::nullopt;
}
Placement readPlacement(const Xml& n, Placement::Kind kind) {
    // Loader.dll 0x10008b80..98 passes a missing attribute to the integer
    // converter, which returns 0 for null (0x1000c6a2..be). Do not apply
    // combine.xml's separate default/clamp, or silently accept bad text.
    const auto layer = maybeNumber<std::int32_t>(n, "layer");
    std::optional<std::string> animation;
    if (const auto* a = attr(n, "animation")) animation = *a;
    return {kind, required(n, "name"), layer.value_or(0), maybePoint(n, "position"),
            std::move(animation), maybeBool(n, "visible"), layer.has_value()};
}
void distinct(std::set<std::string>& names, const std::string& value, const char* category) {
    if (!names.insert(value).second) throw Error(std::string("Duplicate ") + category + ": " + value);
}
Stage readStage(const Xml& n, std::set<std::string>& names) {
    auto id = required(n, "name");
    distinct(names, id, "level id");
    return {std::move(id), required(n, "state"), number<std::uint32_t>(n, "reachable"),
            number<std::uint32_t>(n, "minquota"), number<std::uint32_t>(n, "time")};
}
} // namespace

std::vector<Stage> parseLevelData(std::string_view xml) {
    const auto root = Reader(xml).document("leveldata");
    std::vector<Stage> out;
    std::set<std::string> names;
    const auto add = [&](const Xml& n) {
        out.push_back(readStage(n, names));
    };
    for (const auto& n : root.children) {
        if (n.tag == "level") add(n);
        else if (n.tag == "set") {
            for (const auto& sub : n.children) if (sub.tag == "level") add(sub);
        }
    }
    if (out.empty()) throw Error("leveldata contains no supported level entries");
    return out;
}

std::vector<StageGroup> parseGroupedLevelData(std::string_view xml) {
    const auto root = Reader(xml).document("leveldata");
    std::vector<StageGroup> out;
    std::set<std::string> groupIds, stageIds;
    for (const auto& n : root.children) {
        if (n.tag != "set") throw Error("Expected a named set in grouped leveldata");
        StageGroup g{required(n, "name"), required(n, "state"), std::nullopt, {}};
        distinct(groupIds, g.id, "set id");
        if (const auto* next = attr(n, "nextset"); next && !next->empty()) g.next = *next;
        for (const auto& sub : n.children) {
            if (sub.tag != "level") throw Error("Expected a level in set " + g.id);
            g.stages.push_back(readStage(sub, stageIds));
        }
        out.push_back(std::move(g));
    }
    if (out.empty() || stageIds.empty()) throw Error("Grouped leveldata has no supported stages");
    for (const auto& g : out) if (g.next && !groupIds.count(*g.next))
        throw Error("Unknown nextset in group " + g.id);
    return out;
}

Layout parseLayout(std::string_view xml) {
    const auto root = Reader(xml, true).document("level");
    Layout out{required(root, "name"), point(root, "size"), number<std::uint32_t>(root, "angrytime"), {}};
    std::set<std::string> rooms;
    bool houseSeen = false;
    for (const auto& n : root.children) {
        // Loader 10008a36..10008c6a uses the same placement defaults as an
        // ordinary room object. GFXEngine 10027b01 initializes its room slot
        // null, and 1002824f sets it on room entry. Do not treat a later
        // root child as proof of a global placement, or guess between two.
        if (n.tag == "object" && attr(n, "name") && *attr(n, "name") == "house") {
            if (houseSeen || !out.rooms.empty()) out.globalHouse.reset();
            else out.globalHouse = readPlacement(n, Placement::Kind::object);
            houseSeen = true;
        }
        if (n.tag != "room") continue;
        Room room{required(n, "name"), point(n, "offset"), point(n, "path1"), point(n, "path2"), {}, {}, {}};
        distinct(rooms, room.name, "room");
        for (const auto& child : n.children) {
            if (child.tag == "neighbor") {
                room.edges.push_back({required(child, "name"), required(child, "doorin"),
                                      required(child, "doorout"), number<std::uint32_t>(child, "costs")});
            } else if (child.tag == "floor") {
                room.floors.push_back({point(child, "offset"), point(child, "size"),
                                       maybePoint(child, "hotspot"), maybeBool(child, "wall")});
            } else if (child.tag == "actor" || child.tag == "door" || child.tag == "object") {
                const auto k = child.tag == "actor" ? Placement::Kind::actor :
                               child.tag == "door" ? Placement::Kind::door : Placement::Kind::object;
                room.placements.push_back(readPlacement(child, k));
                if (room.placements.back().name == "house") out.globalHouse.reset();
            }
        }
        out.rooms.push_back(std::move(room));
    }
    for (const auto& room : out.rooms) for (const auto& edge : room.edges)
        if (!rooms.count(edge.target)) throw Error("Connection from " + room.name + " names unknown room " + edge.target);
    return out;
}

InitialRoomPlacement initializeRoomPlacement(const Placement& placement) {
    // Loader.dll 0x10008ad5: visible is !(attribute == "false").
    // 0x10008b26: zero position before an optional read.
    // 0x10008c49: missing initial animation is ms2 for actors, ms otherwise.
    return {placement.position.value_or(Point{0, 0}), placement.layer,
            placement.animation.value_or(placement.kind == Placement::Kind::actor ? "ms2" : "ms"),
            placement.visible.value_or(true)};
}

AddObjectFlagEffect addObjectFlagEffect(std::uint32_t existingFlags, bool messageVisible) noexcept {
    // 0x43a088 skips both writes and actor-list insertion if false.
    if (!messageVisible) return {existingFlags, false};
    // 0x43a096 sets bit 0x20, and 0x43a0be appends only a bit-1 actor.
    return {existingFlags | 0x20u, (existingFlags & 1u) != 0};
}

TrickValues initializeTrickValues(const Trick& trick) noexcept {
    // 0x444390: four null-to-zero branches and one null-to-minus-one.
    // 0x444220: the initial index is zero independent of XML values.
    TrickValues out;
    for (std::size_t i = 0; i < out.quota.size(); ++i)
        out.quota[i] = trick.quota[i].value_or(0);
    out.angryTime = trick.angryTime.value_or(-1);
    return out;
}

std::vector<Trick> parseTricks(std::string_view xml) {
    const auto root = Reader(xml).document("tricks");
    std::vector<Trick> out;
    std::set<std::string> names;
    for (const auto& n : root.children) {
        if (n.tag != "trick") continue;
        auto id = required(n, "name");
        distinct(names, id, "trick");
        Trick entry{std::move(id), {}, maybeNumber<std::int32_t>(n, "angrytime")};
        for (std::size_t i = 0; i < entry.quota.size(); ++i)
            entry.quota[i] = maybeNumber<std::int32_t>(n, "quota" + std::to_string(i + 1));
        out.push_back(std::move(entry));
    }
    return out;
}
std::vector<NearObjectOnce> parseNearObjectOnceTriggers(std::string_view xml) {
    const auto root = Reader(xml).document("triggers");
    std::vector<NearObjectOnce> out;
    for (const auto& actor : root.children) {
        if (actor.tag != "actor") continue;
        for (const auto& behavior : actor.children) {
            if (behavior.tag != "behavior") continue;
            for (const auto& trigger : behavior.children) {
                if (trigger.tag != "trigger") continue;
                const auto* position = attr(trigger, "position");
                const auto* type = attr(trigger, "type");
                if (!position || *position != "nearobj" || !type || *type != "once") continue;
                out.push_back({required(actor, "name"), required(behavior, "name"), required(trigger, "object")});
            }
        }
    }
    return out;
}
} // namespace nfh84::config

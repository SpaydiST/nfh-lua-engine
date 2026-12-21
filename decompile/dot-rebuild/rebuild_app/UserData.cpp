#include "UserData.hpp"
#include "../rebuild_loader/xml_text_decode.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <charconv>
#include <chrono>
#include <fstream>
#include <initializer_list>
#include <set>
#include <system_error>
#include <utility>

namespace nfh::b84::rebuild {
namespace {
namespace fs = std::filesystem;
constexpr std::size_t byteLimit = 1024 * 1024;
constexpr std::size_t pageBytes = 256;
constexpr std::size_t packedLimit = 2 * byteLimit + pageBytes; // UTF-16 BOM + last page
constexpr std::size_t recordLimit = 16384;
constexpr std::size_t nameLimit = 256;
constexpr std::array<std::string_view, 5> levelStates{
    "illegal", "locked", "playable", "finished", "perfect"};
constexpr std::array<std::string_view, 7> setStates{
    "illegal", "locked", "playable", "finished", "bronze", "silver", "gold"};

template <typename State, std::size_t N>
State readState(std::string_view s, const std::array<std::string_view, N>& names) {
    auto i = std::find(names.begin(), names.end(), s);
    if (i == names.end()) throw UserDataError("Unknown progression state");
    return static_cast<State>(i - names.begin());
}

bool xmlSpace(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

bool utf8Xml(std::string_view s) {
    for (std::size_t i = 0; i < s.size();) {
        auto b = static_cast<std::uint8_t>(s[i++]);
        unsigned left{};
        std::uint32_t cp{}, min{};
        if (b < 0x80) cp = b;
        else if (b < 0xc2 || b > 0xf4) return false;
        else if (b < 0xe0) { left = 1; cp = b & 0x1f; min = 0x80; }
        else if (b < 0xf0) { left = 2; cp = b & 0x0f; min = 0x800; }
        else { left = 3; cp = b & 0x07; min = 0x10000; }
        if (left > s.size() - i) return false;
        while (left != 0) {
            --left;
            b = static_cast<std::uint8_t>(s[i++]);
            if ((b & 0xc0) != 0x80) return false;
            cp = (cp << 6) | (b & 0x3f);
        }
        if (cp < min || cp > 0x10ffff || (cp >= 0xd800 && cp <= 0xdfff)
            || cp == 0xfffe || cp == 0xffff
            || (cp < 0x20 && cp != 9 && cp != 10 && cp != 13)) return false;
    }
    return true;
}

void validateName(std::string_view s) {
    if (s.empty() || s.size() > nameLimit || !utf8Xml(s)
        || s.find_first_of("\t\r\n") != std::string_view::npos)
        throw UserDataError("Invalid UTF-8 name");
}

std::string escape(std::string_view s) {
    std::string out;
    for (char c : s) {
        switch (c) {
        case '&': out += "&amp;"; break;
        case '<': out += "&lt;"; break;
        case '>': out += "&gt;"; break;
        case '"': out += "&quot;"; break;
        case '\'': out += "&apos;"; break;
        default: out += c;
        }
    }
    return out;
}

using Attributes = std::map<std::string, std::string, std::less<>>;

struct Tag {
    std::string_view name;
    Attributes attrs;
    bool closed{};
};

class Xml {
public:
    explicit Xml(std::string_view s) : src_(s) {
        if (s.size() > byteLimit || !utf8Xml(s)) fail("Invalid or oversized UTF-8");
        take("\xef\xbb\xbf");
        spaces();
        take("<?xml version=\"1.0\" encoding=\"UTF-8\"?>");
    }
    Tag open() {
        spaces();
        need("<");
        Tag t;
        t.name = name();
        spaces();
        while (at_ != src_.size() && src_[at_] != '>' && src_[at_] != '/') {
            auto k = name();
            spaces();
            need("=");
            spaces();
            auto val = value();
            if (t.attrs.size() == 16 || !t.attrs.emplace(std::string(k), std::move(val)).second)
                fail("Duplicate or too many attributes");
            if (at_ == src_.size() || (!xmlSpace(src_[at_]) && src_[at_] != '>' && src_[at_] != '/'))
                fail("Missing attribute separator");
            spaces();
        }
        t.closed = take("/");
        need(">");
        return t;
    }
    bool done(std::string_view root) {
        spaces();
        if (!take("</")) return false;
        if (name() != root) fail("Wrong closing tag");
        spaces();
        need(">");
        spaces();
        if (at_ != src_.size()) fail("Data after root");
        return true;
    }
private:
    std::string_view src_;
    std::size_t at_{};
    [[noreturn]] void fail(const char* msg) const {
        throw UserDataError(std::string(msg) + " at byte " + std::to_string(at_));
    }
    bool take(std::string_view token) {
        if (src_.substr(at_, token.size()) != token) return false;
        at_ += token.size();
        return true;
    }
    void need(std::string_view token) { if (!take(token)) fail("Unexpected XML token"); }
    void spaces() { while (at_ != src_.size() && xmlSpace(src_[at_])) ++at_; }
    std::string_view name() {
        std::size_t begin = at_;
        while (at_ != src_.size()) {
            char c = src_[at_];
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'
                  || (at_ != begin && c >= '0' && c <= '9'))) break;
            ++at_;
        }
        if (at_ == begin) fail("Expected name");
        return src_.substr(begin, at_ - begin);
    }
    std::string value() {
        if (at_ == src_.size() || (src_[at_] != '"' && src_[at_] != '\''))
            fail("Unquoted attribute");
        const char quote = src_[at_++];
        std::string out;
        while (at_ != src_.size() && src_[at_] != quote) {
            char c = src_[at_++];
            if (c == '<' || c == '\t' || c == '\r' || c == '\n') fail("Invalid attribute character");
            if (c != '&') out += c;
            else if (take("amp;")) out += '&';
            else if (take("lt;")) out += '<';
            else if (take("gt;")) out += '>';
            else if (take("quot;")) out += '"';
            else if (take("apos;")) out += '\'';
            else fail("Unsupported XML escape");
        }
        if (at_ == src_.size()) fail("Unterminated attribute");
        ++at_;
        return out;
    }
};

const std::string* attr(const Attributes& attrs, std::string_view name) {
    auto i = attrs.find(name);
    return i == attrs.end() ? nullptr : &i->second;
}
const std::string& require(const Attributes& attrs, std::string_view name) {
    if (auto* p = attr(attrs, name)) return *p;
    throw UserDataError("Missing attribute " + std::string(name));
}
std::int32_t number(const std::string& v) {
    std::int32_t n{};
    auto end = v.data() + v.size();
    auto r = std::from_chars(v.data(), end, n);
    if (r.ec != std::errc{} || r.ptr != end)
        throw UserDataError("Expected 32-bit decimal integer");
    return n;
}
void optionalNumber(const Attributes& a, std::string_view key, std::int32_t& n) {
    if (auto* s = attr(a, key)) n = number(*s);
}
template <typename F>
void records(std::string_view xml, std::string_view root, F&& f, bool originalPayload = false) {
    if (originalPayload) {
        constexpr std::string_view header = "<?xml version=\"1.0\"?>\r\n\r\n";
        if (xml.substr(0, header.size()) != header)
            throw UserDataError("Invalid Build 84 XML declaration");
        xml.remove_prefix(header.size());
    }
    Xml r(xml);
    auto top = r.open();
    if (top.name != root || top.closed || (originalPayload ? !top.attrs.empty()
        : (top.attrs.size() != 1 || require(top.attrs, "schema") != "1")))
        throw UserDataError("Wrong root or unsupported profile schema");
    std::size_t n{};
    while (!r.done(root)) {
        auto item = r.open();
        if (!item.closed || ++n > recordLimit) throw UserDataError("Invalid record structure");
        f(item);
    }
}
void allowed(const Attributes& a, std::initializer_list<std::string_view> names) {
    for (const auto& entry : a) {
        if (std::find(names.begin(), names.end(), entry.first) == names.end())
            throw UserDataError("Unsupported attribute " + entry.first);
    }
}
template <typename State, std::size_t N>
void optionalState(const Attributes& a, State& s,
                   const std::array<std::string_view, N>& names) {
    if (auto* v = attr(a, "state")) s = readState<State>(*v, names);
}
} // namespace

Catalog parseCatalogXml(std::string_view xml) {
    Catalog c;
    records(xml, "leveldata", [&](const Tag& t) {
        const auto& a = t.attrs;
        if (t.name == "set" || t.name == "levelset") {
            allowed(a, {"name", "nextset", "state"});
            LevelSet s;
            s.name = require(a, "name");
            if (auto* next = attr(a, "nextset")) s.nextset = *next;
            optionalState(a, s.state, setStates);
            c.sets.push_back(std::move(s));
        } else if (t.name == "level") {
            allowed(a, {"name", "set", "state", "reachable", "score", "quota", "minquota", "time"});
            Level l;
            l.name = require(a, "name");
            l.set = require(a, "set");
            optionalState(a, l.state, levelStates);
            optionalNumber(a, "reachable", l.reachable);
            optionalNumber(a, "score", l.score);
            optionalNumber(a, "quota", l.quota);
            optionalNumber(a, "minquota", l.minquota);
            optionalNumber(a, "time", l.time);
            c.levels.push_back(std::move(l));
        } else {
            throw UserDataError("Unsupported catalog element");
        }
    });
    return c;
}

UserData::UserData(Catalog catalog) : base_(std::move(catalog)), state_(base_) {
    if (base_.levels.size() > recordLimit || base_.sets.size() > recordLimit - base_.levels.size())
        throw UserDataError("Too many catalog entries");
    members_.resize(base_.sets.size());
    for (std::size_t i = 0; i < base_.sets.size(); ++i) {
        const auto& s = base_.sets[i];
        validateName(s.name);
        if (!s.nextset.empty()) validateName(s.nextset);
        if (static_cast<std::size_t>(s.state) >= setStates.size() || !sets_.emplace(s.name, i).second)
            throw UserDataError("Invalid or duplicate set " + s.name);
    }
    for (std::size_t i = 0; i < base_.levels.size(); ++i) {
        const auto& l = base_.levels[i];
        validateName(l.name);
        auto set = sets_.find(l.set);
        if (static_cast<std::size_t>(l.state) >= levelStates.size() || set == sets_.end()
            || !levels_.emplace(l.name, i).second)
            throw UserDataError("Invalid, ungrouped or duplicate level " + l.name);
        members_[set->second].push_back(i);
    }
    // A chain may converge but cannot loop or point to a missing levelset.
    const std::size_t nil = base_.sets.size();
    std::vector<std::size_t> next(nil, nil);
    std::vector<unsigned char> mark(nil, 0);
    for (std::size_t i = 0; i < nil; ++i) {
        const auto& n = base_.sets[i].nextset;
        if (n.empty()) continue;
        auto found = sets_.find(n);
        if (found == sets_.end()) throw UserDataError("Unknown nextset " + n);
        next[i] = found->second;
    }
    for (std::size_t i = 0; i < nil; ++i) {
        std::size_t p = i;
        while (p != nil && mark[p] == 0) { mark[p] = 1; p = next[p]; }
        if (p != nil && mark[p] == 1) throw UserDataError("Cyclic nextset chain");
        p = i;
        while (p != nil && mark[p] == 1) { mark[p] = 2; p = next[p]; }
    }
}

const Level* UserData::findLevel(std::string_view name) const noexcept {
    auto i = levels_.find(name);
    return i == levels_.end() ? nullptr : &state_.levels[i->second];
}
const LevelSet* UserData::findSet(std::string_view name) const noexcept {
    auto i = sets_.find(name);
    return i == sets_.end() ? nullptr : &state_.sets[i->second];
}

bool UserData::recordRun(std::string_view id, RunResult result) {
    auto i = levels_.find(id);
    if (i == levels_.end() || !result.completed || result.score < 0) return false;
    auto& l = state_.levels[i->second];
    if (l.state < LevelState::playable) return false;
    l.score = std::max(l.score, result.score);
    l.state = std::max(l.state, result.perfect ? LevelState::perfect : LevelState::finished);
    refreshProgress();
    return true;
}

bool UserData::applyResolvedWorldRecord(std::string_view id, std::int32_t quota,
                                        std::int32_t scoreTag, LevelState rank) noexcept {
    auto i = levels_.find(id);
    if (i == levels_.end() || quota < 0 || quota > 100 ||
        rank < LevelState::playable || rank > LevelState::perfect) return false;
    auto& l = state_.levels[i->second];
    const auto* s = findSet(l.set);
    if (!s || s->state < SetState::playable || l.state < LevelState::playable ||
        l.quota < 0 || quota < l.quota) return false;
    l.quota = quota;
    l.score = scoreTag;
    l.state = rank;
    refreshProgress();
    return true;
}

void UserData::recomputeProgress(Catalog& catalog) const noexcept {
    // 0x40c6fa..0x40c700 skips entry zero; CL carries the preceding entry's
    // half-complete status. nextset metadata is not consulted by this pass.
    bool unlockFollowing = false;
    for (std::size_t i = 1; i < catalog.sets.size(); ++i) {
        auto& current = catalog.sets[i];
        if (current.state == SetState::illegal) {
            unlockFollowing = false;
            continue;
        }
        if (current.state == SetState::locked) {
            if (unlockFollowing) {
                current.state = SetState::playable;
                for (auto id : members_[i])
                    if (catalog.levels[id].state == LevelState::locked)
                        catalog.levels[id].state = LevelState::playable;
            }
            unlockFollowing = false;  // 0x40c80f; don't cascade through a just-opened set
            continue;
        }

        std::size_t eligible = 0, completed = 0, perfect = 0;
        for (auto id : members_[i]) {
            const auto state = catalog.levels[id].state;
            if (state == LevelState::illegal) continue;
            ++eligible;
            if (state == LevelState::finished || state == LevelState::perfect) ++completed;
            if (state == LevelState::perfect) ++perfect;
        }
        if (completed == eligible) {
            const auto imperfect = eligible - perfect;
            if (imperfect == 0) current.state = SetState::gold;
            else if (imperfect == 1) current.state = SetState::silver;
            else if (imperfect == 2) current.state = SetState::bronze;
            else if (current.state == SetState::playable) current.state = SetState::finished;
        }
        unlockFollowing = completed * 2 >= eligible;
    }
}

void UserData::refreshProgress() noexcept {
    recomputeProgress(state_);
}

void UserData::reset() {
    Catalog clean = base_;
    state_ = std::move(clean);
    foreign_.clear();
}

namespace {
std::string formatProfile(const Catalog& c, bool originalPayload, const std::vector<ForeignRecord>* foreign = nullptr) {
    std::string out = originalPayload ? "<?xml version=\"1.0\"?>\r\n\r\n<userdata>\r\n"
        : "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<userdata schema=\"1\">\n";
    const auto indent = originalPayload ? "\t" : "  ";
    const auto end = originalPayload ? "/>\r\n" : "/>\n";
    auto xmlName = [&](const std::string& n) {
        if (!originalPayload) return escape(n);
        if (n.find_first_of("<&\"") != std::string::npos)
            throw UserDataError("Name requires escapes not emitted by the Build 84 writer");
        return n;
    };
    for (const auto& s : c.sets) {
        out += indent;
        out += "<set name=\"" + xmlName(s.name) + "\" state=\""
            + std::string(setStates.at(static_cast<std::size_t>(s.state))) + "\"" + end;
        if (out.size() > byteLimit) throw UserDataError("Profile exceeds size limit");
    }
    for (const auto& l : c.levels) {
        if (originalPayload && (l.score == INT32_MIN || l.quota == INT32_MIN))
            throw UserDataError("INT32_MIN not representable by the original decimal writer");
        out += indent;
        out += "<level name=\"" + xmlName(l.name) + "\" state=\""
            + std::string(levelStates.at(static_cast<std::size_t>(l.state)))
            + "\" score=\"" + std::to_string(l.score) + "\" quota=\"" + std::to_string(l.quota)
            + "\"" + end;
        if (out.size() > byteLimit) throw UserDataError("Profile exceeds size limit");
    }
    if (foreign) for (const auto& f : *foreign) {
        out += indent;
        out += f.level ? "<level name=\"" + xmlName(f.name) + "\" state=\"" + f.state + "\" score=\""
                           + std::to_string(f.score) + "\" quota=\"" + std::to_string(f.quota) + "\"" + end
                       : "<set name=\"" + xmlName(f.name) + "\" state=\"" + f.state + "\"" + end;
        if (out.size() > byteLimit) throw UserDataError("Profile exceeds size limit");
    }
    out += originalPayload ? "</userdata>\r\n" : "</userdata>\n";
    if (out.size() > byteLimit) throw UserDataError("Profile exceeds size limit");
    return out;
}

// formatProfile produces valid UTF-8 from already validated catalog names.
std::string utf16LittleEndian(std::string_view text) {
    std::string bytes;
    const auto unit = [&](std::uint32_t u) {
        bytes.push_back(static_cast<char>(u & 0xff));
        bytes.push_back(static_cast<char>(u >> 8));
    };
    unit(0xfeff);
    for (std::size_t i = 0; i < text.size();) {
        auto c = static_cast<std::uint8_t>(text[i++]);
        unsigned left = c < 0x80 ? 0 : c < 0xe0 ? 1 : c < 0xf0 ? 2 : 3;
        std::uint32_t cp = c & (left == 0 ? 0x7fu : 0x3fu >> left);
        while (left != 0) {
            --left;
            cp = (cp << 6) | (static_cast<std::uint8_t>(text[i++]) & 0x3f);
        }
        if (cp <= 0xffff) unit(cp);
        else {
            cp -= 0x10000;
            unit(0xd800 + (cp >> 10));
            unit(0xdc00 + (cp & 0x3ff));
        }
    }
    return bytes;
}

// Build 84 read stream 0x4142a0 -> 0x41cc50. No game code is loaded.
// The original iterates over independent little-endian 16-byte blocks.
// Use unsigned arithmetic and byte loads, including on unaligned buffers.
using Words = std::array<std::uint32_t, 4>;
constexpr std::uint32_t rol32(std::uint32_t x, unsigned shift) noexcept {
    return (x << shift) | (x >> (32 - shift));
}
constexpr Words profileState() noexcept {
    // Filesystem profile reader 0x403b41 and state constructor 0x41cfe0.
    constexpr std::uint32_t a = 0xaffe1851u, b = 0x57672143u;
    return {
        rol32(b, 17) ^ rol32(a, 13) ^ rol32(a, 27) ^ rol32(a, 5),
        rol32(b, 29) ^ rol32(a, 18) ^ rol32(a, 24) ^ rol32(a, 1),
        rol32(b, 23) ^ rol32(a, 15) ^ rol32(a, 14) ^ rol32(a, 3),
        rol32(b, 12) ^ rol32(a, 11) ^ rol32(a, 7) ^ rol32(a, 4)
    };
}
void decodeProfileBlock(char* data) noexcept {
    constexpr Words state = profileState();
    constexpr Words delta{0x81585aa1u, 0x85819451u, 0x4787c62au, 0x6b901122u}; // 0x4dda84
    constexpr Words rotation{12, 27, 17, 3};
    Words w{0x1e51fadbu, 0x35ecabe2u, 0x481757a2u, 0x98571341u};
    for (unsigned i = 0; i < 16; ++i)
        w[i / 4] += std::uint32_t(static_cast<unsigned char>(data[i])) << (8 * (i % 4));
    for (unsigned round = 0; round < 16; ++round) {
        const auto ac = w[0] ^ w[2], bd = w[1] ^ w[3];
        w = {ac, bd, ac ^ w[1], bd ^ w[2]};
        for (unsigned i = 0; i < 4; ++i) {
            const auto v = w[i] + delta[i];
            const auto swapped = ((v & 0x0f0f0f0fu) << 4) | ((v >> 4) & 0x0f0f0f0fu);
            w[i] = rol32(swapped ^ state[i], rotation[i]);
        }
    }
    for (unsigned i = 0; i < 16; ++i)
        data[i] = static_cast<char>(((w[i/4] ^ state[i/4]) >> (8 * (i % 4))) & 0xffu);
}

std::string unpackProfile(std::string_view packed) {
    if (packed.empty() || packed.size() > packedLimit || packed.size() % pageBytes)
        throw UserDataError("Expected complete Build 84 profile pages");
    std::string bytes(packed);
    for (std::size_t i = 0; i < bytes.size(); i += 16)
        decodeProfileBlock(bytes.data() + i);
    if (bytes.compare(0, 2, "\xff\xfe") != 0)
        throw UserDataError("Missing Build 84 UTF-16LE BOM");
    // Only the final partial page is zero filled. Trim code units, not
    // individual bytes: the last LF's high byte is also zero.
    auto n = bytes.size();
    while (n > 2 && bytes[n - 1] == 0 && bytes[n - 2] == 0) n -= 2;
    if (bytes.size() - n >= pageBytes)
        throw UserDataError("Excess Build 84 profile padding");
    bytes.resize(n);
    try {
        return nfh84::xml_text::decode(bytes, packedLimit).converted;
    } catch (const nfh84::xml_text::Error& e) {
        throw UserDataError(e.what());
    }
}
} // namespace

std::string UserData::writeXml() const {
    return formatProfile(state_, false, &foreign_);
}

std::string UserData::writeBuild84XmlPayload() const {
    Catalog calculated = state_;
    recomputeProgress(calculated);
    return utf16LittleEndian(formatProfile(calculated, true));
}

void UserData::readXml(std::string_view xml) {
    std::vector<ForeignRecord> foreign;
    auto incoming = parseProfile(xml, false, &foreign);
    state_ = std::move(incoming);
    foreign_ = std::move(foreign);
}

Catalog UserData::parseProfile(std::string_view xml, bool originalPayload, std::vector<ForeignRecord>* foreign) const {
    Catalog incoming = base_;
    std::set<std::string, std::less<>> seenSets, seenLevels;
    records(xml, "userdata", [&](const Tag& t) {
        const auto& a = t.attrs;
        const auto& name = require(a, "name");
        validateName(name);
        if (t.name == "set" || t.name == "levelset") {
            allowed(a, {"name", "state"});
            auto state = readState<SetState>(require(a, "state"), setStates);
            if (!seenSets.insert(name).second) throw UserDataError("Duplicate levelset " + name);
            auto i = sets_.find(name);
            if (i != sets_.end()) incoming.sets[i->second].state = state;
            else if (foreign) foreign->push_back({false, name, std::string(require(a, "state")), 0, 0});
        } else if (t.name == "level") {
            allowed(a, {"name", "state", "score", "quota"});
            auto state = readState<LevelState>(require(a, "state"), levelStates);
            auto score = number(require(a, "score"));
            auto quota = number(require(a, "quota"));
            if (!seenLevels.insert(name).second) throw UserDataError("Duplicate level " + name);
            auto i = levels_.find(name);
            if (i != levels_.end()) {
                auto& l = incoming.levels[i->second];
                l.state = state;
                l.score = score;
                l.quota = quota;
            } else if (foreign) {
                foreign->push_back({true, name, std::string(require(a, "state")), score, quota});
            }
        } else {
            throw UserDataError("Unsupported profile element");
        }
    }, originalPayload);
    return incoming;
}

Catalog UserData::parseBuild84Ngh(std::string_view packed) const {
    const auto xml = unpackProfile(packed);
    auto incoming = parseProfile(xml, true);
    // The source format has no authentication. Restrict migration to the
    // exact writer shape and matching IDs/order: dropping an unknown record
    // or supplying defaults for a missing one would silently lose progress.
    if (incoming.levels.empty() || formatProfile(incoming, true) != xml)
        throw UserDataError("Noncanonical Build 84 profile or mismatched catalog");
    return incoming;
}

void UserData::readBuild84Ngh(std::string_view packed) {
    state_ = parseBuild84Ngh(packed);
}

namespace {
std::string readProfileFile(const fs::path& path, std::size_t limit) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw UserDataError("Cannot open profile for reading");
    std::array<char, 8192> block{};
    std::string data;
    while (in.read(block.data(), static_cast<std::streamsize>(block.size())) || in.gcount() > 0) {
        data.append(block.data(), static_cast<std::size_t>(in.gcount()));
        if (data.size() > limit) throw UserDataError("Profile exceeds size limit");
    }
    if (!in.eof() || in.bad()) throw UserDataError("Could not read full profile");
    return data;
}

struct Stage {
    fs::path dir, file;
    ~Stage() {
        std::error_code ec;
        fs::remove(file, ec);
        fs::remove(dir, ec);
    }
};

enum class Publish { replace, createNew };
void saveProfile(const fs::path& directory, const std::string& xml, Publish mode) {
    const auto dest = directory / UserData::filename;
    std::error_code ec;
    auto status = fs::symlink_status(dest, ec);
    if (ec == std::errc::no_such_file_or_directory) ec.clear();
    if (ec || (fs::exists(status) && !fs::is_regular_file(status)))
        throw UserDataError("Refusing to overwrite a non-regular profile path");
    if (mode == Publish::createNew && fs::exists(status))
        throw UserDataError("Rebuilt profile already exists; choose an empty destination");
    static std::atomic<std::uint64_t> counter{0};
    const auto nonce = std::chrono::steady_clock::now().time_since_epoch().count();
    for (unsigned attempt = 0; attempt < 16; ++attempt) {
        auto slot = directory / (std::string(".nfh-stage-") + std::to_string(nonce)
                                + "-" + std::to_string(counter.fetch_add(1, std::memory_order_relaxed)));
        if (!fs::create_directory(slot, ec)) {
            if (ec && ec != std::errc::file_exists)
                throw UserDataError("Cannot create profile staging directory: " + ec.message());
            continue;
        }
        const Stage stage{slot, slot / UserData::filename};
        std::ofstream out(stage.file, std::ios::binary | std::ios::trunc);
        if (!out) throw UserDataError("Cannot open staging profile");
        out.write(xml.data(), static_cast<std::streamsize>(xml.size()));
        out.close();
        if (!out) throw UserDataError("Could not write complete staging profile");
        // A pre-check followed by rename would still overwrite a file
        // created concurrently. The link fails if dest already exists.
        if (mode == Publish::createNew) {
            fs::create_hard_link(stage.file, dest, ec);
            // FAT/exFAT and some network shares have no hard links. copy_file
            // with copy_options::none still refuses to replace an existing file.
            std::error_code probe;
            if (ec && ec != std::errc::file_exists && !fs::exists(dest, probe)) {
                ec.clear();
                fs::copy_file(stage.file, dest, fs::copy_options::none, ec);
            }
        } else fs::rename(stage.file, dest, ec);
        if (ec) throw UserDataError("Cannot publish rebuilt profile: " + ec.message());
        return;
    }
    throw UserDataError("Could not reserve profile staging directory");
}
} // namespace

bool UserData::load(const fs::path& directory) {
    const auto path = directory / filename;
    std::error_code ec;
    const auto status = fs::symlink_status(path, ec);
    if (ec == std::errc::no_such_file_or_directory || (!ec && !fs::exists(status))) {
        reset();
        return false;
    }
    if (ec || !fs::is_regular_file(status))
        throw UserDataError("Profile is not a readable regular file");
    readXml(readProfileFile(path, byteLimit));
    return true;
}

void UserData::save(const fs::path& directory) const {
    saveProfile(directory, writeXml(), Publish::replace);
}

void UserData::importBuild84Profile(const fs::path& sourceFile, const fs::path& rebuiltDirectory) {
    std::error_code ec;
    if (!fs::is_regular_file(fs::symlink_status(sourceFile, ec)) || ec)
        throw UserDataError("Expected an explicit regular Build 84 profile file");
    if (!fs::is_directory(fs::symlink_status(rebuiltDirectory, ec)) || ec)
        throw UserDataError("Expected an existing rebuilt profile directory");
    const auto source = fs::absolute(sourceFile, ec);
    if (ec || fs::equivalent(source.parent_path(), rebuiltDirectory, ec) || ec)
        throw UserDataError("Choose a rebuilt directory separate from the source directory");
    auto incoming = parseBuild84Ngh(readProfileFile(sourceFile, packedLimit));
    saveProfile(rebuiltDirectory, formatProfile(incoming, false), Publish::createNew);
    state_ = std::move(incoming);
}
} // namespace nfh::b84::rebuild

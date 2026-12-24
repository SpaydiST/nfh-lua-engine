#include "UserData.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>

using namespace nfh::b84::rebuild;
namespace fs = std::filesystem;
namespace {
void require(bool ok, const char* text, int line) {
    if (!ok) throw std::runtime_error(std::string("Test failed at line ") + std::to_string(line) + ": " + text);
}
#define CHECK(...) require((__VA_ARGS__), #__VA_ARGS__, __LINE__)

template <typename F> void mustFail(F&& f) {
    try {
        f();
    } catch (const UserDataError&) {
        return;
    }
    throw std::runtime_error("Expected UserDataError");
}

constexpr auto source = u8R"XML(
<leveldata schema="1">
  <set name="tutorial" state="playable"/>
  <set name="intro" state="playable" nextset="bonus"/>
  <set name="house" state="locked" nextset="bonus"/>
  <set name="bonus" state="illegal"/>
  <level name="tutorial1" set="tutorial" state="playable"/>
  <level name="puzzle &lt;1&gt;" set="intro" state="playable" reachable="120" quota="100" minquota="60" time="180"/>
  <level name="finish &amp; win &quot;2&quot;" set="intro" state="playable"/>
  <level name="third" set="intro" state="playable"/>
  <level name="unused" set="intro" state="illegal"/>
  <level name="Дом" set="house" state="locked" quota="-1"/>
  <level name="skip" set="house" state="illegal"/>
  <level name="bonus-one" set="bonus" state="locked"/>
</leveldata>
)XML";

constexpr auto first = "puzzle <1>";
constexpr auto second = "finish & win \"2\"";
constexpr auto house = u8"Дом";

void runSequence(UserData& p) {
    CHECK(p.findLevel(first)->state == LevelState::playable);
    CHECK(p.findLevel(first)->reachable == 120);
    CHECK(p.findLevel(first)->time == 180);
    CHECK(p.findLevel(house)->quota == -1);
    CHECK(p.findLevel("absent") == nullptr);
    CHECK(p.findSet("absent") == nullptr);
    CHECK(!p.recordRun("absent", {true, true, 5}));
    CHECK(!p.recordRun("unused", {true, true, 1}));
    CHECK(!p.recordRun(house, {true, false, 1}));
    CHECK(!p.recordRun(first, {false, true, 500}));
    CHECK(!p.recordRun(first, {true, true, -1}));
    CHECK(p.findLevel(first)->score == 0);

    CHECK(p.recordRun("tutorial1", {true, true, 9}));
    CHECK(p.findSet("tutorial")->state == SetState::playable); // First set never regraded.
    CHECK(p.recordRun(first, {true, true, 101}));
    CHECK(p.findSet("intro")->state == SetState::playable);
    CHECK(p.recordRun(second, {true, false, 50}));
    CHECK(p.findSet("house")->state == SetState::playable); // 2 of 3; no need to finish all.
    CHECK(p.findSet("intro")->state == SetState::playable);
    CHECK(p.recordRun("third", {true, false, 40}));
    CHECK(p.findSet("intro")->state == SetState::bronze);
    CHECK(p.findSet("house")->state == SetState::playable);
    CHECK(p.findLevel(house)->state == LevelState::playable);
    CHECK(p.findLevel("skip")->state == LevelState::illegal);
    CHECK(p.recordRun("third", {true, true, 41}));
    CHECK(p.findSet("intro")->state == SetState::silver);
    CHECK(p.recordRun(second, {true, true, 51}));
    CHECK(p.findSet("intro")->state == SetState::gold);
    CHECK(p.recordRun(first, {true, false, 77}));
    CHECK(p.findLevel(first)->state == LevelState::perfect);
    CHECK(p.findLevel(first)->score == 101);
    CHECK(p.recordRun(house, {true, false, 17}));
    CHECK(p.findSet("bonus")->state == SetState::illegal);
    CHECK(p.findLevel("bonus-one")->state == LevelState::locked);
}

void parserTests(const Catalog& c) {
    UserData p(c);
    runSequence(p);
    auto xml = p.writeXml();
    CHECK(xml.find("puzzle &lt;1&gt;") != std::string::npos);
    CHECK(xml.find("finish &amp; win &quot;2&quot;") != std::string::npos);
    auto sets = xml.find("<set ");
    auto levels = xml.find("<level ");
    CHECK(sets != std::string::npos && sets < levels);
    CHECK(xml.find(" minquota=") == std::string::npos);
    CHECK(xml.find(" reachable=") == std::string::npos);

    UserData q(c);
    q.readXml("\xef\xbb\xbf" + xml);
    CHECK(q.writeXml() == xml);
    CHECK(q.findLevel(first)->reachable == 120);
    CHECK(q.findLevel(first)->minquota == 60);
    CHECK(q.findLevel(first)->quota == 100);
    CHECK(q.findLevel(first)->time == 180);
    CHECK(q.findLevel(house)->score == 17);
    constexpr auto unknown = R"XML(<userdata schema="1">
  <levelset name="ghost" state="gold"/>
  <level name="ghost" state="perfect" score="500" quota="500"/>
  <level name="third" state="finished" score="2147483647" quota="-2147483648"/>
</userdata>)XML";
    q.readXml(unknown);
    CHECK(q.findLevel("ghost") == nullptr && q.findSet("ghost") == nullptr);
    CHECK(q.findLevel(first)->state == LevelState::playable);
    CHECK(q.findLevel("third")->score == INT32_MAX && q.findLevel("third")->quota == INT32_MIN);
    // Records outside this catalog survive a load -> save round trip.
    const auto kept = q.writeXml();
    CHECK(kept.find("name=\"ghost\" state=\"gold\"") != std::string::npos);
    CHECK(kept.find("name=\"ghost\" state=\"perfect\" score=\"500\" quota=\"500\"") != std::string::npos);
    UserData again(c);
    again.readXml(kept);
    CHECK(again.writeXml() == kept);
    q.reset();
    CHECK(q.writeXml().find("ghost") == std::string::npos);
    q.readXml(unknown);
    const auto snapshot = q.writeXml();
    const char* invalid[] = {
        "", "<userdata schema='1'/>", "<userdata schema='2'></userdata>",
        "<userdata schema='1'><levelset name='intro' state='gold'/></wrong>",
        "<userdata schema='1'><levelset name='intro' state='gold'/><levelset name='intro' state='silver'/></userdata>",
        "<userdata schema='1'><level name='third' name='a' state='perfect' score='1' quota='0'/></userdata>",
        "<userdata schema='1'><level name='third' state='bronze' score='1' quota='0'/></userdata>",
        "<userdata schema='1'><level name='third' state='perfect' score='2147483648' quota='0'/></userdata>",
        "<userdata schema='1'><level name='third' state='perfect' score='1s' quota='0'/></userdata>",
        "<userdata schema='1'><level name='third' state='perfect' score='1' quota='--1'/></userdata>",
        "<userdata schema='1'><level name='third' state='perfect' score='1' quota='0' unknown='x'/></userdata>",
        "<userdata schema='1'><level name='&xxe;' state='perfect' score='1' quota='0'/></userdata>",
        "<userdata schema='1'><level name='third'state='perfect' score='1' quota='0'/></userdata>",
        "<userdata schema='1'><levelset name='\xc0\x80' state='gold'/></userdata>",
        "<userdata schema='1'><levelset name='\xed\xa0\x80' state='gold'/></userdata>",
        "<userdata schema='1'><levelset name='\xf4\x90\x80\x80' state='gold'/></userdata>",
        "<!DOCTYPE userdata><userdata schema='1'></userdata>",
        "<userdata schema='1'><levelset name='intro' state='gold'/></userdata>suffix"
    };
    for (auto v : invalid) {
        mustFail([&] { q.readXml(v); });
        CHECK(q.writeXml() == snapshot);
    }
    mustFail([&] { q.readXml(std::string(1024 * 1024 + 1, ' ')); });

    auto bad = c;
    bad.sets[1].nextset = "intro";
    mustFail([&] { UserData pBad(bad); });
    bad = c;
    bad.sets[1].nextset = "absent";
    mustFail([&] { UserData pBad(bad); });
    bad = c;
    bad.levels[1].name = bad.levels[0].name;
    mustFail([&] { UserData pBad(bad); });
    bad = c;
    bad.levels[1].set = "absent";
    mustFail([&] { UserData pBad(bad); });
    bad = c;
    bad.levels[1].state = static_cast<LevelState>(250);
    mustFail([&] { UserData pBad(bad); });
    CHECK(UserData(Catalog{}).writeXml().find("<userdata") != std::string::npos);
}

void assemblyEvidenceTests() {
    // All four mixed member states, including illegal-exclusion, odd/even
    // half thresholds, and 0 eligible. Every tuple uses a skipped first set
    // and two locked followers, so a newly unlocked set cannot cascade.
    for (unsigned index = 0; index < 625; ++index) {
        Catalog c;
        c.sets = {
            {"first", "", SetState::playable},
            {"current", "second-following", SetState::playable},
            {"following", "", SetState::locked},
            {"second-following", "", SetState::locked},
        };
        std::int32_t eligible = 0, finished = 0, imperfect = 0;
        unsigned digits = index;
        for (int j = 0; j < 4; ++j) {
            unsigned st = digits % 5;
            digits /= 5;
            c.levels.push_back({"level" + std::to_string(j), "current", static_cast<LevelState>(st)});
            if (st > 0) ++eligible;
            if (st >= 3) ++finished;
            if (st == 3) ++imperfect;
        }
        c.levels.push_back({"locked", "following", LevelState::locked});
        c.levels.push_back({"illegal", "following", LevelState::illegal});
        c.levels.push_back({"perfect", "following", LevelState::perfect});
        UserData p(std::move(c));
        p.refreshProgress();
        const auto expected = finished < eligible ? SetState::playable
            : imperfect == 0 ? SetState::gold : imperfect == 1 ? SetState::silver
            : imperfect == 2 ? SetState::bronze : SetState::finished;
        CHECK(p.findSet("first")->state == SetState::playable);
        CHECK(p.findSet("current")->state == expected);
        CHECK(p.findSet("following")->state == (finished >= (eligible + 1) / 2
             ? SetState::playable : SetState::locked));
        CHECK(p.findSet("second-following")->state == SetState::locked);
        CHECK(p.findLevel("locked")->state == (finished >= (eligible + 1) / 2
             ? LevelState::playable : LevelState::locked));
        CHECK(p.findLevel("illegal")->state == LevelState::illegal);
        CHECK(p.findLevel("perfect")->state == LevelState::perfect);
    }

    // An intervening illegal set clears the unlock carry just like 0x40c811.
    Catalog barrier;
    barrier.sets = {{"first", "", SetState::playable}, {"complete", "", SetState::playable},
                    {"illegal-set", "", SetState::illegal}, {"last", "", SetState::locked}};
    UserData p(std::move(barrier)); // Zero eligible: the complete set earns Gold.
    p.refreshProgress();
    CHECK(p.findSet("complete")->state == SetState::gold);
    CHECK(p.findSet("last")->state == SetState::locked);
    // The PE tests inequality with the newly derived medal rather than max.
    Catalog reevaluate;
    reevaluate.sets = {{"first", "", SetState::playable}, {"gold-before", "", SetState::gold}};
    reevaluate.levels = {{"fin", "gold-before", LevelState::finished}};
    UserData r(std::move(reevaluate));
    r.refreshProgress();
    CHECK(r.findSet("gold-before")->state == SetState::silver);
}

void payloadTests() {
    Catalog c;
    c.sets = {{"tutorial", "", SetState::playable}, {"chapter", "", SetState::playable}};
    c.levels.push_back({u8"Дом\U0001f40a", "chapter", LevelState::perfect, 0, 123, -1});
    UserData p(c);
    CHECK(p.findSet("chapter")->state == SetState::playable);
    auto bytes = p.writeBuild84XmlPayload();
    CHECK(p.findSet("chapter")->state == SetState::playable);  // Export derives a copy.
    constexpr std::u16string_view expected =
        u"<?xml version=\"1.0\"?>\r\n\r\n<userdata>\r\n"
        u"\t<set name=\"tutorial\" state=\"playable\"/>\r\n"
        u"\t<set name=\"chapter\" state=\"gold\"/>\r\n"
        u"\t<level name=\"Дом\U0001f40a\" state=\"perfect\" score=\"123\" quota=\"-1\"/>\r\n"
        u"</userdata>\r\n";
    CHECK(bytes.size() == 2 + expected.size() * 2);
    CHECK(static_cast<unsigned char>(bytes[0]) == 0xff);
    CHECK(static_cast<unsigned char>(bytes[1]) == 0xfe);
    for (std::size_t i = 0; i < expected.size(); ++i) {
        auto word = static_cast<unsigned char>(bytes[2 + 2 * i])
                  + static_cast<unsigned char>(bytes[3 + 2 * i]) * 256u;
        CHECK(word == expected[i]);
    }
    auto unsafe = c;
    unsafe.levels[0].name = "test&other";
    mustFail([&] { (void)UserData(unsafe).writeBuild84XmlPayload(); });
    unsafe = c;
    unsafe.levels[0].score = INT32_MIN;
    mustFail([&] { (void)UserData(unsafe).writeBuild84XmlPayload(); });
}

struct Temp {
    fs::path path;
    Temp() {
        auto epoch = std::chrono::steady_clock::now().time_since_epoch().count();
        for (int i = 0; i < 32; ++i) {
            path = fs::temp_directory_path() / ("nfhtest-" + std::to_string(epoch)
                                                + "-" + std::to_string(i));
            if (fs::create_directory(path)) return;
        }
        throw std::runtime_error("No test directory available");
    }
    ~Temp() { std::error_code ec; fs::remove_all(path, ec); }
};

std::string binary(std::string_view hex) {
    constexpr std::string_view digits = "0123456789abcdef";
    CHECK(hex.size() % 2 == 0);
    std::string result;
    for (std::size_t i = 0; i < hex.size(); i += 2) {
        const auto hi = digits.find(hex[i]), lo = digits.find(hex[i+1]);
        CHECK(hi < 16 && lo < 16);
        result.push_back(static_cast<char>(hi * 16 + lo));
    }
    return result;
}

void importTests() {
    // Frozen synthetic vector, generated independently from the forward
    // writer (0x41ce20), not by the production read code. No user save.
    // UTF-16LE BOM + canonical XML, 320 bytes followed by 192 zero bytes.
    const auto body = binary(
        "b22ecd559c40e29dc207dc461269e125046a6a0e9466c454bb008775b12ca138"
        "a6c3e7d472dd97ed473aeed7bd3cf9ce7b1ce6f06448f218b6e8a04a2a209814"
        "38ad495f422da89c4c3bfa1ae5ded683a66598e6af19f8606e3ef07bff6fd219"
        "4d8392910a0a6dd0b421915f131452eb828c3e377ae9ca34ec67fb3c3036de36"
        "2c084285f7ac604cfc7563fed6a116dc9d9cb37b5810e5033118e0c6a6c05067"
        "3de62d6eae64b57b0c56ab8b1d265e8be6d51cf4f3f42ed96dae93e67a3fdba3"
        "e91bc9bad141f55450c04f41d7e73ec35b51eae8899117e6214bb67088db249e"
        "8ff3784d8ae0a5f18d2f9a68c46ba822a22cba4c677ba092660db97685b22e2d"
        "d6d903986d0988f1ea18058fceeb9ec47c160693d7652e82d0ecd74bd6e8da02"
        "34b9b491710fe2778598f0edecdb7858c53cc1e7794727037b3de77471f5eba3");
    const auto zero = binary("93bb1194481a65f323ad3a714bea2981");
    const auto dots = binary("826449fe38ffe2caf8ec2897aaec263c");
    std::string packed = body, full = body;
    for (int i = 0; i < 12; ++i) {
        packed += zero;
        full.insert(112, dots); // Longer name instead of padding: exactly 2 pages.
    }
    constexpr auto id = u8"Дом\U0001f40a";
    const auto catalog = [&](int length) {
        const auto group = u8"Т" + std::string(length, '.');
        return Catalog{{{group, "", SetState::playable}},
                       {{id, group, LevelState::playable, 6, 0, 0, 50, 900}}};
    };
    UserData p(catalog(11)), q(catalog(107));
    const auto defaults = p.writeXml();
    p.readBuild84Ngh(packed);
    const auto* l = p.findLevel(id);
    CHECK(l && l->state == LevelState::finished && l->score == -7 && l->quota == 75);
    CHECK(l->time == 900 && l->reachable == 6 && l->minquota == 50);
    CHECK(p.writeBuild84XmlPayload().size() == 320);
    q.readBuild84Ngh(full);
    CHECK(q.findLevel(id)->state == LevelState::finished);
    CHECK(q.writeBuild84XmlPayload().size() == 512);

    const auto snapshot = p.writeXml();
    const auto reject = [&](std::string_view bad) {
        mustFail([&] { p.readBuild84Ngh(bad); });
        CHECK(p.writeXml() == snapshot);
    };
    reject({});
    reject(full); // Different catalog.
    reject(packed.substr(0, 256));
    reject(packed.substr(0, 511));
    reject(p.writeBuild84XmlPayload());
    reject(std::string(2 * 1024 * 1024 + 512, 'x'));
    auto surplus = packed;
    for (int i = 0; i < 16; ++i) surplus += zero;
    reject(surplus);
    // Structurally aligned blocks carrying bad UTF-16, state, and quota.
    reject(std::string(packed).replace(192, 16, binary("1d93d65d2fb2114ee9fd2c7f7f8cc1d0")));
    reject(std::string(packed).replace(224, 16, binary("dd7e03e3098615536c82d3724ea1dd35")));
    reject(std::string(packed).replace(272, 16, binary("7ada674fb85b3e49c22ce4779d513f2a")));
    for (std::size_t i = 0; i < packed.size(); ++i) {
        auto corrupted = packed;
        corrupted[i] ^= 1;
        reject(corrupted);
    }

    Temp temp;
    const auto src = temp.path / "userdata.ngh", dest = temp.path / "rebuilt";
    const auto bytes = [](const fs::path& path) {
        std::ifstream in(path, std::ios::binary);
        CHECK(in.good());
        return std::string(std::istreambuf_iterator<char>(in), {});
    };
    CHECK(fs::create_directory(dest));
    mustFail([&] { p.importBuild84Profile(src, dest); }); // Absent input.
    mustFail([&] { p.importBuild84Profile(temp.path, dest); });
    { std::ofstream out(src, std::ios::binary); out << packed; CHECK(out.good()); }
    mustFail([&] { p.importBuild84Profile(src, dest / "missing"); });
    mustFail([&] { p.importBuild84Profile(src, temp.path); });
    mustFail([&] { p.importBuild84Profile(src, dest / ".."); });
    CHECK(!fs::exists(temp.path / UserData::filename));
    mustFail([&] { q.importBuild84Profile(src, dest); }); // Wrong catalog.
    CHECK(fs::is_empty(dest));
    std::error_code ec;
    const auto alias = temp.path / "link";
    fs::create_symlink(src, alias, ec);
    if (!ec) mustFail([&] { p.importBuild84Profile(alias, dest); });
    p.reset();
    CHECK(p.writeXml() == defaults);
    p.importBuild84Profile(src, dest);
    CHECK(p.writeXml() == snapshot);
    CHECK(bytes(src) == packed && bytes(dest / UserData::filename) == snapshot);
    UserData reloaded(catalog(11));
    CHECK(reloaded.load(dest) && reloaded.writeXml() == snapshot);
    CHECK(reloaded.writeBuild84XmlPayload() == p.writeBuild84XmlPayload());
    reloaded.reset();
    reloaded.save(dest); // Distinguishable on-disk state must not be clobbered.
    CHECK(p.recordRun(id, {true, true, 44}));
    const auto changed = p.writeXml();
    mustFail([&] { p.importBuild84Profile(src, dest); });
    CHECK(p.writeXml() == changed && bytes(dest / UserData::filename) == defaults);
    CHECK(bytes(src) == packed);
    for (const auto& entry : fs::directory_iterator(dest))
        CHECK(entry.path().filename() == UserData::filename);
}

void fileTests(const Catalog& c) {
    Temp t;
    const auto dir = t.path / fs::u8path(u8"Профиль №1");
    CHECK(fs::create_directory(dir));
    auto legacy = dir / "userdata.ngh";
    constexpr auto legacyCheck = "synthetic original profile, not to touch";
    {
        std::ofstream out(legacy, std::ios::binary);
        out << legacyCheck;
        CHECK(out.good());
    }
    UserData p(c), q(c);
    CHECK(!q.load(dir));
    runSequence(p);
    p.save(dir);
    CHECK(q.load(dir));
    CHECK(q.writeXml() == p.writeXml());

    CHECK(p.recordRun(first, {true, true, 200}));
    p.save(dir); // Replaces an existing profile without a delete-first gap.
    CHECK(q.load(dir));
    CHECK(q.findLevel(first)->score == 200);
    CHECK(q.writeXml() == p.writeXml());

    auto previous = q.writeXml();
    {
        std::ofstream corrupt(dir / UserData::filename, std::ios::binary | std::ios::trunc);
        corrupt << "<userdata schema='1'>";
        CHECK(corrupt.good());
    }
    mustFail([&] { q.load(dir); });
    CHECK(q.writeXml() == previous);
    p.reset();
    p.save(dir);
    CHECK(q.load(dir));
    CHECK(q.findLevel(first)->score == 0);
    CHECK(q.findSet("house")->state == SetState::locked);
    CHECK(q.findLevel(house)->quota == -1);
    CHECK(!q.load(dir / "missing"));
    CHECK(q.findLevel(first)->state == LevelState::playable);
    {
        // An update may list levels the player's save has never heard of.
        auto known = dir / "before-update";
        CHECK(fs::create_directory(known));
        auto shorter = q.catalog();
        shorter.levels.erase(shorter.levels.begin()); // tutorial1
        UserData before(shorter);
        CHECK(before.recordRun(first, {true, true, 77}));
        before.save(known);
        UserData after(q.catalog());
        CHECK(after.load(known));
        CHECK(after.findLevel(first)->score == 77);
        CHECK(after.findLevel("tutorial1")->state == LevelState::playable);
    }
    {
        auto broken = dir / "blocked";
        CHECK(fs::create_directory(broken));
        CHECK(fs::create_directory(broken / UserData::filename));
        mustFail([&] { p.save(broken); });
        mustFail([&] { p.load(broken); });
        CHECK(fs::is_directory(broken / UserData::filename));
    }
    std::ifstream in(legacy, std::ios::binary);
    CHECK(std::string(std::istreambuf_iterator<char>(in), {}) == legacyCheck);
    for (const auto& e : fs::directory_iterator(dir))
        CHECK(e.path().filename().u8string().find(".nfh-stage-") != 0);
}
}

int main() {
    try {
        const auto catalog = parseCatalogXml(source);
        assemblyEvidenceTests();
        payloadTests();
        parserTests(catalog);
        fileTests(catalog);
        importTests();
        std::cout << "UserData: progression, XML, read-only Build 84 import and file tests passed\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

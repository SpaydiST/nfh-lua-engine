#include "asset_map.hpp"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

using namespace nfh84::assets;

// Repeats and oddities of fan levels that game.exe reads without a word.
template<class F> void accepts(F f) { f(); }
template<class F> void rejects(F f) {
    try { f(); } catch (const Error&) { return; }
    assert(false && "bad input was accepted");
}

std::string read(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Can't read " + path.string());
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

void synthetic() {
    const auto defs = parseObjectsXml(R"(<?xml version="1.0"?>
<actor name="woody2" gfx="woody"><action name="sneak" actor="woody2" time="auto" actoranim="sn0"/></actor>
<actor name="HAL"/>
<inventar name="bin">
  <image name="std" gfx="gui/inv/bin.tga"/>
  <image name="hover" gfx="gui/inv/bin_hover.tga"/>
  <image name="down" gfx="gui/inv/bin_down.tga"/><flag name="singleuse" />
</inventar>)");
    assert(defs.object("woody2")->gfxKey == "woody");
    const auto* sneak=defs.object("woody2")->uniqueAction("sneak","woody2");
    assert(sneak && !sneak->explicitTicks && sneak->actorBegin=="sn0" && !sneak->actorAfter);
    assert(!defs.object("woody2")->uniqueAction("sneak","HAL"));
    const auto dupe=parseObjectsXml("<door name='d'><action name='enter' actor='w' time='0'/><action name='enter' actor='w' time='1'/></door>");
    // 0x447630 writes over the row of the same name and actor.
    assert(dupe.object("d")->uniqueAction("enter","w")->explicitTicks==1);
    rejects([] {parseObjectsXml("<door name='d'><action name='enter' actor='w' time='-1'/></door>");});
    assert(defs.object("HAL")->kind == DefKind::actor && !defs.object("HAL")->gfxKey);
    assert(!defs.object("Woody2") && !defs.item("missing"));
    assert(*defs.item("bin")->image(State::normal) == "gui/inv/bin.tga");
    assert(*defs.item("bin")->image(State::hover) == "gui/inv/bin_hover.tga");
    assert(*defs.item("bin")->image(State::pressed) == "gui/inv/bin_down.tga");
    assert(!defs.item("bin")->image(static_cast<State>(9)));
    const auto partial = parseObjectsXml("<objects><inventar name='x'><image name='std' gfx='x.tga'/></inventar></objects>");
    assert(partial.item("x")->image(State::normal) && !partial.item("x")->image(State::hover));

    std::u16string_view unicode = u"<?xml version='1.0' encoding='UTF-16'?><actor name='woody' gfx='woody'/>";
    std::string utf16 = "\xff\xfe";
    for (auto v : unicode) {
        utf16.push_back(static_cast<char>(v & 255));
        utf16.push_back(static_cast<char>(v >> 8));
    }
    assert(parseObjectsXml(utf16).object("woody")->gfxKey == "woody");

    const auto anims = parseAnimsXml(R"(<all_objects>
  <object name="woody"><region name="r"/>
    <animation name="ms" type="loop"><frame gfx="woody01.tga"/><frame/><frame gfx="woody01.tga"/></animation>
    <animation name="empty" type="oneshot"/>
  </object>
  <object name="neighbor">
    <animation name="ms" type="oneshot"><frame gfx="neighbor01.TGA" sfx="sfx/ignored.wav"/></animation>
  </object>
</all_objects>)");
    const auto* woody = anims.find(*defs.object("woody2")->gfxKey, "ms");
    assert(woody && woody->playback == Playback::loop && woody->frames.size() == 3);
    assert(woody->frames[0].gfx == "woody01.tga" && !woody->frames[1].gfx && woody->frames[2].gfx == woody->frames[0].gfx);
    assert(anims.find("woody", "empty")->frames.empty());
    const auto* neighbor = anims.find("neighbor", "ms");
    assert(neighbor && neighbor->playback == Playback::oneshot && neighbor->frames[0].gfx == "neighbor01.TGA");
    assert(!anims.find("HAL", "ms") && !anims.find("woody", "absent"));
    const ArchiveNames entries{"gui/inv/bin.tga", "woody01.tga", "gfx/neighbor01.TGA", "../unsafe.tga"};
    assert(exactArchiveSprite(*defs.item("bin")->image(State::normal), entries) == "gui/inv/bin.tga");
    assert(!exactArchiveSprite(*defs.item("bin")->image(State::hover), entries));
    assert(exactArchiveSprite(*woody->frames[0].gfx, entries) == "woody01.tga");
    assert(!exactArchiveSprite(*neighbor->frames[0].gfx, entries));  // Don't guess the folder.
    assert(!exactArchiveSprite("../unsafe.tga", entries));
    assert(!exactArchiveSprite("Woody01.tga", entries));             // Exact case.

    rejects([] { parseObjectsXml("<inventory/>"); });
    accepts([] { parseObjectsXml("<objects><actor name='woody'/><door name='woody'/></objects>"); });
    rejects([] { parseObjectsXml("<actor name='woody' name='neighbor'/>"); });
    rejects([] { parseObjectsXml("<!DOCTYPE objects><objects/>"); });
    rejects([] { parseObjectsXml("<objects><actor name='woody'></objects>"); });
    rejects([] { parseObjectsXml("<objects><actor name='&unknown;'/></objects>"); });
    accepts([] { parseObjectsXml("<inventar name='x'><image name='std' gfx='a.tga'/><image name='std' gfx='b.tga'/></inventar>"); });
    for (const std::string_view bad : {"/abs.tga", "../parent.tga", "a/../parent.tga",
         "a//b.tga", "./local.tga", "C:/abs.tga", "a\\b.tga", "a.tga?x", "a.png", "a/.tga"}) {
        rejects([&] { parseObjectsXml("<inventar name='x'><image name='std' gfx='" + std::string(bad) + "'/></inventar>"); });
    }
    rejects([] { parseAnimsXml("<animation name='ms' type='loop'/>"); });
    accepts([] { parseAnimsXml("<all_objects><object name='o'/><object name='o'/></all_objects>"); });
    accepts([] { parseAnimsXml("<all_objects><object name='o'><animation name='ms' type='loop'/><animation name='ms' type='oneshot'/></object></all_objects>"); });
    rejects([] { parseAnimsXml("<all_objects><object name='o'><animation name='ms' type='guess'/></object></all_objects>"); });
    rejects([] { parseAnimsXml("<all_objects><object name='o'><animation name='ms' type='loop'><frame gfx=''/></animation></object></all_objects>"); });
}

void gfxData() {
    // Synthetic attribute roles; ark_open.tga itself is seen in Peep anims.xml.
    const auto index = indexGfxDataXml(R"(<?xml version="1.0"?>
<object name="ark"><gfxdata object_index="7">
  <file alias="ark_open.tga" entry="example/ark_open.tga" offset="-3/8"/>
  <file alias="ark_idle" entry="example/ark_idle.tga"/>
  <file untouched="true"/>
</gfxdata></object>
<object name="other"><gfxdata><file name="plain.tga" offset="0/0"/></gfxdata></object>)");
    assert(index.objects == 2 && index.gfxdataBlocks == 2 && index.files.size() == 4);
    assert(index.files[0].groups.size() == 2 && index.files[0].groups[0].fields.at("name") == "ark");
    assert(index.files[0].groups[1].fields.at("object_index") == "7");
    assert(index.files[0].fields.at("offset") == "-3/8"); // exact raw metadata, not a coordinate guess
    const ExplicitGfxAliases aliases(index.files, "alias", "entry");
    assert(aliases.size() == 2 && *aliases.path("ark_open.tga") == "example/ark_open.tga");
    const ArchiveNames names{"ark_open.tga", "example/ark_open.tga", "example/ARK_IDLE.TGA", "plain.tga"};
    assert(aliases.resolve("ark_open.tga", names) == "example/ark_open.tga");
    assert(exactArchiveSprite("ark_open.tga", names) == "ark_open.tga");
    assert(!aliases.resolve("ark_idle", names)); // no case or path fallback
    assert(!aliases.resolve("plain.tga", names)); // separate exact API, no implicit guessing
    assert(!aliases.resolve("ark_open.tga", ArchiveNames{"ark_open.tga"})); // no fallback on missing target
    assert(indexGfxDataXml("<gfxdata/>").files.empty());
    const auto identity = indexGfxDataXml("<gfxdata><file name='same.tga'/></gfxdata>");
    const ExplicitGfxAliases same(identity.files, "name", "name"); // only if explicitly known
    assert(same.path("same.tga") && *same.path("same.tga") == "same.tga");
    rejects([] { indexGfxDataXml("<objects/>"); });
    rejects([] { indexGfxDataXml("<gfxdata><file name='a'/></object>"); });
    rejects([] { indexGfxDataXml("<gfxdata><file name='a' name='b'/></gfxdata>"); });
    rejects([] { indexGfxDataXml("<!DOCTYPE gfxdata><gfxdata/>"); });
    rejects([&] { ExplicitGfxAliases bad(index.files, "", "entry"); });
    rejects([&] { ExplicitGfxAliases bad(index.files, "alias", "unconfirmed"); });
    rejects([] {
        const auto bad = indexGfxDataXml("<gfxdata><file id='x' path='../other.tga'/></gfxdata>");
        ExplicitGfxAliases map(bad.files, "id", "path");
    });
    rejects([] {
        const auto bad = indexGfxDataXml("<gfxdata><file id='x' path='a.tga'/><file id='x' path='a.tga'/></gfxdata>");
        ExplicitGfxAliases map(bad.files, "id", "path");
    });
}

void nativeGfxData() {
    // Wholly synthetic fragments in the same schema the archive test verifies.
    const auto index = parseNativeGfxDataXml(R"(<?xml version="1.0"?>
<!-- <object name="comment_only"><gfxdata/></object> -->
<object name="first"><gfxdata>
    <file image="same.tga" offset="-3/8"/>
    <file image="case.TGA" offset="2147483647/-2147483648"/>
</gfxdata></object>
<object name="other"><gfxdata><file image="same.tga" offset="10/-7"/></gfxdata></object>
<object name="empty"><gfxdata/></object>)");
    assert(index.fileCount == 3 && index.objects.size() == 3);
    const auto* first = index.find("first", "same.tga");
    const auto* other = index.find("other", "same.tga");
    assert(first && first->offsetX == -3 && first->offsetY == 8);
    assert(other && other->offsetX == 10 && other->offsetY == -7);
    assert(index.find("first", "case.TGA")->offsetX == 2147483647);
    assert(index.find("first", "case.TGA")->offsetY == (-2147483647-1));
    assert(!index.find("First", "same.tga") && !index.find("first", "case.tga") &&
           !index.find("first", "else/same.tga") && !index.find("empty", "same.tga"));
    assert(index.objects.at("empty").empty() && index.objects.count("comment_only") == 0);

    for (const std::string_view bad : {"", "0/", "/0", "0/0/0", "0.5/0", "+0/0", " 0/0",
                                       "0/ 0", "0/0 ", "2147483648/0", "0/-2147483649"}) {
        rejects([&] {
            parseNativeGfxDataXml("<object name='o'><gfxdata><file image='a.tga' offset='" +
                                  std::string(bad) + "'/></gfxdata></object>");
        });
    }
    rejects([] { parseNativeGfxDataXml("<gfxdata/>"); });
    accepts([] { parseNativeGfxDataXml("<object name='x'><gfxdata/><gfxdata/></object>"); });
    accepts([] { parseNativeGfxDataXml("<object name='x'><gfxdata/></object><object name='x'><gfxdata/></object>"); });
    accepts([] { parseNativeGfxDataXml("<object name='x'><gfxdata metadata='1'/></object>"); });
    rejects([] { parseNativeGfxDataXml("<object name='x'><gfxdata><file image='a.tga' alias='b.tga'/></gfxdata></object>"); });
    accepts([] { parseNativeGfxDataXml("<object name='x'><gfxdata><file image='path/a.tga' offset='0/0'/></gfxdata></object>"); });
    rejects([] { parseNativeGfxDataXml("<object name='x'><gfxdata><file image='a.tga' offset='0/0'><sprite/></file></gfxdata></object>"); });
    accepts([] { parseNativeGfxDataXml("<object name='x'><gfxdata><file image='a.tga' offset='0/0'/><file image='a.tga' offset='0/0'/></gfxdata></object>"); });
}

void validateProjection(const std::filesystem::path& dir) {
    std::size_t inv = 0, states = 0, anims = 0, frames = 0, blank = 0, folders = 0;
    std::size_t gfxFolders = 0, gfxObjects = 0, gfxBlocks = 0, gfxFiles = 0;
    for (const auto& e : std::filesystem::directory_iterator(dir)) {
        if (!e.is_directory()) continue;
        ++folders;
        const auto defs = parseObjectsXml(read(e.path() / "objects.xml"));
        const auto bindings = parseAnimsXml(read(e.path() / "anims.xml"));
        if (std::filesystem::is_regular_file(e.path() / "gfxdata.xml")) {
            const auto stats = indexGfxDataXml(read(e.path() / "gfxdata.xml"));
            ++gfxFolders;
            gfxObjects += stats.objects;
            gfxBlocks += stats.gfxdataBlocks;
            gfxFiles += stats.files.size();
            if (e.path().filename() == "level_peep")
                assert(stats.objects == 20 && stats.gfxdataBlocks == 20 && stats.files.size() == 325);
        }
        inv += defs.inventory.size();
        for (const auto& [id, item] : defs.inventory)
            for (auto s : {State::normal, State::hover, State::pressed}) if (item.image(s)) ++states;
        for (const auto& [object, entries] : bindings.objects)
            for (const auto& [name, a] : entries) {
                ++anims;
                frames += a.frames.size();
                for (const auto& f : a.frames) if (!f.gfx) ++blank;
            }
        if (e.path().filename() == "generic")
            assert(defs.object("woody2") && defs.object("woody2")->gfxKey == "woody");
        if (e.path().filename() == "level_peep")
            assert(*defs.item("bin")->image(State::hover) == "gui/inv/i_bin_hov.tga");
    }
    assert(folders == 18 && inv == 104 && states == 312 && anims == 1088 && frames == 12578 && blank == 52);
    if (gfxFolders) {
        assert(gfxFolders == 18 && gfxObjects == 373 && gfxBlocks == 373 && gfxFiles == 4942);
        std::cout << "Guide gfxdata counts (synthetic XML): " << gfxObjects << " objects / "
                  << gfxBlocks << " blocks / " << gfxFiles << " file rows\n";
    }
    std::cout << "Guide projection: " << inv << " inventory definitions / " << states
              << " states / " << anims << " animations / " << frames
              << " frame records (" << blank << " without a gfx value)\n";
}

int main(int argc, char** argv) {
    if (argc > 2) return 2;
    synthetic();
    gfxData();
    nativeGfxData();
    if (argc == 2) validateProjection(argv[1]);
    std::cout << "asset_map OK\n";
}

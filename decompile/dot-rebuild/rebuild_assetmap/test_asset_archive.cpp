#include "asset_map.hpp"
#include "../rebuild_bnd/bnd.hpp"

#include <cassert>
#include <iostream>

using namespace nfh84::assets;

namespace {
std::string xml(const nfh::bnd::Archive& archive, std::string_view scope, std::string_view entry) {
    const auto bytes = archive.read(std::string(scope) + "/" + std::string(entry));
    return {bytes.begin(), bytes.end()};
}

void realArchive(const nfh::bnd::Archive& archive) {
    static constexpr std::string_view scopes[] = {
        "generic", "level_art", "level_barbecue", "level_bath", "level_DIY", "level_fitness",
        "level_hunter", "level_laundry", "level_mail", "level_peep", "level_piano", "level_pie",
        "level_pig", "level_sofa", "level_suntan", "tutorial_1", "tutorial_2", "tutorial_3"
    };
    const auto genericGfx = parseNativeGfxDataXml(xml(archive, "generic", "gfxdata.xml"));
    const auto* back = genericGfx.find("doorback", "n_enter_0000.tga");
    const auto* left = genericGfx.find("doorleft", "n_enter_0000.tga");
    assert(back && back->offsetX == 431 && back->offsetY == 241);
    assert(left && left->offsetX == 350 && left->offsetY == 258);
    std::size_t objects = 0, inv = 0, states = 0, gfxObjects = 0, gfxFiles = 0;
    std::size_t animCount = 0, frames = 0, blank = 0, hits = 0, inherited = 0, overlaps = 0;
    std::set<std::string, std::less<>> inheritedFiles;
    for (const auto scope : scopes) {
        const auto defs = parseObjectsXml(xml(archive, scope, "objects.xml"));
        const auto gfx = parseNativeGfxDataXml(xml(archive, scope, "gfxdata.xml"));
        const auto anims = parseAnimsXml(xml(archive, scope, "anims.xml"));
        objects += defs.objects.size();
        inv += defs.inventory.size();
        gfxObjects += gfx.objects.size();
        gfxFiles += gfx.fileCount;
        for (const auto& entry : defs.inventory)
            for (const auto state : {State::normal, State::hover, State::pressed})
                if (entry.second.image(state)) ++states;
        if (scope != "generic") {
            for (const auto& [g, images] : gfx.objects) for (const auto& [name, local] : images) {
                if (const auto* common = genericGfx.find(g, name)) {
                    assert(common->offsetX == local.offsetX && common->offsetY == local.offsetY);
                    ++overlaps;
                }
            }
        }
        for (const auto& [gfxObject, clips] : anims.objects) for (const auto& clip : clips) {
            ++animCount;
            for (const auto& f : clip.second.frames) {
                ++frames;
                if (!f.gfx) ++blank;
                else if (gfx.find(gfxObject, *f.gfx)) ++hits;
                else {
                    assert(scope == "level_peep" && gfxObject == "neighbor");
                    const auto* inheritedGfx = genericGfx.find(gfxObject, *f.gfx);
                    assert(inheritedGfx);
                    inheritedFiles.insert(*f.gfx);
                    ++inherited;
                }
            }
        }
        if (scope == "level_peep") {
            const auto* wardrobe = defs.object("anc/wardrobe");
            assert(wardrobe && wardrobe->gfxKey == "anc/wardrobe");
            const auto* entry = anims.find(*wardrobe->gfxKey, "woody_enter");
            assert(entry && !entry->frames.empty() && entry->frames[0].gfx);
            const auto* firstFrame = gfx.find(*wardrobe->gfxKey, *entry->frames[0].gfx);
            assert(firstFrame && firstFrame->offsetX == 328 && firstFrame->offsetY == 245);
            const auto* negative = gfx.find("lir/twistedantenna", "COLORDOGE.tga");
            assert(negative && negative->offsetX == -93 && negative->offsetY == 83);
            assert(!gfx.find("lir/twistedantenna", "colordoge.tga"));
        }
    }
    assert(objects == 837 && inv == 100 && states == 300);
    assert(gfxObjects == 368 && gfxFiles == 4584 && overlaps == 58);
    assert(animCount == 1044 && frames == 11317 && blank == 70 && hits == 11218 && inherited == 29);
    assert(inheritedFiles == (std::set<std::string, std::less<>>{
        "n_shout_hard2_0000.tga", "n_shout_hard2_0001.tga", "n_shout_hard2_0002.tga",
        "n_shout_hard2_0003.tga", "n_shout_hard2_0004.tga"}));
    std::cout << "Build 84 Showcase archive: 18 scopes, " << objects << " objects, " << inv << " inventory definitions, "
              << gfxObjects << " GFX objects, " << gfxFiles << " GFX file rows, " << animCount
              << " animations, " << frames << " frames. " << hits << " exact local GFX matches, "
              << inherited << " exact generic matches, " << blank << " empty frames, "
              << overlaps << " scope overlaps with identical offsets.\n";
}
} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: test_asset_archive /path/to/Build84-Showcase/gamedata.bnd\n";
        return 2;
    }
    try {
        realArchive(nfh::bnd::Archive::open(argv[1]));
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

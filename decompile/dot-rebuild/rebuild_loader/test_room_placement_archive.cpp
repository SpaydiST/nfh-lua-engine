#include "level_config.hpp"
#include "../rebuild_bnd/bnd.hpp"

#include <array>
#include <cassert>
#include <iostream>

using namespace nfh84::config;
namespace {
const Placement& find(const Layout& layout, std::string_view room, std::string_view name) {
    for (const auto& r : layout.rooms)
        if (r.name == room)
            for (const auto& p : r.placements)
                if (p.name == name) return p;
    throw std::runtime_error("Missing specific authored room placement");
}
void check(const nfh::bnd::Archive& archive) {
    static constexpr std::string_view scopes[] = {
        "level_art", "level_barbecue", "level_bath", "level_DIY", "level_fitness",
        "level_hunter", "level_laundry", "level_mail", "level_peep", "level_piano", "level_pie",
        "level_pig", "level_sofa", "level_suntan", "tutorial_1", "tutorial_2", "tutorial_3"
    };
    // Per kind in order: absent, authored false, authored true.
    using VisibilityCounts = std::array<unsigned, 3>;
    VisibilityCounts actor{}, door{}, object{};
    std::size_t omittedPosition = 0, authoredAnimation = 0, defaultActorAnimation = 0, emittedVisible = 0;
    for (const auto scope : scopes) {
        const auto bytes = archive.read(std::string(scope) + "/level.xml");
        const auto layout = [&] {
            try { return parseLayout(std::string(bytes.begin(), bytes.end())); }
            catch (const Error& e) { throw Error(std::string(scope) + "/level.xml: " + e.what()); }
        }();
        for (const auto& r : layout.rooms) for (const auto& p : r.placements) {
            if (scope == "level_peep" || scope == "level_sofa" || scope == "level_mail")
                assert(!p.visible); // Showcase-enabled stages provide no default in the XML.
            auto& count = p.kind == Placement::Kind::actor ? actor :
                          p.kind == Placement::Kind::door ? door : object;
            ++count[!p.visible ? 0u : *p.visible ? 2u : 1u];
            if (!p.position) { assert(p.kind == Placement::Kind::object); ++omittedPosition; }
            if (p.animation) { assert(p.kind == Placement::Kind::actor); ++authoredAnimation; }
            const auto initial = initializeRoomPlacement(p);
            if (initial.visible) ++emittedVisible;
            assert(initial.visible == (!p.visible || *p.visible));
            assert(p.layerAuthored && initial.layer == p.layer);
            if (p.position) assert(initial.position.x == p.position->x && initial.position.y == p.position->y);
            else assert(initial.position.x == 0 && initial.position.y == 0);
            if (p.animation) assert(initial.animation == *p.animation);
            else if (p.kind == Placement::Kind::actor) {
                assert(initial.animation == "ms2");
                ++defaultActorAnimation;
            } else assert(initial.animation == "ms");
        }
        if (scope == "tutorial_1") {
            const auto& normal = find(layout, "lir", "lir/anc");
            const auto& dummy = find(layout, "lir", "lir/anc_dummy");
            assert(normal.kind == Placement::Kind::door && normal.visible == false);
            assert(dummy.kind == Placement::Kind::object && dummy.visible == true);
            assert(normal.position && dummy.position && normal.position->x == dummy.position->x
                   && normal.position->y == dummy.position->y);
        }
        if (scope == "tutorial_3") {
            assert(find(layout, "kit", "kit/lir").visible == true);
            assert(find(layout, "kit", "kit/lir_dummy").visible == false);
        }
    }
    assert((actor == VisibilityCounts{49, 0, 0}));
    assert((door == VisibilityCounts{210, 20, 4}));
    assert((object == VisibilityCounts{248, 5, 18}));
    assert(omittedPosition == 237 && authoredAnimation == 11 && defaultActorAnimation == 38);
    assert(emittedVisible == 529);
    std::cout << "Build 84 Showcase: 17 layouts, 554 room placements; 507 visible omitted, "
                 "25 false, 22 true, 529 emit true; 237 default positions; "
                 "11 authored actor animations and 38 default ms2.\n";
}
} // namespace
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: test_room_placement_archive /path/to/Build84-Showcase/gamedata.bnd\n";
        return 2;
    }
    try {
        check(nfh::bnd::Archive::open(argv[1]));
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

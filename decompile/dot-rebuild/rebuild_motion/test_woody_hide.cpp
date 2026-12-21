#include "woody_hide.hpp"
#include "../rebuild_bnd/bnd.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

using namespace nfh::b84::motion;
using nfh::b84::routing::Point;
namespace assets = nfh84::assets;
namespace cfg = nfh84::config;

#define CHECK(x) if (!(x)) throw std::runtime_error("failed: " #x)

static std::string read(const nfh::bnd::Archive& z, const char* path) {
    const auto b = z.read(path);
    return {b.begin(), b.end()};
}

int main(int argc, char** argv) {
    try {
        if (argc != 2) throw std::runtime_error("usage: test_woody_hide gamedata.bnd");
        const auto z = nfh::bnd::Archive::open(argv[1]);
        const auto layout = cfg::parseLayout(read(z,"level_peep/level.xml"));
        const auto a = assets::parseObjectsXml(read(z,"generic/objects.xml"));
        const auto b = assets::parseObjectsXml(read(z,"level_peep/objects.xml"));
        const auto ga = assets::parseAnimsXml(read(z,"generic/anims.xml"));
        const auto ea = assets::parseAnimsXml(read(z,"level_peep/anims.xml"));
        CHECK(BoundWoodyHideout::bind(layout,a,b,ga,ea,"anc/wardrobe").status == HideBindStatus::no_placement);
        CHECK(BoundWoodyHideout::bind(layout,a,b,ga,ea,"anc/ark").status == HideBindStatus::unsupported_binding);
        CHECK(BoundWoodyHideout::bind(layout,a,b,ga,ea,"lir/sofa").status == HideBindStatus::unsupported_binding);
        CHECK(BoundWoodyHideout::bind(layout,a,b,ga,ea,"invented").status == HideBindStatus::missing_definition);
        unsigned definitions = 0;
        for (const auto* scope : {&a,&b}) for (const auto& [name, object] : scope->objects) {
            if (std::find(object.flags.begin(),object.flags.end(),"hideout") == object.flags.end()) continue;
            ++definitions;
            CHECK(BoundWoodyHideout::bind(layout,a,b,ga,ea,name).status == HideBindStatus::no_placement);
        }
        CHECK(definitions == 1);

        using Fact = std::optional<CatchActor<std::string>>;
        Fact woody{{"lir", 0x20, false}}, neighbor{{"kit", 0x20, false}};
        CHECK(!nativeCaught(woody,neighbor));
        neighbor->currentRoom.reset();
        CHECK(!nativeCaught(woody,neighbor));
        neighbor->currentRoom = "lir";
        CHECK(nativeCaught(woody,neighbor));
        woody->paused = true;
        CHECK(nativeCaught(woody,neighbor)); // Woody pause is not the neighbor pause branch.
        neighbor->paused = true;
        CHECK(!nativeCaught(woody,neighbor));
        neighbor->paused = false;
        neighbor->flags |= actor_hide_bit;
        CHECK(!nativeCaught(woody,neighbor));
        neighbor->flags &= ~actor_hide_bit;

        // Separate synthetic layout, only to demonstrate future support; the
        // supplied archive never receives this object or any hide flag.
        const auto testLayout = cfg::parseLayout(R"(<level name="fixture" size="800/600" angrytime="1">
            <room name="lir" offset="0/0" path1="0/420" path2="800/420">
              <object name="anc/wardrobe" layer="2" position="250/-3"/>
            </room></level>)");
        const auto bound = BoundWoodyHideout::bind(testLayout,a,b,ga,ea,"anc/wardrobe");
        CHECK(bound.status == HideBindStatus::ready && bound.hideout);
        WoodyHideState use;
        HideActorLive live{1,"lir",{10,10},0x20,std::nullopt,"woody"};
        HideObjectLive object{2,7,"anc/wardrobe","lir",{250,-3},0x60};
        CHECK(!use.beginEnter(*bound.hideout,live,object));
        live.position = {636,384};
        auto stale = object; stale.flags = 0x20;
        CHECK(!use.beginEnter(*bound.hideout,live,stale) && live.flags == 0x20);
        CHECK(use.beginEnter(*bound.hideout,live,object));
        CHECK(use.phase() == HidePhase::entering && live.used == 2 && live.flags == 0x24);
        CHECK(!use.beginLeave(*bound.hideout,live,object));
        woody->flags = live.flags;
        CHECK(!nativeCaught(woody,neighbor));
        stale = object; ++stale.incarnation;
        CHECK(!use.enterUseFinished(live,stale));
        CHECK(use.enterUseFinished(live,object));
        CHECK(use.beginLeave(*bound.hideout,live,object));
        CHECK(use.phase() == HidePhase::leaving && !live.used && live.position == (Point{636,384}) && live.flags == 0x24);
        auto wrongActor = live; ++wrongActor.id;
        CHECK(!use.leaveUseFinished(wrongActor));
        CHECK(use.leaveUseFinished(live));
        CHECK(live.flags == 0x20 && use.phase() == HidePhase::free);
        woody->flags = live.flags;
        CHECK(nativeCaught(woody,neighbor));
        std::cout << "Provided archive: no placed hideout; synthetic placed wardrobe verifies enter/leave bit4 chronology and native same-room catch\n";
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}

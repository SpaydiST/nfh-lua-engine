#include "speed_assets.hpp"

#include <cassert>
#include <iostream>
#include <limits>

using namespace nfh::b84::motion;
using nfh84::assets::parseObjectsXml;

namespace {

template<class F> void rejects(F run) {
    try {
        run();
    } catch (const nfh84::assets::Error&) {
        return;
    }
    assert(false && "bad speed input accepted");
}

void parsesNativeActorFieldsWithoutInventingDefaults() {
    const auto defs = parseObjectsXml(R"(
        <actor name="woody2" gfx="woody">
            <speed name="mg0" speed="4" start="-2" noise="0"/>
            <speed name="mg1" speed=" +3 " start="0"/>
            <speed name="mg3" noise="0"/>
            <action name="sneak"><speed name="mg2" speed="100"/></action>
        </actor>
        <actor name="woody" gfx="woody"><speed name="mg0" speed="5" noise="0" start="0"/></actor>
        <door name="door"/>
    )");
    const auto* actor = defs.object("woody2");
    assert(actor && actor->speeds.size() == 3);
    const auto& original = actor->speeds.front();
    assert(original.animation == "mg0" && original.speed == 4 && original.start == -2 && original.noise == 0);
    assert(actor->speeds[1].speed == 3 && actor->speeds[1].start == 0 && !actor->speeds[1].noise);
    assert(!actor->speeds[2].speed && !actor->speeds[2].start && actor->speeds[2].noise == 0);

    const auto bind = bindActorSpeeds(defs, "woody2");
    assert(bind && bind->incomplete.size() == 2);
    assert(bind->incomplete[0] == "mg1" && bind->incomplete[1] == "mg3");
    assert(!bind->table.lookup("mg1") && !bind->table.lookup("mg3") && !bind->table.lookup("mg2"));
    const auto movement = bind->table.lookup("mg0");
    assert(movement && movement->speed == 4 && movement->start == -2 && movement->noise == 0);
    assert(bindActorSpeeds(defs, "woody")->table.lookup("mg0")->speed == 5);
    assert(!bindActorSpeeds(defs, "Woody2") && !bindActorSpeeds(defs, "door"));

    Actor live{{"woody2", RoomId{0}, {1, 5}}, MoveMode::normal, "ms0", false};
    WalkStep job{{1, 0}};
    const auto r = tickWalkStep(live, job, {{0, 0}, {10, 0}}, bind->table);
    assert(r.status == StepStatus::moving && live.location.position.y == 1 && !r.noise);
}

void supportsUtf16AndExactNumericBoundary() {
    const std::u16string_view text = u"<?xml version='1.0' encoding='UTF-16'?><actor name='woody'>"
                                    u"<speed name='sn0' speed='0' start='-2147483648' noise='2147483647'/>"
                                    u"</actor>";
    std::string bytes = "\xff\xfe";
    for (auto v : text) {
        bytes.push_back(static_cast<char>(v & 255));
        bytes.push_back(static_cast<char>(v >> 8));
    }
    const auto defs = parseObjectsXml(bytes);
    const auto bound = bindActorSpeeds(defs, "woody");
    assert(bound && bound->incomplete.empty());
    const auto speed = bound->table.lookup("sn0");
    assert(speed && speed->speed == 0 && speed->start == std::numeric_limits<std::int32_t>::min() &&
           speed->noise == std::numeric_limits<std::int32_t>::max());
}

void rejectsMalformedSpeedWithoutSilentDefaults() {
    for (const std::string_view bad : {"", "5px", "4.5", "+-3", "--3", "2147483648", "-2147483649"}) {
        rejects([&] {
            parseObjectsXml("<actor name='woody'><speed name='mg1' speed='" + std::string(bad) + "'/></actor>");
        });
    }
    rejects([] { parseObjectsXml("<actor name='woody'><speed speed='2'/></actor>"); });
    // 0x447520 writes over the row of the same name.
    const auto twice = parseObjectsXml("<actor name='woody'><speed name='mg1' speed='2'/><speed name='mg1' speed='6'/></actor>");
    assert(twice.object("woody")->speeds.size() == 1 && twice.object("woody")->speeds[0].speed == 6);
    rejects([] { parseObjectsXml("<actor name='woody'><speed name='mg1'><nested/></speed></actor>"); });
}

} // namespace

int main() {
    parsesNativeActorFieldsWithoutInventingDefaults();
    supportsUtf16AndExactNumericBoundary();
    rejectsMalformedSpeedWithoutSilentDefaults();
    std::cout << "3 actor-speed binding scenarios passed\n";
}

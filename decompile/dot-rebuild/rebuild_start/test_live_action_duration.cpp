#include "live_action_duration.hpp"
#include "../rebuild_bnd/bnd.hpp"

#include <cstdlib>
#include <filesystem>
#include <iostream>

using namespace nfh::b84::rebuild::startup;

#define CHECK(expr) do { \
    if (!(expr)) { \
        std::cerr << __FILE__ << ':' << __LINE__ << ": failed: " << #expr << '\n'; \
        std::exit(EXIT_FAILURE); \
    } \
} while (false)

void synthetic_resolver_tests() {
    const auto generic = asset::parseAnimsXml(R"(<all_objects>
        <object name="actor">
            <animation name="one" type="oneshot"><frame/></animation>
            <animation name="three" type="oneshot"><frame/><frame/><frame/></animation>
            <animation name="forever" type="loop"><frame/></animation>
        </object>
    </all_objects>)");
    auto episode = asset::parseAnimsXml(R"(<all_objects>
        <object name="object">
            <animation name="five" type="oneshot"><frame/><frame/><frame/><frame/><frame/></animation>
            <animation name="empty" type="oneshot"/>
            <animation name="forever" type="loop"><frame/></animation>
        </object>
    </all_objects>)");
    asset::ActionDef action;
    action.actorBegin = "three";
    action.objectBegin = "five";
    const auto resolve = [&] { return resolve_live_action_duration(action, "actor", "object", generic, episode); };
    CHECK(resolve() == 4); // longest only; every <frame/> counts without gfx
    action.objectBegin = "empty";
    CHECK(resolve() == 2);
    action.actorBegin = "one";
    CHECK(resolve() == 0);
    action.actorBegin = "inv";
    CHECK(resolve_live_action_duration(action, std::nullopt, "object", generic, episode) == 0);
    action.objectBegin.reset();
    CHECK(resolve_live_action_duration(action, std::nullopt, std::nullopt, generic, episode) == 0);
    action.actorBegin = "invalid";
    CHECK(!resolve());
    action.actorBegin = "forever";
    CHECK(!resolve()); // no object operand and unresolved/looping actor
    action.objectBegin = "five";
    CHECK(resolve() == 4); // known actor loop contributes -1
    action.objectBegin = "forever";
    CHECK(!resolve()); // both loop, native takes the error branch
    action.actorBegin = "three";
    CHECK(resolve() == 2); // known object loop contributes -1
    action.actorBegin = "inv";
    CHECK(resolve() == 0); // actor retains its initial zero, object -1 cannot lower it
    action.actorBegin = "one";
    action.objectBegin.reset();
    episode.objects["actor"]["one"] = generic.objects.at("actor").at("one");
    CHECK(!resolve());  // reject competing catalog entries
    action.explicitTicks = 5;
    CHECK(resolve() == 5); // explicit numbers have no auto lookups
    action.explicitTicks = -1;
    CHECK(!resolve());  // malformed input is outside this binder
    CHECK(!bind_peep_live_action_timings({}, {}, {}, {}));
}

void actual_archive_test(const std::filesystem::path& path) {
    const auto archive = nfh::bnd::Archive::open(path);
    const auto read = [&](const std::string& pathInArchive) {
        const auto bytes = archive.read(pathInArchive);
        return std::string(bytes.begin(), bytes.end());
    };
    auto go = read("generic/objects.xml");
    auto ga = read("generic/anims.xml");
    auto eo = read("level_peep/objects.xml");
    auto ea = read("level_peep/anims.xml");
    const auto result = bind_peep_live_action_timings(go, ga, eo, ea);
    CHECK(result);
    CHECK(result->woody.decline == 18 && result->woody.start == 8 &&
          result->woody.idle1 == 30 && result->woody.idle2 == 21);
    CHECK(result->ark_open == 0 && result->ark_close == 0 &&
          result->ark_take == 18 && result->woody_surprise == 13);
    CHECK(result->sofa_enter == 10 && result->sofa_leave == 10 &&
          result->sofa_sit == 17 && result->sofa_sit_remo == 1 && result->sofa_surprise == 17);
    CHECK(result->binoculars_peep == 32 && result->binoculars_peep_glue == 29);
    const std::map<std::string,std::int32_t,std::less<>> expected{
        {"surprise",23}, {"shout0_light",24}, {"shout0_medium",44},
        {"shout0",25}, {"shout2",25}, {"shout2_extra",91},
        {"doubletake1",14}, {"doubletake3",14}, {"slip1",30}, {"slip3",30},
        {"hurt",11}, {"take_low",7}, {"search",24}, {"discover1",6},
        {"discover3",6}, {"dirty_react",60},
    };
    CHECK(result->neighbor == expected);
    for (auto* xml : {&go, &ga, &eo, &ea}) {
        xml->front() ^= 1;
        CHECK(!bind_peep_live_action_timings(go, ga, eo, ea));
        xml->front() ^= 1;
    }
}

int main(int argc, char** argv) {
    if (argc > 2) return 2;
    synthetic_resolver_tests();
    if (argc == 2) actual_archive_test(argv[1]);
    std::cout << "Build 84 live action timing passed"
              << (argc == 2 ? " (31 real archive durations and four modified-input rejections)" : " (synthetic only)")
              << '\n';
}

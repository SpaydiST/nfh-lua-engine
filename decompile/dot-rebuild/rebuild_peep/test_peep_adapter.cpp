#include "peep_adapter.hpp"
#include "recipe_fingerprint.hpp"

#include <array>
#include <cassert>
#include <string_view>

using namespace nfh84::peep;

static void normalVariantAndWindow() {
    Adapter level;
    const auto entry = level.handle({"script", "step"});
    assert(entry.status == Status::stepped && entry.state.state == 2 && entry.state.resume == 0);
    assert(entry.count == 3 && entry.events[1].target == "0x437f70");
    const auto waiting = level.handle({"script", "step"});
    assert(waiting.status == Status::waiting && waiting.count == 1);
    assert(waiting.events[0].kind == Kind::needObservation && waiting.events[0].target == "lir/sofa");
    assert(waiting.state.state == 2 && waiting.state.sitIndex == 0);
    assert(level.handle({"lir/sofa", "variant", "lir/sofa"}).status == Status::observed);
    constexpr std::array<std::string_view,5> actions{"sit", "sit_remo", "sit", "sit_remo", "sit"};
    for (const auto action : actions) {
        const auto result = level.handle({"script", "step"});
        assert(result.count == 2 && result.events[1].kind == Kind::use);
        assert(result.events[1].target == "lir/sofa" && result.events[1].action == action);
    }
    assert(level.state().state == 3 && level.state().resume == 2 && level.state().sitIndex == 5);
    level.handle({"script", "step"});
    auto result = level.handle({"script", "step"});
    assert(result.status == Status::waiting && result.events[0].target == "kit/binoculars_glue");
    assert(level.handle({"kit/binoculars_glue", "absent"}).status == Status::observed);
    result = level.handle({"script", "step"});
    assert(result.status == Status::waiting && result.events[0].target == "kit/binoculars");
    level.handle({"kit/binoculars", "absent"});
    result = level.handle({"script", "step"});
    assert(result.events[1].target == "kit/window" && result.events[1].action == "peep_no_binoculars");

    assert(level.handle({"script", "restore-shared"}).status == Status::restored && level.state().state == 4);
    level.handle({"kit/binoculars", "present"});
    result = level.handle({"script", "step"});
    assert(result.events[1].target == "kit/binoculars" && result.events[1].action == "peep");
}

static void fartbagAndGlueAreOrdered() {
    Adapter level({2, 1, 0});
    assert(level.handle({"lir/sofa", "variant", "lir/sofa_fartbag"}).status == Status::observed);
    const auto result = level.handle({"script", "step"});
    constexpr std::array<Kind,7> kinds{Kind::branch, Kind::opaque, Kind::use, Kind::reactionBegin,
                                      Kind::reactionLeave, Kind::reactionEnd, Kind::deferredReplace};
    assert(result.count == kinds.size() && result.state.state == 1 && result.state.resume == 2);
    for (std::size_t i = 0; i < kinds.size(); ++i) assert(result.events[i].kind == kinds[i]);
    assert(result.events[2].action == "surprise" && result.events[2].target == "lir/sofa_fartbag");
    assert(result.events[4].action == "leave" && result.events[4].target == "lir/sofa_fartbag");
    assert(result.events[6].target == "lir/sofa_fartbag" && result.events[6].value == "lir/sofa");

    // A replacement request is not a host observation. Restoring to case 2
    // without an observation preserves the originally reported variant.
    level.handle({"script", "restore-shared"});
    assert(level.handle({"script", "step"}).events[2].action == "surprise");
    level.handle({"script", "restore-shared"});
    level.handle({"lir/sofa", "variant", "lir/sofa"});
    assert(level.handle({"script", "step"}).events[1].action == "sit");

    Adapter glue({4, 3, 5});
    glue.handle({"kit/binoculars_glue", "present"});
    const auto reaction = glue.handle({"script", "step"});
    assert(reaction.count == 5 && reaction.state.state == 5);
    assert(reaction.events[1].kind == Kind::opaque && reaction.events[1].target == "0x47b350");
    assert(reaction.events[2].kind == Kind::use && reaction.events[2].action == "peep_glue");
    assert(reaction.events[3].kind == Kind::reaction && reaction.events[3].target == "kit/binoculars_glue");
    assert(reaction.events[4].kind == Kind::deferredRemove && reaction.events[4].target == "kit/binoculars_glue");
    glue.handle({"script", "restore-shared"});
    glue.handle({"kit/binoculars_glue", "unknown"});
    assert(glue.handle({"script", "step"}).status == Status::waiting);
}

static void antennaAndBoundaries() {
    Adapter level({6, 5, 5});
    assert(level.handle({"lir/tv", "variant", "invented"}).status == Status::invalidInput);
    assert(level.handle({"script", "step"}).status == Status::waiting && level.state().state == 6);

    level.handle({"lir/tv", "variant", "lir/twistedantenna"});
    const auto found = level.handle({"script", "step"});
    assert(found.events[1].target == "neighbor" && found.events[1].action == "discover3");
    assert(found.state.state == 7 && found.state.resume == 6);
    const auto shout = level.handle({"script", "step"});
    assert(shout.events[1].value == "shout" && shout.state.state == 8);
    const auto finish = level.handle({"script", "step"});
    assert(finish.events[1].target == "0x47dc70" && finish.state.state == 1);

    Adapter normalTv({6, 5, 5});
    normalTv.handle({"lir/tv", "variant", "lir/tv"});
    const auto normal = normalTv.handle({"script", "step"});
    assert(normal.count == 1 && normal.state.state == 1 && normal.state.resume == 6);
    Adapter exitFlag({9, 6, 0});
    const auto flag = exitFlag.handle({"script", "step"});
    assert(flag.events[1].kind == Kind::write && flag.events[1].target == "context+0x80");
    assert(flag.events[1].value == "1" && flag.state.state == 9);
    Adapter unsupported({10, 4, 3});
    assert(unsupported.handle({"script", "step"}).status == Status::unsupportedState);
    assert(unsupported.state().state == 10 && unsupported.state().resume == 4);
    assert(unsupported.handle({"unrelated", "step"}).status == Status::invalidInput);
    assert(unsupported.handle({"script", "step", "extra"}).status == Status::invalidInput);
}

static void woodyGlueCombinationAndNeighborReaction() {
    Adapter level({4, 3, 5}, RecipeSet::guideProjection);
    constexpr InputEvent combine{"kit/binoculars", "combine", "bin"};
    constexpr InputEvent ready{"kit/binoculars", "approach-ready", "bin"};
    constexpr InputEvent finish{"kit/binoculars", "action-finished", "bin"};
    assert(level.handle(finish).status == Status::rejected);
    auto result = level.handle(combine);
    assert(result.status == Status::waiting && result.events[0].target == "kit/binoculars");
    level.handle({"kit/binoculars", "present"});
    assert(level.handle(combine).events[0].target == "bin");
    level.handle({"bin", "present"});
    assert(level.handle(combine).events[0].target == "kit/binoculars_glue");
    level.handle({"kit/binoculars_glue", "absent"});
    result = level.handle(combine);
    assert(level.combinePhase() == CombinePhase::approaching);
    assert(result.status == Status::interaction && result.count == 1);
    assert(result.events[0].kind == Kind::approach && result.events[0].value == "woody");
    assert(level.handle(combine).status == Status::rejected);
    assert(level.handle(finish).status == Status::rejected);

    result = level.handle(ready);
    assert(level.combinePhase() == CombinePhase::usingItem);
    assert(result.status == Status::interaction && result.count == 1);
    assert(result.events[0].kind == Kind::use && result.events[0].target == "kit/binoculars");
    assert(result.events[0].action == "bin" && result.events[0].value == "woody");
    assert(level.handle(ready).status == Status::rejected);

    result = level.handle(finish);
    assert(level.combinePhase() == CombinePhase::idle && result.state.state == 4);
    constexpr std::array<Kind, 5> effects{Kind::removeObject, Kind::inventoryDelta, Kind::placeObject,
                                         Kind::animation, Kind::soundRequest};
    assert(result.status == Status::interaction && result.count == effects.size());
    for (std::size_t i = 0; i < effects.size(); ++i) assert(result.events[i].kind == effects[i]);
    assert(result.events[0].target == "kit/binoculars");
    assert(result.events[1].target == "bin" && result.events[1].value == "-1");
    assert(result.events[2].target == "kit/binoculars_glue");
    assert(result.events[2].action == "ingredient_room" && result.events[2].value == "3");
    assert(result.events[3].target == "kit/binoculars_glue" && result.events[3].action == "ms2");
    assert(result.events[4].action == "install" && result.events[4].value == "0");
    assert(level.handle(finish).status == Status::rejected);

    // No synthetic "kit/binoculars_glue present" observation injection.
    result = level.handle({"script", "step"});
    assert(result.count == 5 && result.state.state == 5);
    assert(result.events[2].action == "peep_glue" && result.events[3].kind == Kind::reaction);
    assert(result.events[4].kind == Kind::deferredRemove);
    level.handle({"kit/binoculars_glue", "absent"}); // Host applied the deferred removal.
    level.handle({"script", "restore-shared"});
    assert(level.handle({"script", "step"}).events[1].action == "peep_no_binoculars");
}

static void combinationCancelsAndRechecks() {
    Adapter level({}, RecipeSet::guideProjection);
    constexpr InputEvent combine{"kit/binoculars", "combine", "bin"};
    constexpr InputEvent ready{"kit/binoculars", "approach-ready", "bin"};
    constexpr InputEvent finish{"kit/binoculars", "action-finished", "bin"};
    level.handle({"kit/binoculars", "present"});
    level.handle({"kit/binoculars_glue", "absent"});
    level.handle({"bin", "absent"});
    assert(level.handle(combine).status == Status::rejected && level.combinePhase() == CombinePhase::idle);
    level.handle({"bin", "present"});
    assert(level.handle(combine).status == Status::interaction);
    assert(level.handle({"kit/binoculars", "cancel", "bin"}).status == Status::interaction);
    assert(level.handle(ready).status == Status::rejected && level.combinePhase() == CombinePhase::idle);

    assert(level.handle(combine).status == Status::interaction);
    assert(level.handle(ready).status == Status::interaction);
    level.handle({"bin", "unknown"});
    const auto waiting = level.handle(finish);
    assert(waiting.status == Status::waiting && waiting.events[0].target == "bin");
    assert(level.combinePhase() == CombinePhase::usingItem);
    level.handle({"bin", "absent"});
    const auto rejected = level.handle(finish);
    assert(rejected.status == Status::rejected && rejected.count == 0);
    assert(level.combinePhase() == CombinePhase::idle);
}

static void rawArchiveRecipesAreSeparate() {
    constexpr InputEvent glue{"kit/binoculars", "combine", "superglue"};
    constexpr InputEvent bag{"lir/sofa", "combine", "fartbag"};
    Adapter none;
    assert(none.handle(glue).status == Status::rejected);
    assert(none.handle(bag).status == Status::rejected);
    Adapter guide({}, RecipeSet::guideProjection);
    assert(guide.handle(glue).status == Status::rejected);
    assert(guide.handle(bag).status == Status::rejected);

    Adapter raw({4, 3, 5}, RecipeSet::providedArchive);
    raw.handle({"kit/binoculars", "present"});
    raw.handle({"kit/binoculars_glue", "absent"});
    raw.handle({"bin", "present"});
    assert(raw.handle({"kit/binoculars", "combine", "bin"}).status == Status::rejected);
    assert(raw.handle(glue).events[0].target == "superglue");
    raw.handle({"superglue", "present"});
    assert(raw.handle(glue).events[0].kind == Kind::approach);
    assert(raw.handle({"lir/sofa", "cancel", "fartbag"}).status == Status::rejected);
    assert(raw.combinePhase() == CombinePhase::approaching);
    assert(raw.handle({"kit/binoculars", "approach-ready", "superglue"}).events[0].action == "superglue");
    const auto commit = raw.handle({"kit/binoculars", "action-finished", "superglue"});
    assert(commit.count == 4 && commit.events[1].target == "superglue");
    assert(commit.events[2].kind == Kind::placeObject && commit.events[2].value.empty());
    assert(commit.events[3].kind == Kind::soundRequest);
    const auto reaction = raw.handle({"script", "step"});
    assert(reaction.events[2].action == "peep_glue" && reaction.events[4].kind == Kind::deferredRemove);

    Adapter sofa({2, 1, 0}, RecipeSet::providedArchive);
    assert(sofa.handle(bag).events[0].target == "lir/sofa");
    sofa.handle({"lir/sofa", "variant", "lir/sofa"});
    assert(sofa.handle(bag).events[0].target == "fartbag");
    sofa.handle({"fartbag", "present"});
    assert(sofa.handle(bag).events[0].kind == Kind::approach);
    assert(sofa.handle({"kit/binoculars", "approach-ready", "superglue"}).status == Status::rejected);
    assert(sofa.handle({"lir/sofa", "approach-ready", "fartbag"}).events[0].action == "fartbag");
    const auto installed = sofa.handle({"lir/sofa", "action-finished", "fartbag"});
    assert(installed.count == 4 && installed.events[1].target == "fartbag");
    assert(installed.events[2].target == "lir/sofa_fartbag" && installed.events[2].value.empty());
    assert(installed.events[3].kind == Kind::soundRequest);
    const auto caught = sofa.handle({"script", "step"});
    assert(caught.events[2].action == "surprise" && caught.events[4].kind == Kind::reactionLeave);
    assert(caught.events[6].kind == Kind::deferredReplace);
}

int main() {
    using Sha = std::array<std::uint32_t, 8>;
    const Sha abc{{0xba7816bf,0x8f01cfea,0x414140de,0x5dae2223,0xb00361a3,0x96177a9c,0xb410ff61,0xf20015ad}};
    assert(fingerprint_detail::sha256("abc") == abc);
    assert(recognizeProvidedRecipeSet({}, {}, {}, {}) == RecipeSet::none);
    normalVariantAndWindow();
    fartbagAndGlueAreOrdered();
    antennaAndBoundaries();
    woodyGlueCombinationAndNeighborReaction();
    combinationCancelsAndRechecks();
    rawArchiveRecipesAreSeparate();
}

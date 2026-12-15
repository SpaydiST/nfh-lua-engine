#include "pie_neighbor_script.hpp"

#include <filesystem>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace nfh::b84::rebuild::pie;
using Kind = ScriptJobKind;
using sv = std::string_view;

#define CHECK(x) do { if (!(x)) throw std::runtime_error(std::string("Pie neighbor: ")+#x); } while (false)

namespace {
void jobs(const ScriptPlan& plan, std::initializer_list<ScriptJob> expected) {
    CHECK(plan.jobs.size() == expected.size());
    auto cursor = plan.jobs.begin();
    for (const auto& job: expected) {
        CHECK(cursor->kind == job.kind && cursor->target == job.target);
        CHECK(cursor->action == job.action && cursor->logicDelay == job.logicDelay);
        CHECK(cursor->selector == job.selector && cursor->flags == job.flags);
        ++cursor;
    }
}

ScriptJob use(sv target, sv action, int delay) {
    return {Kind::use,target,action,0,0,delay};
}

void cycle(const ScriptTimings& timing) {
    ScriptState state{};
    const auto run = [&](int expected, int next, sv topic = {},
                         std::optional<unsigned> motion = {}) {
        CHECK(state.state == expected);
        const ScriptFacts base{Selection::base,Selection::base,Selection::base,Selection::base};
        auto plan = planScript(state,base,timing);
        CHECK(plan && plan->next.state == next && plan->next.resume == expected);
        CHECK(plan->topic == topic && plan->immediateMotion == motion);
        CHECK(!plan->writesContext80ToOne && !plan->next.glued && !plan->next.exchanged);
        CHECK(plan->sequence == topic.empty());
        state = plan->next;
        return *plan;
    };
    jobs(run(0,2,"applepie"),{{Kind::approach,"kit/applepie",{},0,1}});
    jobs(run(2,3),{use("kit/applepie","take",3)});
    jobs(run(3,4,"microwave",6),{{Kind::approach,"kit/microwave",{},0,1}});
    jobs(run(4,5),{use("kit/microwave","put_apple_pie",3),use("kit/microwave","cook",189),
                   use("kit/microwave","take_apple_pie",3)});
    jobs(run(5,6,"whippedcream"),{{Kind::approach,"kit/whippedcream",{},0,1}});
    jobs(run(6,7,{},0),{use("kit/whippedcream","put_cream",30),use("neighbor","eat",28)});
    jobs(run(7,8,"basin"),{{Kind::approach,"toi/aftershave",{},0,1}});
    jobs(run(8,9),{{Kind::remove,"toi/aftershave"},use("toi/aftershave","take",3),
                   {Kind::remove,"toi/grease"},use("toi/grease","take",3)});
    jobs(run(9,10,"basin"),{{Kind::approach,"toi/basin",{},0,1}});
    jobs(run(10,11),{use("toi/basin","shave",42),use("toi/basin","grease_hair",32)});
    jobs(run(11,12,"basin"),{{Kind::approach,"toi/aftershave",{},0,1}});
    jobs(run(12,1),{use("toi/aftershave","give",3),{Kind::place,"toi/aftershave","toi",1},
                    use("toi/grease","give",3),{Kind::place,"toi/grease","toi",1}});
    jobs(run(1,2,"applepie"),{{Kind::approach,"kit/applepie",{},0,1}});
}

void branches(const ScriptTimings& timing) {
    ScriptFacts f{};
    f.microwave = Selection::replacement;
    CHECK(!planScript({4},f,timing));
    f.atRepairContact = false;
    auto dirty = planScript({4},f,timing);
    CHECK(dirty && dirty->sequence && dirty->next.state == 5 && dirty->topic.empty());
    jobs(*dirty,{{Kind::preReaction},{Kind::reaction,"kit/microwavedirty"},
                 {Kind::approach,"kit/microwavedirty"},use("kit/microwavedirty","clean",23),
                 {Kind::replace,"kit/microwavedirty","kit/microwave",1},
                 {Kind::topic,"applepie"},use("kit/microwave","put_apple_pie",3),
                 use("kit/microwave","cook",189),use("kit/microwave","take_apple_pie",3)});
    f.atRepairContact = true;
    const auto near = planScript({4},f,timing);
    CHECK(near && near->jobs.size() == 8 && near->jobs.at(2).action == "clean");
    f.cream = Selection::replacement;
    const auto foam = planScript({6},f,timing);
    CHECK(foam && foam->immediateMotion == 0 && foam->next.state == 7);
    jobs(*foam,{use("kit/foamcream","put_cream",30),{Kind::preReaction},
                use("neighbor","eat_foam",39),{Kind::reaction,"kit/foamcream",{},2},
                {Kind::replace,"kit/foamcream","kit/whippedcream",1}});
    for (const bool glue: {false,true}) for (const bool swap: {false,true}) {
        f.aftershave = glue ? Selection::replacement : Selection::base;
        f.grease = swap ? Selection::replacement : Selection::base;
        const auto take = planScript({8,7,!glue,!swap},f,timing);
        CHECK(take && take->next.glued == glue && take->next.exchanged == swap);
        const sv bottle = glue ? "toi/aftershave_glue" : "toi/aftershave";
        const sv tin = swap ? "toi/grease_exchanged" : "toi/grease";
        jobs(*take,{{Kind::remove,bottle},use(bottle,"take",3),
                    {Kind::remove,tin},use(tin,"take",3)});
        const auto walk = planScript(take->next,{},timing);
        CHECK(walk && walk->next.glued == glue && walk->next.exchanged == swap);
        const auto basin = planScript(walk->next,{},timing);
        CHECK(basin && !basin->next.glued && !basin->next.exchanged);
        CHECK(basin->jobs.size() == 2u+2u*glue+2u*swap);
        CHECK(basin->jobs.at(glue ? 1 : 0).logicDelay == (glue ? 56 : 42));
        CHECK(basin->jobs.at((glue ? 3 : 1)+(swap ? 1 : 0)).logicDelay == (swap ? 46 : 32));
        if (glue && swap) jobs(*basin,{{Kind::preReaction},use("toi/basin","shave_glue",56),
                                  {Kind::reaction,bottle,{},2},{Kind::preReaction},
                                  use("toi/basin","grow_hair",46),{Kind::reaction,tin,{},2}});
    }
}

void constraints(const ScriptTimings& timing) {
    CHECK(!timing.action("toi/basin","give") && !timing.action("kit/foamcream","eat"));
    CHECK(!planScript({-1},{},timing) && !planScript({14},{},timing) && !planScript({4,-1},{},timing));
    for (const int step: {4,6,8}) CHECK(!planScript({step},{},timing));
    ScriptFacts f{};
    f.aftershave = Selection::base;
    CHECK(!planScript({8},f,timing));
    f.grease = static_cast<Selection>(77);
    CHECK(!planScript({8},f,timing));
    f.grease = Selection::base;
    f.aftershave.reset();
    CHECK(!planScript({8},f,timing));
    const auto structural = planScript({2},{});
    CHECK(structural && !structural->jobs.at(0).logicDelay);
    const auto signal = planScript({13,12,true,false},{},timing);
    CHECK(signal && signal->jobs.empty() && signal->writesContext80ToOne);
    CHECK(signal->next.state == 13 && signal->next.resume == 12 && signal->next.glued);
}
} // namespace

int main(int argc, char** argv) {
    try {
        if (argc < 2) throw std::invalid_argument("usage: pie_neighbor_script_test gamedata.bnd|data-directory [reject.bnd ...]");
        std::filesystem::path path(argv[1]);
        if (std::filesystem::is_directory(path)) path /= "gamedata.bnd";
        const auto timing = ScriptTimings::bind(nfh::bnd::Archive::open(path));
        CHECK(timing);
        cycle(*timing);
        branches(*timing);
        constraints(*timing);
        for (int i = 2; i < argc; ++i) {
            if (ScriptTimings::bind(nfh::bnd::Archive::open(argv[i])))
                throw std::runtime_error(std::string("Pie neighbor unexpectedly accepted: ")+argv[i]);
        }
        std::cout << "Pie neighbor: 14 dispatch arms, 19 bound uses, dirty/foam and 4 basin variants OK\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

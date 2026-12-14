#include "NeighborPathJson.h"
#include "NeighborPathXmlReader.h"
#include "NeighborPathCompatibility.h"
#include "StockNeighborJson.h"
#include "StockNeighborPaths.h"

#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

int checks = 0;

bool expect(bool condition, const char* label) {
    ++checks;
    if (!condition) std::cerr << "FAIL: " << label << '\n';
    return condition;
}

bool parseSchedule(const std::string& bytes, const std::wstring& level,
                   NeighborPathXml::Config& output, std::string& error) {
    return NeighborPathJson::parse(bytes, level, output, error);
}

std::wstring field(const NeighborPathXml::Step& step) {
    std::wstring result;
    const auto add = [&result](const std::wstring& value) {
        result += std::to_wstring(value.size()) + L":" + value + L";";
    };
    add(std::to_wstring(static_cast<int>(step.kind)));
    add(step.activity); add(step.object); add(step.action); add(step.room);
    add(std::to_wstring(step.point.x)); add(std::to_wstring(step.point.y));
    add(std::to_wstring(step.time)); add(std::to_wstring(step.pause)); add(step.run ? L"1" : L"0");
    add(step.name); add(step.variable); add(step.value); add(step.alternative);
    add(step.ifVariable); add(step.equals); add(step.compare); add(step.from); add(step.to);
    add(step.type); add(step.source); add(step.actor); add(step.target); add(step.checkpoint);
    add(step.resume); add(step.item); add(std::to_wstring(step.entry));
    add(std::to_wstring(step.anger)); add(std::to_wstring(step.mode)); add(std::to_wstring(step.flags));
    add(step.enter ? L"1" : L"0"); add(step.option ? L"1" : L"0");
    add(step.repeat ? L"1" : L"0"); add(step.activate ? L"1" : L"0");
    add(step.deferred ? L"1" : L"0"); add(step.container ? L"1" : L"0");
    add(step.boundary ? L"1" : L"0");
    for (const auto& child : step.children) add(field(child));
    return result;
}

std::wstring testExpression(const NeighborPathXml::Step& step) {
    std::wstring result;
    const auto add = [&result](const std::wstring& value) {
        result += std::to_wstring(value.size()) + L":" + value + L";";
    };
    add(std::to_wstring(static_cast<int>(step.kind)));
    add(step.type); add(step.object); add(step.alternative); add(step.action);
    add(step.value); add(step.actor);
    return result;
}

struct NormalizedProgram {
    bool loop = true;
    std::wstring start;
    std::vector<std::wstring> instructions;
    std::vector<const NeighborPathXml::Step*> sourceSteps;
};

bool normalize(const NeighborPathXml::Actor& actor, NormalizedProgram& result) {
    if (!actor.present || actor.steps.empty()) return false;

    std::size_t first = 0;
    bool hasEventZero = false;
    for (std::size_t i = 0; i < actor.steps.size(); ++i) {
        if (actor.steps[i].kind == NeighborPathXml::Kind::Label && actor.steps[i].entry == 0) {
            first = i;
            hasEventZero = true;
            break;
        }
    }
    if (!hasEventZero && !actor.start.empty()) {
        auto found = actor.labels.find(actor.start);
        if (found == actor.labels.end()) return false;
        first = found->second;
    } else if (!hasEventZero) {
        // Old XML starts with a goto to its first state label. Treat that as
        // the same entry point as JSON's explicit actor.start field.
        std::set<std::size_t> seen;
        while (first < actor.steps.size()) {
            const auto& step = actor.steps[first];
            if (step.kind != NeighborPathXml::Kind::Goto || !step.ifVariable.empty()) break;
            auto target = actor.labels.find(step.label);
            if (target == actor.labels.end() || !seen.insert(target->second).second) break;
            first = target->second;
            if (actor.steps[first].kind == NeighborPathXml::Kind::Label &&
                actor.steps[first].entry != ~0u) break;
        }
    }

    std::map<std::wstring, std::wstring> tests;
    for (std::size_t i = first; i < actor.steps.size(); ++i) {
        const auto& step = actor.steps[i];
        if (step.kind == NeighborPathXml::Kind::Test) tests[step.variable] = testExpression(step);
    }

    std::map<std::wstring, std::wstring> targetKey;
    std::size_t instructionCount = 0;
    for (std::size_t i = first; i < actor.steps.size(); ++i) {
        const auto& step = actor.steps[i];
        if (step.kind == NeighborPathXml::Kind::Label) {
            targetKey[step.name] = step.entry == ~0u
                ? L"position:" + std::to_wstring(instructionCount)
                : L"entry:" + std::to_wstring(step.entry);
        } else {
            ++instructionCount;
        }
    }

    result.loop = actor.loop;
    if (!actor.start.empty()) result.start = targetKey[actor.start];
    else result.start = actor.steps[first].kind == NeighborPathXml::Kind::Label
        ? targetKey[actor.steps[first].name] : L"position:0";

    for (std::size_t i = first; i < actor.steps.size(); ++i) {
        const auto& step = actor.steps[i];
        if (step.kind == NeighborPathXml::Kind::Label) {
            // Entry metadata is compared separately: the new tutorial JSON
            // intentionally starts at native idle state 0; old XML starts at 2.
            continue;
        }
        if (step.kind == NeighborPathXml::Kind::Test) {
            result.instructions.push_back(L"TEST:" + testExpression(step));
            result.sourceSteps.push_back(&step);
            continue;
        }

        NeighborPathXml::Step withoutPrivateCondition = step;
        if (step.kind == NeighborPathXml::Kind::Goto) withoutPrivateCondition.ifVariable.clear();
        auto normalized = field(withoutPrivateCondition);
        if (step.kind == NeighborPathXml::Kind::Goto) {
            const std::wstring marker = L"@TARGET@";
            const auto target = targetKey.find(step.label);
            if (target != targetKey.end()) normalized += marker + target->second;
            else normalized += marker + step.label; // Preserve runtime resume targets such as $state.

            const auto expression = tests.find(step.ifVariable);
            if (expression != tests.end()) normalized += L"@IFTEST@" + expression->second;
            else if (!step.ifVariable.empty()) normalized += L"@IFVAR@" + step.ifVariable;
        }
        result.instructions.push_back(std::move(normalized));
        result.sourceSteps.push_back(&step);
    }
    return true;
}

unsigned initialEntry(const NeighborPathXml::Actor& actor) {
    std::size_t first = 0;
    if (!actor.start.empty()) {
        auto label = actor.labels.find(actor.start);
        if (label == actor.labels.end()) return ~0u;
        first = label->second;
    } else {
        while (first < actor.steps.size() && actor.steps[first].kind == NeighborPathXml::Kind::Goto &&
               actor.steps[first].ifVariable.empty()) {
            auto label = actor.labels.find(actor.steps[first].label);
            if (label == actor.labels.end()) break;
            first = label->second;
            if (actor.steps[first].kind == NeighborPathXml::Kind::Label &&
                actor.steps[first].entry != ~0u) break;
        }
    }
    return first < actor.steps.size() && actor.steps[first].kind == NeighborPathXml::Kind::Label
        ? actor.steps[first].entry : ~0u;
}

bool sameProgram(const NeighborPathXml::Actor& json, const NeighborPathXml::Actor& xml,
                 const std::wstring& level, const char* actorName) {
    NormalizedProgram left, right;
    if (!normalize(json, left) || !normalize(xml, right)) return false;
    if (left.loop != right.loop || left.start != right.start) {
        std::cerr << "CFG shape differs for " << NeighborPathXml::utf8(level) << "/" << actorName
                  << ": start " << NeighborPathXml::utf8(left.start) << "/" << NeighborPathXml::utf8(right.start)
                  << ", nodes " << left.instructions.size() << "/" << right.instructions.size() << '\n';
        return false;
    }
    const std::size_t common = (std::min)(left.instructions.size(), right.instructions.size());
    for (std::size_t i = 0; i < common; ++i) {
        if (left.instructions[i] != right.instructions[i]) {
            std::cerr << "CFG differs for " << NeighborPathXml::utf8(level) << "/" << actorName
                      << " at node " << i << '\n'
                      << " JSON: " << NeighborPathXml::utf8(left.instructions[i]).substr(0, 240) << '\n'
                      << " XML:  " << NeighborPathXml::utf8(right.instructions[i]).substr(0, 240) << '\n';
            const auto* jsonStep = left.sourceSteps[i];
            const auto* xmlStep = right.sourceSteps[i];
            if (jsonStep && jsonStep->kind == NeighborPathXml::Kind::Goto)
                std::cerr << " JSON goto label=" << NeighborPathXml::utf8(jsonStep->label) << '\n';
            if (xmlStep && xmlStep->kind == NeighborPathXml::Kind::Goto)
                std::cerr << " XML goto label=" << NeighborPathXml::utf8(xmlStep->label) << '\n';
            return false;
        }
    }
    if (left.instructions.size() != right.instructions.size()) {
        std::cerr << "CFG shape differs for " << NeighborPathXml::utf8(level) << "/" << actorName
                  << ": nodes " << left.instructions.size() << "/" << right.instructions.size() << '\n';
        const std::size_t leftStart = left.instructions.size() > 3 ? left.instructions.size() - 3 : 0;
        const std::size_t rightStart = right.instructions.size() > 3 ? right.instructions.size() - 3 : 0;
        for (std::size_t i = leftStart; i < left.instructions.size(); ++i)
            std::cerr << " JSON tail: " << NeighborPathXml::utf8(left.instructions[i]).substr(0, 200) << '\n';
        for (std::size_t i = rightStart; i < right.instructions.size(); ++i)
            std::cerr << " XML tail:  " << NeighborPathXml::utf8(right.instructions[i]).substr(0, 200) << '\n';
        return false;
    }
    return true;
}

bool hasEntry(const NeighborPathXml::Actor& actor, unsigned entry) {
    for (const auto& step : actor.steps)
        if (step.kind == NeighborPathXml::Kind::Label && step.entry == entry) return true;
    return false;
}

bool conditionalTransition(const NeighborPathXml::Actor& actor, const std::wstring& variable,
                           const std::wstring& equals, unsigned destination,
                           const std::wstring& checkpoint, const std::wstring& resume) {
    for (const auto& step : actor.steps) {
        if (step.kind != NeighborPathXml::Kind::Goto || step.ifVariable != variable || step.equals != equals) continue;
        auto label = actor.labels.find(step.label);
        if (label == actor.labels.end()) continue;
        const auto& target = actor.steps[label->second];
        if (target.kind == NeighborPathXml::Kind::Label && target.entry == destination &&
            step.checkpoint == checkpoint && step.resume == resume) return true;

        for (std::size_t i = label->second + 1; i < actor.steps.size(); ++i) {
            const auto& trampoline = actor.steps[i];
            if (trampoline.kind == NeighborPathXml::Kind::Label && trampoline.entry == ~0u) continue;
            if (trampoline.kind != NeighborPathXml::Kind::Goto || !trampoline.ifVariable.empty()) break;
            auto final = actor.labels.find(trampoline.label);
            if (final != actor.labels.end() && actor.steps[final->second].kind == NeighborPathXml::Kind::Label &&
                actor.steps[final->second].entry == destination && trampoline.checkpoint == checkpoint &&
                trampoline.resume == resume) return true;
            break;
        }
    }
    return false;
}

bool hasNative(const std::vector<NeighborPathXml::Step>& steps) {
    for (const auto& step : steps) {
        if (step.kind == NeighborPathXml::Kind::Native || hasNative(step.children)) return true;
    }
    return false;
}

bool testStockSchedules() {
    bool ok = true;
    std::set<std::wstring> levels;
    std::size_t count = 0;
    const unsigned reverseStarts[] = {3,2,12,7,24,11,25,15,7,19,20,10,5,9,0,0};
    for (const auto& stock : StockNeighborJson::defaults) {
        ++count;
        const std::wstring level = stock.level;
        ok &= expect(levels.insert(level).second, "stock JSON level is unique");

        NeighborPathXml::Config json;
        std::string error;
        const bool parsed = parseSchedule(stock.json, level, json, error);
        if (!parsed) std::cerr << "JSON stock " << NeighborPathXml::utf8(level) << ": " << error << '\n';
        ok &= expect(parsed, "stock JSON parses for its level");
        if (!parsed) continue;

        ok &= expect(json.level == level, "parsed JSON retains requested level");
        ok &= expect(json.actors[0].present && json.actors[1].present,
                     "stock JSON contains both neighbor actors");
        ok &= expect(!hasNative(json.actors[0].steps) && !hasNative(json.actors[1].steps),
                     "stock JSON contains no native steps");
        ok &= expect(count <= sizeof(reverseStarts)/sizeof(reverseStarts[0]) &&
                     initialEntry(json.actors[1]) == reverseStarts[count-1],
                     "neighbor2 JSON starts at its last independent activity or tutorial idle");

        const StockNeighborPaths::Default* old = nullptr;
        for (const auto& candidate : StockNeighborPaths::defaults) {
            if (level == candidate.level) { old = &candidate; break; }
        }
        ok &= expect(old != nullptr, "matching expanded XML template exists");
        if (!old) continue;

        NeighborPathXml::Config xml;
        const bool xmlParsed = NeighborPathXml::parse(old->xml, level, xml, error);
        if (!xmlParsed) std::cerr << "XML stock " << NeighborPathXml::utf8(level) << ": " << error << '\n';
        ok &= expect(xmlParsed, "expanded XML stock template still parses");
        if (xmlParsed) {
            const bool tutorialIdleStart = level == L"tutorial_2" || level == L"tutorial_3";
            if (tutorialIdleStart) {
                ok &= expect(initialEntry(json.actors[0]) == 0 && initialEntry(json.actors[1]) == 0,
                             "JSON tutorials start at native idle entry 0");
                ok &= expect(hasEntry(xml.actors[0], 0) && hasEntry(xml.actors[1], 0),
                             "legacy tutorial XML includes event entry 0");
            }
            ok &= expect(sameProgram(json.actors[0], xml.actors[0], level, "neighbor"),
                         "neighbor JSON and XML control flow match from entry 0");
            if (level == L"level_piano") {
                ok &= expect(conditionalTransition(json.actors[1], L"activity_origin", L"6", 1, L"$state", L"6") &&
                             conditionalTransition(xml.actors[1], L"activity_origin", L"6", 1, L"$state", L"6"),
                             "piano neighbor2 branch reaches entry 1 through equivalent XML/JSON transfers");
            }
        }
    }
    ok &= expect(count == 16, "exactly 16 stock JSON schedules");
    return ok;
}

bool testHumanReadableFeatures() {
    const std::string sample = R"JSON({
      "version": 1,
      "level": "level_piano",
      "actors": [{
        "actor": "neighbor",
        "paths": [{
          "name": "main",
          "steps": [
            {"if": {"test": "active", "object": "lir/sofa"},
             "then": [{"do": "wait", "time": 4}],
             "else": [{"do": "set", "variable": "seen", "value": 1}]},
            {"do": "visit", "object": "lir/sofa", "actions": ["sit", "sit_remo", "sit"]},
            {"do": "wait", "time": 12}
          ]
        }]
      }]
    })JSON";
    NeighborPathXml::Config config;
    std::string error;
    bool ok = parseSchedule(sample, L"level_piano", config, error);
    if (!ok) std::cerr << "Feature sample: " << error << '\n';
    ok &= expect(ok, "nested conditions and readable steps compile");
    if (!ok) return false;

    const auto& steps = config.actors[0].steps;
    bool multiActionVisit = false;
    bool conditionHasTestAndBranches = false;
    bool hasDelay = false;
    bool hasTest = false;
    for (const auto& step : steps) {
        if (step.kind == NeighborPathXml::Kind::Test) hasTest = true;
        if (step.kind == NeighborPathXml::Kind::Visit && step.container && step.children.size() == 3 &&
            step.children[0].action == L"sit" && step.children[1].action == L"sit_remo" &&
            step.children[2].action == L"sit") multiActionVisit = true;
        if (step.kind == NeighborPathXml::Kind::Goto && !step.ifVariable.empty()) conditionHasTestAndBranches = true;
        if (step.kind == NeighborPathXml::Kind::Wait && step.time == 12) hasDelay = true;
    }
    ok &= expect(multiActionVisit, "repeated visit actions remain in one editable visit");
    ok &= expect(conditionHasTestAndBranches && hasTest,
                 "nested if compiles into a test and conditional control flow");
    ok &= expect(hasDelay, "wait time remains in game ticks");

    const std::string boolValues = R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[{"do":"set","variable":"seen","value":true},{"do":"wait","time":2,"ifvar":"seen","equals":true},{"if":{"variable":"seen","equals":false},"then":[{"do":"complete"}],"else":[]}]}]}]})JSON";
    ok &= expect(parseSchedule(boolValues, L"test_level", config, error),
                 "boolean set values and conditions compile");
    bool boolSetNormalized = false;
    bool falseConditionNormalized = false, primitiveBoolean = false;
    for (const auto& step : config.actors[0].steps) {
        if (step.kind == NeighborPathXml::Kind::Wait && step.ifVariable == L"seen" && step.equals == L"1") primitiveBoolean = true;
        if (step.kind == NeighborPathXml::Kind::Set && step.variable == L"seen" && step.value == L"1")
            boolSetNormalized = true;
        if (step.kind == NeighborPathXml::Kind::Goto && step.equals == L"0")
            falseConditionNormalized = true;
    }
    ok &= expect(boolSetNormalized, "boolean true assignment normalizes to integer 1");
    ok &= expect(falseConditionNormalized, "boolean false condition normalizes to integer 0");
    ok &= expect(primitiveBoolean, "primitive equals true matches numeric boolean assignment");

    const std::string objectRoute = R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[{"do":"move","object":"lir/score"},{"do":"move","room":"anc","object":"anc/flower"}]}]}]})JSON";
    ok &= expect(parseSchedule(objectRoute, L"level_piano", config, error),
                 "object-targeted move does not require a manually chosen room");
    unsigned objectMoves = 0;
    for (const auto& step : config.actors[0].steps)
        if (step.kind == NeighborPathXml::Kind::Move && !step.object.empty()) ++objectMoves;
    ok &= expect(objectMoves == 2 && config.actors[0].expanded,
                 "old room-and-object move and new object-only move share the expanded runner");
    return ok;
}

bool testAlarmCompatibilityBoundaries() {
    bool ok=true;
    using K=NeighborPathXml::Kind;
    for(bool art:{false,true})for(const char* actor:{"neighbor","neighbor2"}) {
        const auto level=art?L"level_art":L"level_fitness";
        const std::string start=art?"20":"21",inspect=art?"21":"22",finish=art?"22":"23";
        const std::string room=art?"$stored_room":"$noise_target";
        const std::string route="{\"version\":1,\"actors\":[{\"actor\":\""+std::string(actor)+"\",\"paths\":["
            "{\"name\":\"alarm_start\",\"state\":"+start+",\"steps\":[{\"do\":\"activity\",\"name\":\"noise\"},"
            "{\"do\":\"walk\",\"room\":\""+room+"\"}],\"next\":{\"go\":\"inspect\",\"checkpoint\":\"$state\",\"resume\":"+start+"}},"
            "{\"name\":\"custom\",\"steps\":[],\"next\":{\"go\":\"inspect\",\"checkpoint\":\"$state\",\"resume\":"+start+"}},"
            "{\"name\":\"inspect\",\"state\":"+inspect+",\"steps\":[{\"do\":\"select_pet\",\"variable\":\"noise_pet\",\"room\":\""+room+"\"}],"
            "\"next\":{\"go\":\"finish\",\"checkpoint\":\"$state\",\"resume\":"+start+"}},"
            "{\"name\":\"finish\",\"state\":"+finish+",\"steps\":[],\"next\":null}]}]}";
        NeighborPathXml::Config config;std::string error;
        if(!expect(parseSchedule(route,level,config,error),"legacy alarm and adjacent custom path parse"))return false;
        ok &= expect(NeighborPathCompatibility::repairAlarmReturn(config)==2,
            "compatibility repairs only two native alarm transitions");
        const auto& program=config.actors[std::string(actor)=="neighbor2"?1:0];
        const auto custom=program.labels.at(L"custom");
        ok &= expect(program.steps[custom].boundary&&program.steps[custom].entry==~0u
            &&program.steps[custom+1].kind==K::Goto&&program.steps[custom+1].resume==std::wstring(start.begin(),start.end()),
            "unnumbered author path keeps its own resume value");
        ok &= expect(NeighborPathCompatibility::repairAlarmReturn(config)==0,
            "compatibility repair is idempotent and does not later rewrite custom path");
    }
    return ok;
}

bool testDefaultsAndValidation() {
    bool ok = true;
    NeighborPathXml::Config config;
    std::string error;
    const std::string omitted = R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[]}]}]})JSON";
    ok &= expect(parseSchedule(omitted, L"test_level", config, error) &&
                 config.actors[0].start == L"main" && config.actors[0].loop,
                 "start defaults to first path and loop defaults to true");
    ok &= expect(!config.actors[0].steps.empty() &&
                 config.actors[0].steps.back().kind == NeighborPathXml::Kind::Goto &&
                 config.actors[0].steps.back().label == L"main",
                 "omitted next loops back to the start");

    const std::string nonLoop = R"JSON({"version":1,"actors":[{"actor":"neighbor","loop":false,"paths":[{"name":"main","steps":[]}]}]})JSON";
    ok &= expect(parseSchedule(nonLoop, L"test_level", config, error) && !config.actors[0].loop &&
                 config.actors[0].steps.back().kind == NeighborPathXml::Kind::Complete,
                 "loop false completes at the final path");

    const std::string nextNull = R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[],"next":null}]}]})JSON";
    ok &= expect(parseSchedule(nextNull, L"test_level", config, error) &&
                 config.actors[0].steps.back().kind == NeighborPathXml::Kind::Complete,
                 "explicit null next completes the path");

    const std::vector<std::string> invalid = {
        R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[],"mystery":1}]}]})JSON",
        R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[],"next":"missing"}]}]})JSON",
        R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","state":-1,"steps":[]}]}]})JSON",
        R"JSON({"version":1,"actors":[{"actor":"neighbor","loop":"yes","paths":[{"name":"main","steps":[]}]}]})JSON",
        R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[{"do":"wait","time":"later"}]}]}]})JSON",
        R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[{"do":"move","object":"lir/score","position":"300/420"}]}]}]})JSON",
        R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[{"do":"move"}]}]}]})JSON",
        R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[{"do":"set","variable":"__json_user","value":1}]}]}]})JSON",
        R"JSON({"version":1,"actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[],"next":{"go":"main","checkpoint":"$__json_fake"}}]}]})JSON",
        R"JSON({"version":1,"level":"other_level","actors":[{"actor":"neighbor","paths":[{"name":"main","steps":[]}]}]})JSON"
    };
    for (const auto& bytes : invalid) {
        config.level = L"unchanged";
        std::string failure;
        const bool rejected = !parseSchedule(bytes, L"test_level", config, failure);
        ok &= expect(rejected, "invalid schema or reference is rejected");
        ok &= expect(config.level == L"unchanged", "schema failure leaves output config unchanged");
        ok &= expect(!failure.empty(), "schema failure reports a reason");
    }

    const std::string oldXml =
        "<neighbor_path version=\"1\" level=\"test_level\"><actor name=\"neighbor\">"
        "<native activity=\"legacy_activity\"/></actor></neighbor_path>";
    NeighborPathXml::Config xml;
    ok &= expect(NeighborPathXml::parse(oldXml, L"test_level", xml, error) &&
                 xml.actors[0].steps.size() == 1 &&
                 xml.actors[0].steps[0].kind == NeighborPathXml::Kind::Native,
                 "legacy version 1 XML native schedule still parses");
    return ok;
}

// Names and conditions borrowed from the Re:Neighbour language must compile to
// exactly the same engine steps as the long-hand JSON they abbreviate.
bool testReNeighbourIdeas() {
    const auto compileOne = [](const std::string& steps, NeighborPathXml::Config& config, std::string& error,
                               const std::string& extra = "") {
        const std::string json = std::string("{\"version\":1,\"level\":\"level_piano\",\"actors\":[{\"actor\":\"neighbor\"") +
            extra + ",\"paths\":[{\"name\":\"main\",\"steps\":[" + steps + "]}]}]}";
        return parseSchedule(json, L"level_piano", config, error);
    };
    const auto same = [&](const std::string& shortSteps, const std::string& longSteps, const char* label) {
        NeighborPathXml::Config a, b;
        std::string errorA, errorB;
        bool ok = compileOne(shortSteps, a, errorA) && compileOne(longSteps, b, errorB);
        if (!ok) std::cerr << label << ": " << errorA << " / " << errorB << '\n';
        ok &= expect(ok, label);
        if (!ok) return false;
        const auto& left = a.actors[0].steps;
        const auto& right = b.actors[0].steps;
        bool equal = left.size() == right.size();
        for (size_t i = 0; equal && i < left.size(); ++i) equal = field(left[i]) == field(right[i]);
        return expect(equal, label);
    };
    bool ok = true;
    ok &= same(R"({"do":"act","object":"lir/sofa","anim":"sit","interruptible":true})",
               R"({"do":"use","object":"lir/sofa","action":"sit","option":true})", "act is use with an interruptible option");
    ok &= same(R"({"do":"walk_to","object":"kit/fridge"},{"do":"step_to","object":"kit/x"},{"do":"walk_to_room","room":"lir"})",
               R"({"do":"approach","object":"kit/fridge"},{"do":"approach","object":"kit/x","enter":false},{"do":"walk","room":"lir"})",
               "walk_to, step_to and walk_to_room");
    ok &= same(R"({"do":"sit_in","object":"lir/sofa","trick_variant":"lir/sofa_fartbag"},{"do":"get_up","object":"lir/sofa"})",
               R"({"do":"enter","object":"lir/sofa","alternative":"lir/sofa_fartbag"},{"do":"leave","object":"lir/sofa"})", "sit_in and get_up");
    ok &= same(R"({"do":"prank_begins"},{"do":"trick","object":"kit/x","shout_dir":2,"flags":3},{"do":"think","name":"sofa"})",
               R"({"do":"event","type":"prank-start"},{"do":"react","object":"kit/x","anger":2,"mode":3},{"do":"activity","name":"sofa"})",
               "prank_begins, trick and think");
    ok &= same(R"({"do":"walk_style","style":"run"},{"do":"walk_style","style":"sneak"},{"do":"walk_style","style":"run_to_toilet"})",
               R"({"do":"speed","value":"run"},{"do":"speed","value":1},{"do":"speed","value":"sick"})", "walk_style names");
    ok &= same(R"({"do":"replace_object","from":"a","to":"b"},{"do":"remove_object","object":"c"},{"do":"add_object","object":"d","room":"kit"},{"do":"set_object_anim","object":"e","anim":"empty"})",
               R"({"do":"replace","from":"a","to":"b"},{"do":"remove","object":"c"},{"do":"place","object":"d","room":"kit"},{"do":"object_state","object":"e","value":"empty"})",
               "object helpers");
    // The long-hand condition and the short one compile to the same tests.
    {
        NeighborPathXml::Config shortForm, longForm;
        std::string errorA, errorB;
        const bool compiled = compileOne(R"({"if":{"exists":"kit/binoculars"},"then":[{"do":"wait","time":1}],"else":[{"do":"wait","time":2}]})", shortForm, errorA) &&
            compileOne(R"({"if":{"test":"active","object":"kit/binoculars"},"then":[{"do":"wait","time":1}],"else":[{"do":"wait","time":2}]})", longForm, errorB);
        ok &= expect(compiled, "short exists condition compiles");
        if (compiled) {
            const auto count = [](const NeighborPathXml::Config& config, NeighborPathXml::Kind kind, const wchar_t* type) {
                size_t n = 0;
                for (const auto& step : config.actors[0].steps) n += step.kind == kind && (!type || step.type == type);
                return n;
            };
            ok &= expect(count(shortForm, NeighborPathXml::Kind::Test, L"active") == 1 &&
                         count(longForm, NeighborPathXml::Kind::Test, L"active") == 1, "exists is the active-object test");
        }
    }
    const auto expectFails = [&](const std::string& steps, const char* part, const char* label) {
        NeighborPathXml::Config config;
        std::string error;
        const bool parsed = compileOne(steps, config, error);
        ok &= expect(!parsed && error.find(part) != std::string::npos, label);
        if (parsed || error.find(part) == std::string::npos) std::cerr << "  got: " << error << '\n';
    };
    expectFails(R"({"do":"act","object":"a","anim":"b","action":"c"})", "given twice", "an alias and its target cannot both be given");
    expectFails(R"({"if":{"not":{"exists":"a"},"extra":1},"then":[]})", "unknown field", "not takes no extra fields");
    expectFails(R"({"if":{"all":[]},"then":[]})", "nonempty", "all needs conditions");
    expectFails(R"({"if":{"object_is":"a"},"then":[]})", "alternative", "object_is needs its alternative");
    expectFails(R"({"match":"x","cases":[]})", "nonempty", "match needs cases");
    return ok;
}

} // namespace

int main() {
    bool ok = true;
    ok &= testReNeighbourIdeas();
    ok &= testStockSchedules();
    ok &= testHumanReadableFeatures();
    ok &= testAlarmCompatibilityBoundaries();
    ok &= testDefaultsAndValidation();
    std::cout << (ok ? "PASS" : "FAIL") << ": " << checks << " assertions\n";
    return ok ? 0 : 1;
}

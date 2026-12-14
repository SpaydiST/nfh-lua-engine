"""Check reversed activity journeys and preserved native action bodies."""
import json
from pathlib import Path

import generate_json_paths as generator

HERE = Path(__file__).resolve().parent
checks = 0


def check(condition, message):
    global checks
    checks += 1
    assert condition, message


def payload(steps):
    """All work instructions in branch order, excluding control-only changes."""
    result = []
    for step in steps:
        if "if" in step:
            result.extend(payload(step.get("then", [])))
            result.extend(payload(step.get("else", [])))
        elif "do" in step:
            if step["do"] == "set" and step.get("variable") == "activity_origin":
                continue
            if step["do"] == "inventory" and step.get("object") == generator.BATH_CANDY_MARKER:
                continue
            result.append(step)
    return result


class Journey:
    """Control-flow model; child jobs are atomic and native tests are supplied."""
    def __init__(self, actor, variables=None, tests=None, inventory=None):
        self.paths = {path["name"]: path for path in actor["paths"]}
        self.entries = {path["state"]: path["name"] for path in actor["paths"]}
        self.current = actor["start"]
        self.variables = dict(variables or {})
        self.tests = dict(tests or {})
        self.inventory = dict(inventory or {})

    def condition(self, condition):
        if "test" in condition:
            key = (condition["test"], condition.get("object", ""))
            actual = self.inventory.get(key[1], self.tests.get(key, 0)) if key[0] == "inventory" else self.tests.get(key, 0)
        else:
            actual = self.variables.get(condition["variable"], 0)
        expected = condition.get("equals", 1)
        operation = condition.get("compare", "eq")
        return {"eq": lambda: actual == expected, "ne": lambda: actual != expected,
                "lt": lambda: actual < expected, "le": lambda: actual <= expected,
                "gt": lambda: actual > expected, "ge": lambda: actual >= expected}[operation]()

    def steps(self, steps):
        for step in steps:
            if "go" in step:
                return step["go"]
            if "if" in step:
                target = self.steps(step.get("then" if self.condition(step["if"]) else "else", []))
                if target is not None:
                    return target
            if step.get("do") == "set":
                self.variables[step["variable"]] = step["value"]
            if step.get("do") == "add":
                variable = step["variable"]
                self.variables[variable] = self.variables.get(variable, 0) + step["value"]
            if step.get("do") == "inventory":
                item = step["object"]
                self.inventory[item] = max(0, self.inventory.get(item, 0) + step["value"])
        return None

    def run(self, count, start=None):
        if start is not None:
            self.current = self.entries[start]
        trace = []
        for _ in range(count):
            path = self.paths[self.current]
            trace.append(path["state"])
            self.current = self.steps(path["steps"]) or path["next"]["go"]
        return trace


def main():
    graphs = json.loads((HERE / "stock-paths.json").read_text(encoding="utf-8"))
    names = json.loads((HERE / "path-names.json").read_text(encoding="utf-8"))
    original_graphs = json.dumps(graphs, sort_keys=True)
    original_names = json.dumps(names, sort_keys=True)
    outputs = dict(generator.generate(graphs, names))
    actors = {}
    for level, body in outputs.items():
        first, second = json.loads(body)["actors"]
        actors[level] = second
        first_paths = {path["state"]: path for path in first["paths"]}
        second_paths = {path["state"]: path for path in second["paths"]}
        check(second["paths"][0]["name"] == second["start"], level + ": readable paths begin with the selected start")
        check(len(first_paths) == len(second_paths), level + ": all native event entries retained")
        check(len({path["name"] for path in second["paths"]}) == len(second_paths), level + ": unique names")
        for entry, path in first_paths.items():
            expected = payload(path["steps"])
            if level in ("tutorial_2", "tutorial_3"):
                substitutions = {"lir/sign1": "kit/sign2", "kit/sign2": "lir/sign1", "sign1": "sign2", "sign2": "sign1"}
                def swap(value):
                    if isinstance(value, dict):
                        return {key: swap(child) for key, child in value.items()}
                    if isinstance(value, list):
                        return [swap(child) for child in value]
                    return substitutions.get(value, value) if isinstance(value, str) else value
                expected = swap(expected)
            check(payload(second_paths[entry]["steps"]) == expected,
                  f"{level}/{entry}: actions, approach, child jobs, timers and effects preserved")
    check(json.dumps(graphs, sort_keys=True) == original_graphs, "normal source graphs were not modified")
    check(json.dumps(names, sort_keys=True) == original_names, "normal source names were not modified")

    bath = actors["level_bath"]
    bath_order = [path["state"] for path in bath["paths"]]
    check([entry for entry in bath_order if entry in (7, 5, 3, 1)] == [7, 5, 3, 1],
          "bath JSON lists bath, milk, candy, album in the reversed reading order")
    check(Journey(bath).run(13) == [7, 14, 15, 5, 6, 3, 4, 1, 2, 7, 14, 15, 5],
          "bath shower -> pudding -> candy -> book reverse cycle")
    check(Journey(bath, tests={("active", "toi/tub_empty"): 1}).run(10)
          == [7, 8, 5, 6, 3, 4, 1, 2, 7, 8], "empty tub branch rejoins pudding")
    for recovery in (18, 20):
        for origin, expected in ((1, 1), (0, 5)):
            journey = Journey(bath, inventory={generator.BATH_CANDY_MARKER: origin})
            journey.variables.clear()  # Native actor inventory survives rebind.
            check(journey.run(2, recovery) == [recovery, expected], "toilet returns to the correct activity")
            check(journey.inventory[generator.BATH_CANDY_MARKER] == origin, "recovery replay retains the native marker")
            journey.run(1)
            check(journey.inventory[generator.BATH_CANDY_MARKER] == 0, "marker is consumed after approaching the next activity")
    stuffed = Journey(bath, tests={("variant", "toi/toilet"): 1}, inventory={generator.BATH_CANDY_MARKER: 1})
    check(stuffed.run(3, 18) == [18, 20, 1], "stuffed toilet retains candy continuation until recovery")
    candy = Journey(bath)
    candy.run(1, 3);candy.run(1, 3)
    check(candy.inventory[generator.BATH_CANDY_MARKER] == 1, "replayed candy entry does not accumulate markers")

    laundry = actors["level_laundry"]
    check(Journey(laundry).run(18) == [11, 12, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 13, 14, 15, 16, 11, 12],
          "fish precede the complete take/wash/dry/hang/take/iron chain")
    check(Journey(laundry, tests={("active", "bed/ironingboard"): 1}).run(16)
          == [11, 12, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 13, 14, 11, 12],
          "no clothes on board skips ironing and rejoins fish")

    suntan = actors["level_suntan"]
    check(Journey(suntan, tests={("world-mode", ""): -1, ("active", "bal/ewer"): 1}).run(18)
          == [9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 3, 4, 5, 1, 2, 7, 8, 9],
          "chair/watering -> coffee -> toothbrush reverse cycle retains ewer preparation")
    for coffee_variant in (0, 1):
        for ewer_active in (0, 1):
            journey = Journey(suntan, tests={("variant", "kit/coffeebox"): coffee_variant,
                                           ("active", "bal/ewer"): ewer_active})
            check(journey.run(2, 5) == [5, 1], "all coffee variants return to toothbrush")
    poisoned = Journey(suntan, {"ewer_poisoned": 1})
    check(poisoned.run(2, 16) == [16, 3], "poisoned flower still takes the native recovery")
    check(Journey(suntan, {"ewer_poisoned": 1}).run(7, 16) == [16, 3, 4, 5, 1, 2, 9], "absent ewer is not placed after coffee and teeth")
    for ewer in ("bal/ewer", "bal/ewer_poisoned"):
        check(Journey(suntan, tests={("active", ewer): 1}).run(2, 2) == [2, 7], "either ewer variant can be prepared after teeth")

    pig = Journey(actors["level_pig"])
    check(pig.run(11) == [24, 25, 26, 27, 28, 29, 1, 3, 4, 5, 6],
          "pig starts cookie/parrot, then safely enters the sleep/key/bottle chain without a key")
    keyed_pig = Journey(actors["level_pig"], tests={("inventory", "pigkey"): 1})
    check(keyed_pig.run(10) == [24, 25, 26, 27, 28, 29, 1, 2, 3, 4], "pig preserves optional key return")

    tutorial2 = actors["tutorial_2"]
    journey = Journey(tutorial2)
    check(journey.run(3) == [0, 0, 0], "tutorial stays idle until a native event")
    trace = journey.run(101, 2)
    check(trace[:3] == [2, 3, 3] and trace[-3:] == [4, 5, 2], "tutorial preserves sign wait and looping event entries")
    tutorial3 = Journey(actors["tutorial_3"])
    check(tutorial3.run(3, 5) == [5, 6, 1], "tutorial3 target notification and first halt preserved")
    check(tutorial3.run(3, 7) == [7, 8, 8], "tutorial3 second event entry and halt preserved")
    print(f"PASS {checks} JSON generation checks; 16 levels, reversed journeys and preserved action bodies")


if __name__ == "__main__":
    main()

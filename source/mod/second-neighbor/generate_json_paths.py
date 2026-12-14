"""Generate semantic JSON views of the expanded stock schedules.

Reads the same graphs and routing tables as the legacy XML generator.
"""
from pathlib import Path
import argparse
import copy
import json
import re
import sys

HERE = Path(__file__).resolve().parent
SOURCE = HERE
sys.path.insert(0, str(SOURCE))
import generate_paths as legacy  # noqa: E402

ROUTE_NAMES = [
    "peep", "sofa", "piano", "bath", "pig", "laundry", "hunter", "fitness",
    "pie", "barbecue", "diy", "art", "mail", "suntan", "tutorial2", "tutorial3",
]
TEST_TYPES = {
    "object_active": "active", "object_variant": "variant",
    "object_state": "object-state", "has_action": "action",
    "at_object": "at-object", "behavior_active": "behavior-active",
    "motion_class": "motion-class", "inventory": "inventory",
    "used_object": "used-object", "object_has_jobs": "has-jobs",
    "world_mode": "world-mode",
}

# Reverse complete activities, never the actions which carry an item or a
# cached prank flag to their next use. Two-activity loops need only a new start.
# Tutorials keep their event-driven idle start; their sign targets are swapped.
REVERSE_STARTS = {
    "level_peep": 3, "level_sofa": 2, "level_piano": 12, "level_bath": 7,
    "level_pig": 24, "level_laundry": 11, "level_hunter": 25,
    "level_fitness": 15, "level_pie": 7, "level_barbecue": 19,
    "level_DIY": 20, "level_art": 10, "level_mail": 5, "level_suntan": 9,
    "tutorial_2": 0, "tutorial_3": 0,
}
JSON_REVERSE_REDIRECTS = {
    "level_bath": [(2, 3, 7), (4, 5, 1), (6, 7, 3), (8, 1, 5), (15, 1, 5)],
    # Keep wash/dry/hang/take/iron together; feed the fish before that chain.
    "level_laundry": [(12, 13, 1), (10, 11, 13), (14, 1, 11), (16, 1, 11)],
    "level_art": [(11, 15, 7)],  # Broken statue also returns to the wheel.
    # Sunbath + take/water/return ewer -> coffee -> teeth -> sunbath.
    "level_suntan": [(5, 7, 1), (5, 9, 1)],
}
BATH_CANDY_MARKER = "neighbor2_bath_candy_pending"

# Keep each activity's approach/action blocks together in reading order.
# Conditional recovery/event paths follow the main activities; native state
# numbers and every explicit transition stay unchanged.
REVERSE_PATH_ORDER = {
    "level_peep": [3, 4, 5, 6, 7, 8, 1, 2, 0, 9],
    "level_sofa": [2, 3, 4, 5, 8, 9, 6, 1, 7, 10, 11, 12, 13, 14, 0, 16],
    "level_piano": [12, 13, 6, 7, 1, 2, 3, 4, 5, 8, 9, 10, 11, 14, 15, 16, 17, 18, 19, 20, 0, 21],
    "level_bath": [7, 8, 14, 15, 5, 6, 3, 4, 1, 2, 16, 17, 18, 20, 0, 21],
    "level_pig": [24, 25, 26, 27, 28, 29, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
                  15, 16, 17, 18, 19, 20, 21, 22, 23, 0, 30, 31, 32, 14, 33],
    "level_laundry": [11, 12, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 13, 14, 15, 16, 0, 17, 18, 19, 20, 21, 22, 23, 24],
    "level_hunter": [25, 26, 21, 22, 23, 24, 19, 20, 9, 10, 11, 12, 13, 14, 15, 16,
                     17, 18, 1, 2, 3, 4, 5, 6, 7, 8, 0, 27, 28, 29, 30],
    "level_fitness": [15, 16, 17, 18, 9, 10, 13, 14, 11, 12, 19, 20, 1, 2, 3, 4, 5, 6, 7, 8, 0, 21, 22, 23, 24],
    "level_pie": [7, 8, 9, 10, 11, 12, 1, 2, 3, 4, 5, 6, 0, 13],
    "level_barbecue": [19, 20, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 0, 18, 21, 22, 23, 24],
    "level_DIY": [20, 21, 18, 19, 11, 12, 13, 14, 15, 16, 17, 7, 8, 9, 10, 1, 2, 3, 4, 5, 6, 0, 22, 23, 24, 25],
    "level_art": [10, 11, 12, 13, 7, 8, 9, 1, 2, 3, 4, 5, 6, 15, 16, 17, 18, 19, 0, 20, 21, 22, 14, 23, 24],
    "level_mail": [5, 6, 7, 8, 1, 2, 3, 4, 0, 9],
    "level_suntan": [9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 3, 4, 5, 1, 2, 7, 8, 6, 0, 19, 20, 21, 22],
    "tutorial_2": [0, 2, 3, 4, 5],
    "tutorial_3": [0, 2, 3, 4, 5, 6, 1, 7, 8],
}


def reverse_graph(level, graph, names):
    """Adapt only the second actor's event continuations and tutorial targets."""
    graph, names = copy.deepcopy(graph), dict(names)
    states = {state["entry"]: state for state in graph["states"]}
    if level == "level_bath":
        # Candy and shower sickness share toilet recovery. Remember which
        # activity should follow it in the actor's native inventory. The bit
        # survives interpreter resets and interrupted repair on the live actor.
        # No object/gfx is attached to it. Inventory deltas are idempotent here.
        test = {"kind": "inventory", "object": BATH_CANDY_MARKER, "actor": "self"}
        item = {"kind": "inventory", "actor": "self", "object": BATH_CANDY_MARKER}
        states[3]["commands"].insert(0, {
            "kind": "if", "test": {**test, "value": 0, "op": "eq"},
            "then": [{**item, "value": 1}], "else": [],
        })
        # Consume only after the next activity's Approach has committed. A
        # cancelled repair may replay toilet entry 18/20 before that point.
        for entry in (2, 6, 7):
            states[entry]["commands"].insert(0, {**item, "value": -1000000})
        branch = {
            "kind": "if",
            "test": test,
            "then": [{"kind": "goto", "label": "s1", "checkpoint": "$state"}],
            "else": [{"kind": "goto", "label": "s5", "checkpoint": "$state"}],
        }
        states[18]["commands"][0]["else"] = [copy.deepcopy(branch)]
        states[20]["commands"].append(copy.deepcopy(branch))
    if level == "level_suntan":
        # Coffee now leads to teeth. Test the ewer again afterwards: poison
        # or the other actor may have removed either variant in the meantime.
        def go(entry):
            return {"kind": "goto", "label": "s" + str(entry),
                    "checkpoint": states[2].get("next_checkpoint"),
                    "resume": states[2].get("next_resume")}
        states[2]["commands"].append({
            "kind": "if", "test": {"kind": "object_active", "object": "bal/ewer"},
            "then": [go(7)], "else": [{
                "kind": "if", "test": {"kind": "object_active", "object": "bal/ewer_poisoned"},
                "then": [go(7)], "else": [go(9)],
            }],
        })
        states[2]["next"] = "s9"
    if level in ("tutorial_2", "tutorial_3"):
        replacements = {
            "lir/sign1": "kit/sign2", "kit/sign2": "lir/sign1",
            "sign1": "sign2", "sign2": "sign1",
        }
        def swap(value):
            if isinstance(value, dict):
                return {key: swap(child) for key, child in value.items()}
            if isinstance(value, list):
                return [swap(child) for child in value]
            return replacements.get(value, value) if isinstance(value, str) else value
        graph = swap(graph)
        names = {
            key: value.replace("first", "@FIRST@").replace("second", "first").replace("@FIRST@", "second")
            for key, value in names.items()
        }
    return graph, names


def routing_tables():
    """Read the same visit and reverse-routing tables as generate_paths.py."""
    routing = (SOURCE / "RoutineRouting.h").read_text(encoding="utf-8")
    redirects = {}
    visits = {}
    for match in re.finditer(r"VisitRedirect (\w+)Reverse\[\]=\{(.*?)\n\};", routing, re.S):
        rows = []
        for row in re.findall(r"\{([0-9, ]+)\}", match[2]):
            values = [int(value) for value in row.split(",")]
            rows.append(values + [None] * (4 - len(values)))
        redirects[match[1]] = rows
    for name in ROUTE_NAMES:
        match = re.search(r"VisitEntry " + name + r"Visits\[\]=\{(.*?)\n\};", routing, re.S)
        visits[name] = {int(value) for value in re.findall(r"\{(\d+),", match[1])} if match else set()
    return redirects, visits


class JsonWriter:
    def __init__(self, graph, names, redirects, visits, second, start=None):
        self.graph = graph
        self.names = names
        self.redirects = redirects
        self.visits = visits
        self.second = second
        self.start = start
        self.state = None
        self.entries = {state["id"]: state["entry"] for state in graph["states"]}
        self.id_by_entry = {state["entry"]: state["id"] for state in graph["states"]}

    def path_name(self, state_id):
        if state_id == "$resume_state":
            return state_id
        try:
            return self.names[state_id]
        except KeyError as exc:
            raise ValueError("Missing semantic name for " + str(state_id)) from exc

    @staticmethod
    def attrs_without_none(value):
        return {key: item for key, item in value.items() if item is not None}

    def condition(self, test):
        kind = test["kind"]
        if kind == "var":
            condition = {
                "variable": test["var"],
                "equals": test["value"],
                "compare": test.get("op", "eq"),
            }
            # The old Writer emits a native test immediately before this
            # comparison. Keep that side effect explicit in the JSON condition.
            if test["var"] == "used_object":
                condition["test"] = "used-object"
            return condition

        if kind not in TEST_TYPES:
            raise ValueError("Unmapped test: " + str(test))
        state_value = test.get("state", test.get("test_value", test.get("value") if kind == "object_state" else None))
        native = self.attrs_without_none({
            "test": TEST_TYPES[kind],
            "object": test.get("object", test.get("normal")),
            "alternative": test.get("alternative"),
            "action": test.get("action"),
            "value": state_value,
            "actor": test.get("actor"),
        })
        default = 0 if kind == "inventory" else 1
        expected = test.get("result", 1) if kind == "object_state" else test.get("value", test.get("count", default))
        native["equals"] = expected
        native["compare"] = test.get("op", "gt" if kind == "inventory" else "eq")
        return native

    def transition(self, target, checkpoint=None, resume=None):
        dest = self.entries.get(target)
        if "resume_state" not in self.graph.get("variables", {}):
            resume = None
        transition = self.attrs_without_none({
            "go": self.path_name(target),
            "checkpoint": checkpoint,
            "resume": resume,
        })
        if self.second:
            for source, normal, reverse, origin in self.redirects:
                if self.state == source and dest == normal:
                    reversed_transition = dict(transition)
                    if checkpoint is not None and str(checkpoint) == str(normal):
                        reversed_transition["checkpoint"] = reverse
                    reversed_transition["go"] = self.path_name("s" + str(reverse))
                    condition = {"variable": "activity_origin", "equals": origin, "compare": "eq"}
                    if origin is None:
                        return reversed_transition, None
                    return transition, {"if": condition, "then": [reversed_transition]}
        return transition, None

    def goto_steps(self, target, checkpoint=None, resume=None):
        normal, redirected = self.transition(target, checkpoint, resume)
        result = []
        if redirected is not None:
            result.append(redirected)
        result.append(normal)
        return result

    def command(self, original):
        cmd = copy.deepcopy(original)
        kind = cmd.pop("kind")
        if kind == "if":
            return [{
                "if": self.condition(cmd["test"]),
                "then": self.commands(cmd.get("then", [])),
                "else": self.commands(cmd.get("else", [])),
            }]
        if kind == "goto":
            return self.goto_steps(cmd["label"], cmd.get("checkpoint"), cmd.get("resume"))
        if kind == "unresolved":
            raise ValueError("Unresolved command: " + str(cmd))

        for key in ("evidence", "note", "function", "args"):
            cmd.pop(key, None)
        if kind != "event":
            cmd.pop("source", None)
        if "var" in cmd:
            cmd["variable"] = cmd.pop("var")
        if kind == "test":
            cmd["type"] = cmd.pop("test")
        if kind == "recover":
            raise ValueError("Recovery must be expanded to editable actions before generation")

        if kind in ("react", "sequence", "approach") and "child" in cmd:
            children = cmd.pop("child")
            cmd["steps"] = self.commands(children)

        allowed = {
            "approach", "use", "leave", "enter", "replace", "remove", "place", "set", "add",
            "select", "activity", "speed", "event", "wait", "move", "walk", "object_state",
            "select_pet", "test", "align", "complete", "inventory", "react", "sequence", "transfer",
        }
        if kind not in allowed:
            raise ValueError("Unmapped command: " + kind)
        result = {"do": kind}
        result.update(cmd)
        if kind == "use":
            action = result.pop("action", None)
            result["actions"] = action if isinstance(action, list) else [action]
        return [self.attrs_without_none(result)]

    @staticmethod
    def merge_uses(steps):
        merged = []
        for step in steps:
            if merged and step.get("do") == "use" and merged[-1].get("do") == "use":
                previous_attrs = {key: value for key, value in merged[-1].items() if key != "actions"}
                current_attrs = {key: value for key, value in step.items() if key != "actions"}
                if previous_attrs == current_attrs:
                    merged[-1]["actions"].extend(step["actions"])
                    continue
            merged.append(step)
        return merged

    def commands(self, commands):
        steps = []
        for command in commands:
            steps.extend(self.command(command))
        return self.merge_uses(steps)

    def path(self, state):
        self.state = state["entry"]
        steps = []
        if state["entry"] in self.visits:
            steps.append({"do": "set", "variable": "activity_origin", "value": state["entry"]})
        steps.extend(self.commands(state["commands"]))
        target = state.get("next") or state["id"]
        next_transition, redirected = self.transition(target, state.get("next_checkpoint"), state.get("next_resume"))
        if redirected is not None:
            steps.append(redirected)
        result = {
            "name": self.path_name(state["id"]),
            "state": state["entry"],
            "steps": self.merge_uses(steps),
            "next": next_transition,
        }
        return result

    def actor(self, name):
        return {
            "actor": name,
            "start": self.path_name(self.id_by_entry[self.start] if self.start is not None
                                    else self.id_by_entry.get(0, self.graph["start"])),
            "loop": True,
            "paths": [self.path(state) for state in self.graph["states"]],
        }


def generate(graphs, path_names):
    redirects_by_route, visits_by_route = routing_tables()
    outputs = []
    for route, level in enumerate(legacy.LEVELS):
        graph = graphs[level]
        names = path_names[level]
        expected_ids = {state["id"] for state in graph["states"]}
        if expected_ids != set(names):
            raise ValueError(f"{level}: path name map mismatch; missing={sorted(expected_ids-set(names))}, extra={sorted(set(names)-expected_ids)}")
        if len(set(names.values())) != len(names):
            raise ValueError(level + ": semantic path names must be unique")
        route = ROUTE_NAMES[route]
        reverse, reverse_names = reverse_graph(level, graph, names)
        redirects = redirects_by_route.get(route, []) + [
            [source, normal, target, None]
            for source, normal, target in JSON_REVERSE_REDIRECTS.get(level, [])
        ]
        actors = [
            JsonWriter(graph, names, [], visits_by_route[route], False).actor("neighbor"),
            JsonWriter(reverse, reverse_names, redirects, visits_by_route[route], True,
                       REVERSE_STARTS[level]).actor("neighbor2"),
        ]
        order = REVERSE_PATH_ORDER[level]
        paths = {path["state"]: path for path in actors[1]["paths"]}
        if len(order) != len(paths) or set(order) != set(paths):
            raise ValueError(level + ": reverse reading order must include every state exactly once")
        actors[1]["paths"] = [paths[entry] for entry in order]
        document = {"version": 1, "level": level, "actors": actors}
        validate_document(document)
        outputs.append((level, json.dumps(document, ensure_ascii=False, indent=2) + "\n"))
    return outputs


def validate_document(document):
    if document["version"] != 1 or len(document["actors"]) != 2:
        raise ValueError("Invalid generated document envelope")
    for actor in document["actors"]:
        paths = actor["paths"]
        names = {path["name"] for path in paths}
        if actor["start"] not in names:
            raise ValueError(actor["actor"] + ": missing start path")
        def validate_targets(value):
            if isinstance(value, dict):
                target = value.get("go")
                if target is not None and target not in names and target != "$resume_state":
                    raise ValueError(actor["actor"] + ": unknown path target " + str(target))
                for child in value.values():
                    validate_targets(child)
            elif isinstance(value, list):
                for child in value:
                    validate_targets(child)
        for path in paths:
            if re.fullmatch(r"s\d+|branch_\d+|branch_end_\d+", path["name"]):
                raise ValueError("Native/generated label leaked as path name: " + path["name"])
            if path["next"]["go"] not in names and path["next"]["go"] != "$resume_state":
                raise ValueError(actor["actor"] + ": unknown next path " + path["next"]["go"])
            validate_targets(path["steps"])


def cpp_header(outputs):
    result = (
        "#pragma once\n"
        "// Generated by generate_json_paths.py from stock-paths.json.\n"
        "namespace StockNeighborJson {\n"
        "struct Default { const wchar_t* level; const char* json; };\n"
        "static constexpr Default defaults[]={\n"
    )
    for level, body in outputs:
        chunks = [body[index:index + 7000] for index in range(0, len(body), 7000)]
        if any(")PATHJSON\"" in chunk for chunk in chunks):
            raise ValueError("JSON contains C++ raw-string terminator")
        result += f'    {{L"{level}",\n'
        result += "\n".join('        R"PATHJSON(' + chunk + ')PATHJSON"' for chunk in chunks)
        result += "},\n"
    result += "};\n}\n"
    return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--export", type=Path)
    args = parser.parse_args()
    graphs = json.loads((SOURCE / "stock-paths.json").read_text(encoding="utf-8"))
    path_names = json.loads((HERE / "path-names.json").read_text(encoding="utf-8"))
    if set(graphs) != set(legacy.LEVELS):
        raise ValueError("Stock graph levels differ from legacy generator")
    outputs = generate(graphs, path_names)
    result = cpp_header(outputs)
    target = HERE / "StockNeighborJson.h"
    if args.check:
        if target.read_text(encoding="utf-8") != result:
            raise SystemExit("Generated JSON header is stale")
    else:
        target.write_text(result, encoding="utf-8", newline="\n")
    if args.export:
        for level, body in outputs:
            folder = args.export / level
            folder.mkdir(parents=True, exist_ok=True)
            (folder / "neighbor_path.json").write_text(body, encoding="utf-8", newline="\n")
    raw_size = sum(len(body.encode("utf-8")) for _, body in outputs)
    path_count = sum(len(json.loads(body)["actors"][0]["paths"]) for _, body in outputs)
    print(f"PASS {len(outputs)} levels, {len(outputs) * 2} actors, {path_count} paths per actor aggregate / {path_count * 2} total, {raw_size:,} JSON bytes, {target.stat().st_size:,} header bytes, zero native/branch labels")


if __name__ == "__main__":
    main()

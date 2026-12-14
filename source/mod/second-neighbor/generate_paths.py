"""Generate the embedded, fully editable stock schedules. No game is executed."""
from pathlib import Path
from xml.sax.saxutils import quoteattr
import argparse
import copy
import json
import re

HERE = Path(__file__).resolve().parent
LEVELS = ["level_peep", "level_sofa", "level_piano", "level_bath", "level_pig", "level_laundry", "level_hunter", "level_fitness", "level_pie", "level_barbecue", "level_DIY", "level_art", "level_mail", "level_suntan", "tutorial_2", "tutorial_3"]
NATIVE_SIZES = [0x20,0x28,0x24,0x1c,0x28,0x28,0x24,0x28,0x1c,0x28,0x28,0x28,0x20,0x24,0x1c,0x1c]

class Writer:
    def __init__(self, graph, redirects, visits, second):
        self.graph, self.redirects, self.visits, self.second = graph, redirects, visits, second
        self.lines, self.serial, self.state = [], 0, None
        self.entries = {s["id"]: s["entry"] for s in graph["states"]}
    def emit(self, tag, **attrs):
        attrs = {k: v for k, v in attrs.items() if v is not None}
        def value(v): return str(v).lower() if isinstance(v, bool) else str(v)
        self.lines.append("    <" + tag + "".join(" " + k + "=" + quoteattr(value(v)) for k, v in attrs.items()) + "/>" )
    def goto(self, target, checkpoint=None, resume=None):
        dest = self.entries.get(target)
        if "resume_state" not in self.graph.get("variables",{}):resume=None
        transition = dict(checkpoint=checkpoint,resume=resume)
        if self.second:
            for src, normal, reverse, origin in self.redirects:
                if self.state == src and dest == normal:
                    attrs = {"ifvar": "activity_origin", "equals": origin} if origin is not None else {}
                    reversed_transition=dict(transition)
                    if checkpoint is not None and str(checkpoint)==str(normal):reversed_transition["checkpoint"]=reverse
                    self.emit("goto", label="s" + str(reverse), **reversed_transition, **attrs)
                    if origin is None: return
        self.emit("goto", label=target, **transition)
    def condition(self, test):
        kind = test["kind"]
        if kind == "var":
            if test["var"] == "used_object": self.emit("test", type="used-object", variable="used_object")
            return dict(ifvar=test["var"], equals=test["value"], compare=test.get("op", "eq"))
        self.serial += 1
        variable = "condition_" + str(self.serial)
        types = {"object_active": "active", "object_variant": "variant", "object_state": "object-state", "has_action": "action", "at_object": "at-object", "behavior_active": "behavior-active", "motion_class": "motion-class", "inventory": "inventory", "used_object": "used-object", "object_has_jobs": "has-jobs", "world_mode": "world-mode"}
        if kind not in types: raise ValueError("Unmapped test: " + str(test))
        state_value=test.get("state",test.get("test_value",test.get("value") if kind=="object_state" else None))
        self.emit("test", type=types[kind], variable=variable, object=test.get("object", test.get("normal")), alternative=test.get("alternative"), action=test.get("action"), value=state_value, actor=test.get("actor"))
        default = 0 if kind == "inventory" else 1
        expected=test.get("result",1) if kind=="object_state" else test.get("value", test.get("count", default))
        return dict(ifvar=variable, equals=expected, compare=test.get("op", "gt" if kind == "inventory" else "eq"))
    def command(self, cmd):
        cmd = copy.deepcopy(cmd)
        kind = cmd.pop("kind")
        if kind == "if":
            self.serial += 1; token = str(self.serial)
            yes, done = "branch_" + token, "branch_end_" + token
            condition = self.condition(cmd["test"])
            self.emit("goto", label=yes, **condition)
            for step in cmd.get("else", []): self.command(step)
            self.emit("goto", label=done)
            self.emit("label", name=yes)
            for step in cmd.get("then", []): self.command(step)
            self.emit("label", name=done)
            return
        if kind == "goto": self.goto(cmd["label"],cmd.get("checkpoint"),cmd.get("resume")); return
        if kind == "unresolved": raise ValueError("Unresolved command: " + str(cmd))
        for key in ("evidence", "note", "function", "args"): cmd.pop(key, None)
        if kind != "event": cmd.pop("source",None)
        if "var" in cmd: cmd["variable"] = cmd.pop("var")
        if kind == "test":
            cmd["type"] = cmd.pop("test")
        if kind == "recover": raise ValueError("Recovery must be expanded to editable actions before generation")
        if kind in ("react", "sequence", "approach") and "child" in cmd:
            children = cmd.pop("child")
            self.emit(kind, **cmd); self.lines[-1] = self.lines[-1][:-2] + ">"
            for child in children:
                if child["kind"] in ("if", "goto", "react", "wait", "set", "test"): raise ValueError("Reaction child must be an engine command: " + str(child))
                before = len(self.lines); self.command(child)
                self.lines[before:] = ["  " + line for line in self.lines[before:]]
            self.lines.append("    </" + kind + ">"); return
        allowed = {"approach", "use", "leave", "enter", "replace", "remove", "place", "set", "add", "select", "activity", "speed", "event", "wait", "move", "walk", "object_state", "select_pet", "test", "align", "complete", "inventory", "react", "sequence", "transfer"}
        if kind not in allowed: raise ValueError("Unmapped command: " + kind)
        self.emit(kind, **cmd)
    def body(self):
        self.emit("goto", label=self.graph["start"])
        for state in self.graph["states"]:
            self.state = state["entry"]
            self.emit("label", name=state["id"], entry=state["entry"])
            if state["entry"] in self.visits: self.emit("set", variable="activity_origin", value=state["entry"])
            for command in state["commands"]: self.command(command)
            self.goto(state.get("next") or state["id"],state.get("next_checkpoint"),state.get("next_resume"))
        return "\n".join(self.lines)

def generate(graphs):
    routing = (HERE / "RoutineRouting.h").read_text()
    redirects, visits = {}, {}
    for match in re.finditer(r"VisitRedirect (\w+)Reverse\[\]=\{(.*?)\n\};", routing, re.S):
        rows = []
        for row in re.findall(r"\{([0-9, ]+)\}", match[2]):
            values = [int(v) for v in row.split(",")]; rows.append(values + [None] * (4 - len(values)))
        redirects[match[1]] = rows
    route_names = ["peep", "sofa", "piano", "bath", "pig", "laundry", "hunter", "fitness", "pie", "barbecue", "diy", "art", "mail", "suntan", "tutorial2", "tutorial3"]
    for name in route_names:
        match = re.search(r"VisitEntry " + name + r"Visits\[\]=\{(.*?)\n\};", routing, re.S)
        visits[name] = set(int(x) for x in re.findall(r"\{(\d+),", match[1])) if match else set()
    strings, bindings = [], []
    aliases = {"kit/football": "kit/window", "kit/bowlingball": "kit/window"}
    pairs = []
    def scan(x):
        if isinstance(x, dict):
            if x.get("kind") == "replace" and not x["from"].startswith("$") and not x["to"].startswith("$"): pairs.append((x["from"], x["to"]))
            if x.get("kind") == "select" and "object" in x and "alternative" in x: pairs.append((x["object"], x["alternative"]))
            if x.get("kind") == "object_variant": pairs.append((x["normal"], x["alternative"]))
            for v in x.values(): scan(v)
        elif isinstance(x, list):
            for v in x: scan(v)
    scan(graphs)
    parent = {}
    def key(x):
        parent.setdefault(x, x)
        if parent[x] != x: parent[x] = key(parent[x])
        return parent[x]
    for a,b in pairs + list(aliases.items()):
        if not a.startswith("$") and not b.startswith("$"): parent[key(b)] = key(a)
    aliases = {name:key(name) for name in parent}
    for route, level in enumerate(LEVELS):
        graph = graphs[level]
        bodies = [Writer(graph, redirects.get(route_names[route], []), visits[route_names[route]], who).body() for who in range(2)]
        xml = '<?xml version="1.0" encoding="UTF-8"?>\n<!-- Expanded stock schedule. Every action below is editable.\n     Restart the level to reload. Labels/gotos preserve normal and prank branches.\n     neighbor2 is used only when explicitly placed in level.xml. -->\n'
        xml += '<neighbor_path version="2" level="' + level + '">\n'
        for who, body in enumerate(bodies): xml += '  <actor name="' + ('neighbor2' if who else 'neighbor') + '" loop="true">\n' + body + '\n  </actor>\n'
        xml += '</neighbor_path>\n'
        assert "<native" not in xml
        strings.append((level, xml))
        state_offset = 0x10 if route in (0,3,4,10,12) else 0xc
        occupied = set()
        for name, binding in graph.get("variables", {}).items():
            offset, size = binding["offset"], binding["size"]
            if offset == state_offset: continue
            if binding.get("scope") == "actor": continue
            flags = (1 if binding.get("type") == "string" else 0) | (2 if binding.get("scope",binding.get("carrier")) == "world" else 0)
            assert size in (1,4) and (offset == 0x38 if flags & 2 else 0xc <= offset < 0x30), (level,name,binding)
            assert flags & 2 or offset+size<=NATIVE_SIZES[route]-4,(level,name,"native bookkeeping field is reserved")
            fields = set(range(offset, offset + size)); assert not occupied & fields, (level,name,"overlapping fields")
            occupied |= fields
            bindings.append(f'    {{{route},L"{name}",{offset},{size},{flags}}},')
    result = '#pragma once\n// Generated by generate_paths.py from stock-paths.json.\nnamespace StockNeighborPaths {\nstruct Default { const wchar_t* level; const char* xml; };\nstatic constexpr Default defaults[]={\n'
    for level, xml in strings:
        result += '    {L"' + level + '",\n' + '\n'.join('R"PATHXML(' + xml[i:i+7000] + ')PATHXML"' for i in range(0,len(xml),7000)) + '},\n'
    result += '};\nstruct Binding { size_t route; const wchar_t* name; unsigned offset,size,flags; };\nstatic constexpr Binding bindings[]={\n' + '\n'.join(bindings) + '\n};\nstruct Alias { const wchar_t* name; const wchar_t* key; };\nstatic constexpr Alias aliases[]={\n'
    result += '\n'.join('    {L"' + a + '",L"' + b + '"},' for a,b in sorted(aliases.items())) + '\n};\n}\n'
    return result, strings

def main():
    parser=argparse.ArgumentParser();parser.add_argument("--check",action="store_true");parser.add_argument("--export",type=Path);args=parser.parse_args()
    graphs=json.loads((HERE/"stock-paths.json").read_text(encoding="utf-8"))
    assert set(graphs)==set(LEVELS)
    result,strings=generate(graphs);target=HERE/"StockNeighborPaths.h"
    if args.check: assert target.read_text(encoding="utf-8")==result,"Generated header is stale"
    else: target.write_text(result,encoding="utf-8",newline="\n")
    if args.export:
        for level,xml in strings:
            folder=args.export/level;folder.mkdir(parents=True,exist_ok=True);(folder/"neighbor_path.xml").write_text(xml,encoding="utf-8",newline="\n")
    print("PASS 16 expanded stock schedules; zero native blocks")
if __name__=="__main__": main()

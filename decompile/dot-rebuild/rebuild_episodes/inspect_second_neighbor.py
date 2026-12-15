#!/usr/bin/env python3
"""Read stock path descriptions from the user's Second Neighbor source.

A schedule is comparative evidence, not an instruction to run the mod or
a substitute for checking Build 84 behavior and the supplied data.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys

ENTRY = re.compile(r'\{L"(level_\w+)",(?P<body>(?:\s*R"PATHJSON\([\s\S]*?\)PATHJSON")+)[ \t]*\}')
LITERAL = re.compile(r'R"PATHJSON\(([\s\S]*?)\)PATHJSON"')


def load_schedules(text):
    schedules = {}
    for entry in ENTRY.finditer(text):
        level = entry[1]
        schedule = json.loads("".join(LITERAL.findall(entry["body"])))
        if level in schedules or schedule.get("level") != level or schedule.get("version") != 1:
            raise ValueError(f"unrecognized schedule {level}")
        primary = [a for a in schedule["actors"] if a["actor"] == "neighbor"]
        if len(primary) != 1:
            raise ValueError(f"missing or ambiguous primary actor for {level}")
        states = {}
        for branch in primary[0]["paths"]:
            state = branch["state"]
            if type(state) is not int or state in states:
                raise ValueError(f"duplicate or invalid state in {level}: {state}")
            states[state] = branch
        schedules[level] = states
    if not schedules:
        raise ValueError("no recognized Second Neighbor stock schedule")
    return schedules


def actions(node):
    if isinstance(node, dict):
        if "do" in node:
            text = node["do"]
            for key in ("object", "name", "from", "to", "type"):
                if key in node:
                    text += " " + str(node[key])
            if "actions" in node:
                text += " " + "/".join(node["actions"])
            yield text
        for key in ("if", "then", "else", "steps"):
            if key in node:
                yield from actions(node[key])
    elif isinstance(node, list):
        for part in node:
            yield from actions(part)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("header", type=Path, help="known StockNeighborJson.h source")
    parser.add_argument("--level")
    parser.add_argument("--state", action="append", type=int)
    parser.add_argument("--json", action="store_true", help="preserve the complete conditional structure")
    args = parser.parse_args()
    if args.state and not args.level:
        parser.error("--state requires --level")
    data = args.header.read_bytes()
    print("Source SHA256:", hashlib.sha256(data).hexdigest(), file=sys.stderr if args.json else sys.stdout)
    schedules = load_schedules(data.decode("utf-8-sig"))
    if not args.level:
        if args.json:
            print(json.dumps(schedules, ensure_ascii=False))
            return
        for level, states in schedules.items():
            print(f"{level}: {len(states)} primary states")
        return
    if args.level not in schedules:
        parser.error("level not present in the stock table")
    states = schedules[args.level]
    selected = args.state or list(states)
    if args.json:
        absent = [state for state in selected if state not in states]
        if absent:
            parser.error(f"states not present: {absent}")
        print(json.dumps({state: states[state] for state in selected}, ensure_ascii=False, indent=2))
        return
    for state in selected:
        branch = states.get(state)
        if branch is None:
            parser.error(f"state not present: {state}")
        print(state, branch["name"])
        if args.state:
            for action in actions(branch["steps"]):
                print("  ", action)


if __name__ == "__main__":
    main()

"""Recreate minimal test XML from the checked-in guide's archive metadata.

This does not extract original XML bytes or recover missing XML fields.
"""
import argparse
import json
from pathlib import Path
import re
import xml.etree.ElementTree as ET


def write(node, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    ET.ElementTree(node).write(path, encoding="utf-8", xml_declaration=True)


def attrs(row, exclude=()):
    return {k: v for k, v in row.items() if k not in exclude and isinstance(v, str)}


def export(guide, destination):
    contents = guide.read_text(encoding="utf-8-sig")
    match = re.search(r'<script id="model" type="application/json">(.*?)</script>', contents, re.S)
    if not match:
        raise ValueError("No embedded archive model in Game-guide.html")
    model = json.loads(match[1])
    root = ET.Element("leveldata")
    # The guide groups by episode, not by original <set>. One test set
    # deliberately avoids manufacturing a season assignment.
    projected = ET.SubElement(root, "set", name="fixture")
    ids = set()
    for entry in model["levels"]:
        key = entry["id"]
        if not re.fullmatch(r"[A-Za-z0-9_]+", key) or key in ids or entry["settings"]["name"] != key:
            raise ValueError("Unexpected episode key: " + key)
        ids.add(key)
        ET.SubElement(projected, "level", attrs(entry["settings"]))
        level = ET.Element("level", attrs(entry["attributes"]))
        for room in entry["rooms"]:
            n = ET.SubElement(level, "room", attrs(room, ("tag",)))
            for child in room["children"]:
                ET.SubElement(n, child["tag"], attrs(child, ("tag", "source")))
        write(level, destination / key / "level.xml")
        tricks = ET.Element("tricks")
        for row in model["rows"]:
            if row["source"] == key + "/tricks.xml" and row["tag"] == "trick":
                ET.SubElement(tricks, "trick", attrs(row, ("tag", "source")))
        write(tricks, destination / key / "tricks.xml")
    write(root, destination / "leveldata.xml")


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("guide", type=Path)
    cli.add_argument("output", type=Path)
    options = cli.parse_args()
    export(options.guide, options.output)

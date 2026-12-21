"""Reproduce the checked Guide projection; not an original XML export."""
from argparse import ArgumentParser
import json
from pathlib import Path
import re
import xml.etree.ElementTree as ET


def write(node, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    ET.ElementTree(node).write(path, encoding="utf-8", xml_declaration=True)


def attrs(row, exclude=()):
    return {k: v for k, v in row.items() if k not in exclude and isinstance(v, str)}


def export(guide, output):
    embedded = re.search(
        r'<script id="model" type="application/json">(.*?)</script>',
        guide.read_text(encoding="utf-8-sig"), re.S,
    )
    if not embedded:
        raise ValueError("No embedded Guide model")
    raw = json.loads(embedded[1])
    folders = ["generic", *(level["id"] for level in raw["levels"])]
    for folder in folders:
        if not re.fullmatch(r"[a-zA-Z0-9_]+", folder):
            raise ValueError("Unexpected level key")
        objects_root = ET.Element("objects")
        animations_root = ET.Element("all_objects")
        for idx, row in enumerate(raw["rows"]):
            if row["source"] == f"{folder}/objects.xml" and row["tag"] in {"actor", "inventar"}:
                obj = ET.SubElement(objects_root, row["tag"], attrs(row, ("tag", "source")))
                child_tag = "image" if row["tag"] == "inventar" else "speed"
                for child in row.get("children", []):
                    if child["tag"] == child_tag:
                        ET.SubElement(obj, child_tag, attrs(child, ("tag",)))
            if row["source"] == f"{folder}/anims.xml" and row["tag"] == "animation":
                # Guide rows do not retain their enclosing object identity.
                # One synthetic object per row preserves frames, not this linkage.
                obj = ET.SubElement(animations_root, "object", name=f"projection_{idx}")
                a = ET.SubElement(obj, "animation", attrs(row, ("tag", "source")))
                for frame in row.get("children", []):
                    if frame["tag"] == "frame":
                        ET.SubElement(a, "frame", attrs(frame, ("tag",)))
        write(objects_root, output / folder / "objects.xml")
        write(animations_root, output / folder / "anims.xml")
        # Only the counts are available for this file, not its raw row fields
        # or grouping; reproduce shape for bounds/testing, never for resolution.
        for f in raw.get("files", []):
            if f["path"] == f"{folder}/gfxdata.xml":
                tags = f["tags"]
                gfx_root = ET.Element("projection")
                objs = [ET.SubElement(gfx_root, "object") for _ in range(tags["object"])]
                blocks = [ET.SubElement(objs[i % len(objs)], "gfxdata")
                          for i in range(tags["gfxdata"])]
                for i in range(tags["file"]):
                    ET.SubElement(blocks[i % len(blocks)], "file")
                write(gfx_root, output / folder / "gfxdata.xml")
                break



if __name__ == "__main__":
    cli = ArgumentParser(description=__doc__)
    cli.add_argument("guide", type=Path)
    cli.add_argument("output", type=Path)
    args = cli.parse_args()
    export(args.guide, args.output)

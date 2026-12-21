#!/usr/bin/env python3
"""Check exact action, placement, frame and offset joins without extracting assets."""
import re
import sys
import xml.etree.ElementTree as ET
import zipfile


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def member(archive, name):
    data = archive.read(name)
    try:
        text = data.decode("utf-8-sig")
    except UnicodeDecodeError:
        # The supplied Peep level has a legacy Windows punctuation byte.
        # The identifiers checked below themselves are all ASCII.
        text = data.decode("cp1252")
    no_decl = re.sub(r"^\s*<\?xml[^?]*\?>", "", text, count=1)
    return ET.fromstring("<fragments>" + no_decl + "</fragments>")


def check_actor(archive, scope, placement_room, actor, action, graphic, anim,
                texture, offset, position):
    defs = member(archive, f"{scope}/objects.xml")
    entity = defs.find(f"./actor[@name='{actor}']")
    require(entity is not None and entity.attrib.get("gfx") == graphic, f"actor {actor}")
    use = entity.find(f"./action[@name='{action}']")
    require(use is not None and use.attrib.get("actor") == actor and
            use.attrib.get("actoranim") == anim, f"{actor} action {action}")
    anims = member(archive, f"{scope}/anims.xml")
    clip = anims.find(f"./all_objects/object[@name='{graphic}']/animation[@name='{anim}']")
    first = clip.find("frame") if clip is not None else None
    require(first is not None and first.attrib.get("gfx") == texture, f"{graphic} first frame")
    gfx = member(archive, f"{scope}/gfxdata.xml")
    rows = gfx.findall(f"./object[@name='{graphic}']/gfxdata/file[@image='{texture}']")
    require(len(rows) == 1 and rows[0].attrib.get("offset") == offset, f"{texture} file row")
    layout = member(archive, "level_peep/level.xml")
    place = layout.find(f"./level/room[@name='{placement_room}']/actor[@name='{actor}']")
    require(place is not None and place.attrib.get("position") == position and
            place.attrib.get("layer") == "4", f"{actor} placement")
    require("animation" not in place.attrib and "anim" not in place.attrib,
            f"{actor} spawn animation should remain unspecified")


def main():
    if len(sys.argv) != 2:
        raise SystemExit("usage: verify_peep_metadata.py <existing gamedata.bnd>")
    with zipfile.ZipFile(sys.argv[1]) as archive:
        check_actor(archive, "generic", "room3", "woody", "start", "woody", "start",
                    "w_triumph_0022.tga", "420/336", "364/375")
        check_actor(archive, "level_peep", "ancy", "neighbor2", "stuk", "neighbor", "stuk",
                    "N_hammer_001.tga", "439/309", "500/420")
        layout = member(archive, "level_peep/level.xml").find("level")
        for name, layer in (("shadow", "5"), ("light1", "6"), ("light2", "7")):
            item = layout.find(f"./object[@name='{name}']")
            require(item is not None and item.attrib.get("layer") == layer, name)
        require(not any(path.lower().endswith(".tga") for path in archive.namelist()),
                "the supplied metadata archive has no texture members")
    print("Real Peep: action -> actoranim -> exact frame image -> scoped offset verified for both actors; no TGA members.")


if __name__ == "__main__":
    main()

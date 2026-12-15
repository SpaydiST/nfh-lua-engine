#!/usr/bin/env python3
"""Check real Peep action → exact frame, offset, and SFX metadata (no extraction)."""
import argparse
import collections
import zipfile

from verify_peep_metadata import member, require

GEN = "generic"
PEEP = "level_peep"


def unique(parent, xpath):
    items = parent.findall(xpath)
    require(len(items) == 1, f"expected one {xpath}, got {len(items)}")
    return items[0]


def check_action(tables, entity_tag, entity, name, actor, fields):
    source = unique(tables[PEEP, "objects"], f"./{entity_tag}[@name='{entity}']")
    action = unique(source, f"./action[@name='{name}'][@actor='{actor}']")
    for key, value in fields.items():
        require(action.get(key) == value, f"{entity}:{name} expected {key}={value!r}")
    return source.get("gfx")


class Clips:
    def __init__(self, tables):
        self.tables = tables
        self.registered = {
            f.attrib["file"] for scope in (GEN, PEEP)
            for f in tables[scope, "sfxdata"].findall("./sfxdata/*")
        }

    def check(self, scope, obj, name, count, first=None, first_offset=None, cues=()):
        source = unique(self.tables[scope, "anims"], f"./all_objects/object[@name='{obj}']")
        anim = source.findall(f"./animation[@name='{name}']")
        if count is None:
            require(not anim, f"{scope}/{obj}:{name} should not be defined")
            return set(), set()
        require(len(anim) == 1, f"{scope}/{obj}:{name} not uniquely defined")
        frames = anim[0].findall("frame")
        require(len(frames) == count, f"{scope}/{obj}:{name} frame count")
        sounds = tuple((idx, f.attrib["sfx"]) for idx, f in enumerate(frames) if "sfx" in f.attrib)
        require(sounds == cues, f"{scope}/{obj}:{name} exact indexed sounds, got {sounds!r}")
        require(all(cue in self.registered for _, cue in sounds), f"{name} unregistered cue")
        if not frames:
            return set(), set()
        rows = collections.defaultdict(list)
        for f in unique(self.tables[scope, "gfxdata"], f"./object[@name='{obj}']/gfxdata"):
            if f.tag == "file":
                rows[f.attrib["image"]].append(f.attrib["offset"])
        require(frames[0].get("gfx") == first, f"{scope}/{obj}:{name} first frame")
        require(rows[first] == [first_offset], f"{scope}/{obj}:{name} first exact offset")
        names = {f.get("gfx") for f in frames}
        require(None not in names and all(len(rows[n]) == 1 for n in names),
                f"{scope}/{obj}:{name} missing or ambiguous gfx row")
        return names, {cue for _, cue in sounds}


def union(groups):
    combined = (set(), set())
    for frames, sounds in groups:
        combined[0].update(frames)
        combined[1].update(sounds)
    return combined


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gamedata")
    parser.add_argument("--asset-keys", action="store_true", help="print exact candidates, not an extraction")
    args = parser.parse_args()
    with zipfile.ZipFile(args.gamedata) as data:
        names = {f.filename for f in data.infolist() if not f.is_dir()}
        require(len(names) == 214 and all(n.endswith(".xml") for n in names),
                "not the same 214-XML metadata-only fixture")
        tabs = {(scope, name): member(data, f"{scope}/{name}.xml")
                for scope in (GEN, PEEP) for name in ("anims", "objects", "gfxdata", "sfxdata")}
        lay = member(data, f"{PEEP}/level.xml")
    at = Clips(tabs)

    r3 = unique(lay, "./level/room[@name='room3']")
    r2 = unique(lay, "./level/room[@name='room2']")
    path = unique(r3, "./neighbor[@name='room2']")
    require(path.get("doorin") == "room3/room2" and path.get("doorout") == "room2/room3", "door pair")
    require(unique(r3, "./door[@name='room3/room2']").get("layer") == "2" and
            unique(r2, "./door[@name='room2/room3']").get("layer") == "2", "door layer")
    left = check_action(tabs, "door", "room3/room2", "enter", "woody",
                        {"actoranim": "inv", "objanim": "woody_enter", "objnextanim": "ms", "time": "18"})
    right = check_action(tabs, "door", "room2/room3", "leave", "woody",
                         {"actoranim": "inv", "objanim": "woody_leave", "objnextanim": "ms",
                          "actornextanim": "ms3", "time": "23"})
    require((left, right) == ("doorleft", "doorright"), "door scope")
    door = union([
        at.check(GEN, left, "woody_enter", 19, "w_enter_0006.tga", "350/258", ((4,"sfx/door_open1.wav"),)),
        at.check(GEN, left, "ms", 1, "w_enter_0024.tga", "350/258"),
        at.check(GEN, right, "woody_leave", 24, "w_enter_0000.tga", "586/258", ((16,"sfx/door_close1.wav"),)),
        at.check(GEN, right, "ms", 1, "w_enter_0000.tga", "586/258"),
    ])
    require(len(door[0]) == 25 and len(door[1]) == 2, "door candidate counts")

    require(unique(lay, "./level/room[@name='ancy']/object[@name='anc/ark']").get("layer") == "1", "ark placement")
    ark = check_action(tabs, "object", "anc/ark", "open", "woody",
                       {"actoranim": "open", "actornextanim": "ms0", "objanim": "open", "time": "auto"})
    check_action(tabs, "object", "anc/ark", "take", "woody",
                 {"actoranim": "take0", "actornextanim": "ms0", "objanim": None, "time": "auto"})
    require(ark == "anc/ark", "ark graphics object")
    for clip in ("ms", "empty", "open"):
        at.check(PEEP, ark, clip, 0)
    require(unique(tabs[PEEP,"gfxdata"], "./object[@name='anc/ark']/gfxdata/file").attrib ==
            {"image":"ark_open.tga","offset":"628/315"}, "ark catalog-only row")
    woody = unique(tabs[GEN, "objects"], "./actor[@name='woody']").get("gfx")
    require(woody == "woody", "Woody graphics key")
    actor_ark = union([
        at.check(GEN, woody, "open", 1, "w_use_mid_0000.tga", "424/329"),
        at.check(GEN, woody, "take0", 19, "w_itemfound0_0000.tga", "413/332",
                 ((3,"sfx/wod_ha1.wav"),(12,"sfx/give_take2.wav"),(14,"sfx/give_take1.wav"))),
    ])
    require(len(actor_ark[0]) == 18 and len(actor_ark[1]) == 3, "positive-content actor candidate counts")

    require(unique(lay, "./level/room[@name='room1']/object[@name='kit/binoculars']").get("layer") == "2",
            "binocular placement")
    norm = check_action(tabs, "object", "kit/binoculars", "peep", "neighbor",
                        {"actoranim": "phone", "actornextanim": "ms1", "objanim": "ms", "time":"auto"})
    glue = check_action(tabs, "object", "kit/binoculars_glue", "peep_glue", "neighbor",
                        {"actoranim": "burn", "actornextanim": "ms1", "objanim": "inv", "time":"auto"})
    check_action(tabs, "object", "kit/binoculars", "superglue", "woody",
                 {"actoranim": "use_mid", "actornextanim": "smile", "objanim": None, "time":"23"})
    require((norm, glue) == ("kit/binoculars", "kit/binoculars_glue"), "binocular graphics keys")
    at.check(PEEP, norm, "ms", 0)
    at.check(PEEP, glue, "inv", None)
    at.check(PEEP, glue, "ms2", None)
    at.check(PEEP, glue, "ms", 1, "phonebroke.tga", "705/352")
    # These exist, but a similarly named action does not select them.
    for scope_obj, clipname, count in [(norm,"peep",72),(glue,"peep_glue",89)]:
        row=unique(tabs[PEEP,"anims"],f"./all_objects/object[@name='{scope_obj}']/animation[@name='{clipname}']")
        require(len(row.findall("frame")) == count, f"unused {scope_obj} named clip")
    nearby = unique(tabs[PEEP, "objects"], "./actor[@name='neighbor']").get("gfx")
    require(nearby == "neighbor", "Neighbor graphics key")
    binoc = union([
        at.check(GEN, woody, "use_mid", 12, "w_use_mid_0000.tga", "424/329", ((1,"sfx/use1.wav"),)),
        at.check(GEN, woody, "smile", 13, "w_smile_0000.tga", "428/337", ((1,"sfx/wod_laugh2.wav"),)),
        at.check(PEEP, nearby, "phone", 33, "n_phone_0000.tga", "424/310",
                 ((4,"sfx/give_take2.wav"),(11,"sfx/na_shout3.wav"),(23,"sfx/na_shout3.wav"))),
        at.check(PEEP, nearby, "burn", 30, "n_burn_0000.tga", "422/300",
                 ((2,"sfx/na_fire2.wav"),(3,"sfx/na_aaa_hurt3.wav"),(14,"sfx/na_step1.wav"),(15,"sfx/na_sup_huh2.wav"))),
    ])
    require(len(binoc[0]) == 74 and len(binoc[1]) == 8, "selected binocular actor candidate counts")
    install = {"sfx/install1.wav", "sfx/install2.wav"}
    require(install <= at.registered, "native event 0 install choices missing generic registration")
    print("Peep media: exact door/action and active actor clips verified; metadata-only BND has no TGA/WAV.")
    print("25 door tokens / 2 cues; 18 positive-content Ark actor tokens / 3 cues (object frames empty).")
    print("74 selected binocular actor tokens / 8 cues; 2 install variants (object state incomplete).")
    if args.asset_keys:
        for label, inputs in (("door",door),("ark actor",actor_ark),("binoculars actor",binoc),
                              ("binoculars event 0",(set(),install))):
            for name in sorted(inputs[0]):
                print(label, "TGA", name, sep="\t")
            for name in sorted(inputs[1]):
                print(label, "WAV", name, sep="\t")


if __name__ == "__main__":
    main()

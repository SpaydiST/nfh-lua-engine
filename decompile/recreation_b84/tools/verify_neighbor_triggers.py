#!/usr/bin/env python3
"""Read-only Build 84 trigger census. Static evidence, not a native gameplay replay."""

import argparse
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import xml.etree.ElementTree as ET
import zipfile


def require(ok, label):
    if not ok:
        raise SystemExit("FAIL: " + label)


def pinned(path, digest):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == digest, f"unexpected SHA-256: {path.name}")
    return data


def check_pe(game, loader):
    # For these exact two hashes .text/.rdata offsets equal VA minus image base.
    # No PE loading, execution, disassembler or third-party packages.
    def check(address, expected):
        binary, base = (game, 0x400000) if address < 0x10000000 else (loader, 0x10000000)
        actual = binary[address-base:address-base+len(expected)]
        require(actual == expected, f"{address:#x}: {actual.hex()} != {expected.hex()}")

    for address, target in (
        (0x1000492E, 0x100050F0), (0x10004946, 0x100050F0),  # generic then local
        (0x440862, 0x4726C0), (0x4408FA, 0x4727D0),       # register object, noise
        (0x43B2EE, 0x472390), (0x43B2F5, 0x439CD0), (0x43B2FC, 0x438A80),
        (0x472435, 0x471BC0), (0x4724AC, 0x471BC0), (0x472525, 0x472350),
        (0x472620, 0x448180), (0x448256, 0x447D90),
        (0x477724, 0x4729C0), (0x477767, 0x4729C0), (0x47CF36, 0x4729C0),
        (0x477837, 0x472120), (0x47787A, 0x472120), (0x47CAE5, 0x472120),
        (0x4778E7, 0x4728D0), (0x47725C, 0x4728D0), (0x47A7BD, 0x4728D0),
        (0x4707C6, 0x47D410), (0x46F4A6, 0x47D410), (0x45E756, 0x47D410),
        (0x470758, 0x47E120), (0x46F424, 0x47E120), (0x45E6E8, 0x47E120),
        (0x47E186, 0x47D520), (0x47E1D4, 0x47D780),
        (0x47E27B, 0x47E000), (0x47E409, 0x47E000),
        (0x47E063, 0x47DDC0), (0x47E0AC, 0x47D9E0),
        (0x47BDC8, 0x4439D0), (0x47BDFC, 0x438070), (0x47BE1B, 0x438B90),
        (0x438BBC, 0x4381C0), (0x438AE9, 0x4381C0),
    ):
        check(address, b"\xe8" + struct.pack("<i", target-address-5))

    for vtable, run, receive, accept in (
        (0x4E5164, 0x470860, 0x470700, 0x470770),  # Peep
        (0x4E4F90, 0x46F650, 0x46F2D0, 0x46F450),  # Sofa
        (0x4E34F8, 0x45E770, 0x45E690, 0x45E700),  # Mail
    ):
        check(vtable + 8, struct.pack("<4I", run, 0x44A6B0, receive, accept))

    check(0x10027770, b"generic\\trigger.xml\0")
    check(0x100277D4, b"%s\\trigger.xml\0")
    for address, expected in {
        0x1000443D: "8d 8c 24 3c 05 00 00 68 d4 77 02 10",
        0x1000491E: "68 70 77 02 10", 0x10004933: "8d 84 24 2c 05 00 00",
        0x1000BD99: "83 c8 01", 0x1000BDC9: "83 c8 04", 0x1000BDF9: "83 c8 02",
        0x1000BE2A: "0d 00 10 00 00", 0x1000BE5C: "0d 00 20 00 00",
        0x1000BE72: "ff 50 08",
        0x471E0C: "2b c3 99 33 c2 2b c2 83 f8 0f", 0x471E1A: "0f 9c c3",
        0x472459: "7c 67", 0x472515: "81 c9 00 02 00 00",
        0x47254C: "f6 c4 10 74 38 84 db 74 34",
        0x447E0D: "ff 50 14", 0x447E17: "8a 48 04",
        0x46F3EE: "8b 4d 10", 0x46F3F6: "89 4d 0c",
        0x47D42D: "8b 0d bc b9 51 00", 0x47D45C: "8b 15 a4 b9 51 00",
        0x47D4A9: "8b 0d 9c b9 51 00", 0x47D4CC: "8b 15 90 b9 51 00",
        0x47E140: "8b 0d b0 b9 51 00", 0x47E1A2: "8b 15 80 b9 51 00",
        0x47E242: "8b 0d 90 b9 51 00", 0x47E3CB: "8b 15 a4 b9 51 00",
        0x436DA9: "b8 03 00 00 00",
    }.items():
        check(address, bytes.fromhex(expected))

    # Capture consecutive PUSH string, PUSH global, CALL initializer, not text matches.
    names = {}
    for match in re.finditer(rb"\x68(.{4})\x68(.{4})\xe8(.{4})", game, re.S):
        ptr, slot, rel = struct.unpack("<IIi", b"".join(match.groups()))
        if match.start() + 0x400000 + 15 + rel == 0x413F70:
            names[slot] = ptr
    for slot, token in {
        0x5195EC: "neighbor", 0x519628: "woody", 0x519EAC: "startle_woody",
        0x51B480: "alarm", 0x51B570: "music/jingle_joke.mp3",
        0x51B980: "dirty_microwave", 0x51B9B0: "mum_smeared",
        0x51B9BC: "soap_on_floor", 0x51B9A4: "toi/groundsoap",
        0x51B99C: "stuffed_toilet", 0x51B990: "toi/toiletstuffed",
    }.items():
        require(slot in names, f"unresolved global {slot:#x}")
        check(names[slot], (token + "\0").encode("utf-16-le"))


def census(archive):
    def xml(path):
        return ET.fromstring(archive.read(path))

    levels = [x.get("name") for x in xml("leveldata.xml").iter("level")]
    require(levels == ["level_peep", "level_sofa", "level_mail"], "episode catalog")
    files = [p for p in archive.namelist() if p.endswith("/trigger.xml")]
    require(len(files) == len(set(files)) == 18, "18 unambiguous trigger profiles")
    rows = []
    for path in files:
        stage = path.split("/")[0]
        scope = "generic" if stage == "generic" else "catalog" if stage in levels else "resource-only"
        for actor in xml(path).findall("actor"):
            for behavior in actor.findall("behavior"):
                for trigger in behavior.findall("trigger"):
                    row = dict(stage=stage, scope=scope, recipient=actor.attrib["name"],
                               probe=trigger.get("actor", actor.attrib["name"]),
                               behavior=behavior.attrib, trigger=trigger.attrib)
                    rows.append(row)
    primary = [r for r in rows if r["recipient"] == "neighbor"]
    require(len(rows) == 93 and len(primary) == 79, "recipient census")
    require(sum(r["scope"] == "catalog" for r in primary) == 8, "catalog-local count")
    sofa = [r for r in rows if r["stage"] == "level_sofa"]
    require(sofa == [dict(stage="level_sofa", scope="catalog", recipient="neighbor",
                          probe="neighbor", behavior={"name": "dirty_microwave"},
                          trigger={"object": "kit/microwavedirty", "position": "nearobj",
                                   "type": "once"})], "Sofa local once/nearobj")
    require(xml("level_sofa/tricks.xml").find("trick[@name='kit/microwavedirty']").get("quota1") == "10",
            "Sofa microwave initial quota")
    # objects.xml and combine.xml are fragment streams, not single XML documents.
    def fragment(path, kind):
        data = archive.read("level_sofa/" + path)
        data = re.sub(rb"<!--.*?-->", b"", data, flags=re.S)
        return ET.fromstring(re.search(b"<" + kind + rb' name="kit/microwavedirty".*?</' + kind + b">",
                                       data, flags=re.S).group())
    target = fragment("objects.xml", b"object")
    require(target.find("hotspot[@name='neighbor']").get("offset") == "298/395", "Sofa hotspot")
    require(target.find("action[@name='clean']").get("time") == "23", "Sofa repair")
    recipe = fragment("combine.xml", b"combination")
    require([(e.get("name"), e.get("remove")) for e in recipe.findall("ingredient")]
            == [("kit/microwave", "true"), ("egg", "true")], "Sofa producer")
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("loader", type=Path)
    parser.add_argument("gamedata", type=Path)
    parser.add_argument("--json", action="store_true", help="print all authored rules and attributes")
    args = parser.parse_args()
    check_pe(pinned(args.game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f"),
             pinned(args.loader, "14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f"))
    data = pinned(args.gamedata, "075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42")
    with zipfile.ZipFile(io.BytesIO(data)) as archive:
        rows = census(archive)
    if args.json:
        print(json.dumps(rows, indent=2, ensure_ascii=False))
    else:
        print("PASS static Build 84: trigger registration, queue, vtables, dispatch, reactions.")
        print("18 profiles, 93 rules, 79 primary neighbor (1 generic, 8 local catalog, 70 resource-only).")
        print("Not a native replay. --json lists every authored rule, including other recipients.")


if __name__ == "__main__":
    main()

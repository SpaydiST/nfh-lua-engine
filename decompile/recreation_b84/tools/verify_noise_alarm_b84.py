#!/usr/bin/env python3
"""Read-only stock Build 84 noise/alarm evidence. Never loads original code."""

import argparse
import hashlib
from pathlib import Path
import re
import struct
import xml.etree.ElementTree as ET
import zipfile


def require(result, description):
    if not result:
        raise SystemExit(f"FAIL: {description}")


def pinned(path, digest):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == digest, f"unexpected SHA-256: {path.name}")
    return data


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("loader", type=Path)
    parser.add_argument("gamedata", type=Path)
    args = parser.parse_args()
    game = pinned(args.game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    loader = pinned(args.loader, "14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f")
    pinned(args.gamedata, "075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42")

    def check(address, expected):
        binary, base = (game, 0x400000) if address < 0x10000000 else (loader, 0x10000000)
        if isinstance(expected, str):
            expected = bytes.fromhex(expected)
        actual = binary[address-base:address-base+len(expected)]
        require(actual == expected, f"instruction {address:#x}: {actual.hex()} != {expected.hex()}")

    def call(address, target):
        check(address, b"\xe8" + struct.pack("<i", target-address-5))

    # Order: registry → tick → listener predicate → actor dispatcher.
    for address, target in (
        (0x1000492E, 0x100050F0), (0x10004946, 0x100050F0),
        (0x1000BC8E, 0x1000C680), (0x4408FA, 0x4727D0),
        (0x43B2EE, 0x472390), (0x43B2F5, 0x439CD0),
        (0x472435, 0x471BC0), (0x4724AC, 0x471BC0), (0x472525, 0x472350),
        (0x472620, 0x448180), (0x448256, 0x447D90),
        (0x477724, 0x4729C0), (0x477767, 0x4729C0), (0x47CF36, 0x4729C0),
        (0x47707D, 0x472120), (0x4770BA, 0x472120),
        (0x477837, 0x472120), (0x47787A, 0x472120), (0x47CAE5, 0x472120),
        (0x476057, 0x474A20), (0x476363, 0x475850),
        (0x4707C6, 0x47D410), (0x46F4A6, 0x47D410), (0x45E756, 0x47D410),
        (0x470758, 0x47E120), (0x46F424, 0x47E120), (0x45E6E8, 0x47E120),
        (0x47A713, 0x477F60), (0x47A760, 0x47A1D0), (0x47A7BD, 0x4728D0),
        (0x47A816, 0x437F70), (0x47A82F, 0x44AC80), (0x47A887, 0x477F60),
        (0x47A8A6, 0x437F70), (0x47A8D2, 0x477F60), (0x47A91D, 0x444D30),
        (0x47A280, 0x43C2B0), (0x47A3BB, 0x43C2B0),
        (0x45C280, 0x4728D0),
    ):
        call(address, target)
    for approach, inspect in zip(
        (0x454288, 0x4563FB, 0x458E91, 0x459BCF, 0x45E465, 0x4615CC, 0x4650B4, 0x468370, 0x46B534),
        (0x4542F4, 0x45646A, 0x458EFD, 0x459C32, 0x45E4D1, 0x461638, 0x465120, 0x4683DC, 0x46B5A0),
    ):
        call(approach, 0x4764B0)
        call(inspect, 0x47A690)
    for address, expected in {
        0x1000BC93: "89 46 14", 0x1000BD99: "83 c8 01", 0x1000BDC9: "83 c8 04",
        0x1000BE5C: "0d 00 20 00 00",
        0x472459: "7c 67", 0x472515: "81 c9 00 02 00 00",
        0x448199: "8a 46 78 84 c0", 0x4481A8: "b0 01",
        0x447E0D: "ff 50 14", 0x447E17: "8a 48 04", 0x447E1E: "c6 44 24 12 00",
        0x447E2D: "8a 44 24 13 84 c0 0f 94 c0", 0x447E51: "c6 44 24 13 01 74 d5",
        0x447EE0: "ff 52 0c", 0x447F9B: "ff 50 10",
        0x47406F: "33 db 89 5c 24 18 88 5e 04", 0x47470E: "88 46 04",
        0x47C7DE: "c6 40 16 00", 0x47CF79: "c6 45 16 01", 0x47CFFD: "ff 52 0c",
        0x458E46: "8b 15 50 9c 51 00 6a 01", 0x458E6B: "c7 41 38 02 00 00 00",
        0x458E78: "8b 57 18",
        0x459B31: "83 c0 fe 83 f8 05", 0x459BBC: "8b 0d c4 b4 51 00",
        0x459C0E: "8b 0d c4 b4 51 00",
        0x47A6B3: "6a 01 51 8b c4", 0x47A6B8: "c7 45 38 00 00 00 00",
        0x47A6D5: "ff 50 20", 0x47A6E7: "8b 15 ec b4 51 00",
        0x47A865: "8b 0d 7c b4 51 00", 0x47A8B0: "8b 0d b4 b4 51 00",
        0x47E140: "8b 0d b0 b9 51 00", 0x47E1A2: "8b 15 80 b9 51 00",
        0x47E1F0: "8b 0d bc b9 51 00", 0x47E3A6: "8b 0d 9c b9 51 00",
    }.items():
        check(address, expected)

    # String references are pulled from PUSH text, PUSH slot, CALL initializer.
    strings = {}
    for match in re.finditer(rb"\x68(.{4})\x68(.{4})\xe8(.{4})", game, re.S):
        ptr, slot, rel = struct.unpack("<IIi", b"".join(match.groups()))
        if match.start() + 0x400000 + 15 + rel == 0x413F70:
            strings[slot] = ptr
    for slot, token in {
        0x519C50:"fast", 0x519C9C:"noise", 0x51B4C4:"kit", 0x51B480:"alarm",
        0x519E88:"wakeup", 0x519EAC:"startle_woody", 0x5195B4:"dog", 0x5195F4:"chili",
        0x51B4EC:"search", 0x51B47C:"shout0_light", 0x51B4B4:"shout2",
        0x51B498:"dog_shout", 0x51B484:"chili_shout",
        0x51B9B0:"mum_smeared", 0x51B980:"dirty_microwave",
        0x51B9BC:"soap_on_floor", 0x51B99C:"stuffed_toilet",
    }.items():
        require(slot in strings, f"string slot {slot:#x}")
        check(strings[slot], (token + chr(0)).encode("utf-16-le"))

    for vtable, receiver, query in (
        (0x4E5164,0x470700,0x470770), (0x4E4F90,0x46F2D0,0x46F450),
        (0x4E34F8,0x45E690,0x45E700),
    ):
        check(vtable + 0x10, struct.pack("<2I", receiver, query))

    with zipfile.ZipFile(args.gamedata) as bnd:
        catalog = ET.fromstring(bnd.read("leveldata.xml"))
        levels = [e.get("name") for e in catalog.iter("level")]
        require(levels == ["level_peep","level_sofa","level_mail"], "stock level catalog")
        rules = ET.fromstring(bnd.read("generic/trigger.xml"))
        require([(a.get("name"),b.get("name"),t.attrib) for a in rules for b in a for t in b] == [
            ("neighbor","alarm",dict(noise="2",position="house",type="always")),
            ("dog","wakeup",dict(noise="1",position="room",type="always")),
            ("chili","wakeup",dict(noise="1",position="room",type="always")),
        ], "generic noise watches")

        def uncomment(path):
            return re.sub(rb"<!--.*?-->", b"", bnd.read(path), flags=re.S)

        def fragments(path):
            s = uncomment(path).decode("windows-1252").split("?>",1)[-1]
            return ET.fromstring("<fragments>"+s+"</fragments>")

        common = fragments("generic/objects.xml")
        for i in range(4):
            woody = common.find("./actor[@name='woody']")
            neighbor = common.find("./actor[@name='neighbor']")
            require(woody.find(f"./speed[@name='mg{i}']").get("noise") == "1", "Woody walk noise")
            require(woody.find(f"./speed[@name='sn{i}']").get("noise") == "0", "Woody sneak noise")
            require(neighbor.find(f"./speed[@name='mg{i}']").get("noise") == "0", "Neighbor normal noise")
            require(neighbor.find(f"./speed[@name='mr{i}']").get("noise") == "0", "Neighbor run noise")
        for pet, delay in (("dog","35"),("chili","22")):
            actor = common.find(f"./actor[@name='{pet}']")
            for name in ("bark1","bark3"):
                use = actor.find(f"./action[@name='{name}']")
                require(use.get("noise") == "2" and use.get("time") == delay, f"{pet}/{name} producer")

        for level in levels:
            require(not re.search(rb'<actor\s+name="(?:dog|chili)"', uncomment(f"{level}/level.xml")),
                    f"{level} has no pet placement")
            noisy = [row.attrib["name"] for row in fragments(f"{level}/objects.xml").iter()
                     if int(row.get("noise","0")) > 0]
            require(noisy == (["saw"] if level=="level_sofa" else []), f"{level} producer inventory")
        sofa = fragments("level_sofa/objects.xml").find("./object[@name='lir/sofa']/action[@name='saw']")
        require(sofa.get("noise") == "1" and sofa.get("actor") == "woody", "Sofa key one, not alarm")

    print("PASS static Build 84 noise: sources, thresholds, queue and busy dispatch, 3 catalog recipients, 9 alarm runs.")
    print("Playable archive: no placed pets, woody mg=1/sn=0, Sofa saw=1. Original binaries were not executed.")


if __name__ == "__main__":
    main()

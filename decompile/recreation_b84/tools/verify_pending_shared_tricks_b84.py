#!/usr/bin/env python3
"""Check naming/delivery identity in pinned Build 84; read bytes, never load the PE."""

import argparse
import hashlib
from pathlib import Path
import re
import struct
import xml.etree.ElementTree as ET
import zipfile


def require(ok, label):
    if not ok:
        raise SystemExit("FAIL: " + label)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("gamedata", type=Path)
    args = parser.parse_args()
    image = args.game.read_bytes()
    require(hashlib.sha256(image).hexdigest() ==
            "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f", "PE fingerprint")
    require(hashlib.sha256(args.gamedata.read_bytes()).hexdigest() ==
            "075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42", "BND fingerprint")

    def check(address, expected):
        if isinstance(expected, str):
            expected = bytes.fromhex(expected)
        off = address - 0x400000
        require(image[off:off+len(expected)] == expected, f"bytes at {address:#x}")

    for address, target in (
        # The four equalities, followed by replacement at the tail.
        (0x471B2F, 0x413780), (0x471B53, 0x413780), (0x471B77, 0x413780),
        (0x471B9B, 0x413780), (0x47235D, 0x4720B0), (0x47236D, 0x471F80),
        (0x472525, 0x472350), (0x4725E5, 0x448BF0), (0x472620, 0x448180),
        # Mail/Sofa receive/query wrappers; factory and position resolution.
        (0x45E6E8, 0x47E120), (0x46F424, 0x47E120), (0x45E756, 0x47D410), (0x46F4A6, 0x47D410),
        (0x47E186, 0x47D520), (0x47E1D4, 0x47D780), (0x47D5ED, 0x47A4A0), (0x47D84D, 0x47A4A0),
        (0x47A4F7, 0x448BF0), (0x47A51F, 0x422C40), (0x47A560, 0x422C40),
        (0x422C5A, 0x480742), (0x47A62C, 0x44B9F0),
        # Reaction before the repair builder, which uses a later active swap.
        (0x47D6C8, 0x47C290), (0x47D928, 0x47C290), (0x47D732, 0x47AE70), (0x47D992, 0x47AE70),
        (0x438D52, 0x43C280), (0x479348, 0x422C40), (0x479372, 0x422C40),
        (0x479387, 0x438C80), (0x4793BC, 0x43AB40),
    ):
        check(address, b"\xe8" + struct.pack("<i", target-address-5))

    for address, expected in {
        0x471F0A: "8b 47 10 89 46 10 8b 4f 14 89 4e 14",  # key and flags
        0x47254C: "f6 c4 10 74 38 84 db 74 34",  # one-shot consumed on detected match
        0x4725D1: "8b 4e 0c",  # recipient name
        0x4725F7: "8b 46 1c", 0x4725FC: "8b 4e 14", 0x472603: "8b 56 08",  # flags, target, message
        0x47D42D: "8b 0d bc b9 51 00", 0x47D45C: "8b 15 a4 b9 51 00",  # soap and TOI name
        0x47D4A9: "8b 0d 9c b9 51 00", 0x47D4CC: "8b 15 90 b9 51 00",  # toilet name
        0x47E140: "8b 0d b0 b9 51 00", 0x47E1A2: "8b 15 80 b9 51 00",
        0x47A50E: "39 6c 24 0c 0f 95 c0", 0x47A550: "3b c1 0f 94 c1",  # exists and same room
        0x438D4F: "53 6a 20",  # zero, mask 0x20, then setFlags
        0x47D828: "8b 0d c8 b9 51 00",  # microwave's canonical target (not packet target)
    }.items():
        check(address, expected)

    check(0x4E56C8, b"CreateGoToObjXJob: Target object not found\0")
    check(0x4E568C, b"CreateGoToObjXJob: Target object not in same room as actor\0")

    names = {}
    for match in re.finditer(rb"\x68(.{4})\x68(.{4})\xe8(.{4})", image, re.S):
        ptr, slot, rel = struct.unpack("<IIi", b"".join(match.groups()))
        if match.start() + 0x400000 + 15 + rel == 0x413F70:
            names[slot] = ptr
    for slot, token in (
        (0x51B9B0, "mum_smeared"), (0x51B980, "dirty_microwave"),
        (0x51B9C0, "anc/mum_smeared"), (0x51B9C8, "kit/microwavedirty"),
        (0x51B9BC, "soap_on_floor"), (0x51B99C, "stuffed_toilet"),
    ):
        require(slot in names, f"named slot {slot:#x}")
        check(names[slot], (token + chr(0)).encode("utf-16-le"))

    with zipfile.ZipFile(args.gamedata) as game:
        for stage, expected in (("mail", ("mum_smeared", "dirty_microwave")),
                                ("sofa", ("dirty_microwave",))):
            trigger = ET.fromstring(game.read(f"level_{stage}/trigger.xml"))
            actor = trigger.find("./actor[@name='neighbor']")
            for name in expected:
                entry = actor.find(f"./behavior[@name='{name}']/trigger")
                obj = "anc/mum_smeared" if name=="mum_smeared" else "kit/microwavedirty"
                require(entry is not None and entry.attrib == {"object":obj,"position":"nearobj","type":"once"},
                        f"{stage}/{name} watch")

    print("PASS Build 84 pending names, dedup and delivery; both factories re-resolve authored names.")
    print("Missing/off-room checks throw; a retained inactive record is a separate case. No native launch.")


if __name__ == "__main__":
    main()

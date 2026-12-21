#!/usr/bin/env python3
"""Read-only proof for the authored Mail soap/toilet consumers; no original PE execution."""
import argparse
import hashlib
from pathlib import Path
import struct
import xml.etree.ElementTree as ET
import zipfile


def require(ok, why):
    if not ok:
        raise SystemExit(f"FAIL {why}")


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
        start = address - 0x400000
        require(image[start:start+len(expected)] == expected, f"instruction {address:#x}")

    calls = {
        0x45e6e8:0x47e120, 0x45e756:0x47d410,
        0x47e27b:0x47e000, 0x47e2ec:0x47ddc0, 0x47e363:0x47ddc0, 0x47e409:0x47e000,
        0x47e46d:0x47d9e0, 0x47e063:0x47ddc0, 0x47e07e:0x4766e0, 0x47e0ac:0x47d9e0,
        0x47e0c7:0x4766e0, 0x47e0f8:0x444d30,
        0x47de7e:0x47c7f0, 0x47debd:0x47c320, 0x47df08:0x47c320,
        0x47df40:0x47b610, 0x47df7b:0x47c640, 0x47df94:0x4766e0,
        0x47dbbd:0x47c290,
    }
    for address,target in calls.items():
        check(address, b"\xe8"+struct.pack("<i",target-address-5))

    # Each recipient test and dispatch refer to these global string slots.
    # VA initializer sites fetch the argument string and persistent storage.
    names = {
        0x4b9140:(0x51b9bc,"soap_on_floor"), 0x4b9160:(0x51b99c,"stuffed_toilet"),
        0x4b8fe0:(0x51b9a4,"toi/groundsoap"), 0x4b9060:(0x51b990,"toi/toiletstuffed"),
    }
    for address,(slot,name) in names.items():
        off=address-0x400000
        string=struct.unpack_from("<I",image,off+1)[0]
        check(address, b"\x68"+struct.pack("<I",string)+b"\x68"+struct.pack("<I",slot))
        check(string,(name+chr(0)).encode("utf-16-le"))
    for address, expected in {
        0x47d42d:"8b 0d bc b9 51 00", 0x47d45c:"8b 15 a4 b9 51 00",
        0x47d484:"8b 15 a4 b9 51 00", 0x47d4a9:"8b 0d 9c b9 51 00",
        0x47d4cc:"8b 15 90 b9 51 00",
        0x47e242:"8b 0d 90 b9 51 00", 0x47e3cb:"8b 15 a4 b9 51 00",
        0x47de3c:"68 50 b3 47 00",
        0x47de9d:"6a 00 6a 02 75 4b", 0x47dea3:"8b 15 08 b5 51 00", 0x47deee:"8b 0d b8 b4 51 00",
        0x47da4e:"68 50 b3 47 00", 0x47dab6:"0f 85 e9 00 00 00",
        0x47dba5:"6a 00 6a 00", 0x47dbec:"6a 01", 0x47dbef:"8b 0d dc b9 51 00",
        0x47dbf9:"8b 15 90 b9 51 00",
    }.items():
        check(address,bytes.fromhex(expected))
    check(0x4e1be4,struct.pack("<I",0x479560))  # RemoveObject callback Do

    with zipfile.ZipFile(args.gamedata) as game:
        def fragments(name):
            text=game.read(name).decode("windows-1252").split("?>",1)[-1]
            return ET.fromstring("<fragments>"+text+"</fragments>")
        root=fragments("level_mail/trigger.xml")
        rows=[(b.attrib["name"],t.attrib) for b in root.find("./triggers/actor[@name='neighbor']") for t in b]
        products=("toi/groundsoap","kit/groundsoap","toi/toiletstuffed")
        require(rows[2:]==[(name,{"object":obj,"position":"nearobj","type":"once"})
                           for name,obj in zip(("soap_on_floor","soap_on_floor","stuffed_toilet"),products)],
                "local trigger order and flags")
        local=fragments("level_mail/objects.xml")
        tricks=fragments("level_mail/tricks.xml")
        combine=fragments("level_mail/combine.xml")
        for product in products:
            row=local.find(f"./object[@name='{product}']")
            expected="0/6" if product.endswith("groundsoap") else "505/397"
            require(row.find("./hotspot[@name='neighbor']").get("offset")==expected,f"{product} hotspot")
            require(row.find("./action[@name='clean']").get("time")=="47",f"{product} clean row")
            rec=tricks.find(f"./tricks/trick[@name='{product}']")
            require(tuple(rec.get(f"quota{k}") for k in range(1,5))==("10","0","0","0"),f"{product} quotas")
            recipe=combine.find(f"./combination[@name='{product}']")
            expected=(((product[:3],"false"),("soap","true")) if product.endswith("groundsoap") else
                      (("toi/toilet","true"),("toiletpaper","true")))
            require(tuple((i.get("name"),i.get("remove")) for i in recipe)==expected,f"{product} producer")
        base=local.find("./object[@name='toi/toilet']")
        require(base.find("./hotspot[@name='neighbor']").get("offset")=="505/397","retained toilet hotspot")
        generic=fragments("generic/objects.xml").find("./actor[@name='neighbor']")
        anims=fragments("generic/anims.xml").find(".//object[@name='neighbor']")
        for key in ("slip1","slip3","shout2","shout2_extra","doubletake1","doubletake3"):
            use=generic.find(f"./action[@name='{key}']")
            require(use is not None and use.get("time")=="auto" and use.get("actoranim")==key,f"{key} action")
            require(anims.find(f"./animation[@name='{key}']").get("type")=="oneshot",f"{key} clip")
        print("PASS Mail soap/blocked-toilet trigger order, dual factories, nested Use, remove-only and repair.")
        print("Pinned data supplies quotas 10,0,0,0 and both producer/contact forms. Original PE was not run.")


if __name__=="__main__":
    main()

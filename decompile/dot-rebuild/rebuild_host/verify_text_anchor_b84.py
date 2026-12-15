"""Verify the world-bubble anchor without executing either native image."""
from pathlib import Path
import struct
import sys
from xml.etree import ElementTree as XML
from zipfile import ZipFile

from verify_cursor_b84 import Image


def main(directory, gamedata):
    base = 0x10000000
    loader = Image(directory / "Loader.dll",
                   "14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f", base)
    gfx = Image(directory / "GFXEngine.dll",
                "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f", base)
    for symbol, address, name in (
        (0x1001b4b0, 0x10001bd6, "region"),
        (0x1001b370, 0x10001bfd, "position"),
        (0x1001b630, 0x10001c48, "size"),
        (0x1001b930, 0x10001ca2, "type"),
        (0x1001b850, 0x10001cc1, "text"),
    ):
        loader.string_push(symbol, name)
        loader.check(symbol + 5, "68")
        loader.check(address, loader.data[symbol + 6 - base:symbol + 10 - base])
    loader.check(0x10001ced, "7421")
    loader.call(0x10001cef, 0x10002630)
    loader.check(0x1000263e, "c700 68780210")
    loader.check(0x10027868 + 8, struct.pack("<I", 0x10001310))
    loader.check(0x1000133d, "ff9034010000")
    gfx.check(0x100a1938 + 0x134, struct.pack("<I", 0x10028900))
    gfx.call(0x10028971, 0x10029eb0)
    gfx.check(0x10029eb0, "8b10 83c130 8911 8b5004 895104")
    gfx.check(0x10029ed0, "8b5130 8910 8b5134 895004")
    gfx.check(0x1002a801, "8b550c 03ce 8b7510 2bca 03c7 2bc6")
    gfx.check(0x1002a81e, "0f84 fb000000")  # no animation -> near the bubble path
    gfx.call(0x1002a931, 0x10029ed0)
    gfx.check(0x1002a936, "8b44242c 8b4c2428 8b542420 03d8 8d040a")
    gfx.call(0x1002a961, 0x1002e210)
    with ZipFile(gamedata) as bnd:
        anims = XML.fromstring(bnd.read("generic/anims.xml"))
        woody = anims.find("./object[@name='woody']/region[@type='text']")
        if woody is None or woody.attrib != {"position": "358/330", "size": "0/0", "type": "text"}:
            raise ValueError("Different text anchor")
        raw_objects = bnd.read("generic/objects.xml")
        objects = raw_objects.decode("utf-16" if raw_objects.startswith(b"\xff\xfe") else "utf-8-sig")
        if '<actor name="woody" gfx="woody" hotspot="463/419">' not in objects:
            raise ValueError("Different pivot")
        strings = XML.fromstring(bnd.read("level_peep/strings.xml"))
        desc = strings.find("./string[@name='kit/binoculars'][@category='description']")
        if desc is None or desc.get("text") != (
            "These are phone! But it is very hot! I can fire something here"
        ):
            raise ValueError("Different Peep fixture text")
    print(f"TEXT_ANCHOR_STATIC_OK {loader.count} Loader / {gfx.count} GFX checks; "
          "Woody anchor, pivot and exact Peep description")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: verify_text_anchor_b84.py NATIVE_PE_DIR GAMEDATA_BND")
    main(Path(sys.argv[1]), Path(sys.argv[2]))

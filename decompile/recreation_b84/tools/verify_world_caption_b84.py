"""Verify the world hover -> HUD caption anchors in stock Build 84."""
from pathlib import Path
import sys
import xml.etree.ElementTree as ET
import zipfile

from verify_menu_b84 import Image


def main():
    if len(sys.argv) != 4:
        raise SystemExit("usage: verify_world_caption_b84.py GAME_EXE GFX_DLL GAMEDATA_BND")
    exe = Image(Path(sys.argv[1]), "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f", 0x400000)
    gfx = Image(Path(sys.argv[2]), "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f", 0x10000000)
    exe.ops({0x407740: "8b4f348b11", 0x407749: "ff521c"})
    gfx.table(0x100a3908 + 0x1c, 0x1000f550)
    gfx.table(0x100a3908 + 0x40, 0x1000fbb0, 0x1000f540, 0x1000fc90)
    gfx.ops({0x1000f58b: "897e50", 0x1000f5ac: "897e54c6466001",
             0x1000f141: "ff5048", 0x1000fe0f: "ff5040",
             0x1000e770: "8b4c24483bcd", 0x1000e7ab: "ff520c",
             0x1000e9ed: "396c2444", 0x1000ebaa: "8b4c24443bcd",
             0x1000fec0: "e86b1a0200"})
    gfx.calls(0x1000e740, 0x1000fc29)
    gfx.calls(0x10013c90, 0x1000ff26)
    for site, ptr, glob, value in (
        (0x10062520, 0x100a496c, 0x100ce4c0, "name"),
        (0x10062b60, 0x100a4620, 0x100ce458, "string"),
        (0x10062e00, 0x100a44f4, 0x100ce4c8, "with"),
        (0x10064300, 0x100a4568, 0x100ce008, "use"),
    ):
        gfx.ops({site: (b"\x68" + ptr.to_bytes(4, "little") + b"\x68" +
                        glob.to_bytes(4, "little")).hex()})
        gfx.check(ptr, (value + "\0").encode("utf-16-le"))
    gfx.check(0x100a3c9c, b"\x00\x00")
    gfx.check(0x100a3d34, "...\0".encode("utf-16-le"))
    with zipfile.ZipFile(Path(sys.argv[3])) as data:
        status = ET.fromstring(data.read("dialogs/menu.xml")).find("text[@name='text']")
        if status is None or status.find("font").get("name") != "ingame_info" or status.get("size") != "520/24":
            raise ValueError("unexpected HUD field")
        row = ET.fromstring(data.read("generic/strings.xml")).find("string[@category='string'][@name='with']")
        if row is None or not row.get("text"):
            raise ValueError("missing localized operand connector")
    print(f"B84_WORLD_CAPTION_OK {exe.count + gfx.count} PE checks and authored string/font fields")


if __name__ == "__main__":
    main()

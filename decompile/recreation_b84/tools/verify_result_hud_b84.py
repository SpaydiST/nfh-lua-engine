"""Audit the pinned GFX panel wiring and original stock dialog geometry.

python3 verify_result_hud_b84.py GFXEngine.dll DATA_DIRECTORY
Reads PE and BND files as data only. No DLL loading or program execution.
"""
from pathlib import Path
import struct
import sys
import xml.etree.ElementTree as ET
import zipfile

from verify_menu_b84 import Image


def verify(gfx, data):
    g = Image(gfx, "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f", 0x10000000)
    # Main GUI: +0c retains GUIEngine at +28, +10 constructs the HUD.
    g.table(0x100a3c08+0x0c,0x1000eec0,0x1000f230)
    g.ops({0x1000eec1:"8b4928",0x1000f24d:"8d7e28",0x10010fe0:"ff500c"})
    g.calls(0x10011b90,0x10010fed)
    g.calls(0x1000ddb0,0x10011bd4)
    g.calls(0x10004e20,0x1000dddc)
    g.calls(0x1000de00,0x10011051)
    g.ops({0x10004e4d:"897e08",0x1000e484:"8b4f08"})
    # The same +34 appends six HUD panels and the later game-over panel.
    for name,push,ptr,load,add in [
        ("menucentertop",0x1000f284,0x100a3d18,0x1000f292,0x1000f2a4),
        ("menuleft",0x1000f2e8,0x100a3d00,0x1000f2ee,0x1000f30b),
        ("menu_bubble",0x1000f34f,0x100a3ce8,0x1000f355,0x1000f36a),
        ("menuleft_bar",0x1000f3ae,0x100a3ccc,0x1000f3b4,0x1000f3c9),
        ("menuright",0x1000f40d,0x100a3cb4,0x1000f413,0x1000f428),
        ("menu",0x1000f46c,0x100a3ca0,0x1000f47a,0x1000f48f),
        ("gameover",0x1000de1b,0x100a3d6c,0x1000de21,0x1000e48d)]:
        g.xml(push,ptr,"dialogs\\"+name+".xml")
        g.calls(0x10004f60,load)
        g.check(add,bytes.fromhex("ff5034" if name in ("menucentertop","gameover") else "ff5234"))
    g.table(0x100a41f0+8,0x10009e20)
    g.table(0x100a41f0+0x34,0x10009d10,0x10009da0)
    g.calls(0x10018d20,0x10009d5c)
    g.calls(0x10024210,0x10009d6a)
    g.calls(0x10026630,0x10009dfb)
    g.ops({0x10009d46:"8b7e0c8b5704",0x10009d71:"896f04",
           0x10009d78:"8928",0x10009e40:"8b4e088b11ff52088b363b770c75f1"})

    def require(test, why):
        if not test:
            raise ValueError(why)
    with zipfile.ZipFile(data/"gamedata.bnd") as game, zipfile.ZipFile(data/"gfxdata.bnd") as art:
        def dialog(name):
            return ET.fromstring(game.read("dialogs/"+name+".xml"))
        def size(path):
            with art.open(path) as src:
                return struct.unpack_from("<HH",src.read(18),12)
        over=dialog("gameover")
        require(over.get("offset")=="125/70" and size(over.get("gfx"))==(550,400),"gameover bounds")
        main=dialog("menu")
        require(main.get("offset")=="123/511" and size(main.get("gfx"))==(458,89),"HUD bounds")
        require(main.find("text[@name='text']").get("offset")=="8/1","HUD status field")
        options=dialog("options")
        for key,pos,box in [("timelimit_text","320/388","221/17"),("mastervolume_text","410/249","237/44")]:
            row=options.find("text[@name='%s']"%key)
            require(row.get("offset")==pos and row.get("size")==box,key)
            require(row.find("font").get("name")=="options_small",key+" font")
        for key in ["cancel","ok"]:
            control=options.find("button[@name='%s']"%key)
            require(control.find("font").get("name")=="options_small",key+" font")
            require(size(control.find("image[@name='std']").get("gfx"))==(137,24),key+" button")
        font=ET.fromstring(game.read("fonts.xml")).find("font[@name='options_small']")
        require(font.get("size")=="14" and font.get("bold")=="false","options font")
    print("B84_RESULT_HUD_OK",g.count,"PE checks; stock HUD, gameover and options bounds")


if __name__=="__main__":
    if len(sys.argv)!=3:
        raise SystemExit("usage: verify_result_hud_b84.py GFXEngine.dll DATA_DIRECTORY")
    verify(Path(sys.argv[1]),Path(sys.argv[2]))

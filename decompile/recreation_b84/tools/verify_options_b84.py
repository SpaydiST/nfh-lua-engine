"""Static checks for Build 84 options; never load or run the PE files."""

from pathlib import Path
import struct
import sys
import xml.etree.ElementTree as ET
import zipfile

from verify_menu_b84 import Image


def verify(root, data):
    e = Image(root/"game.exe", "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f", 0x400000)
    g = Image(root/"GFXEngine.dll", "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f", 0x10000000)
    # Constructor and menu seed. 4018bb retains the actual GameOptions.
    e.ops({0x40a8c0:"33c9",0x40a8d1:"ba01000000",
           0x40a8d6:"c7400860000000c7400c40000000",0x40a8e4:"884810884811",
           0x40a8ff:"895014",0x40a90b:"88502d884804885005",
           0x4018d1:"8a562d88571d",0x4018ef:"8b4e08894f08",
           0x4018f5:"8a561088570c",0x4018fb:"8b460c894710",
           0x401901:"8a4e11884f14",0x401907:"8b5614895718",
           0x40190d:"8a46048847298a4e05884f2a",0x40192c:"ff5208"})
    e.calls(0x401110,0x4018bb)
    # Draft audio has two separate mute flags and two volume bytes.
    e.ops({0x402692:"8a450533db",0x40269f:"0fbe5d04",
           0x4026cf:"8a450784c0",0x4026da:"0fbe5d06",
           0x40f04e:"d835108f4e00",0x40f057:"ff5014",
           0x40f08f:"d835108f4e00",0x40f098:"ff5210"})
    e.check(0x4e8f10,struct.pack("<f",100))
    e.calls(0x40f030,0x4026b8)
    e.calls(0x40f070,0x4026f2)

    # Stock page replacement and the otherwise empty speaker frames.
    g.xml(0x1001a963,0x100a2ee8,"dialogs\\options.xml")
    g.ops({0x1001aa55:"8b4e14",0x1001aa65:"ff5234",0x1001aa69:"8b4e10",0x1001aa79:"ff5238",
           0x1001aa85:"8b4e14",0x1001aa95:"ff5238",0x1001aa99:"8b4e10",0x1001aaa9:"ff5234",
           0x10021057:"8b4e18518bcf",0x10021ba1:"83e800",
           0x10021ba8:"0f84c300000048",0x10021bae:"480f85"})
    g.calls(0x10021a90,0x1001fba2,0x100206d3,0x1002105d)
    g.calls(0x1000ca00,0x10021bf3,0x10021c50,0x10021c9b,0x10021cca)
    def wide(site, addr, value):
        g.check(site,b"\x68"+struct.pack("<I",addr))
        g.check(addr,(value+"\0").encode("utf-16le"))
    wide(0x10021bcf,0x100a2220,"gui/main/box_links.tga")
    wide(0x10021c2c,0x100a21f0,"gui/main/box_rechts.tga")

    # Options is bound to the ProgressBar, not the thumb Slider class.
    g.calls(0x1000bd70,0x1000b9db,0x1002096c,0x10020a85)
    g.ops({0x1000b850:"c706ac3f0a10",0x1000b966:"c6462b01",
           0x1000b9d0:"2bd30fafc299f739",
           0x1000bbf0:"8b0d1cf00c10",0x1000bc29:"895e20",0x1000bc68:"895e24",
           0x1000ba7c:"8d7e2c",0x1000be35:"2bc10faf022bf999f7ff",
           0x1000be48:"897e44",0x1000be5c:"89563489462c",
           0x10020043:"88580d",0x100200e1:"885819",
           0x100219ae:"8a400d",0x100219c1:"8b4254",0x100219d0:"8b4554"})
    g.calls(0x1000bd40,0x1000724a)
    g.calls(0x1000ab50,0x1000ba80,0x1000babe,0x1000bb1d)
    for site, addr, global_, key in [(0x1005be00,0x100a3fe4,0x100cf020,"back"),
                                     (0x1005be20,0x100a3fd8,0x100cf01c,"front"),
                                     (0x1005a680,0x100a518c,0x100cf314,"hover")]:
        wide(site,addr,key)
        g.check(site+5,b"\x68"+struct.pack("<I",global_))

    def require(test, reason):
        if not test:
            raise ValueError(reason)
    with zipfile.ZipFile(data/"gamedata.bnd") as game, zipfile.ZipFile(data/"gfxdata.bnd") as art:
        page=ET.fromstring(game.read("dialogs/options.xml"))
        def at(tag,key,x_y):
            elem=page.find(f"{tag}[@name='{key}']")
            require(elem is not None and elem.get("offset")==x_y,key+" position")
            return elem
        for key,x_y in [("logo","235/15"),("speakers_left","0/281"),("speakers_right","543/281")]:
            at("frame",key,x_y)
        for key,x_y in [("mastervolume","295/252"),("musicvolume","295/290")]:
            bar=at("progressbar",key,x_y)
            require(bar.get("mouse")=="true" and bar.find("range").attrib=={"min":"0","max":"100","steps":"15"},key)
            for image in bar.findall("image"):
                require(struct.unpack_from("<HH",art.read(image.get("gfx")),12)==(104,35),key+" image")
        for key, x_y in [("mute_master","251/248"),("mute_music","251/292"),("reset_userdata","262/335"),
                         ("soundquality1","296/367"),("timelimit","296/388"),("autoscroll","296/409"),
                         ("coloredcursors","296/430"),("cancel","262/455"),("ok","402/455")]:
            at("button",key,x_y)
        for key,x_y,w_h in [("mastervolume_text","410/249","237/44"),("musicvolume_text","410/287","237/44"),
                            ("soundquality1text","320/367","221/17"),("timelimit_text","320/388","221/17"),
                            ("autoscroll_text","320/409","221/17"),("coloredcursors_text","321/430","221/17"),
                            ("statusbar","0/540","800/46")]:
            label=at("text",key,x_y)
            require(label.get("size")==w_h,key+" size")
            require(label.find("font").get("name")==("menu_medium" if key=="statusbar" else "options_small"),key+" font")
    print("B84_OPTIONS_OK",e.count+g.count,"PE checks; stock seed, speakers, volume math and XML")


if __name__=="__main__":
    if len(sys.argv)!=3:
        raise SystemExit("usage: verify_options_b84.py PE_DIRECTORY DATA_DIRECTORY")
    verify(Path(sys.argv[1]),Path(sys.argv[2]))

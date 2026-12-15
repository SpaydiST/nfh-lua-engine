"""Static assertions for EPISODE_INTRO_B84.md; no game code is executed.

Run python -B verify_episode_intro_b84.py DIR_WITH_THREE_PES [RELEASE_DATA_DIR].
The BND checks are optional: they describe the pinned release, not engine limits.
"""
import hashlib
from pathlib import Path
import struct
import sys
import xml.etree.ElementTree as ET
import zipfile

from verify_menu_b84 import Image


def wide(image, site, ptr, value):
    image.check(site, b"\x68"+struct.pack("<I", ptr))
    image.check(ptr, (value+"\0").encode("utf-16le"))


def verify(root):
    e = Image(root/"game.exe", "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f", 0x400000)
    g = Image(root/"GFXEngine.dll", "d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f", 0x10000000)
    l = Image(root/"Loader.dll", "14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f", 0x10000000)

    # game.exe imports / GFX exports: the same decorated names and ordinals.
    for slot, iat, imp, exp, code, name in [
        (2, 0x4dc038, 0xfb556, 0x100b0bab, 0xa440, b"?createGUIEngine@@"),
        (3, 0x4dc034, 0xfb5ee, 0x100b0c41, 0x101e0, b"?createInGameGUI@@"),
        (4, 0x4dc030, 0xfb704, 0x100b0c95, 0x2c3f0, b"?createLoadingScreen@@"),
    ]:
        e.table(iat, imp)
        e.check(e.base+imp+2, name)
        g.table(0x100b0a58 + slot*4, code)
        g.table(0x100b0a70 + slot*4, exp-g.base)
        g.check(0x100b0a88 + slot*2, struct.pack("<H", slot))
        g.check(exp, e.cstring(e.base+imp+2)+b"\0")
    e.table(0x4dc1b4, 0xfb3bc)
    e.check(0x4fb3be, b"?createGameLoader@@")
    e.table(0x4dc1b0, 0xfb388)
    e.check(0x4fb38a, b"?createMsgList@@")
    g.table(0x1009f154, 0xb03ac)
    g.check(0x100b03ae, e.cstring(0x4fb38a)+b"\0")
    g.table(0x1009f140, 0xb03fc, 0xb03ec)
    g.check(0x100b03fe, b"Sleep\0")
    g.check(0x100b03ee, b"GetTickCount\0")
    l.table(0x100275c4+8, 0x10009040, 0x100090d0, 0x100091a0,
            0x100091b0, 0x10009260, 0x100092d0, 0x10009300)
    l.ops({
        0x10009260: "6aff", 0x1000927b: "8b4308", 0x1000928f: "8b7c2420", 0x10009294: "8b4e08",
        0x100092a3: "ff5208", 0x100092a8: "3b7308",
    })

    # Shared app loading screen and the separate loader bound to it.
    e.ops({
        0x40ed72: "ff1530c04d00", 0x40eda4: "894618", 0x40edb8: "ff5008", 0x40edd8: "ff15b4c14d00",
        0x40ee00: "894e28", 0x4060a1: "8b4828", 0x4060c1: "8b4818", 0x406308: "89472c",
        0x4065f1: "89472c",
    })
    e.calls(0x4060a0, 0x4062de, 0x4065c7)
    e.calls(0x4060c0, 0x4093c2, 0x408cab)
    g.calls(0x1002c480, 0x1002c42d)
    g.calls(0x1002bdc0, 0x1002c4e3)
    g.table(0x100a1898+8, 0x1002c030, 0x1002c050, 0x1002c230, 0x1002c240, 0x1002be80)
    g.ops({
        0x1002c4e8: "c70698180a10", 0x1002c036: "894820", 0x1002c078: "3bc8",
        0x1002c083: "72028bc28b00894624", 0x1002c090: "0f8447010000",
        0x1002c096: "3bc87505c644240f01", 0x1002c0aa: "c7442418d6000000c744241cd9010000",
        0x1002c1e8: "750d8b4e2881c1c80000003bcf731d",
        0x1002c1fb: "ff5214385c240f897e28740d68fa000000",
        0x1002c230: "8b51248b010354240489542404ff600c", 0x1002c25c: "8b4608",
        0x1002c264: "0f85ff000000", 0x1002c37b: "ff52388b4e088b11ff520c395e18741b",
        0x1002c3a6: "395e207426395e147421", 0x1002c3d6: "ff523c", 0x10031c30: "ff2544f10910",
        0x10031c45: "ff1540f10910",
    })
    g.calls(0x10031c30, 0x1002c1dd, 0x1000ef57, 0x1000f03e)
    g.calls(0x10031c40, 0x1002c20c)
    g.calls(0x1002d470, 0x1002c3a1)
    g.calls(0x1002ca70, 0x1002c3cc)
    g.xml(0x1002c26f, 0x100a18d0, "loading.tga")
    g.xml(0x1002c2af, 0x100a18d0, "loading.tga")
    g.xml(0x1002c12d, 0x100a18f4, "gui/progress_back.tga")
    g.xml(0x1002c180, 0x100a18dc, "gui/progress_front.tga")
    wide(g, 0x1002bf46, 0x100a190c, "loadingscreen")

    # The key-bearing and replay construction paths converge in one view.
    e.calls(0x409cb0, 0x4095a6)
    e.calls(0x409d50, 0x4096a6)
    e.calls(0x4060e0, 0x409d04)
    e.calls(0x4063d0, 0x409d9a)
    e.calls(0x406970, 0x40637d, 0x40664d)
    e.calls(0x409110, 0x4095da, 0x4096da)
    e.table(0x4e79c0+0x1c, 0x408c50)
    e.ops({
        0x409d09: "c706c0794e00", 0x409d9f: "c706c0794e00", 0x40637a: "89774c", 0x406652: "8b4f30",
        0x40665c: "ff521c", 0x40667e: "894f4c", 0x439811: "8b4968", 0x406d35: "894d30",
        0x406e58: "894d30", 0x406ecc: "ff1534c04d00", 0x406efd: "894534", 0x406f34: "c6455101",
    })
    e.calls(0x43c160, 0x406e2e)
    e.calls(0x43c040, 0x43c1a6)
    e.calls(0x43bf00, 0x43c091)
    e.calls(0x43bb90, 0x43bf51)
    e.calls(0x43c1f0, 0x406d0b)
    e.calls(0x43c0d0, 0x43c236)
    e.calls(0x43bfd0, 0x43c121)
    e.calls(0x43bd30, 0x43c021)
    e.calls(0x43b9b0, 0x43bc66, 0x43be05)

    # Single frame split by Ghidra at EH continuations; reuse [ebp-234h].
    e.ops({
        0x409110: "558bec", 0x409139: "8b7d08", 0x409146: "ff15b0c14d00", 0x40914f: "8b4f08",
        0x40915d: "ff5244", 0x409169: "ff5218", 0x4091b1: "ff5214", 0x4091d2: "8b4f4c",
        0x4091d7: "8d95ccfdffff", 0x4091ef: "8d85ccfdffff", 0x409286: "ff5214",
        0x4092a3: "8d8dccfdffff518d95ccfeffff", 0x409341: "ff5214eb18", 0x40935e: "8d4dd0",
        0x4093ab: "ff500c", 0x4093cf: "ff5218", 0x40941d: "8b4f4c", 0x409424: "8b55dc",
        0x40942f: "8b4f2c", 0x409437: "ff5008", 0x40943b: "8b4f10", 0x40944a: "ff5218",
        0x40944e: "8b4f14", 0x40945d: "ff5218", 0x409461: "8b4f1c", 0x409470: "ff5218",
        0x4094ac: "ff5010", 0x4094ca: "ff520c", 0x4094d4: "ff5208", 0x4094ef: "ff5210",
    })
    e.calls(0x413940, 0x4091ea)
    e.calls(0x47fde4, 0x409202, 0x4092bd)
    e.calls(0x409c20, 0x40947a)
    e.xml(0x40917a, 0x4e8eb8, r"generic\strings.xml")
    e.xml(0x4091fc, 0x4e7a48, r"%s\strings.xml")
    e.xml(0x4092b0, 0x4e7a30, r"dialogs\briefing\%s.xml")
    wide(e, 0x409361, 0x4e7a20, "analyse")
    for site in [0x409382, 0x408d19, 0x408d35]:
        wide(e, site, 0x4e7a58, "loading")
    e.ops({
        0x408c9b: "385f510f84440100008b4704", 0x408cd9: "8b4f188b018b5f108b6f14ff50208b06",
        0x408cf1: "ff52208d1c408b45008bcdff502003d8", 0x408d05: "538bceff50088b1633db538bceff520c",
        0x408d72: "ff500c", 0x408dc8: "ff5218", 0x408dcf: "ff5014",
    })

    # World queues, tick gate and first-frame message.
    for vft in [0x4e0a78, 0x4e0cb8]:
        e.table(vft+8, 0x43af30, 0x4361f0)
        e.table(vft+0x1c, 0x439810)
        e.table(vft+0x30, 0x4397d0)
    e.ops({
        0x43bf56: "c706b80c4e00", 0x43c026: "c706b80c4e00", 0x43b9cb: "33db",
        0x43ba18: "8b2db0c14d00", 0x43ba23: "ffd5", 0x43ba47: "894e08", 0x43ba60: "ffd5",
        0x43ba85: "894e0c", 0x43badb: "895e54", 0x43bb4b: "889e88000000", 0x43af4b: "33ed",
        0x43af60: "0f8409010000", 0x43b238: "396e540f858c0000008b068bceff5028",
        0x43b249: "8b0d008a5100", 0x43b26c: "c700a4094e00", 0x43b2b1: "8b4e08", 0x43b2ba: "ff5008",
        0x43b2cd: "8b4e548a86880000004184c0894e540f84b7000000", 0x43b3a1: "8b4c2414",
        0x43b3a9: "8b4e08", 0x43b3b2: "ff5218", 0x43b3ba: "ff501c", 0x43b3bd: "8b4c2410",
        0x43b3c7: "890e", 0x435ffd: "ff909c000000",
    })
    wide(e, 0x4a1500, 0x4e0d10, "music/jingle_levelstart.mp3")
    e.ops({
        0x4a1505: "68008a5100",
    })
    e.calls(0x413f70, 0x4a150a)
    e.calls(0x438690, 0x43b259)
    e.calls(0x472390, 0x43b2ee)
    e.calls(0x439cd0, 0x43b2f5)
    e.calls(0x438a80, 0x43b2fc)
    e.table(0x4e09a4+8, 0x435fd0)
    e.calls(0x406950, 0x408dea)
    e.ops({
        0x408df1: "7475", 0x408e23: "8b4f34", 0x408e31: "ff5208", 0x408e68: "8b5748",
        0x408e76: "0f83a3000000", 0x408e89: "8b4f14", 0x408e90: "8b4f30", 0x408e99: "ff520c",
        0x408ea1: "ff501c", 0x408eb7: "ff5208", 0x408ebb: "8b4f10", 0x408ed1: "ff5218",
        0x408ed5: "8b4f18", 0x408ee6: "ff5218", 0x408f50: "8b4f18", 0x408f57: "8b4f34",
        0x408f65: "ff5208", 0x408f94: "8b4f14", 0x408fa4: "ff5218", 0x408fa8: "8b4f10",
        0x408fb8: "ff5218", 0x408fc0: "885f51",
    })

    # Incoming show +9c / hide +98 and creation of the actual episode intro.
    g.calls(0x1000a570, 0x1000a482)
    g.calls(0x1000a850, 0x1000a5b6)
    g.calls(0x10010910, 0x10010212)
    g.calls(0x1000ec20, 0x10010955)
    g.calls(0x10010520, 0x1000f054)
    g.calls(0x10010e30, 0x10010563)
    g.table(0x100a3908+8, 0x1000f010)
    g.table(0x100a39d0+0x98, 0x10011540, 0x10011500)
    g.table(0x100a41f0+0x34, 0x10009d10, 0x10009da0)
    g.table(0x100a41f0+0x44, 0x10009c00, 0x10009780)
    g.ops({
        0x1000a88f: "c706f0410a10", 0x10009c01: "8b4920", 0x10009781: "8b4934",
        0x1001095a: "c70608390a10", 0x1000eca1: "895e28", 0x1000f082: "8b7c2440",
        0x1000f08e: "ff5210", 0x1000f0aa: "8918", 0x1000f0ba: "ff520c", 0x1000f0c6: "ff5208",
        0x10010568: "c706d0390a10", 0x10010e83: "897e04", 0x10011516: "8b7104",
        0x10011556: "8b7104", 0x1000ef0b: "8d6e28", 0x1000ef3e: "894648", 0x1000ef5c: "8bc8",
        0x1000ef74: "ff5234", 0x1000ef91: "8b4648", 0x1000efa6: "ff5038", 0x1000efae: "ff5224",
        0x1000efbd: "c7464800000000",
    })
    g.calls(0x1000eef0, 0x10011521)
    g.calls(0x1000ef90, 0x10011561)
    g.calls(0x10010490, 0x1000ef13)
    g.calls(0x10011c70, 0x100104d5)
    g.calls(0x10001f70, 0x10011ca3)
    g.calls(0x10004e20, 0x10001fa2)
    g.calls(0x10011ff0, 0x1000ef5e)
    g.table(0x100a39a4+8, 0x10011ee0)
    g.table(0x100a39a4+0x18, 0x10011f20, 0x10011fc0, 0x10001e50, 0x10004ef0, 0x10011eb0)
    g.ops({
        0x10004ed5: "896e08", 0x100104da: "c706a4390a10", 0x10011cc9: "885e3c895e40",
        0x10011cda: "c744243420030000c744243858020000", 0x10011ee5: "8b4e44", 0x10011ef5: "ff522c",
        0x10011efd: "ff500c", 0x10011f05: "ff5230", 0x10011f0e: "e92d35ffff",
    })

    # HUD before the episode title. Attach six XML panels at GUI creation.
    g.calls(0x10010910, 0x10010212)
    g.table(0x100a3908+0x10, 0x1000f230)
    g.table(0x100a41f0+8, 0x10009e20)
    g.ops({
        0x10010246: "ff5210", 0x10009d46: "8b7e0c8b5704", 0x10009d71: "896f048b45045f8928",
        0x10009e36: "8b303b770c", 0x10009e40: "8b4e088b11ff52088b363b770c75f1",
        0x1000f148: "8b75288b3e", 0x1000f155: "ff5708", 0x10011cb6: "8a15f0650c10",
        0x10011d58: "8a1516660c10668b0d14660c10", 0x100c65f0: "80", 0x100c6614: "222321",
    })
    for name, ref, ptr, parse, attach in (
        ("menucentertop", 0x1000f284, 0x100a3d18, 0x1000f292, 0x1000f2a4),
        ("menuleft", 0x1000f2e8, 0x100a3d00, 0x1000f2ee, 0x1000f30b),
        ("menu_bubble", 0x1000f34f, 0x100a3ce8, 0x1000f355, 0x1000f36a),
        ("menuleft_bar", 0x1000f3ae, 0x100a3ccc, 0x1000f3b4, 0x1000f3c9),
        ("menuright", 0x1000f40d, 0x100a3cb4, 0x1000f413, 0x1000f428),
        ("menu", 0x1000f46c, 0x100a3ca0, 0x1000f47a, 0x1000f48f),
    ):
        g.xml(ref, ptr, "dialogs\\"+name+".xml")
        g.calls(0x10004f60, parse)
        g.ops({attach:"ff5034" if name=="menucentertop" else "ff5234"})

    # SetLevelSizeMsg posts addScore(0,0,0); disabled World skips the
    # timer. Right panel uses the score packet's reachable and minquota.
    l.table(0x1002760c+8, 0x10008240)
    l.ops({0x100083f5: "c7000c760210", 0x1000826d: "ff904c010000"})
    e.table(0x4e07b8+0x14c, 0x4409f0)
    e.calls(0x438070, 0x440a26)
    e.table(0x4e09f8+8, 0x435da0)
    e.table(0x4e09ec+8, 0x435d50)
    e.calls(0x438a80, 0x43b2fc)
    wide(e, 0x40d657, 0x4e71a0, "reachable")
    wide(e, 0x40d791, 0x4e718c, "minquota")
    e.ops({
        0x40d6ed: "894110", 0x40d827: "89411c", 0x440a0f: "6a006a00899084000000",
        0x440a1c: "6a00", 0x438101: "c700f8094e00", 0x43815c: "8b5110895614",
        0x43816c: "8b511c5189561c", 0x435dcd: "ff90d4000000", 0x435d7d: "ff90e0000000",
        0x43b2dc: "0f84b7000000",
    })
    g.table(0x100a39d0+0xd4, 0x10011360, 0x1000ec10, 0x1000ec10, 0x10011310)
    g.calls(0x1000f710, 0x1001133e)
    g.calls(0x1000f730, 0x1001139e)
    g.calls(0x10015a20, 0x1000f7a6, 0x1000f80c, 0x1000f8bf)
    g.calls(0x10015c20, 0x1000f7be)
    wide(g, 0x100686b0, 0x100a3520, "trickcount")
    wide(g, 0x100686d0, 0x100a3508, "bonuscount")
    wide(g, 0x10015ac4, 0x100a3d68, "/")
    g.ops({
        0x10011326: "8b4424148b50088b70048b41042bd652", 0x1000f78b: "85ed", 0x1000f795: "7514",
        0x1000f7ab: "8b44244085c075108b4424308b78386a00", 0x10015a3c: "8b0d00d70c10",
        0x10015c3a: "8b0d14d70c10", 0x100686b5: "6800d70c10", 0x100686d5: "6814d70c10",
    })

    # GUI-only zero-delta queue: 0 -> 1 -> 6 -> 2. Mode 1 enables
    # trickcount blinking, mode 2 disables it and writes the colored quota.
    g.calls(0x1000fab0, 0x1000f0f0)
    g.table(0x1000fb34, 0x1000fac2, 0x1000fadd, 0x1000faed)
    g.calls(0x1000f7d0, 0x1000fade)
    g.calls(0x1000f830, 0x1000faef)
    g.calls(0x10014e00, 0x1000f89c)
    g.calls(0x100091f0, 0x10015bde)
    g.table(0x100a5228+8, 0x100092a0, 0x1000c8e0)
    g.ops({
        0x1000fac9: "c743180100000089730c", 0x1000f807: "6a01525051",
        0x1000f812: "c7431402000000c74310e8030000c7431806000000",
        0x1000fa88: "568b700c03f13bf25e73108b481489481889500cc74010ffffffff",
        0x1000f8ba: "6a00525051", 0x10014e18: "8b4424283bc1",
        0x10014e26: "c644241085c6442411b0b36e7c16", 0x100091f0: "884816c6401501",
        0x100092a0: "8a411684c0741f8b51188b44240481c2a70000003bd0730e",
        0x100092b8: "8941188a411584c00f94c0884115", 0x1000c8f7: "8a411584c0",
        0x1000549c: "ff5008", 0x100054b4: "ff500c",
    })

    # Stack locals, literals, lookup arguments, drawable creation and positions.
    for site, ptr, value in [
        (0x10012017, 0x100a371c, "titlename"), (0x10012028, 0x100a3700, "title_shadow"),
        (0x10012042, 0x100a36f4, "logo"), (0x10012059, 0x100a36e4, "jowood"),
        (0x10012070, 0x100a36d0, "presents"), (0x10012087, 0x100a36b0, "presents_shadow"),
        (0x1001209e, 0x100a36a8, "in"), (0x100120b5, 0x100a3694, "in_shadow"),
        (0x100120d2, 0x100a3664, "gui/logo/logo_main.tga"),
        (0x100120ec, 0x100a3634, "gui/logo/JWD_vienna.tga"),
        (0x10012106, 0x100a36d0, "presents"), (0x10012120, 0x100a36a8, "in"),
        (0x1001213a, 0x100a3628, "title"), (0x10012154, 0x100a3614, "briefing"),
        (0x1001216e, 0x100a35fc, "levelstart"), (0x10012188, 0x100a35e0, "intro_verybig"),
        (0x100121a2, 0x100a35cc, "intro_big"), (0x100121b9, 0x100a35b0, "intro_medium"),
    ]:
        wide(g, site, ptr, value)
    g.ops({
        0x10012013: "8d44245c", 0x1001201d: "8bd9", 0x10012024: "8d4c243c", 0x1001203e: "8d542440",
        0x10012055: "8d442444", 0x1001206c: "8d4c2458", 0x10012083: "8d542464",
        0x1001209a: "8d442470", 0x100120b1: "8d4c247c", 0x100120c8: "83c440",
        0x100120cb: "8d942494000000", 0x100120e5: "8d8424ac000000", 0x100120ff: "8d8c24a0000000",
        0x10012119: "8d9424b8000000", 0x10012133: "8d8424a8000000", 0x1001214d: "8d8c24b4000000",
        0x10012167: "8d9424a8000000", 0x10012181: "8d8424bc000000", 0x1001219b: "83c440",
        0x1001219e: "8d4c247c", 0x100121b5: "8d54247c", 0x100121cc: "83c410", 0x10012213: "ff5044",
        0x10012217: "8b8c248c000000", 0x10012226: "8b942490000000", 0x10012249: "ff500c",
        0x1001224d: "8b8c2494000000", 0x10012258: "8b54247c", 0x1001227c: "ff500c",
        0x10012280: "8b8c24a4000000", 0x1001228f: "8b54247c", 0x100122b2: "ff500c",
    })
    g.calls(0x10002490, 0x100122db, 0x100122fe)
    g.calls(0x100020a0, 0x10012318, 0x10012332)
    g.calls(0x10002300, 0x1001243f, 0x1001249d, 0x100124f2, 0x10012553, 0x100125a8, 0x1001260b)
    g.calls(0x10002590, 0x10012642, 0x1001265d, 0x10012691, 0x100126ac,
            0x100126e0, 0x100126fb, 0x1001272f, 0x1001274a)
    g.ops({
        0x100122b6: "8b8c2498000000", 0x100122c6: "8b542438", 0x100122e1: "8b8c24a8000000",
        0x100122f1: "8b542434",
        0x10012337: "8b8424c80000008bb424dc000000f7d8898424d0000000ba2003000083c6328bc22b8424d80000008bcef7d9d1e8",
        0x1001236e: "c78424d400000064000000", 0x1001238b: "c78424b4000000ceffffff",
        0x10012396: "89942498000000", 0x100123d0: "8b8c248c000000",
        0x100123e4: "c78424b80000002c010000c78424c4000000e0fcffffc78424c80000005e010000",
        0x1001241f: "c744244c32000000c784248c0000005e010000c78424e00000002c010000",
        0x10012473: "8b8c248c000000", 0x100124bc: "8b942498000000", 0x10012526: "8b8c249c000000",
        0x10012572: "8b942490000000", 0x100125de: "8b8c2494000000", 0x10012624: "be20030000",
        0x10012629: "2bf0", 0x10012631: "d1ee", 0x10012638: "c744245864000000",
        0x10012670: "83c006", 0x10012681: "83c204",
    })
    g.calls(0x100026d0, 0x1001276c, 0x100127ae, 0x100127d0, 0x100127fe,
            0x10012855, 0x10012883, 0x100128b1, 0x10012908, 0x10012939, 0x10012990,
            0x100129be, 0x10012a0a, 0x10012a43, 0x10012a89, 0x10012ac5, 0x10012b08)
    g.ops({
        0x10012759: "8d43015053518b4c2440", 0x10012797: "8d4301", 0x100127a1: "8b4c2450",
        0x100127bd: "8d4301", 0x100127c3: "8b4c244c",
        0x100127e2: "8d83b80b0000508d83c409000050518b4c2440",
        0x1001282d: "8d83b80b0000508d83c4090000", 0x10012840: "8b4c2450",
        0x10012867: "8d83b80b0000508d83c409000050518b4c244c",
        0x10012895: "8d83b80b0000508d83c409000050518b4c2444",
        0x100128d5: "8d837c1500005083c1048d83881300005051894c24388b4c2458",
        0x1001291d: "8d837c150000508d838813000050518b4c2454",
        0x1001295d: "8d837c1500005083c1048d83881300005051894c24388b4c2448",
        0x100129a2: "8d837c150000508d838813000050518b4c2470",
        0x100129da: "8d834c1d0000508944245c8d83581b000050518b4c2448",
        0x100129f8: "c744242c24030000", 0x10012a22: "8d83581b0000", 0x10012a31: "c744242c20030000",
        0x10012a64: "8d83581b0000", 0x10012a6c: "8b4c2458", 0x10012a77: "c744247ce4fcffff",
        0x10012aa0: "8d83581b0000", 0x10012aa8: "c7442478e0fcffff", 0x10012abc: "8b542454",
        0x10012aeb: "81c3401f00005352518b4c2444", 0x10012b18: "895f40",
    })
    g.calls(0x10001e80, 0x1000270e)
    g.calls(0x10001e60, 0x10001e8a)
    g.table(0x100a51ac+8, 0x10001ec0)
    g.ops({
        0x10002713: "c700ac510a10", 0x10002778: "c21800", 0x10001e60: "8948082bca",
        0x10001e6b: "89500489480c", 0x10001eb1: "2bcf2bd6", 0x10001eb6: "894820895024",
        0x10001eed: "7314", 0x10001f13: "3b750072028bc5", 0x10001f24: "2bf20fafc699f7fb034110",
        0x10001f36: "0fafc699f7fb", 0x10001f50: "ff5024", 0x10001f5f: "0f94c0",
    })

    # Full key blacklist, mouse bit gate, timeout, ack and receiver.
    g.calls(0x10011dd0, 0x10011eca, 0x10011fa7, 0x10011fdd)
    g.ops({
        0x1000f043: "8944241c", 0x1000f0ea: "8b74241c", 0x1000f0f5: "8b4d4885c974068b0156ff5028",
        0x10011ebe: "3b7740760c8a473c84c07505", 0x10011f3a: "833801",
        0x10011f45: "75658a513c84d2755e8b4004",
        0x10011fc5: "8a5804b20184da751584500674108a413c84c07509", 0x10011df7: "c70078350a10",
        0x10011e47: "8b4f08", 0x10011e56: "ff5248", 0x10011e62: "ff5208", 0x10011e81: "c6473c01",
        0x10011c4d: "ff9094000000", 0x1000f16f: "8b4d28", 0x1000f17e: "ff5048",
        0x1000f18a: "ff5018", 0x1000f1aa: "ff5048", 0x1000f1b6: "ff501c", 0x1000f1d4: "890e",
    })
    site = 0x10011f51
    for vk in [9, 0x12, 0x11, 0xa2, 0xa3, 0xa0, 0xa1, 0x10,
               0x5b, 0x5c, 0x14, 0xa4, 0xa5, 0x90]:
        cmp = bytes([0x83,0xf8,vk]) if vk < 128 else b"\x3d"+struct.pack("<I",vk)
        end = site + len(cmp) + 2
        g.check(site, cmp + bytes([0x74, 0x10011fac-end]))
        site = end
    g.table(0x100a3578+8, 0x10011c20)
    e.calls(0x4370d0, 0x43b07c)
    e.calls(0x43e9e0, 0x437117)
    e.table(0x4e07b8+0x94, 0x4417a0)
    e.calls(0x42d7b0, 0x441846)
    e.table(0x4e17cc+8, 0x43e990)
    e.ops({
        0x436207: "8b490c", 0x436220: "ff5218", 0x43b078: "89742428", 0x43711c: "c706b8074e00",
        0x43ea3a: "897e14", 0x43b148: "8b4e0c", 0x43b162: "ff500c", 0x43b191: "8b4c2428",
        0x43b1a3: "ff5208", 0x4417bc: "8b4f14", 0x4417c9: "ff503084c00f85a5000000",
        0x4397d0: "8a8188000000", 0x4417d9: "c6808800000001", 0x4417ec: "c700cc174e00",
        0x42d7b1: "8b4908", 0x441854: "ff5208", 0x44187e: "b001", 0x43e9bd: "ff9098000000",
    })
    print(f"Static checks: game.exe {e.count}, GFXEngine.dll {g.count}, Loader.dll {l.count}")


def verify_media(data):
    def archive(file, sha):
        path = data/file
        if hashlib.sha256(path.read_bytes()).hexdigest() != sha:
            raise ValueError(f"{file}: expected release SHA256 {sha}")
        return zipfile.ZipFile(path)

    def label(z, name, category, key):
        node = ET.fromstring(z.read(name))
        matches = [it.get("text") for it in node.findall("string")
                   if it.get("category") == category and it.get("name") == key]
        if len(matches) != 1 or not matches[0]:
            raise ValueError(f"{name}: expected one {category}/{key}")
        return matches[0]

    with archive("gamedata.bnd", "075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42") as z:
        for category, key in [("levelstart","in"), ("levelstart","presents"),
                              ("loading","analyse"), ("loading","loading")]:
            label(z, "generic/strings.xml", category, key)
        # Menu artwork is registered before the 8-second title and remains
        # on the same display list until the HUD is disposed.
        for key, offset, sprite in (
            ("menucentertop", "123/506", "interface_center_top"),
            ("menuleft", "0/530", "interface_left_bottom"),
            ("menu_bubble", "0/466", "interface_left_bubble_norm"),
            ("menuleft_bar", "85/482", "interface_bar_dialog"),
            ("menuright", "581/471", "interface_right"),
            ("menu", "123/511", "interface_center"),
        ):
            node = ET.fromstring(z.read(f"dialogs/{key}.xml"))
            if (node.get("offset"), node.get("gfx")) != (offset, f"gui/ingame/{sprite}.tga"):
                raise ValueError(f"{key}: wrong HUD canvas or position")
        right = ET.fromstring(z.read("dialogs/menuright.xml"))
        for key, offset, size, color, caption in (
            ("time", "84/20", "90/29", "122/182/182", "notimelimit"),
            ("quota", "65/85", "52/34", "255/255/255", None),
            ("percent", "118/85", "16/32", "255/255/255", "percent"),
            ("trickcount", "163/62", "49/29", "240/240/0", None),
            ("bonuscount", "163/96", "47/29", "255/160/0", None),
        ):
            field = right.find(f"./text[@name='{key}']")
            if field is None or (field.get("offset"), field.get("size"), field.get("color")) != (offset, size, color):
                raise ValueError(f"{key}: unexpected field")
            captions = [item.get("text") for item in field.findall("caption")]
            if captions != ([caption] if caption else []):
                raise ValueError(f"{key}: unexpected initial caption")
        for key, value in (("notimelimit", "--:--"), ("percent", "%")):
            if label(z, "generic/strings.xml", "string", key) != value:
                raise ValueError(f"{key}: unexpected generic caption")
        titles = {Path(p).stem:label(z, p, "briefing", "title") for p in z.namelist()
                  if p.startswith("dialogs/briefing/") and p.endswith(".xml")}
        if len(titles) != 17 or len(set(titles.values())) != 17:
            raise ValueError("expected 17 distinct release titles")
        for key in ["level_peep","level_sofa","level_mail"]:
            print(key, titles[key])
    with archive("gfxdata.bnd", "c70da0381aa72777278ea23fc57f6573c11cdcb7f0d8d027dfe3c2439fbebe24") as z:
        images = {"loading.tga":(800,600,24), "gui/logo/JWD_vienna.tga":(510,283,16),
                  "gui/logo/logo_main.tga":(358,207,32), "gui/progress_back.tga":(372,51,16),
                  "gui/progress_front.tga":(372,51,16)}
        images.update({"gui/ingame/"+name+".tga": dims for name, dims in (
            ("interface_center_top", (458,5,16)), ("interface_left_bottom", (85,70,16)),
            ("interface_left_bubble_norm", (85,64,16)), ("interface_bar_dialog", (38,118,16)),
            ("interface_right", (219,129,16)), ("interface_center", (458,89,16)),
        )})
        for path, dimensions in images.items():
            if struct.unpack_from("<HHB", z.read(path), 12) != dimensions:
                raise ValueError(f"{path}: unexpected TGA header")
    print("Release BND checks: 17 titles, 6 shared strings, 6 HUD panels, 5 HUD fields, 11 TGA headers")


if __name__ == "__main__":
    if len(sys.argv) not in (2,3):
        raise SystemExit(__doc__)
    verify(Path(sys.argv[1]))
    if len(sys.argv) == 3:
        verify_media(Path(sys.argv[2]))

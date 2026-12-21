"""Static check for actionable Build 84 Mail soap and toilet recipes."""
import argparse
import hashlib
from pathlib import Path
import xml.etree.ElementTree as ET
import zipfile

from verify_input_b84 import PE
from verify_wrong_floor_b84 import verify_wrong_floor


def verify_game(p):
    # Held floor Combine uses region's hotspot, never mouse X/Y.
    p.check(0x407165, "8b4818 894d10 8b501c 895514")
    p.check(0x407891, "894708 884f18 895f14 895f10")  # held object: offset is zero
    p.call(0x440359, 0x4454a0)
    p.call(0x44037f, 0x4484d0)
    p.call(0x4403b2, 0x472dc0)
    p.call(0x4403de, 0x447730)
    # Positive room + inventory: point and room into a GoToThenJob.
    p.call(0x4367ed, 0x44b540)
    p.call(0x436828, 0x44b9f0)
    p.word32(0x4e1a48+8, 0x44b750)
    p.call(0x44b7d5, 0x444b00)
    p.call(0x44b7ee, 0x444690)
    p.check(0x44b7f3, "8b4e10 3b08 750f 8b5614 3b5004 7507")
    p.call(0x44b897, 0x4757a0)
    p.call(0x44b8b0, 0x444d30)
    p.call(0x44b8ed, 0x444d30)
    # Combine first pass: room, held item, no object => owner laydown.
    p.check(0x44b0ed, "396c241c 0f84c3020000 396c2428 0f8409010000")
    p.check(0x44b103, "8a5604 52 55 51 8b0d50965100")
    p.call(0x44b141, 0x477f60)
    p.check(0x44b157, "6a01")
    p.call(0x44b171, 0x444d30)
    p.check(0x4a76b0, "6840194e00 6850965100")
    p.wide(0x4e1940, "laydown")
    # With a GLObject instead (toilet), apply the item-key action to it.
    p.call(0x44b093, 0x477f60)
    p.call(0x44b0ba, 0x444d30)
    # Combine's resume: consume only remove=true ingredients, set the
    # positive result's position, place on declared layer, emit SFX 0.
    p.call(0x44b41f, 0x449f80)
    p.call(0x44a03c, 0x437ac0)
    p.call(0x44a0d5, 0x438c80)
    p.check(0x44a144, "6a20")
    p.call(0x44a146, 0x43c2b0)
    p.call(0x44a20f, 0x444670)
    p.check(0x44a224, "8b4720 50")
    p.call(0x44a243, 0x43ab40)
    p.call(0x43aeb4, 0x439fe0)
    p.call(0x44a297, 0x449d10)
    p.check(0x44a29c, "84c0 7408 55 8bcb")
    p.call(0x44a2a3, 0x438550)


def verify_assets(path):
    assert hashlib.sha256(path.read_bytes()).hexdigest() == "075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42"
    with zipfile.ZipFile(path) as game:
        def fragments(name):
            text = game.read(name).decode("windows-1252").split("?>", 1)[-1]
            return ET.fromstring("<fragments>" + text + "</fragments>")
        root = fragments("level_mail/combine.xml")
        layout = fragments("level_mail/level.xml").find("level")
        objects = fragments("level_mail/objects.xml")
        actor = fragments("generic/objects.xml").find("./actor[@name='woody']")
        anims = fragments("generic/anims.xml")
        lay = actor.find("./action[@name='laydown']")
        assert lay.attrib == dict(name="laydown", actor="woody", actoranim="laydown", actornextanim="smile", time="auto", noise="0")
        a = anims.find(".//animation[@name='laydown']")
        assert a.attrib["type"] == "oneshot" and len(a.findall("frame")) == 4
        for room, hotspot in (("toi", "496/420"), ("kit", "347/410")):
            key = f"{room}/groundsoap"
            positive = root.find(f"./combination[@name='{key}']")
            assert positive.attrib == dict(name=key, trick="true")
            assert [i.attrib for i in positive.findall("ingredient")] == [
                dict(name=room, remove="false"), dict(name="soap", remove="true")]
            r = layout.find(f"./room[@name='{room}']")
            f = r.find(f"./floor[@hotspot='{hotspot}']")
            assert f is not None and f.get("wall") != "true"
            assert layout.find(f".//object[@name='{key}']") is None
            assert objects.find(f"./object[@name='{key}']").get("gfx") == "toi/groundsoap"
        toilet = root.find("./combination[@name='toi/toiletstuffed']")
        assert toilet.attrib == dict(name="toi/toiletstuffed", trick="true")
        assert [i.attrib for i in toilet.findall("ingredient")] == [
            dict(name="toi/toilet", remove="true"), dict(name="toiletpaper", remove="true")]
        fixture = objects.find("./object[@name='toi/toilet']")
        assert fixture.find("./hotspot[@name='woody']").get("offset") == "530/397"
        use = fixture.find("./action[@name='toiletpaper']")
        assert use.attrib == dict(name="toiletpaper", actor="woody", actoranim="use_low", objanim="ms",
                                  objnextanim="ms", actornextanim="smile", time="23", noise="0")
    print("MAIL_PRODUCER_ASSETS_OK two soap hotspots + toiletpaper action")


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("game", type=Path)
    cli.add_argument("loader", type=Path)
    cli.add_argument("gamedata", type=Path)
    args = cli.parse_args()
    p = PE(args.game, "21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f")
    verify_wrong_floor(p)
    before = p.checks
    verify_game(p)
    p.done()
    l = PE(args.loader, "14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f")
    l.check(0x10009f8d, "c7461001000000")
    l.check(0x10009fba, "7441")
    l.done()
    verify_assets(args.gamedata)
    print("MAIL_PRODUCERS_STATIC_OK", p.checks-before, "extra game.exe checks")

#!/usr/bin/env python3
"""Build the launcher's standard game: one copy's levels, pictures and sounds with another copy's texts.

  python android/make_standard_data.py --base ORIGINAL/data --texts TRANSLATED/data --roles ENGLISH/data --fonts DIR --logo OTHER/data NEW_DATA

--roles gives fonts.xml, --fonts the TTF files that hold the translation's letters.
All sources are only read. NEW_DATA must not exist yet and stays out of the repository.
"""
import argparse
import html
from pathlib import Path
import re
import shutil
import struct
import sys
import zipfile

STRING = re.compile(r'<string\s+name="([^"]*)"\s+category="([^"]*)"\s+text="([^"]*)"')
# Texts the Russian copy lacks.
EXTRA = {("generic/strings.xml", "camera"): "Камера соседа", ("level_barbecue/strings.xml", "walkman"): "плеер"}
COMMENT = re.compile(r"<!--.*?-->", re.S)


def decode(data):
    if data[:2] in (b"\xff\xfe", b"\xfe\xff"):
        return data.decode("utf-16")
    try:
        return data.decode("utf-8-sig")
    except UnicodeDecodeError:
        return data.decode("cp1250")


def strings(text):
    return {(m[1], m[2]): m[3] for m in STRING.finditer(COMMENT.sub("", text))}


def plain(text):
    return text.replace("ё", "е").replace("Ё", "Е")  # these fonts have no such letter


def family(ttf):
    data = ttf.read_bytes()
    for i in range(struct.unpack_from(">H", data, 4)[0]):
        tag, _, at, _ = struct.unpack_from(">4sIII", data, 12 + 16 * i)
        if tag == b"name":
            count, base = struct.unpack_from(">HH", data, at + 2)
            for k in range(count):
                platform, _, _, ident, size, offset = struct.unpack_from(">6H", data, at + 6 + 12 * k)
                if platform == 3 and ident == 1:
                    return data[at + base + offset:at + base + offset + size].decode("utf-16-be")
    sys.exit(f"{ttf} has no family name")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for name in ("base", "texts", "roles", "fonts", "logo"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("target", type=Path)
    args = parser.parse_args()
    if args.target.exists():
        sys.exit(f"{args.target} already exists")
    args.target.mkdir(parents=True)
    faces = {p.stem.lower(): (p, family(p)) for p in sorted(args.fonts.iterdir()) if p.suffix.lower() == ".ttf"}

    def role(match):
        old = match[1].lower()
        stem = "acmesa" if "secret agent" in old else "bluehigc" if "condensed" in old else "bluehigh" if "blue highway" in old else None
        return f'file="{faces[stem][1]}"' if stem else match[0]

    missing, done = [], 0

    # The base lists no tutorials although it has them; quotas as in the mods that do.
    def catalog(text):
        text = re.sub(r'\s*<level\s+name="tutorial_\d"[^>]*/>', "", text)
        rows = "".join(f'\n\t\t<level name="tutorial_{n}" state="playable" reachable="{r}" minquota="{q}" time="0"/>'
                       for n, r, q in ((1, 1, 100), (2, 2, 97), (3, 1, 100)))
        return re.sub(r'(<set\s+name="tutorial"[^>]*>)', lambda m: m[1] + rows, text, count=1)

    with zipfile.ZipFile(args.base / "gamedata.bnd") as base, zipfile.ZipFile(args.texts / "gamedata.bnd") as texts, \
            zipfile.ZipFile(args.roles / "gamedata.bnd") as roles, \
            zipfile.ZipFile(args.target / "gamedata.bnd", "w", zipfile.ZIP_DEFLATED) as new:
        have = set(texts.namelist())
        for item in base.infolist():
            data = base.read(item)
            if item.filename == "fonts.xml":
                body = re.sub(r"<install[^>]*/>\s*", "", decode(roles.read(item.filename)))
                body = re.sub(r'file="([^"]*)"', role, body)
                data = re.sub(r"(<fonts[^>]*>)", lambda m: m[1] + "".join(
                    f'\n\t<install file="{p.name}"/>' for p, _ in faces.values()), body, count=1).encode("utf-8")
            elif item.filename == "leveldata.xml":
                data = re.sub(r"<\?xml[^>]*\?>", '<?xml version="1.0"?>', catalog(decode(data))).encode("utf-8")
            elif item.filename.endswith(".xml") and item.filename in have:
                old = decode(data)
                wanted = strings(old)
                if wanted:
                    ready = strings(decode(texts.read(item.filename)))

                    def translate(match):
                        nonlocal done
                        key = match[1], match[2]
                        # "use X with Y" has forms of its own; the plain name is the nearest one.
                        text = ready.get(key) or (ready.get((key[0], "name")) if key[1] == "with" else None) \
                            or EXTRA.get((item.filename, key[0]))
                        if text is None:
                            if match[3].strip():
                                missing.append(f"{item.filename}: {key[0]} {key[1]} = {html.unescape(match[3])[:60]}")
                            return match[0]
                        done += 1
                        return f'<string name="{key[0]}" category="{key[1]}" text="{plain(text)}"'

                    data = re.sub(r"<\?xml[^>]*\?>", '<?xml version="1.0"?>', STRING.sub(translate, old)).encode("utf-8")
            new.writestr(item, data)
    shutil.copyfile(args.base / "sfxdata.bnd", args.target / "sfxdata.bnd")
    logo = "gui/logo/logo_main.tga"
    with zipfile.ZipFile(args.logo / "gfxdata.bnd") as source:
        picture = source.read(logo)
    with zipfile.ZipFile(args.base / "gfxdata.bnd") as old, \
            zipfile.ZipFile(args.target / "gfxdata.bnd", "w", zipfile.ZIP_DEFLATED) as new:
        for item in old.infolist():
            new.writestr(item, picture if item.filename == logo else old.read(item))
    shutil.copyfile(args.roles / "game.xml", args.target / "game.xml")
    for path, _ in faces.values():
        shutil.copyfile(path, args.target / path.name)
    print(f"{done} texts translated, {len(missing)} left")
    print("\n".join(missing[:40]))


if __name__ == "__main__":
    main()

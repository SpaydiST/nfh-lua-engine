"""Copy a game data folder and list all fourteen classic levels in the copy.

    python make_campaign_data.py SOURCE_DATA NEW_DATA

The source is only read.
"""
import re
import shutil
import sys
import zipfile
from pathlib import Path

# Quotas a lesson can be won with; Build 84 ends it by its own director.
TUTORIALS = (("tutorial_1", 1, 100), ("tutorial_2", 2, 97), ("tutorial_3", 1, 100))
SETS = (
    ("set01", "set02", (("peep", 4, 50, 3600), ("sofa", 6, 55, 3600), ("mail", 6, 60, 3600),
                        ("pie", 7, 65, 4320), ("piano", 8, 70, 4320), ("bath", 9, 75, 4320))),
    ("set02", "set03", (("art", 7, 60, 5040), ("suntan", 6, 65, 5040), ("pig", 7, 70, 5040), ("barbecue", 6, 75, 5040))),
    ("set03", None, (("laundry", 8, 60, 7200), ("fitness", 10, 65, 7200), ("DIY", 8, 70, 7200), ("hunter", 9, 75, 7200))),
)


def catalog(old):
    """Rows the source already has keep their own numbers."""
    rows = {m[1]: m[0] for m in re.finditer(r'<level name="([^"]+)"[^>]*/>', old)}
    out = ['<?xml version="1.0"?>', "<leveldata>", '\t<set name="tutorial" state="playable">']
    for name, reachable, quota in TUTORIALS:
        out.append("\t\t" + rows.get(name, f'<level name="{name}" state="playable" reachable="{reachable}" minquota="{quota}" time="0"/>'))
    out.append("\t</set>")
    for name, following, levels in SETS:
        out.append(f'\t<set name="{name}"' + (f' nextset="{following}"' if following else "") + ' state="playable">')
        for level, reachable, quota, time in levels:
            out.append("\t\t" + rows.get(f"level_{level}", f'<level name="level_{level}" state="playable" reachable="{reachable}" '
                                         f'minquota="{quota}" time="{time}"/>'))
        out.append("\t</set>")
    return "\r\n".join(out + ["</leveldata>", ""])


def main():
    source, target = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()
    if target == source or source in target.parents:
        sys.exit("Choose a new folder outside the source")
    target.mkdir(parents=True, exist_ok=True)
    if any(target.iterdir()):
        sys.exit(f"{target} is not empty")
    for file in source.iterdir():
        if file.name.lower() == "gamedata.bnd" or not file.is_file():
            continue
        shutil.copy2(file, target / file.name)
    with zipfile.ZipFile(source / "gamedata.bnd") as old, zipfile.ZipFile(target / "gamedata.bnd", "w", zipfile.ZIP_DEFLATED) as new:
        for item in old.infolist():
            data = old.read(item)
            if item.filename == "leveldata.xml":
                text = data.decode("utf-16" if data[:2] in (b"\xff\xfe", b"\xfe\xff") else "utf-8-sig")
                data = catalog(text).encode()
            new.writestr(item, data)
    print(target)


main()

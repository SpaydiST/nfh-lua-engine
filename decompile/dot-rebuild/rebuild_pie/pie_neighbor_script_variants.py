#!/usr/bin/env python3
"""Check semantic binding with repacked XML and corrupted in-scope copies only."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
from zipfile import ZIP_DEFLATED, ZipFile

OBJECTS = "level_pie/objects.xml"
ANIMS = "level_pie/anims.xml"
TRICKS = "level_pie/tricks.xml"
GENERIC = "generic/anims.xml"

CHANGES = {
    "no-icon": (OBJECTS, b'<icon name="basin"', b'<icon name="unrelated"'),
    "wrong-user": (OBJECTS, b'name="shave" actor="neighbor"', b'name="shave" actor="woody"'),
    "wrong-literal": (OBJECTS, b'time="189"', b'time="188"'),
    "missing-end": (OBJECTS, b'actornextanim="spit"', b'actornextanim="unbound"'),
    "duplicate": (OBJECTS, b'<action name="eat" actor="neighbor"',
                  b'<action name="eat" actor="neighbor" time="42"/><action name="eat" actor="neighbor"'),
    "repair-takes-precedence": (OBJECTS, b'<object name="kit/microwavedirty" gfx="kit/dirtymicrowave">',
        b'<object name="kit/microwavedirty" gfx="kit/dirtymicrowave"><action name="repair" actor="neighbor" time="1"/>'),
    "missing-begin": (ANIMS, b'<animation name="cook_no_bing"', b'<animation name="unbound"'),
    "wrong-auto": (ANIMS, b'<animation name="eatcake" type="oneshot"', b'<animation name="eatcake" type="loop"'),
    "missing-trick": (TRICKS, b'<trick name="kit/foamcream"', b'<trick name="unrelated"'),
    "no-generic": (GENERIC, None, None),
}


def run_cases(executable, source):
    with ZipFile(source) as archive:
        members = {k: archive.read(k) for k in (OBJECTS, ANIMS, TRICKS, GENERIC)}
    with TemporaryDirectory() as work:
        paths = []
        # The positive case has no leveldata, world, graphics or sound archive
        # and a whitespace-only XML change. This is a script binder, not a mount.
        for case, (part, old, new) in {"valid": (OBJECTS, b'<icon name="basin"', b'  <icon name="basin"'),
                                       **CHANGES}.items():
            if old and members[part].count(old) != 1:
                raise ValueError(f"{case}: input is not the expected XML fixture")
            path = Path(work) / (case + ".bnd")
            paths.append(path)
            with ZipFile(path, "w", compression=ZIP_DEFLATED) as out:
                for key, raw in members.items():
                    if key != part:
                        out.writestr(key, raw)
                    elif old:
                        out.writestr(key, raw.replace(old, new))
        subprocess.run([executable.resolve(), *paths], check=True)
    print(f"Pie neighbor: repacked XML accepted, {len(CHANGES)} malformed profiles rejected")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("gamedata", type=Path)
    args = parser.parse_args()
    run_cases(args.executable, args.gamedata)

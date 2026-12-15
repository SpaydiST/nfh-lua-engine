#!/usr/bin/env python3
"""Exercise the compiled Pie stock test on in-scope, temporary XML-only archives."""
from argparse import ArgumentParser
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory
from zipfile import ZIP_DEFLATED, ZipFile

# Tests mutate inputs only. No original executable or DLL is run.
CHANGES = {
    "overstock": ("objects", b'content name="superglue" count="1"', b'content name="superglue" count="2"'),
    "empty": ("objects", b'content name="soap" count="1"', b'content name="soap" count="0"'),
    "wrong-stage": ("objects", b'content name="hairrestorer"', b'content name="laxative"'),
    "duplicate": ("objects", b'content name="superglue"', b'content name="marker"'),
    "missing": ("objects", b'<content name="marker" count="1"/>', b''),
    "missing-placement": ("level", b'<object name="anc/ark" layer="1"/>', b''),
    "wrong-action": ("objects", b'action name="egg" actor="woody"', b'action name="egg" actor="neighbor"'),
    "wrong-delay": ("objects", b'objanim="cook" actornextanim="smile" time="auto"',
                    b'objanim="cook" actornextanim="smile" time="23"'),
    "wrong-result": ("combine", b'combination name="kit/foamcream"', b'combination name="kit/applepie"'),
    "wrong-ingredient": ("combine", b'ingredient name="hairrestorer"', b'ingredient name="shavingfoam"'),
    "wrong-removal": ("combine", b'ingredient name="kit" remove="false"', b'ingredient name="kit" remove="true"'),
    "wrong-soap": ("combine", b'ingredient name="lir" remove="false"', b'ingredient name="fro" remove="false"'),
    "wrong-score": ("tricks", b'name="toi/aftershave_glue" quota1="20"', b'name="toi/aftershave_glue" quota1="19"'),
}


def verify_archives(executable: Path, source: Path) -> None:
    with ZipFile(source) as archive:
        members = {k: archive.read(k) for k in (
            "level_pie/level.xml", "level_pie/objects.xml", "level_pie/anims.xml",
            "level_pie/combine.xml", "level_pie/tricks.xml", "generic/objects.xml", "generic/anims.xml")}
    with TemporaryDirectory() as work:
        paths = []
        # First run is positive: repacked XML fragments with benign whitespace,
        # no leveldata, graphics, sound or unrelated gameplay members.
        for case, (part, old, new) in {"valid": ("combine", b'<combination name="kit/foamcream"',
                                                       b'  <combination name="kit/foamcream"'), **CHANGES}.items():
            key = "level_pie/" + part + ".xml"
            if members[key].count(old) != 1:
                raise ValueError(f"{case}: input is not the reference Build 84 projection")
            path = Path(work) / (case + ".bnd")
            paths.append(path)
            with ZipFile(path, "w", compression=ZIP_DEFLATED) as out:
                for name, value in members.items():
                    out.writestr(name, value.replace(old, new) if name == key else value)
        run([executable.resolve(), *paths], check=True)


if __name__ == "__main__":
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("gamedata", type=Path)
    args = parser.parse_args()
    verify_archives(args.executable, args.gamedata)

"""Test independent Pie variants and strict catalog scene-switch isolation.

Usage: python3 rebuild_host/test_pie_invalid_open.py /path/to/probe /path/to/gamedata.bnd
For the probe use the RUN source list from verify_showcase_data.py, C++17 and -lz.
"""
from pathlib import Path
import subprocess
import sys
import tempfile
from zipfile import ZipFile, ZIP_DEFLATED

CASES = (
    ("level.xml", '<door name="toi/anc"', '<door visible="false" name="toi/anc"'),
    ("level.xml", '<door name="anc/kit"', '<door visible="false" name="anc/kit"'),
    ("level.xml", '<object name="toi/grease"', '<object visible="false" name="toi/grease"'),
    ("level.xml", '<object name="toi/basin"', '<object position="1/1" name="toi/basin"'),
    ("objects.xml", 'actoranim="shave" time="auto" noise="0"', 'actoranim="shave" time="auto" noise="1"'),
    ("level.xml", '<object name="toi/aftershave" layer="1"/>',
     '<object name="toi/aftershave" layer="1"/><object name="toi/aftershave_glue" layer="1"/>'),
)

GLUE_USE = ('<action name="superglue" actor="woody" actoranim="use_mid" objanim="ms" '
            'objnextanim="ms" actornextanim="smile" time="11" noise="0"/>')
INSTALL_ONLY = (
    ("combine.xml", '<ingredient name="superglue" remove="true"/>',
     '<ingredient name="superglue" remove="false"/>'),
    ("objects.xml", GLUE_USE, GLUE_USE.replace('time="11"', 'time="12"')),
    ("objects.xml", GLUE_USE, GLUE_USE.replace('noise="0"', 'noise="1"')),
    ("objects.xml", GLUE_USE, GLUE_USE.replace('actoranim="use_mid"', 'actoranim="use_low"')),
    ("objects.xml", GLUE_USE, GLUE_USE.replace('actornextanim="smile"', 'actornextanim="ms3"')),
    ("objects.xml", GLUE_USE, GLUE_USE.replace('objnextanim="ms"', 'objnextanim="inv"')),
    ("objects.xml", GLUE_USE, GLUE_USE + GLUE_USE),
)


FOAM_USE = GLUE_USE.replace('name="superglue"', 'name="shavingfoam"')
HAIR_USE = GLUE_USE.replace('name="superglue"', 'name="hairrestorer"')
DISABLED_VARIANTS = (
    ("disabled-foam", ("combine.xml", '<ingredient name="shavingfoam" remove="true"/>',
                       '<ingredient name="shavingfoam" remove="false"/>')),
    ("disabled-foam", ("objects.xml", FOAM_USE, FOAM_USE.replace('time="11"', 'time="12"'))),
    ("disabled-foam", ("objects.xml", FOAM_USE, FOAM_USE.replace('noise="0"', 'noise="1"'))),
    ("disabled-grease", ("combine.xml", '<ingredient name="hairrestorer" remove="true"/>',
                         '<ingredient name="hairrestorer" remove="false"/>')),
    ("disabled-grease", ("objects.xml", HAIR_USE, HAIR_USE.replace('time="11"', 'time="12"'))),
    ("disabled-grease", ("objects.xml", HAIR_USE, HAIR_USE.replace('noise="0"', 'noise="1"'))),
)


def main(probe, archive):
    with ZipFile(archive) as source, tempfile.TemporaryDirectory(prefix="pie-open-") as work:
        variants = [("valid", None)] + [("invalid", v) for v in CASES]
        variants += [("disabled-install", v) for v in INSTALL_ONLY]
        variants.extend(DISABLED_VARIANTS)
        catalog = ("level_peep", "level_mail", "level_sofa")
        variants.extend((stage, None) for stage in catalog)
        for index, (mode, variant) in enumerate(variants):
            directory = Path(work) / str(index)
            directory.mkdir()
            changed = 0
            with ZipFile(directory / "gamedata.bnd", "w", ZIP_DEFLATED) as out:
                for name in source.namelist():
                    data = source.read(name)
                    if mode in catalog and name == mode + "/objects.xml":
                        # Layout and trick parsing still pass; the later
                        # host-specific actor/object bindings must not.
                        data = b"<bad/>"
                        changed += 1
                    if variant and name == "level_pie/" + variant[0]:
                        before, after = map(str.encode, variant[1:])
                        changed += data.count(before)
                        data = data.replace(before, after)
                    out.writestr(name, data)
            if (variant or mode in catalog) and changed != 1:
                raise ValueError(f"{mode} / {variant} fixture is not the expected version")
            run = Path(work) / f"run-{index}"
            run.mkdir()
            subprocess.run([probe, directory, mode], cwd=run, check=True)
    print(f"CATALOG_OPEN_OK isolated_switches={len(catalog)} preserved_profile=1 resumed_door=1")
    print(f"PIE_OPEN_OK repacked=1 preserved_previous_scene={len(CASES)} "
          f"disabled_install={len(INSTALL_ONLY)} isolated_recipes={len(DISABLED_VARIANTS)}")


if __name__ == "__main__":
    main(*(Path(arg).resolve() for arg in sys.argv[1:]))

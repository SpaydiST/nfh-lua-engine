#!/usr/bin/env python3
"""Pack mod files (scripts/, dialogs/, cursor/, docs/, <level>/script.lua) into data\\modloader.bnd.

The engine reads mod files ONLY from modloader.bnd, so this is the single way
to ship them. Other entries already in the archive (neighbor_path.json, videos,
sounds, level XML) are kept byte for byte; entries with the same name are replaced.

  python pack_mod.py <source folder> <modloader.bnd> [--dry-run] [--prune]
  --prune also removes entries of the packed folders that are not in the source folder (the archive then mirrors it)

<source folder> holds the files with their archive layout, for example
  src\\scripts\\init.lua  src\\scripts\\levels\\level_peep.lua  src\\cursor\\ghost.tga

Close the game first. A backup  modloader.bnd.bak-<time>  is made beside the archive.
"""
import os, shutil, sys, time, zipfile

FOLDERS = ("scripts", "dialogs", "cursor", "docs", "mods")           # top-level folders that are packed whole
LEVEL_FILE = "script.lua"                            # also <level>/script.lua


def collect(src):
    files = {}
    for root, _, names in os.walk(src):
        for n in names:
            full = os.path.join(root, n)
            rel = os.path.relpath(full, src).replace("\\", "/")
            top = rel.split("/")[0]
            if top in FOLDERS or rel.endswith("/" + LEVEL_FILE):
                files[rel] = full
    return files


def main(argv):
    args = [a for a in argv if not a.startswith("--")]
    dry = "--dry-run" in argv
    prune = "--prune" in argv
    if len(args) != 2:
        print(__doc__)
        return 2
    src, archive = args
    if not os.path.isdir(src) or not os.path.isfile(archive):
        print("source folder or archive not found")
        return 2
    files = collect(src)
    if not files:
        print("nothing to pack: no scripts/, dialogs/, cursor/ or <level>/script.lua under", src)
        return 2
    with zipfile.ZipFile(archive) as old:
        keep = [i for i in old.infolist() if i.filename not in files
                and not (prune and i.filename.split("/")[0] in FOLDERS)]
        replaced = [i.filename for i in old.infolist() if i.filename in files]
        pruned = [i.filename for i in old.infolist() if prune and i.filename not in files and i.filename.split("/")[0] in FOLDERS]
    print("pack %d file(s), replace %d, keep %d other entries" % (len(files), len(replaced), len(keep)))
    for rel in sorted(files):
        print("  %s %s" % ("~" if rel in replaced else "+", rel))
    for rel in pruned:
        print("  - %s (not in the source)" % rel)
    if dry:
        return 0
    backup = "%s.bak-%s" % (archive, time.strftime("%Y%m%d-%H%M%S"))
    shutil.copy2(archive, backup)
    temp = archive + ".tmp"
    with zipfile.ZipFile(backup) as old, zipfile.ZipFile(temp, "w", zipfile.ZIP_DEFLATED) as new:
        for info in keep:
            new.writestr(info, old.read(info.filename), compress_type=info.compress_type)
        for rel, full in sorted(files.items()):
            new.write(full, rel)
    with zipfile.ZipFile(temp) as check:
        if check.testzip() is not None or len(check.namelist()) != len(keep) + len(files):
            os.remove(temp)
            print("verification failed; archive untouched")
            return 1
    os.replace(temp, archive)
    print("done; backup:", backup)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

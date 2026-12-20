#!/usr/bin/env python3
"""Pack mod files (scripts/, dialogs/, cursor/, docs/, <level>/script.lua) into data\\modloader.bnd.

The engine reads mod files ONLY from modloader.bnd, so this is the single way
to ship them. Other entries already in the archive (neighbor_path.json, videos,
sounds, level XML) are kept byte for byte; entries with the same name are replaced.

  python pack_mod.py <source folder> <modloader.bnd> [--dry-run] [--prune]
  --prune mirrors only the supplied root directories and named mods.
  For an episode shipped under scripts/levels/, it also removes the old
  <level>/script.lua alias unless both scripts are explicitly supplied.

<source folder> holds the files with their archive layout, for example
  src\\scripts\\init.lua  src\\scripts\\levels\\level_peep.lua  src\\cursor\\ghost.tga

Close the game first. A backup  modloader.bnd.bak-<time>  is made beside the archive.
"""
import os, re, shutil, sys, time, zipfile

ROOT_FOLDERS = ("scripts", "dialogs", "cursor", "docs")
NAME = re.compile(r"[a-zA-Z0-9_-]{1,120}\Z")


def is_level_script(parts):
    return len(parts) == 2 and parts[1] == "script.lua" and NAME.fullmatch(parts[0])


def collect(src):
    files = {}
    for root, _, names in os.walk(src):
        for n in names:
            full = os.path.join(root, n)
            rel = os.path.relpath(full, src).replace("\\", "/")
            parts = rel.split("/")
            if parts[0] in ROOT_FOLDERS or parts[0] == "mods" or is_level_script(parts):
                files[rel] = full
    return files


def prune_scope(src, files):
    root_folders = {name for name in ROOT_FOLDERS if os.path.isdir(os.path.join(src, name))}
    mods_dir = os.path.join(src, "mods")
    named_mods = set()
    if os.path.isdir(mods_dir):
        with os.scandir(mods_dir) as children:
            named_mods = {child.name for child in children if child.is_dir(follow_symlinks=False)}
    episodes = set()
    for name in files:
        parts = name.split("/")
        if len(parts) == 3 and parts[:2] == ["scripts", "levels"] and parts[2].endswith(".lua"):
            episode = parts[2][:-4]
            if NAME.fullmatch(episode):
                episodes.add(episode)

    def manages(name):
        parts = name.split("/")
        if parts[0] in root_folders:
            return True
        if parts[0] == "mods":
            return len(parts) >= 3 and parts[1] in named_mods
        return bool(is_level_script(parts) and parts[0] in episodes)

    return manages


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
    manages = prune_scope(src, files) if prune else lambda _name: False
    with zipfile.ZipFile(archive) as old:
        keep, replaced, pruned = [], [], []
        for info in old.infolist():
            if info.filename in files:
                replaced.append(info.filename)
            elif manages(info.filename):
                pruned.append(info.filename)
            else:
                keep.append(info)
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

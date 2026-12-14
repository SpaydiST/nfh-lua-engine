"""Put the showcase into a game folder:  python build_showcase.py <game folder>
  scripts/ dialogs/ ... -> data/modloader.bnd (mirrors the source: --prune)   gui/ -> data/gfxdata.bnd
Close the game first. Backups are made by pack_mod.py (modloader) and here (gfxdata)."""
import os, shutil, subprocess, sys, time, zipfile
here = os.path.dirname(os.path.abspath(__file__))
src = os.path.join(here, 'showcase')
game = sys.argv[1]
data = os.path.join(game, 'data')
subprocess.check_call([sys.executable, os.path.join(os.path.dirname(here), 'pack_mod.py'), src, os.path.join(data, 'modloader.bnd'), '--prune'])
gfx = os.path.join(data, 'gfxdata.bnd')
files = {}
for root, _, names in os.walk(os.path.join(src, 'gui')):
    for n in names:
        full = os.path.join(root, n)
        files['gui/' + os.path.relpath(full, os.path.join(src, 'gui')).replace(os.sep, '/')] = full
bak = gfx + '.bak-' + time.strftime('%Y%m%d-%H%M%S')
shutil.copy2(gfx, bak)
with zipfile.ZipFile(bak) as zin, zipfile.ZipFile(gfx, 'w', zipfile.ZIP_DEFLATED) as zout:
    for item in zin.infolist():
        if item.filename not in files: zout.writestr(item, zin.read(item.filename))
    for name, full in files.items(): zout.write(full, name)
os.remove(bak)
print('gfxdata.bnd: %d pictures written' % len(files))

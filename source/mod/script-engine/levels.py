"""Level list of the game (leveldata.xml inside data/gamedata.bnd).
The game reads leveldata.xml before any mod code runs, so levels are opened or added in the data archive itself:
  python levels.py <gamedata.bnd> unlock <level|*>          state="playable" for the level (and its set), or for everything
  python levels.py <gamedata.bnd> add <level> <set> [reachable minquota time]   a new level entry in a set
A backup <gamedata.bnd>.bak-leveldata is written once."""
import re, shutil, sys, zipfile, os

def main(argv):
    if len(argv) < 4:
        print(__doc__); return 2
    bnd, cmd, name = argv[1], argv[2], argv[3]
    backup = bnd + ".bak-leveldata"
    if not os.path.exists(backup):
        shutil.copyfile(bnd, backup)
    with zipfile.ZipFile(backup) as z:
        items = [(i, z.read(i.filename)) for i in z.infolist()]
    out = []
    for info, data in items:
        if info.filename.lower() == "leveldata.xml":
            text = data.decode("utf-16")
            if cmd == "unlock":
                if name == "*":
                    text = re.sub(r'state="locked"', 'state="playable"', text)
                else:
                    text = re.sub(r'(<level name="%s" state=")\w+(")' % re.escape(name), r'\1playable\2', text)
            elif cmd == "add":
                if len(argv) < 5:
                    print("add needs a set name"); return 2
                r, q, t = (argv[5:8] + ["4", "50", "3600"][len(argv[5:8]):])[:3]
                entry = '\t\t<level name="%s" state="playable" reachable="%s" minquota="%s" time="%s"/>\r\n' % (name, r, q, t)
                text, n = re.subn(r'(<set name="%s"[^>]*>\r?\n)' % re.escape(argv[4]), lambda m: m.group(1) + entry, text, count=1)
                if not n:
                    print("set %s not found" % argv[4]); return 1
            data = b"\xff\xfe" + text.encode("utf-16-le")
        out.append((info, data))
    tmp = bnd + ".tmp"
    with zipfile.ZipFile(tmp, "w", zipfile.ZIP_STORED) as z:
        for info, data in out:
            z.writestr(info.filename, data)
    os.replace(tmp, bnd)
    print("ok")
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv))

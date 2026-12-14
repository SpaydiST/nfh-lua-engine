"""Headless checks: raw-map EXEs; run native TGA/WAV decoders, never game startup/audio output."""
from pathlib import Path
import json
import subprocess
import zipfile
import sys

project = Path(__file__).resolve().parents[2]
lab = Path(sys.argv[1]).resolve() if len(sys.argv)>1 else project / "analysis/custom-music-v4"
lab.mkdir(parents=True,exist_ok=True)
results = []
for name, root in (
    ("StopWoody", Path(r"C:\Program Files (x86)\StopWoody")),
    ("JoWooD", Path(r"C:\Users\belig\Documents\JoWooD")),
    ("NFHTEST", Path(r"C:\Users\belig\Documents\NFHTEST")),
):
    assets = lab / ("Проверка " + name)
    assets.mkdir(exist_ok=True)
    with zipfile.ZipFile(root / "data/gfxdata.bnd") as archive:
        (assets / "stock.tga").write_bytes(archive.read("loading.tga"))
    command = [str(project / "mod/custom-loading/test_native.exe"), str(root / "bin/game.exe"), str(assets)]
    for attempt in range(20):
        run = subprocess.run(command, capture_output=True, timeout=40)
        if run.returncode != 8:
            break
    text = run.stdout.decode("utf-8", errors="replace") + run.stderr.decode("utf-8", errors="replace")
    results.append({"host": name, "command": command, "exit": run.returncode, "output": text.strip()})
    assert run.returncode == 0, (name, run.returncode, text)
(lab / "native-results.json").write_text(json.dumps(results, ensure_ascii=False, indent=2), encoding="utf-8")
print(json.dumps(results, ensure_ascii=True, indent=2))

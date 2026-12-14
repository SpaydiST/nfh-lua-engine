"""Console-only integration check; never launches the game or edits its installation."""
from pathlib import Path
import json
import shutil
import subprocess
import uuid

root = Path(__file__).resolve().parents[2]
lab = root / "analysis" / ("alpha-loader-smoke-" + uuid.uuid4().hex[:8])
lab.mkdir()
java = Path(r"C:\Program Files\Eclipse Adoptium\jdk-21.0.6.7-hotspotin\java.exe")
jar = root / "java-mod-installer/dist/ModInstaller.jar"
fixtures = root / "java-mod-installer/native/architectures/x86"
for name in ("smoke-host.exe", "firstmod.dll", "secondmod.dll"):
    shutil.copy2(fixtures / name, lab / ("host.exe" if name == "smoke-host.exe" else name))
original = (lab / "host.exe").read_bytes()
results = []


def run(label, command):
    result = subprocess.run(list(map(str, command)), capture_output=True, timeout=30)
    results.append({"name": label, "exit": result.returncode})
    assert result.returncode == 0, (label, result.stdout, result.stderr)


run("Install renderer DLL into console fixture", [java, "-jar", jar, "install", lab / "host.exe",
    "--mod", root / "mod/window-alpha/WindowAlphaFixmod.dll"])
run("Load actual renderer DLL through actual ModLoader", [lab / "host.exe", "--linger"])
assert "REFUSED: unsupported executable." in (lab / "lastet.log").read_text()
results.append({"name": "Unsupported EXE refused without hooks", "passed": True})
run("Restore console fixture", [java, "-jar", jar, "restore", lab / "host.exe"])
assert (lab / "host.exe").read_bytes() == original
results.append({"name": "Installer rollback exact bytes", "passed": True})
for name in ("game.exe", "game_original_original.exe"):
    source = Path(r"C:\Program Files (x86)\StopWoody\bin") / name
    target = lab / name
    run("Patch copy " + name, [java, "-jar", jar, "patch-copy", source, target])
    run("Host guard accepts patched " + name,
        [root / "java-mod-installer/build/host_guard_check.exe", "--exe", target])
report = root / "analysis/tga-investigation/loader-test-results.json"
report.write_text(json.dumps(results, indent=2), encoding="utf-8")
print(json.dumps(results, indent=2))

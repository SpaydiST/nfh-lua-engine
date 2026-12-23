#!/usr/bin/env python3
"""P03: import a real Build 84 userdata.ngh, working on a copy only.

  python verify_profile_import.py NFH84-ImportProfile.exe BUILD/data userdata.ngh
"""
from pathlib import Path
import re
import subprocess
import sys
import tempfile


def main(tool, data, original):
    raw = original.read_bytes()
    with tempfile.TemporaryDirectory(prefix="nfh-import-") as folder:
        root = Path(folder)
        source, target, refused = root / "userdata.ngh", root / "rebuilt", root / "refused"
        target.mkdir(); refused.mkdir()
        source.write_bytes(raw)
        run = lambda file, to: subprocess.run([tool, data, file, to], capture_output=True, text=True, errors="replace")
        first = run(source, target)
        assert first.returncode == 0, first.stderr
        saved = (target / "userdata.rebuild.xml").read_bytes()
        assert run(source, target).returncode == 1 and (target / "userdata.rebuild.xml").read_bytes() == saved
        damaged = [raw[:-1], b""] + [raw[:i] + bytes([raw[i] ^ 0x40]) + raw[i + 1:] for i in range(0, len(raw), 41)]
        for bytes_ in damaged:
            (root / "damaged.ngh").write_bytes(bytes_)
            assert run(root / "damaged.ngh", refused).returncode == 1 and not list(refused.iterdir())
        assert source.read_bytes() == raw and original.read_bytes() == raw
    levels = re.findall(r'<level name="(\w+)" state="(\w+)" score="(\d+)" quota="(\d+)"', saved.decode())
    print(f"REAL_PROFILE_IMPORT_OK {len(raw)} bytes, {levels}, {len(damaged)} damaged copies refused, original unchanged")


if __name__ == "__main__":
    if len(sys.argv) != 4: raise SystemExit(__doc__)
    main(*(Path(a).resolve() for a in sys.argv[1:]))

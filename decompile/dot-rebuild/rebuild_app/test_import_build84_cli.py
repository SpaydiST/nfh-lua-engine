#!/usr/bin/env python3
"""Exercise the standalone importer with generated test fixtures, not real saves."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET


def main(executable, data, valid_fixture, *invalid_fixtures):
    with tempfile.TemporaryDirectory(prefix="nfh-import-cli-") as directory:
        root = Path(directory)
        original = root / "исходный профиль"
        destination = root / "новый профиль"
        original.mkdir()
        destination.mkdir()
        source = original / "userdata.ngh"
        shutil.copyfile(valid_fixture, source)
        raw = source.read_bytes()
        args = [executable, data, source, destination]
        assert subprocess.run([executable, data, source, original], capture_output=True).returncode == 1
        assert list(original.iterdir()) == [source] and source.read_bytes() == raw
        subprocess.run(args, check=True, capture_output=True)
        rebuilt = destination / "userdata.rebuild.xml"
        snapshot = rebuilt.read_bytes()
        fields = {elt.attrib["name"]: elt.attrib for elt in ET.fromstring(snapshot).findall("level")}
        assert fields["level_peep"]["state"] == "perfect", fields
        assert fields["level_peep"]["score"] == "3" and fields["level_peep"]["quota"] == "100", fields
        assert fields["level_sofa"]["score"] == "2" and fields["level_sofa"]["quota"] == "75", fields
        assert source.read_bytes() == raw
        assert subprocess.run(args, capture_output=True).returncode == 1
        assert rebuilt.read_bytes() == snapshot and list(destination.iterdir()) == [rebuilt]
        for fixture in invalid_fixtures:
            failing_dir = root / fixture.stem
            failing_dir.mkdir()
            damaged = original / fixture.name
            shutil.copyfile(fixture, damaged)
            before = damaged.read_bytes()
            assert subprocess.run([executable, data, damaged, failing_dir], capture_output=True).returncode == 1
            assert not list(failing_dir.iterdir()) and damaged.read_bytes() == before
        assert sorted(p.name for p in original.iterdir()) == sorted(["userdata.ngh", *(f.name for f in invalid_fixtures)])
    print(f"IMPORT_CLI_OK original_unchanged=1 no_overwrite=1 invalid={len(invalid_fixtures)} unicode_paths=1")


if __name__ == "__main__":
    main(*(Path(arg).resolve() for arg in sys.argv[1:]))

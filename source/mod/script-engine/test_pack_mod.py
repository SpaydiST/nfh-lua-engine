import contextlib
import io
from pathlib import Path
import tempfile
import unittest
import zipfile

from pack_mod import main


class PackModScopeTest(unittest.TestCase):
    def pack(self, src, archive, prune=True):
        args = [str(src), str(archive)]
        if prune:
            args.append("--prune")
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(main(args), 0)
        with zipfile.ZipFile(archive) as packed:
            self.assertIsNone(packed.testzip())
            return {name: packed.read(name) for name in packed.namelist()}

    def sources(self, directory, files):
        for name, body in files.items():
            dest = directory / name
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(body)

    def archive(self, path, files):
        with zipfile.ZipFile(path, "w") as data:
            for name, body in files.items():
                data.writestr(name, body)

    def test_move_episode_preserves_unrelated_resources_and_mods(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            source, archive = root / "source", root / "modloader.bnd"
            self.sources(source, {"scripts/levels/level_peep.lua": b"new",
                                  "mods/A/scripts/init.lua": b"updated"})
            keep = {"level_peep/level.xml": b"stock",
                    "level_other/script.lua": b"another episode",
                    "dialogs/keep.xml": b"other root folder",
                    "mods/B/scripts/init.lua": b"other mod"}
            self.archive(archive, {"level_peep/script.lua": b"stale",
                                   "scripts/old.lua": b"stale root script",
                                   "mods/A/scripts/old.lua": b"stale named script", **keep})
            self.assertEqual(self.pack(source, archive), {
                **keep, "scripts/levels/level_peep.lua": b"new", "mods/A/scripts/init.lua": b"updated"})

    def test_named_only_does_not_prune_root(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            source, archive = root / "source", root / "modloader.bnd"
            fresh = {"mods/A/scripts/init.lua": b"new"}
            keep = {"scripts/init.lua": b"root",
                    "level_peep/script.lua": b"root level",
                    "mods/B/scripts/init.lua": b"other mod"}
            self.sources(source, fresh)
            self.archive(archive, {"mods/A/scripts/old.lua": b"stale", **keep})
            self.assertEqual(self.pack(source, archive), {**keep, **fresh})

    def test_without_prune_keeps_old_files_and_explicit_alias_is_supported(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            source, archive = root / "source", root / "modloader.bnd"
            fresh = {"scripts/levels/level_peep.lua": b"new", "level_peep/script.lua": b"intentional"}
            self.sources(source, fresh)
            self.archive(archive, {"scripts/keep.lua": b"keep"})
            self.assertEqual(self.pack(source, archive, False), {**fresh, "scripts/keep.lua": b"keep"})
            self.assertEqual(self.pack(source, archive), fresh)


if __name__ == "__main__":
    unittest.main()

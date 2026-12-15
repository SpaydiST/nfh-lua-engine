import os
from pathlib import Path
import tempfile
import unittest
import zipfile

from extract_media_pack import stage


class ExtractMediaPackTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.zip = self.root / "NFHLUATEST.zip"
        self.out = self.root / "staged"

    def write(self, files):
        with zipfile.ZipFile(self.zip, "w", zipfile.ZIP_DEFLATED) as z:
            for path, data in files:
                z.writestr(path, data)

    def test_only_media_from_nested_windows_layout(self):
        self.write([
            ("NFHLUATEST/build/Data/GFXDATA.BND", b"gfx"),
            (r"NFHLUATEST\build\Data\sfxdata.bnd", b"sfx"),
            ("NFHLUATEST/build/data/sfxdatahigh.bnd", b"high"),
            ("NFHLUATEST/build/bin84/game.exe", b"not extracted"),
        ])
        self.assertEqual(len(stage(self.zip, self.out)), 3)
        self.assertEqual((self.out / "data/gfxdata.bnd").read_bytes(), b"gfx")
        self.assertEqual((self.out / "data/sfxdata.bnd").read_bytes(), b"sfx")
        self.assertFalse((self.out / "bin84").exists())
        with self.assertRaises(FileExistsError):
            stage(self.zip, self.out)

    def test_does_not_mix_folders(self):
        self.write([("a/data/gfxdata.bnd", b"a"), ("b/data/sfxdata.bnd", b"b")])
        with self.assertRaises(ValueError):
            stage(self.zip, self.out)
        self.assertFalse(self.out.exists())

    def test_disallows_traversal_and_ambiguity(self):
        for paths in [
            ("../data/gfxdata.bnd", "../data/sfxdata.bnd"),
            ("a/data/gfxdata.bnd", "a/data/GFXDATA.BND", "a/data/sfxdata.bnd"),
            ("a/data/gfxdata.bnd", "a/data/sfxdata.bnd", "b/data/gfxdata.bnd", "b/data/sfxdata.bnd"),
        ]:
            with self.subTest(paths=paths):
                self.write([(p, b"test") for p in paths])
                with self.assertRaises(ValueError):
                    stage(self.zip, self.out)
                self.assertFalse(self.out.exists())

    def test_bad_zip_crc_leaves_no_output(self):
        with zipfile.ZipFile(self.zip, "w", zipfile.ZIP_STORED) as z:
            z.writestr("build/data/gfxdata.bnd", b"abcdGFXBNDabcd")
            z.writestr("build/data/sfxdata.bnd", b"sfx")
        self.zip.write_bytes(self.zip.read_bytes().replace(b"abcdGFXBNDabcd", b"abcdBADBNDabcd"))
        with self.assertRaises(zipfile.BadZipFile):
            stage(self.zip, self.out)
        self.assertFalse(os.path.lexists(self.out))


if __name__ == "__main__":
    unittest.main()

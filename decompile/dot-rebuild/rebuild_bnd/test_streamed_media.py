#!/usr/bin/env python3
"""Repack local media into temporary ZIP32s, compare every mounted member,
and optionally verify a live scene through the existing portable host.
"""
import argparse
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import zipfile


class Stream:
    """Deliberately non-seekable: zipfile emits ZIP32 data descriptors."""
    def __init__(self, file):
        self.write = file.write
        self.flush = file.flush


def repack(source, path):
    uppercase = str.maketrans('abcdefghijklmnopqrstuvwxyz/', 'ABCDEFGHIJKLMNOPQRSTUVWXYZ\\')
    with zipfile.ZipFile(source) as archive, path.open('xb') as sink:
        with zipfile.ZipFile(Stream(sink), 'w', allowZip64=False) as target:
            written = set()
            for entry in reversed(archive.infolist()):
                if entry.filename.endswith(('/', '\\')):
                    continue
                name = entry.filename.translate(uppercase)
                if name in written:
                    raise ValueError(f'not a unique Windows path: {name}')
                written.add(name)
                rebundled = zipfile.ZipInfo()
                rebundled.filename = name
                method = zipfile.ZIP_STORED if len(written) % 2 else zipfile.ZIP_DEFLATED
                target.writestr(rebundled, archive.read(entry), method)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('probe', type=Path, help='compiled test_streamed_media')
    parser.add_argument('data', type=Path, help='local Build 84 data directory')
    parser.add_argument('--host', action='store_true', help='also run verify_release_media.py')
    parser.add_argument('--stages', action='store_true', help='replay Peep, Mail and Sofa on the repacks only')
    args = parser.parse_args()
    data = args.data.resolve()
    with tempfile.TemporaryDirectory(prefix='nfh-streamed-') as temp:
        graphics = Path(temp) / 'art.pack'
        sound = Path(temp) / 'sound.pack'
        inputs = [('graphics', data/'gfxdata.bnd', graphics), ('sound', data/'sfxdata.bnd', sound)]
        if (data/'sfxdatahigh.bnd').is_file():
            sound = Path(temp) / 'sound-hi.pack'
            inputs.append(('sound', data/'sfxdatahigh.bnd', sound))
        for role, src, dst in inputs:
            repack(src, dst)
            subprocess.run([args.probe.resolve(), role, src, dst], cwd=temp, check=True)
        root = Path(__file__).resolve().parents[1]
        if args.host:
            script = root / 'verify_release_media.py'
            subprocess.run([sys.executable, script, data, '--graphics', graphics, '--sound', sound,
                            '--both-layouts'], cwd=temp, check=True)
        if args.stages:
            game = Path(temp) / 'test-data'
            game.mkdir()
            shutil.copyfile(data/'gamedata.bnd', game/'gamedata.bnd')
            graphics.rename(game/'gfxdata.bnd')
            sound.rename(game/'sfxdata.bnd')
            script = root / 'verify_three_stage_runtime.py'
            subprocess.run([sys.executable, script, game, '--episodes', 'peep', 'mail', 'sofa',
                            '--jobs', '2'], cwd=temp, check=True)


if __name__ == '__main__':
    main()

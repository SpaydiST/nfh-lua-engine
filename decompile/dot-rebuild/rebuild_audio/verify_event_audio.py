#!/usr/bin/env python3
"""Exercise event dispatch against local user packs, including ambiguous replacements."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
from zipfile import ZIP_DEFLATED, ZipFile


def damaged_fixture(pack, output):
    with ZipFile(pack) as src, ZipFile(output, "w", ZIP_DEFLATED) as dst:
        dst.writestr("SFX/LEVELSTART.WAV", src.read("sfx/levelstart.wav"))
        dst.writestr("SFX/APPLAUSE.WAV", src.read("sfx/applause.wav"))
        dst.writestr("SFX/Applause.wav", src.read("sfx/applause.wav"))
        dst.writestr("sfx/install1.wav", b"not a wav")
        dst.writestr("other/small1.wav", src.read("sfx/small1.wav"))
        dst.writestr("sfx/medium1.wav", src.read("sfx/medium1.wav"))
        dst.writestr("SFX/MEDIUM1.WAV", b"invalid")
        dst.writestr("music/jingle_joke.mp3", b"not music")
        dst.writestr("MUSIC/JINGLE_CAUGHT.MP3", src.read("music/jingle_caught.mp3"))
        dst.writestr("music/jingle_CAUGHT.mp3", b"invalid")
        dst.writestr("MUSIC/TITEL.MP3", b"unused")
        dst.writestr("Music/titel.mp3", b"unused")
        dst.writestr("music/ingame2_normal.mp3", b"invalid")


def independent_decode(executable, pack):
    # Independent reference, not the Windows decoder or sound hardware.
    with ZipFile(pack) as src:
        jingles = [name for name in src.namelist() if name.startswith("music/jingle_") and name.endswith(".mp3")]
        if len(jingles) != 6:
            raise ValueError(f"{pack}: expected six jingles")
        loops = ["music/titel.mp3"] + [
            f"music/ingame{bank}_{speed}.mp3"
            for bank in (1, 2) for speed in ("normal", "fast", "slow")
        ]
        for name in jingles + loops:
            data = src.read(name)
            if data.startswith(b"ID3"):
                size = 0
                for octet in data[6:10]:
                    if octet > 127:
                        raise ValueError(f"{name}: invalid ID3 size")
                    size = size * 128 + octet
                data = data[10+size:]
            if data.startswith(bytes(417)):
                data = data[417:]
            if data[-128:-125] == b"TAG":
                data = data[:-128]
            run = subprocess.run([executable, "-loglevel", "error", "-xerror", "-threads", "1",
                                  "-f", "mp3", "-i", "pipe:0", "-f", "s16le", "-acodec",
                                  "pcm_s16le", "pipe:1"], input=data, stdout=subprocess.PIPE,
                                 check=True, timeout=30)
            if not any(run.stdout) or len(run.stdout) % 4:
                raise ValueError(f"{name}: empty, silent or partial stereo output")
            print(f"{pack.name}/{name}: independent stereo frames={len(run.stdout)//4}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("test", type=Path, help="compiled test_event_audio")
    parser.add_argument("data", type=Path, help="release data directory")
    parser.add_argument("--renamed", type=Path, help="compatible copy of a release sound pack")
    parser.add_argument("--ffmpeg", help="optional executable for the independent decode check")
    parser.add_argument("--background", type=Path, help="optional compiled test_background_music")
    args = parser.parse_args()
    tests = [args.test.resolve(strict=True)]
    if args.background:
        tests.append(args.background.resolve(strict=True))
    data = args.data.resolve(strict=True)
    for name in ("sfxdata.bnd", "sfxdatahigh.bnd"):
        pack = data / name
        for test in tests:
            subprocess.run([test, data, pack], check=True)
        if args.ffmpeg:
            independent_decode(args.ffmpeg, pack)
    if args.renamed:
        for test in tests:
            subprocess.run([test, data, args.renamed], check=True)
    with TemporaryDirectory(prefix="b84-event-audio-") as tmp:
        fixture = Path(tmp) / "replacement.pack"
        damaged_fixture(data / "sfxdata.bnd", fixture)
        for test in tests:
            subprocess.run([test, data, fixture, "broken"], check=True)


if __name__ == "__main__":
    main()

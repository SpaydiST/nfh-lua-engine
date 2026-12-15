# Read-only mod BND resource subset

The existing Lua engine's `source/mod/script-engine/pack_mod.py` opens modloader.bnd as a ZIP and emits ordinary ZIP_STORED/ZIP_DEFLATED entries. This C++17 reader consumes that subset, retaining exact names. It checks bounds, checksum and consistency, and never writes extracted files. It does not claim ZIP64, encryption, or compatibility with every game archive.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror bnd.cpp test_bnd.cpp -lz -o /tmp/nfh_bnd_check
python3 test_fixtures.py /tmp/nfh_bnd_check
```

The tests above use synthetic archives. Streamed ZIP32 members (bit 3) must
carry the CRC and both sizes immediately after the payload, with or without
the four-byte descriptor signature. Nonzero local fields must agree with the
directory. A broken descriptor fails when the member is read, not when
otherwise independent media are loaded.

## Physical media names

Only the media mount builds a secondary lookup index. The exact physical
name wins. Otherwise the **whole** path must have one match after folding
ASCII letter case and treating `\` and `/` as equivalent separators.
An ambiguous match fails. No basename search, guessed folder, path segment
removal or pack merging. Logical XML keys are unchanged. Raw `Archive::read`,
`contains` and `names` still use literal names even after mounting.

## Optional check with local data

From the project root:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
  -fno-sanitize-recover=all rebuild_bnd/bnd.cpp rebuild_bnd/test_streamed_media.cpp \
  rebuild_tga/tga.cpp rebuild_audio/pcm_wave.cpp -lz -o /tmp/nfh_stream_probe
python3 rebuild_bnd/test_streamed_media.py /tmp/nfh_stream_probe /path/to/data --host --stages
```

The script writes temporary archives only. It reverses order, changes case
and separators, omits directory entries, and alternates stored/deflated
records on a non-seekable output stream. It compares every remounted file
byte-for-byte, decodes TGA sprites, and inspects PCM in `sfxdata.bnd` and
the optional `sfxdatahigh.bnd`. MP3s receive only byte and CRC checks here.
`--host` compares a real Peep scene on defaults and explicit renamed packs;
`--stages` replays the three supported stage checks with **only** the
remounted media present. These two optional host runs use the supplied
Build 84 game profile and prefer the high pack for the transformed sound
fixture if present. Neither tests audio hardware or the Windows GUI.

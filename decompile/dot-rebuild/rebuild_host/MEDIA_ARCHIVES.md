# Media packs in the portable host

The game profile and the media packs are independent inputs. Build the
`RunSession` with the directory containing the supported `gamedata.bnd`.
Then call:

```cpp
auto media = nfh::rebuild::HostMedia::bind(run, mediaRoot, graphicsFile, soundFile);
```

The two file arguments are individually optional. An explicit path is used
as given, not relative to the game directory. It can refer to a renamed
classic ZIP/BND in a separate location. No known media hash, release tag,
member count or exact pack length is required. The Win32 thumbnail host
still takes a data directory, not these optional CLI arguments.

* For omitted files, search only the supplied media root, its `data`,
  `build`, and `build/data` directories, using ASCII-insensitive physical
  names. Multiple same-priority candidates require an explicit choice.
  `sfxdatahigh.bnd` can stand in for an absent `sfxdata.bnd`, and is taken
  when it lies beside a readable one with fewer files (fan mods); never silently
  switch when the primary or explicit file is corrupt. No pack merging.
* `graphicsSource()` and `soundSource()` expose path, status and diagnostic.
  Opening checks the BND container and presence of the right media kind.
  Compatibility is then checked per requested asset, not presumed for the
  entire game. Missing media does not invent pixels or audio, nor does a
  corrupt frame suppress an independently valid sound on that frame.
* Logical object, animation, frame and registered sound keys remain exact.
  Use the authored graphics object directory for a bare animation filename;
  keep explicit full paths as-is. The supplied release uses
  `woody/W_triumph_0022.tga` where the XML binds
  `woody/w_triumph_0022.tga`. For mounted packs only, look up the exact
  physical path first, then allow one unique full-path match ignoring ASCII
  case and treating Windows backslashes as slashes.
  No search by basename, accent removal, or directory guessing. An ambiguous
  non-exact match is reported separately. `Archive::read` and `contains`
  are always byte-exact, including for scripts and metadata.
* The portable bridge only binds a scene with live draw records. It uses
  that stage's own metadata and generic scope. Advancing a simulated
  render pass can emit decoded frames and validated PCM candidates, not
  device playback. Do not equate this with a finished playable episode.

## Check the data

Run from the project root with paths to your own files. The first command
exercises the portable session and renderer, not the original game binary.
Use a release directory or select graphics and sound files together:

```sh
python3 verify_release_media.py /path/to/data
python3 verify_release_media.py /path/to/data --graphics /elsewhere/art.bnd --sound /elsewhere/audio.bnd
```

Optional full CRC and decoder census (expects at least one usable TGA
and one usable WAV, **not** specific counts). MP3s are CRC-checked only.
The optional third pack need not be present:

```sh
tmp=$(mktemp -d)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
    rebuild_host/test_media_census.cpp rebuild_bnd/bnd.cpp \
    rebuild_tga/tga.cpp rebuild_audio/pcm_wave.cpp -lz -o "$tmp/census"
"$tmp/census" /path/to/gfxdata.bnd /path/to/sfxdata.bnd /path/to/sfxdatahigh.bnd
```

The supplied release check decoded 4,453 TGA files and inspected 276 PCM
WAVs per standard and high-quality pack. Each had 13 additional MP3s.
The graphics archive had 3,031 mixed-case file names, no folded collisions.
This is evidence for one release, not a compatibility whitelist.

For a reproducible negative/variant test, build the existing
`rebuild_host/test_real_host_media.cpp` probe with the source list of the
host-media case in `verify_showcase_data.py`. Then run
`python3 rebuild_host/test_media_archives.py /path/to/probe /path/to/data`.
It combines the real game profile with tiny generated graphics/audio packs
and covers mixed-case build paths, explicit renamed packs, standard vs HQ,
missing or malformed data, wrong roles, ambiguous names, exact-match
precedence, bad CRCs, rendered pixel bytes and a real frame-triggered cue.

## Win32 diagnostic window

Build with `build_dev_host.py`; the build captures a source snapshot and checks
the result's PE32/i386 header. Start the rebuilt diagnostic program, not the
original game executable:

```text
NFH84DevHost.exe [data directory] [graphics archive] [sound archive] [separate rebuilt profile directory]
```

Omit both archive paths to search the selected data directory. Paths can
point to compatible renamed archives. The normal window offers the stages
from the actual catalog, using the supplied menu and briefing art. Start an
episode with the arrow or Enter; Escape opens the pause menu, and the result
screen can return to the episode list. The item tray uses the active episode's
inventory images. Open Options from the pause menu or with O in the picker.
Mute applies on confirmation; the time limit only changes at the next start
or restart. Cancel leaves both settings unchanged. F2 toggles the developer inspection controls; the normal
menu and HUD are resource-backed but not a claim of full native UI parity.

The camera uses an 800×512 scene within the presentation surface. It follows
the actor in world coordinates with the verified focus and clamp rules, and
its displayed translation is also inverted for click picking. Ctrl+arrows
pan for inspection, Home/3 returns to Woody, and End/1 toggles focus on the
Neighbor; an outside click releases that focus before world input. Automatic
reaction focus remains off in this host. F6 advances one logic update;
Space toggles running. Paint, resize and camera-only motion do not advance
the scene or replay sound. Floor walks and object/door/use-with clicks use
authored regions and live item state, not the sprite alpha. Ordinary
same-layer ties follow native FIFO registration; unresolved cases can use
the named menu (right-click or F8). Stage-specific effects, cursor
animation and complete original menu/HUD parity are not claimed.

F7 toggles sound. The rebuilt host decodes animation WAV cues and authored
event SFX, and attempts one-shot MP3 playback and a separate menu/game loop through
optional Windows Media Foundation and WinMM. It retains PCM buffers until the device completes playback
and aborts old audio on pause/scene change. The same events are not replayed
when unmuting or repainting. The loop uses the authored menu and normal in-game tracks; native bank
selection, tempo changes and mixing parity are not claimed. Optional codec
availability remains platform-dependent. Linux tests
and x86 cross-linking do not verify Windows speaker/device playback.

Normal play writes only to an explicitly supplied existing rebuilt profile
directory. Native userdata.ngh is never changed. The separately built import
utility can copy a validated matching legacy profile to an empty rebuilt
destination, preserving the original. Do not equate imported synthetic test
fixtures with verified compatibility for all historical profiles.

## Isolated Pie diagnostic

```text
NFH84DevHost.exe --pie-diagnostic [data directory] [graphics archive] [sound archive]
```

This explicit developer entry point does not add Pie to the campaign or take a
profile directory. It uses the original Pie rooms, Woody's authored
introduction, ordinary room/stock actions, and the Neighbor's clean loop.
He prepares and eats the pie, goes through the hall to the bathroom, removes
the bottle and hair grease, shaves and grooms, restores both items to the
shelf, and returns to the kitchen. The room crossings use the same paired
door leases as Woody. After each restoration, both objects become drawable
again and start their original idle animations at frame zero.

Three verified pranks are available. The hall's Ark provides superglue
for the bathroom aftershave. The first-aid cabinet provides shaving foam for
the whipped cream in the kitchen and hair restorer for the grease in the
bathroom. Select an item with Tab, then click the authored target. The item
is spent only after the swap succeeds; once the Neighbor has selected an
object for his routine, a late install is rejected. The independent traps
can be combined using items actually picked up during a single run.

Reactions award diagnostic points during the Neighbor's actions, not at
installation. The foam container stays active until he reacts and the
ordinary whipped cream is restored. The bathroom products are instead taken
off the shelf first and handled separately when he uses the basin. Absent
another install, the next loop is clean. The host records event requests and decodes frame/event WAV cues for
optional F7 output. MP3 decoding uses the optional Windows backend above.

Other recipes, thought bubbles, and campaign outcomes are not enabled here.
The rebuilt host does not alter any archive or infer a campaign score,
time limit, or additional level from the presence of assets.

To exercise clean loops, door contention, and the complete prank with the
release profile:

```sh
python3 verify_three_stage_runtime.py /path/to/data --episodes pie pie_glue pie_new_tricks pie_doors \
  --pie-graphics /path/to/compatible-art.pack \
  --pie-sound /path/to/compatible-audio.pack
```

Omit both explicit media options to test the default paths only. When both
are present the runner first replays Pie on the default packs, then opens a
separate test session with the explicit packs. Add `--pie-repack` to test
new archive names, entry order, letter case and Windows separators with no
default media files.
These tests validate decoded audio buffers, not audio device playback.

# Build 84 activation-to-frame/cue clock

Portable, bounded metadata reconstruction based on the verified private PE32
`GFXEngine.dll`, `Loader.dll` and the supplied Peep metadata. No original
binaries were run. The available `gamedata.bnd` has no TGA or WAV resources;
only test-generated pixels/PCM are decoded in the clock tests.

## Verified cursor behavior

| Component and addresses | Meaning |
|---|---|
| `game.exe 0x4377f0` | Posts an activation with object, animation name and signed frame (message +0x04/+0x08/+0x0c) only when the logical name differs. That deduplication is upstream; the clock takes accepted activation messages. |
| `GFXEngine.dll 0x10028557–0x1002856b → 0x10029fe0` | Pass the exact animation name and signed frame to the graphics object's selection routine; `0x1002a03c–0x1002a05a` installs the lookup result, then subtracts one from the supplied start before updating its cursor. Missing track does not retain the previous drawable. |
| `GFXEngine.dll 0x100298c0–0x100298fa` | Nonempty track stores the pre-advance cursor. Effective valid start is `0..N-1`; for start at or below zero or at/above N the internal cursor is initially −1, so the first advancing draw selects frame 0. For a valid positive start s, a non-advancing draw can already see s−1, without emitting that row's sound; first advancing draw uses s. Empty tracks do not enter this cursor update. Extreme signed values are normalized safely by the portable implementation. |
| `GFXEngine.dll 0x10029880–0x100298af` | Empty count returns false and does not advance. Nonempty increments once per advancing call, wraps to zero for loop, or holds the last frame for one-shot (returns false on later advances). One-frame loops still progress at every enabled pass even though the image slot stays at zero. |
| `GFXEngine.dll 0x1002a824–0x1002a854` | A passed Boolean controls progression. Cue ID is read from the newly selected row via `0x10029920` only if advancement succeeds. The image ID via `0x10029900` is read separately, with −1 meaning no image. Missing image is not a reason to synthesize a replacement or to drop an otherwise present frame cue. Subsequent native spatial/audio handling is outside this clock. |
| `Loader.dll 0x10001a20–0x10001a6b`, `0x10001aaa`, `0x10001b02–0x10001bb1` | Read `type`, compare with `loop`, then read each `frame` row's `gfx` and `sfx`; row count increments even without a graphic. `GFXEngine.dll 0x10027e62–0x10027e72` transfers the loop flag to the track, and `0x100281ae–0x100281d8` joins sound ID and graphic ID into one row. Regions are not frames. |
| `Loader.dll 0x1000188c–0x10001911` | On `sfx` registration visits the exact `file` attribute. Portable reader keeps exact filename membership only, not order, mixer gain or file-system ID. |

There is deliberately no assertion that a world logic update is always an
advancing draw or that a viewport/hidden entity is drawn at every logic
tick. The caller must pass the confirmed advancing-draw flag, not wall
time or an assumed FPS. No mixer cue is generated from a redraw or an
action name; a returned cue is the registered-filename *candidate* selected
by that metadata row. The real mixer still defers to audibility/position,
volume/gates, file format, and asset availability.

## Host API

1. Build `AnimationMedia` per explicitly chosen `anims.xml` scope. It
   reuses the bounded visual index and checks the frame-aligned SFX overlay.
   `parse_sound_filenames` verifies scoped `sfxdata.xml` filename
   membership; duplicate filenames do not infer native registrations'
   precedence, and volume attributes are not interpreted.
2. Keep a cursor for each selected drawable in this portable host.
   `activate_object` accepts a confirmed object identifier, explicit
   compatible metadata scope, clip name (null clears), and signed start.
   Catalogs own names and must stay alive and in place while borrowed.
   The graphics track is not chosen by the action name or file basename.
3. `render_pass(true)` returns at most one frame-entry event; `current()`
   and `render_pass(false)` produce a silent view. Pass an existing
   index to `bind_frame` for the scoped graphics-table offset, then
   `load_scene_texture` with the actual matching graphics archive. Pass
   a candidate SFX name and verified registration(s) to `load_scene_cue`
   with the actual audio archive. No fallback path resolution is inferred.
4. Bind live draw order, camera, entity visibility, native render-pass
   scheduling and discrete audio dispatch separately. This module does
   not complete gameplay jobs, play sound, render real missing assets,
   or turn the Win32 thumbnail-inspector into a complete renderer.

## Reproducible checks

```sh
temp=$(mktemp -d)
python3 make_scene_media_fixture.py "$temp/valid.bnd" "$temp/bad-crc.bnd"
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
  animation_clock.cpp scene_media.cpp frame_binding.cpp scene_render.cpp \
  ../rebuild_video/video_pixels.cpp ../rebuild_tga/tga.cpp \
  ../rebuild_assetmap/asset_map.cpp ../rebuild_bnd/bnd.cpp ../rebuild_audio/pcm_wave.cpp \
  test_animation_clock.cpp -lz -o "$temp/checked-clock"
"$temp/checked-clock" "$temp/valid.bnd" /local/private/gamedata.bnd
```

The optional real BND check covers door `woody_enter` start slot 4 and
`sfx/door_open1.wav`, all 30 Neighbor `burn` frames and four indexed cues,
empty Ark clips, the glued binoculars' single-frame `ms` and their absent
`inv`. It also proves that real exact texture/audio member lookup still
fails closed given only metadata. Synthetic tests cover an invisible but
audible frame, repeated slots/files, one-shot hold, loop wrapping, region
exclusion, invalid XML paths and the actual TGA/WAV bytes used.

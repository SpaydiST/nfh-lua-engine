# Peep: doorway, Ark and binoculars media

Scope is the supplied, modified Build 84 `gamedata.bnd`
(SHA-256 `075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42`).
It has 235 central-directory entries (214 XML files and 21 directories),
not a single TGA or WAV. Neither this module nor its tests distribute any
private game data. `game.exe` was disassembled, never executed.

## Authored source and missing parts

| Event | Verified visual and audio references | Smallest known payloads for this bounded use |
|---|---|---|
| One Woody doorway traversal `room3 → room2` | `room3/room2` (`doorleft`) Woody `enter` selects `woody_enter` (19 frames, authored time 18; index 4 `sfx/door_open1.wav`). Partner `room2/room3` (`doorright`) Woody `leave` selects `woody_leave` (24 frames, authored time 23; index 16 `sfx/door_close1.wav`). Both return door object to `ms`, and the second action sets Woody's next animation to `ms3`. Both door placements are layer 2. | `w_enter_0000.tga`–`w_enter_0024.tga` (25 distinct metadata tokens, 41 distinct graphics-object/token rows even though 16 tokens are shared; standalone door idles add none). Two exact WAV names. Excludes later Woody idle, full room art and transitions outside this pair. |
| Positive-content Ark `anc/ark` (room `ancy`, layer 1) | Woody actor clips `open` (index 0 `w_use_mid_0000.tga`, offset 424/329) and `take0` (first `w_itemfound0_0000.tga`, 413/332), with `wod_ha1.wav` and `give_take{1,2}.wav` embedded on `take0` frames. Ark-object `open`, `empty` and `ms` all have **zero frames**. `ark_open.tga` at 628/315 is a graphics catalog row, not a frame selected by any of these clips. | 18 distinct TGA tokens and three WAV cues for Woody's active positive-content clips; his next `ms0` and the separate empty-container response are not included. Ark prop motion cannot be made authentic with a texture archive alone: recover matching nonempty sequences or prove that this supplied modification intentionally does not show them. |
| Actual binoculars actions | Woody `superglue` names actor `use_mid` and next `smile`, no object clip. Normal `kit/binoculars peep` names Neighbor `phone` (33 frames), next `ms1`, object `ms` (zero frames). Glued `kit/binoculars_glue peep_glue` names Neighbor `burn` (30 positions, 16 distinct tokens), next `ms1`, object `inv` (no clip in this object table). `inv` is compared as a special name by UseJob; absence is not evidence that a replacement visible clip is required. | 74 actor TGA tokens and eight frame WAV names for `use_mid`, `smile`, `phone`, and `burn` only. Event 0 requests the installation sound conditionally with two candidates: `sfx/install1.wav`, `sfx/install2.wav`; do not force a variant. For an explicitly chosen glued `ms` pose there is one more token, `phonebroke.tga` (705/352); no default spawn rule established. |

The supplied data has active object clips named `peep` (72 frames) and
`peep_glue` (89 frames) with composite animation cues. **They are not the
object clips selected by the similarly named current action records.** The
Glue `ms2` clip from the guide projection is absent here. Likewise a
graphics-only `binoculars_ms.tga` row cannot supply the empty normal-object
`ms` clip without additional verified evidence.

The numeric indices above are zero-based XML frame positions, not audio
timestamps; authored action `time`, repeated frame rows, the game/mixer
clock, and placement contact/pivot/transform are separate concerns. In
particular, `inv` without a drawable frame is not itself a reason to block a
game action, and a missing resource must not synthesize an animation-complete
callback.

## Binary corroboration and boundaries

* `game.exe 0x4741e0` builds the paired `enter` / `leave` use request
  through `0x474418 → 0x478030`. `0x4772f0` resolves action records on
  targets and invokes `0x4377f0` separately for actor and object. This
  is evidence against treating action name and clip name as interchangeable.
* `0x44a2a3 → 0x438550` requests combination event 0 when its condition
  passes. `0x438582–0x43858c` selects table `0x518a08` size two;
  `0x4385cf–0x4385e1` checks the world sound gate and invokes the variant
  chooser with that size. Initialization at `0x4a2be0–0x4a2bf9` puts
  `sfx/install1.wav` and `sfx/install2.wav` (strings at `0x4e0e7c` and
  `0x4e0e58`, respectively) into those exact two entries. Both occur in
  the verified generic SFX registrations.
* `0x402ed0` names `gfxdata.bnd` and `sfxdata.bnd` via globals
  `0x513cc8` and `0x513ccc`. This is not a verified archive member list.
  The actual smallest likely inputs are the required members from those
  archives or local copies for exact lookup, not another executable or a
  full game installation. Texture basenames are **candidate tokens**;
  do not infer physical paths, renames, case folds or cross-archive precedence.
  The `--asset-keys` switch prints the exact checked tokens and WAV names,
  excluding alternate branches, background art and unverified clips.

## Tested boundary

`scene_media` joins confirmed frame or filename with the exact selected
BND member and existing TGA/PCM parsers. It distinguishes missing metadata,
absent archive, absent member, invalid scope, corrupt entry, and unsupported
payload; callers cannot pass arbitrary bytes under a claimed name. It does
not choose a cue, play PCM, start an animation, or schedule a gameplay event.
The PCM subset is only mono/stereo 8/16-bit RIFF PCM as supported by
`rebuild_audio`; sample format of the program's absent sound files has not
been verified.

Run from this directory. The private BND is opened read-only; synthetic
fixtures are generated only into a temporary directory.

```sh
PYTHONDONTWRITEBYTECODE=1 python3 verify_peep_interaction_media.py /path/to/gamedata.bnd
temp=$(mktemp -d)
python3 make_scene_media_fixture.py "$temp/valid.bnd" "$temp/bad-crc.bnd"
g++ -std=c++17 -Wall -Wextra -Werror -pedantic scene_media.cpp frame_binding.cpp \
  scene_render.cpp ../rebuild_video/video_pixels.cpp ../rebuild_tga/tga.cpp \
  ../rebuild_assetmap/asset_map.cpp ../rebuild_bnd/bnd.cpp ../rebuild_audio/pcm_wave.cpp \
  test_scene_media.cpp -lz -o "$temp/scene_media"
"$temp/scene_media" "$temp/valid.bnd" "$temp/bad-crc.bnd"
```

The previous `test_real_peep_visual.cpp` also now exercises the C++ exact
frame binding on this BND across all three interactions. See the compilation
recipe in [PEEP_VISUAL.md](PEEP_VISUAL.md).

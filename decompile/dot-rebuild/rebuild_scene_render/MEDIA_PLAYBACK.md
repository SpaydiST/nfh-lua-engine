# Build 84 portable scene playback

`MediaPlayback` joins explicit host state with the recovered ordinary-world
presentation paths. It writes the caller's format-3 (little-endian B,G,R,X)
rows, preserving existing contents outside drawn pixels, and returns typed
PCM *candidates*. This does not open a window, invent a background,
guess frame cadence or camera coordinates, play sound, or render unknown
geometry. For decoded image/alpha arithmetic and exact resource keys see
[WORLD_DRAW.md](WORLD_DRAW.md) and [ANIMATION_CLOCK.md](ANIMATION_CLOCK.md).

1. Parse the intended `SceneDrawCatalog` and construct playback **in
   place**. Pass the explicitly chosen exact filename registrations from
   those same metadata scopes into its constructor. The catalog stays in
   place because active cursors borrow it.
2. On model change call `update(snapshot, journal)` with a complete owned
   snapshot and only the **new** exact activations, in recorded order. A
   snapshot gives instance ID, object-definition key, active state,
   room/global/roomless classification, local anchor, effective layer,
   optional clip already mapped to target coordinates, optional alpha
   policy and lifetime incarnation. Same-bucket order is snapshot order,
   not ID/name sorting. Existing clocks survive coordinate-only updates;
   replaced/removed instances lose their prior clocks. Matching journal
   entries reset the animation even when the clip name is unchanged.
   A null clip explicitly clears; an unresolved selection also clears
   and reports its typed reason. Orphaned/stale/invalid entries do not
   modify any cursor. Invalid/duplicate snapshots are rejected without
   committing any input. The adapter does **not** invent a default clip
   from the registry or coalesce packets with equal names.
3. `render(PlaybackDraw{advance,target_adjustment,extent,rows,viewport},
   graphicsArchive,soundArchive,optionalBackdrop)` is an explicit ordinary render pulse.
   A false advance repaints silently; a true advance may produce cue
   candidates, which are emitted in bucket/submission order. Unresolved
   room/layer/anchor, roomless, inactive, and special layer 5+ subjects
   never advance in this ordinary pass. A valid selected image-less
   frame may emit a cue candidate; an absent or failed TGA never fabricates
   an image. Failed target/composition rejects cursor updates and reports
   no events for that pass. Resource availability and decode failures
   on individual entries do not stop valid other entries or rewind
   the logical animation. A status of 'queued' means submitted, not
   necessarily visible through the supplied viewport and clip.
4. Candidate WAVs must match exact registered `sfx/*.wav` members and
   pass the bounded PCM inspector; repeated filename events may share
   immutable PCM bytes **within a pass**, but each frame-entry event
   remains distinct. This is purely a candidate boundary: spatial gain,
   volume, decoder variants, native audio playback and channel selection
   are not inferred. In particular, off-viewport status does not
   prohibit emitting a typed candidate; the original then evaluates
   gain separately.

## Evidence and bounds

GFXEngine.dll `0x1002507a–0x100250cf` walks the five ordinary layers
and each existing list in order. `0x1002a824–0x1002a854` advances the
cursor and remembers the cue id separately from image lookup; the
image-missing branch at `0x1002a854` reaches the same cue branch
`0x1002a8b6–0x1002a916`, where the original applies spatial gain before
possible playback. This implementation preserves the observable
candidate boundary, not the mixer or special-layers pass.

Resource keys are scoped and exact. No module scans alternative names,
opens the original executable, or manufactures art. Sprite decode/PCM
result reuse is pass-local so replacing archive handles cannot leave stale
cached media. The controlled archive reader independently enforces its
own entry ceiling. Adapter-bounded work here includes subject/journal
count, unique exact decode attempts, total *retained* decoded pixels/PCM
bytes, and existing compositor target/visible limits. These are portable
host limits, not asserted original capacities. Without an explicit alpha
policy the image key remains available for diagnostics but no rasterization
is queued (metadata does not establish a default blend policy).

## Static global house

The host recognizes the unique direct `house` before the first room in
`level.xml`. Loader.dll 0x10008a36–0x10008c6a uses the usual placement and
initial-animation defaults; GFXEngine.dll 0x10027b01 initializes the current
room to null before 0x1002824f binds the first room. 0x100283fa–0x1002841d and
0x100255bf–0x1002564e therefore attach no room parent to this placement.
Only a visible layer-zero, single-frame, silent loop selected as `ms` is
cached. Its resolved origin includes the authored graphic pivot and frame
offset, not room offsets or an assumption about the declared level size.
The host retains that one decoded image per bound scene (bounded separately
by the TGA pixel limit); other decoding is still pass-local. Missing or
unsupported art does not generate a fallback or prevent foreground playback.
The borrowed backdrop uses the same camera translation and clip as the
ordinary pass. It is the first draw in bucket zero, under the same composer
preflight and visible-pixel budget, with no synthetic actor/frame/cue rows.
Shadow and lighting layers 5–7 are not part of this path.

## Reproduce

```sh
tmp=$(mktemp -d)
python3 make_scene_media_fixture.py "$tmp/valid.bnd" "$tmp/bad.bnd"
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
  media_playback.cpp world_draw.cpp animation_clock.cpp scene_media.cpp frame_binding.cpp scene_render.cpp \
  ../rebuild_video/video_pixels.cpp ../rebuild_tga/tga.cpp ../rebuild_loader/level_config.cpp \
  ../rebuild_assetmap/asset_map.cpp ../rebuild_bnd/bnd.cpp ../rebuild_audio/pcm_wave.cpp \
  test_media_playback.cpp -lz -o "$tmp/playback"
"$tmp/playback" "$tmp/valid.bnd" "$tmp/bad.bnd" /local/private/gamedata.bnd
```

The optional private archive exercises the actual Peep registry with a
camera translation supplied by the test. The tests verify first doorway,
start Woody and neighbor burn image keys; door and neighbor sound keys;
Ark's empty clip; preserved caller background with no assets; and silent
repaint. Synthetic resources verify real output bytes, row orientation,
clip, bucket/tie order, straight-alpha blend, cadence, stale identities,
missing/corrupt resources and atomic cursor rollback on target/visible
budget failures. For the real-media host tests use the `house` case of
`verify_three_stage_runtime.py`; that is an offscreen pixel and pointer
test, not evidence of an interactive Windows run.

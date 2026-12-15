# Peep visual binding from actual Build 84 metadata

TGA data is separate from the metadata. This pass verified the supplied
private `gamedata.bnd` (SHA-256
`075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42`).
It contains the placement, actor/object, animation and graphics tables, but
no TGA members. No stock XML, textures or binary files are included in this
module. The only rendered fixture below is deliberately synthetic.

## What resolves exactly

| Scope / evidence | Placement | Explicit action and frame lookup |
|---|---|---|
| `generic/objects.xml`, `generic/anims.xml`, `generic/gfxdata.xml` | `level_peep/level.xml`: Woody, room3, position 364/375, layer 4 | `woody` graphics object; action `start` names actor Woody and animation `start`; frame index 0 is `w_triumph_0022.tga`, exact graphics row (woody, image) has offset 420/336. The animation has 9 frames. |
| `level_peep/objects.xml`, `level_peep/anims.xml`, `level_peep/gfxdata.xml` | `level_peep/level.xml`: neighbor2, ancy, position 500/420, layer 4 | definition `neighbor2` references graphics object `neighbor`; action `stuk` names actor neighbor2 and animation `stuk`; frame index 0 is `N_hammer_001.tga`, exact graphics row (neighbor, image) has offset 439/309. The animation has 18 frames; indices 0 and 1 intentionally repeat the filename. |

Neither actor placement provides an animation. In the static game.exe job
routine, 0x4719e3 calls 0x4714a0, which queues a named `start` use request.
This supports following an explicit action, not assigning a default spawn
pose or timing. `anc/ark` has an `open` animation with no frames in the
supplied data, even though its graphics table lists `ark_open.tga`; the
resolver correctly does not substitute that image for an empty animation.

The active graphics schema groups `file image` and signed `offset` under
`object/@name` → `gfxdata`. There is no separate target-name attribute to
invent. Frame resolution therefore uses an exact `(graphics object, image)`
pair; an alternate occurrence of the same image in a different graphics
object cannot supply its offset. One optional supplemental catalog may
supply an exact row: one verified example is Peep neighbor animation
`eshock` frame index 32, `n_shout_hard2_0000.tga`, whose only matching
`(neighbor, image)` offset is in generic (413/340). An unequal offset in the two catalogs is
reported as a conflict; identical rows are safe. The caller supplies the
definition and animation scopes explicitly. The resolver does not invent
order for duplicate actor definitions or animation names.

## Draw and texture boundaries

> Follow-up: [WORLD_DRAW.md](WORLD_DRAW.md) recovers the separate ordinary
> world-sprite key construction, room origin and authored graphics pivot.
> The earlier exact-direct-member helper below remains deliberately unchanged.

An image token is a candidate, not an archive entry ID. GFXEngine.dll
0x1000a96c–0x1000a987 forwards the supplied image name after encoding it
for its file interface; that does not establish a native pipeline rule for
path prefixes or archive precedence. The adapter only recognizes an exact,
case-sensitive name in a separately verified archive listing. It will not
try `object/image`, basename/case substitutions, or other extension/path
rules. If the eventual texture archive proves a different key layout,
extend this interface with evidence instead of changing the metadata join.

GFXEngine.dll 0x1002a7c7–0x1002a809 combines current graphic position with
effective context and optional parent adjustment, then subtracts the graphic
pivot pair. 0x1002a866–0x1002a887 adds the indexed graphics-entry pair and
passes the resulting position to the painter context. `frame_origin`
models the checked arithmetic given already-resolved position, adjustment,
pivot and frame offset. Do **not** substitute XML placement, room or actor
hotspot fields directly: this pass did not establish that mapping or the
current camera transform. The actual texture remains unavailable.

The ordinary compositor supports five verified native list buckets (0–4).
Raw Peep `level.xml` also gives `shadow`, `light1` and `light2` layers 5,
6 and 7 respectively. Those are reported unsupported by this adapter; they
are not silently put in bucket 4. The rendering calls here consume only an
explicitly located and decoded sprite, not those late overlay passes.

## Running checks

From this directory, the portable fixture only needs neighboring modules.

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic frame_binding.cpp scene_render.cpp \
    ../rebuild_video/video_pixels.cpp ../rebuild_tga/tga.cpp \
    ../rebuild_assetmap/asset_map.cpp test_frame_binding.cpp -o test_frame_binding
./test_frame_binding
```

With a copy of the user's existing archive (never bundled), recheck the native
XML chain independently with `python3 verify_peep_metadata.py path/to/gamedata.bnd`.
`test_real_peep_visual.cpp` uses the project's BND reader; link the same
sources as above, replace the test source with this test, and add
`../rebuild_bnd/bnd.cpp -lz`. Pass the same archive path as the only argument.
That test validates the real metadata via the C++ adapter without producing
a framebuffer from absent textures.

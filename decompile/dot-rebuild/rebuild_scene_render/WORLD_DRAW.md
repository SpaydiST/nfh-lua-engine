# Build 84 ordinary world draw records

This module joins active scene records, already selected animation frames,
room and sprite geometry, and the original **world** resource-key
construction. It is not the Windows host, a full renderer, an invented
default pose, or a verification of any absent media payload.

## Verified keys and transforms

1. **World sprite filename is `<graphics-object>/<image>`.** Loader.dll
   `0x100017c3–0x1000187e` reads `file/@image` and signed `@offset`.
   GFXEngine.dll `0x10027fe4–0x10027ffa` concatenates the active graphics
   object with the literal slash at `0x100a3d68`; `0x1002803e–0x10028068`
   appends the image text. At `0x10028086 → 0x10029a60`, the concatenated
   name reaches the resource reader, and `0x10029b1d–0x10029b38` converts
   then opens it. The key is the graphics definition, not the room-local
   placement name. For example, `room3/room2` uses
   `doorleft/w_enter_0006.tga`, not `room3/room2/w_enter_0006.tga` or
   `w_enter_0006.tga`. Nested keys such as `kit/binoculars_glue` stay
   intact. This is the verified request key, not confirmation of the
   actual absent archive's member list, base-file precedence, alternative
   case, or path aliases. Direct GUI/other assets keep their own API.
2. **Graphics hotspot is the top-level definition attribute.** Loader.dll
   `0x1000b036–0x1000b079` reads `object/@hotspot` into the graphics
   message point (zero when absent). GFXEngine.dll
   `0x10027d87–0x10027d9d → 0x10029f4e–0x10029f5d` copies it into
   the drawable's pivot. Child `<hotspot name=... offset=...>` is for
   named gameplay interactions and does not replace this pivot.
3. **Room and local points stay separate.** Loader.dll
   `0x100085c5–0x100085f3` reads room `@offset` into the room message.
   GFXEngine.dll `0x10028266–0x10028279 → 0x1002a990` stores the room
   origin. Ordinary placement at `0x10025638–0x1002564e` assigns the
   local position and parent reference. Ordinary draw
   `0x1002a7de–0x1002a80f` adds parent point and effective drawer
   translation, subtracts the graphic pivot; `0x1002a866–0x1002a887`
   adds the selected signed image offset. The adapter's checked ordinary
   equation is:

   `target = room_origin + local_anchor + target_adjustment - graphics_pivot + image_offset`

   `target_adjustment` is a caller-resolved effective camera/viewport
   translation, not a reconstruction of camera state. A deliberate
   global-layer object has no room origin; a roomless actor is withheld.
   This does not model special graphics ignore-translation flags or the
   later overlay buckets.

## Host API boundary

`SceneDrawCatalog::parse` uses the real layout's named room origins and
explicit generic/episode catalog scopes. Duplicate logical definitions
must have identical graphic key/pivot to agree; conflicting definition
facets need independent evidence. Duplicate clip scope is rejected.
Graphic offset is an exact `(graphics key, image)` lookup; a known
supplement can contribute the same key, but differing offsets reject.
The catalog must stay alive and in place while clocks/plans borrow it.

`DrawableClock::activate` takes an already observed logical activation,
not an inferred idle from position. The caller advances it only on an
explicit progressing pass. `FrozenFrame` owns its names and index, so
`SceneDrawCatalog::plan` does not mutate any cursor or emit cues. Pass
`DrawSubject` from the current host registry with explicitly known
activation, residence, anchor and layer. A roomless actor, missing
placement/layer, unselected frame, or layer outside 0–4 is not turned into
an invented sprite. Do not confuse raw special layers 5–7 with a
combination's authored layer: the latter is resolved before drawing
(see [room placement](../rebuild_loader/ROOM_PLACEMENT_B84.md)).

`load_world_texture` checks the same native key before exact archive
lookup and TGA decode. Missing/corrupt members remain visible as typed
errors. Compose successfully loaded tiles with the existing ordered
compositor; callers retain live same-bucket order, screen extent and
alpha policy. Sound/score/gameplay ownership stays separate.

Tests read only the user's existing metadata, including real Peep named
registry records for `room3/room2`, Ark and binoculars, plus explicit live
actor states. With target adjustment zero, these metadata origin results
are in the level/world coordinate system, not screenshots:

| Record / clip | Exact member request | Origin |
|---|---|---|
| Room3 departure door / woody_enter[0] | `doorleft/w_enter_0006.tga` | 3353/211 |
| Woody in room3 / start[0] | `woody/w_triumph_0022.tga` | 3442/252 |
| Neighbor at the recorded room1 contact / burn[0] | `neighbor/n_burn_0000.tga` | 2878/251 |
| Glued binoculars / ms[0], effective layer 1 | `kit/binoculars_glue/phonebroke.tga` | 2048/312 |
| Twisted antenna / ms[0], effective layer 3 | `lir/twistedantenna/COLORDOGE.tga` | 432/−27 |

The metadata-only archive has none of those TGA payloads. Ark's empty clip
still produces no frame. The binoculars use the omitted combination
layer default (1); the antenna's authored 12 is clamped to 3 in the
stock profile. Explicit layer zero is not a pointer target. Only the
test-generated TGA fixture is actually composed.

```sh
temp=$(mktemp -d)
python3 make_scene_media_fixture.py "$temp/valid.bnd" "$temp/bad-crc.bnd"
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
  world_draw.cpp animation_clock.cpp scene_media.cpp frame_binding.cpp scene_render.cpp \
  ../rebuild_video/video_pixels.cpp ../rebuild_tga/tga.cpp ../rebuild_loader/level_config.cpp \
  ../rebuild_assetmap/asset_map.cpp ../rebuild_bnd/bnd.cpp ../rebuild_audio/pcm_wave.cpp \
  test_world_draw.cpp -lz -o "$temp/world-draw"
"$temp/world-draw" "$temp/valid.bnd" /local/private/gamedata.bnd
```

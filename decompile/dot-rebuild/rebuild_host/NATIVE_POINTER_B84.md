# Build 84: native world pointer evidence

Static inspection only. These are native observations, **not** a claim that
the diagnostic host implements every branch, reproduces the original UI,
or has been run on Windows. Preferred image VAs; offsets in the tables are
bytes. No original executable or DLL was run. SHA-256 inputs:

| Input | SHA-256 |
|---|---|
| game.exe | `21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f` |
| Loader.dll | `14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f` |
| GFXEngine.dll | `d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f` |
| Local logic fixture gamedata.bnd | `075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42` |

These identify evidence, not required fingerprints of graphics or audio.

## What is actually clickable

The game uses **authored rectangles**, not a sprite alpha mask, occupied
pixels, bounding box, distance to a waypoint, or named actor hotspot.
Graphics definitions are shared by logical objects. Resolve the *live*
object's graphics key and current animation, parent room and placement.

* Loader.dll `0x10001bd4–0x10001d6a` matches `region`, reads `position`
  and `size` pairs, and compares `type` to `text`. For the string bindings,
  see initializers `0x1001b4b0`, `0x1001b370`, `0x1001b630`,
  `0x1001b930`, `0x1001b850` respectively. The special branch calls
  `0x10002630` (vtable `0x10027868`), otherwise `0x10002660` (vtable
  `0x10027880`). Both messages store x,y,w,h starting at +4.
* `text` uses dispatcher `0x10001310` → sink +0x134; all other types
  including the missing attribute use `0x100012c0` → +0x138. In
  GFXEngine.dll the sink vtable installed at `0x10027478` is
  `0x100a1c10`: +0x134 → `0x10028900` → `0x10029eb0` stores a
  **separate** text rectangle at graphics definition +0x30.
  +0x138 → `0x10028850` → `0x10029e50` → `0x1002ab20` appends a 16-byte
  ordinary rectangle to that definition's vector (begin/end +0x24/+0x28).
  Keep all ordinary regions; exclude text even if its size is zero.
* The active animation is the track pointer at drawable +0x28, installed
  by `0x10029fe0–0x1002a05f`; no track means no hit. A *valid empty
  track* is not a null track. `0x1002a140–0x1002a1a4` tests this pointer
  but never asks for the frame image, texture, dimensions or alpha.
* `createGFXEngine` `0x100264e0 → 0x100275a0 → 0x10027950` installs
  vtable `0x100a1ae0`. Slot +0x20 (`0x10025990`) first converts a
  game-canvas pixel to world coordinates by subtracting translation
  (+0x6c,+0x70). Any Win32 scaling/letterbox conversion must precede it.
  For each candidate, `0x1002a140` subtracts the parent origin if present
  (`0x1002aa40`), subtracts the local anchor (+4,+8), and adds the
  **graphics pivot** (+0xc,+0x10). No per-image offset participates.
  For pivot vs actor approach offsets see
  [WORLD_DRAW.md](../rebuild_scene_render/WORLD_DRAW.md).
* `0x10029e60` accepts the union of the definition's ordinary rectangles:
  signed `x0 <= x <= x0+w && y0 <= y <= y0+h` (rejects below via
  `jl`, above via `jg`, accepts last Y via `jle`). The upper edges
  **are inclusive**. No regions means no hit. Widen or check endpoint
  arithmetic in a portable implementation rather than relying on overflow.
* Slot +0x28 (`0x10025910`) starts at engine+0x40 with count 4 and
  decrements by 0x0c: **buckets 4,3,2,1, not 0**. Each list starts at
  sentinel→next and follows next, **not reverse**. First hit wins;
  `0x1002a120` returns the drawable's logical name (+0x30), not its
  graphics key. Visibility-gated placement `0x100283d0 → 0x10025540`
  sets position and parent then appends immediately before the sentinel
  (`0x10025653–0x10025682`). The ordinary remove operation
  `0x100256c0 → 0x10026630` unlinks matches in all five lists; a later
  insertion appends anew. Preserve *live* list order; do not assume
  alphabetical, reversed draw order, or that all mutations retain original
  XML order. Picking is not restricted to the currently selectable actions.

## Floors, walls and ownership

* In Loader.dll `0x1000884a–0x10008a0c`, a `floor` contains `offset`,
  `size`, optional `hotspot` (defaults to 0/0 at `0x1000897d`) and
  `wall` (true only when the comparison to `true` succeeds at
  `0x100089c2`). Bindings: `0x1001c090, 0x1001c8d0, 0x1001cc30,
  0x1001c250, 0x1001d030, 0x1001cdd0`. Allocation `0x10008e10` gives
  vtable `0x10027640`; dispatcher `0x100081a0` calls sink +0x160.
* GFXEngine.dll `0x100285a0–0x1002866a` adds room origin to **offset**
  only. `0x10025790 → 0x100017d0` appends the world rectangle, room
  name +0x14, unchanged local hotspot +0x18/+0x1c, and wall byte +0x20.
  GFX slot +0x24 (`0x10025890`) walks the vector forward, stopping at
  the first inclusive rectangle containing the world point. Wall and floor
  may share an edge; the earlier one wins, not necessarily the floor.
* Slot +0x30 (`0x10025a40`) resolves a logical name to its parent room:
  `0x1002b980 → 0x1001bd90 → 0x1002aa20`. Slot +0x2c
  (`0x100259b0`) subtracts room origin to recover the local click.
  Ordinary no-item floor movement uses this local click, **not** the
  hotspot, followed by gameplay path projection
  [motion notes](../rebuild_motion/README.md).

## Input and command precedence (game.exe)

Use the raw instructions for call arguments; some decompiled locals in
`App_input_commands.cpp` overlap or have misleading names.

1. `0x412ad0` receives button state (+4), changed mask (+6), X/Y
   (+8/+0xc). `0x407dc0` stores position. Input +0x51 blocks dispatch;
   UI capture and camera mode are separate branches. Normal L-button
   releases inside the prior accepted release's `GetDoubleClickTime()`
   interval are suppressed at `0x407ee3–0x407f08`. Normal path:
   `0x40806f → 0x406fb0` context, `0x408077 → 0x407240` cursor,
   `0x40807c–0x4080a7 → 0x4077a0` on **release** only. The changed
   bit must be set and the current bit clear. L passes 0; R passes
   1 (sneaking field). A diagnostic right-click menu is not this path.
2. At `0x406fed–0x40708b`, Input+0x24 is graphics; +0x30 is world
   (vtable `0x4e0cb8`), +0x34 is the in-game GUI. World+0x10 names
   Woody (`0x436240`, globals `0x5195e0 ← 0x519628`, initialized at
   `0x4a75b0, 0x4a7510`, literal `0x4e7b4c`). +0x14 masks object flags
   (`0x436270`); +0x18 gets the standard action (`0x436300`). The
   `0x406950` guard suppresses context flags if input+0x53 is set, the
   world is absent, or its +0x3c reports true.
3. Resolve target room from the graphics hit's parent; only if absent
   substitute the floor/wall record's room. Compare with Woody's graphics
   room. `0x4070a2–0x40712b`: if there is a hit and **same room, or not
   a door (flag 2), or an item is selected**, use the object (context
   +0x18). Otherwise the fallback requires both a room and region.
   `0x40712d–0x40719a`: non-wall → floor (+0x19) with its hotspot.
   Wall with held item → nocombine (+0x1b); wall without item in
   another room → room goto (+0x1a); same-room wall without item → none.
   An unavailable action should not be turned into a click through the
   hit to whatever is behind it.
4. `0x40739d–0x407567`: with item, the object cursor is `usewith`.
   Otherwise test in order: bits 0x200/0x400/0x800/0x1000 →
   `doorup/doordown/doorleft/doorright`, 2 → `move`, 0x40 → `hide`,
   then standard action `look` → `look`, else `use`. Floor gives
   `usewith` or `move`; room goto displays `move`, with action text
   `end` for `fro` instead of `goto` (`0x40763e–0x4076e9`).
   Door flag 2 comes from the logical `door` definition, not the name
   of the sprite (Loader.dll `0x10009c6e–0x10009c9a`,
   `0x1000a355–0x1000a35b`, `0x1000af60–0x1000af6e`). Flag names
   `hideout/singleuse/doordown/doorup/doorleft/doorright` map to
   0x40/0x80/0x400/0x200/0x800/0x1000 at `0x1000ad35–0x1000ae95`.
5. Dispatch snapshots GUI+0x18 then calls GUI+0x14 with null **before**
   choosing the branch (`0x4077cc–0x4077e6`). This clears the selected
   slot, not the item's stock. GFXEngine.dll `0x100101e0 → 0x10010910`
   installs `0x100a3908`; getter `0x1000f520 → 0x10013a70` reads
   index +0x3ac, setter `0x1000f4d0 → 0x10013ad0` resets it to −1 at
   `0x10013b95` and skips reselection on null.
   * Object with item → Combine(target, item), point 0/0
     (`0x407810–0x40789a`). Without item, flag 0x80 →
     Combine(target, null) (`0x4078fe–0x407974`), otherwise
     UseObject (`0x4079ed`). See [container flow](../rebuild_peep/container_flow.md).
   * Floor with item → Combine(item, room, local hotspot)
     (`0x407afd–0x407b6e`). Without item → GoToPos(room, local click,
     mode 0) (`0x407be0–0x407c74`); room goto → mode 1
     (`0x407c79–0x407d17`). Nocombine posts illegal sound, not a walk
     (`0x407d19`). The input branch alone does not grant inventory,
     imply route feasibility or guarantee a successful combination.

## Small independent fixture checks

* Peep `anc/ark`: room `ancy` origin (333,228), anchor (−518,−8),
  no graphics pivot, region (625,315) size (70,70). Its own inclusive
  rectangle is world **[440,510]×[535,605]**. The actor hotspot
  (640,390) is not part of this test. The valid `ms` and `empty` tracks
  have zero frames. No visible TGA is required to pick an active track.
* Peep `room3/room2` uses generic `doorleft`, not a definition called
  `room3/room2` in anims.xml. Room (3121,−40), anchor (−118,−7),
  pivot zero, region (351,258) size (36,194) gives world
  **[3354,3390]×[211,405]**. The door can extend outside the room's
  authored floor rectangles; a separate floor hit is not mandatory.
* Sofa `lir/sofa` has two ordinary regions (370,345; 62,67) and
  (408,320; 37,36). Peep's same graphics name instead has (320,390;
  62,67). `anc/wardrobe` has a text-only (280,270; 0,0) in addition
  to its real rectangle. Never cache regions across incompatible scopes.
* In Peep `ancy`, at room-local (400,360) both a wall and floor
  rectangle match. The earlier wall wins the region lookup. This is
  independent of the object test, which can still take priority.

### Rebuilt supported insertion lifetimes

The Peep and Classic scene registries now store a monotone insertion number
for each ordinary drawable whose Add/Remove lifetime is reconstructed.
Initial placements follow XML FIFO. Installing, removing and repairing a
variant clear the outgoing registration and append the incoming one; merely
changing a door pose does not. Incarnations are not insertion numbers.
The picker resolves equal-layer hits by the earliest known insertion and
refuses ties involving unknown registrations. The compositor uses the same
FIFO for ranked entries within each layer, retaining unranked actor slots
without claiming their original relink behavior. The native picker checks
layers descending (excluding layer 0); the painter checks layers ascending.

The release-media Mail replay checks kitchen coordinate `(300,300)` in all
four phases: authored microwave, installed dirty microwave on a higher
layer, candlebox trap first at frame 870, and repaired microwave first at
frame 948. The two restored objects both have incarnation 1 but different
positions in the insertion queue. Portable actor poses, timing, media and
result replays remain separately asserted; this is not Windows GUI QA.

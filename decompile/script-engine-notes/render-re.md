# World rendering in GFXEngine.dll — what a native script renderer must plug into

Build 84 RVAs unless noted (Build 78 in brackets where known). Sources: Layers99
(`mod/layers99/Addresses.h`, `Layers99.cpp`, `LayerRenderer.h`, verified in game and by its
native tests on both builds), WindowAlphaFix (`mod/window-alpha`), and the Ghidra decompile
of GFXEngine 84 (`ghidra-gfx84/all-decompile.c`). Labels: CONFIRMED = seen in code that is
verified in game or by native tests; DECOMPILE = read in the decompile only, not exercised.

## 1. Two engines

- **GUIEngine** (menus, pages, the HUD) — `gui-re.md`. Our pages, tweens and console live there.
- **Scene engine** (rooms, objects, actors): the object `update` draws every frame.
  `update` = 0x249a0 [78: 0x24aa0], thiscall (engine, queue, time, animate, extra). CONFIRMED (Layers99 hook).

## 2. Frame loop (CONFIRMED, Layers99 renderLayers)

- `engine+12` holds **5 lists** of 12 bytes: `{allocator, head, count}`. Node = `{next, prev, object}`.
  Lists 0..3 are layers 0..3; list 4 holds layers 4.. (Layers99 keeps the logical layer 4..99
  of each node in its own side table and keeps list 4 sorted by it).
- Draw order: list 0 → 4, inside a list in node order. Each node:
  `drawObject(engine+0x6c, node->object, engine, engine[0x18], animate)` = 0x2a790 [78: 0x2a1b0].
- The drawing context is `engine[2]`, a game.exe `DirectDraw1Context` (29 slots; vtables
  game 84 0xdcc38 / 0xdcbc0). Slot 11 = begin frame (game 0x26dd0), slot 12 = end frame (0x269b0).
- Each sprite is painted by a game.exe painter (84: 0x2d800, 47 vtable entries point at it):
  painter fields `[1]` = the graphic object, `[2]` = source surface; the graphic object's
  draw position is at **+0x18/+0x1c** (`fields[1] + 6 ints`). Software draw = painter slot 7, hardware = slot 8.
- Surfaces: slot 4 size, slot 5 format (1, 3 = 32-bit; 16-bit otherwise), slot 6 lock → `{data, pitch}`,
  slot 7 unlock, slot 0/1 AddRef/Release. CONFIRMED (WindowAlphaFix and Layers99 use them every frame).

## 3. Hit test (CONFIRMED)

- Scene hit = 0x25910 [78: 0x259e0], thiscall (engine, out, point). Private per-object tester
  0x2a140 [78: 0x29b40] with ESI = object, EAX = point. A hit returns `object[12]` (offset 0x30, AddRef'd):
  the owner the game asked about.

## 4. Where scene objects come from

- **Registry**: graphic objects live in `scene+4`, looked up by name with 0x2b980 [78: 0x2b4e0]
  (`lookup(registry, &out, name)`, stdcall). CONFIRMED (Layers99 moveHook).
- **Placement message** (Loader → GFX receiver, vtable slots 0xa1d90 / 0xa1ab8):
  `create(receiver, msg)` = 0x283d0 [78: 0x27f70]. `msg+4` = object name, `msg+0x10` = layer,
  byte `msg+0x14` = place it. It calls **0x25540(scene, name, layer, receiver+0x10)** which
  (DECOMPILE) looks the graphic object up by name, resets it (0x29fb0), attaches it (0x2a080)
  and appends a node to `scene+12+layer*12`. So placement never creates graphics; it puts an
  existing registered object into a layer list.
- **Remove**: 0x289a0 [78: 0x28540] (message). **Move to another layer**: 0x26340 [78: 0x26410]
  (scene, name, layer). **Clear**: 0x26470. **Release**: 0x27710. CONFIRMED (hooked by Layers99).
- The graphic objects themselves are created while gfxdata.xml / anims.xml load (Loader graphics
  messages; SecondNeighbor already proxies both files, `Kind::Graphics` and `Kind::Animations`,
  and serves neighbor2 pixels from the game graphics). The factory itself is NOT yet traced.

## 5. Consequences for a script renderer that draws "like the game"

1. **New world sprites = real game objects described in XML.** Inject an `<object>` (anims.xml:
   animations and frames; gfxdata.xml: images and offsets; objects.xml: the object) at load time,
   the way action.define injects actions. The game then creates, registers, places (layer),
   draws, animates (loop / oneshot) and hit-tests it with its own code; WindowAlphaFix alpha and
   Layers99 blend modes apply automatically. Pictures come from mod files through the same image
   path SecondNeighbor uses for neighbor2 (to be extended to mod folders).
2. **Runtime control** of such objects already exists or is small: `object.place/remove/move`
   (stage 15), layer change = the native move-to-layer call (0x26340), animation = the game's
   object animation call (to trace, like `actor.play`).
3. **Effects the game cannot do** (per-sprite alpha, tint, scale, rotation): a script painter in
   the same pipeline — swap the painter for one node while it is drawn, as Layers99 does for a
   layer (`paintHook` / `PainterProxy`). Needs the node → script sprite mapping and 32-bit and
   16-bit paths.
4. **Hook ownership**: Layers99 already patches the scene vtable slots (update, create, remove,
   move, hit, clear, release) and the painter slots. A script renderer must live in the same
   module (absorb Layers99), not hook them a second time.

## 6. Open questions (next RE)

- Graphic object factory and its registration in `scene+4` (needed only if sprites are made
  without XML at runtime).
- Object animation call (play an animation of a placed object by name).
- Which path reads world images (gfx 0x29460 image load is hooked by SecondNeighbor) and how to
  serve `.tga` from `data/mods` for it.
- 16-bit fullscreen painter path for the effects painter.

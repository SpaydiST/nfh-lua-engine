# Text bubbles (stage 10 RE, read only, Build 84 GFXEngine.dll; addresses = RVA, image base 0x10000000)

Status: partial. Nothing hooked yet. HYPOTHESIS unless marked CONFIRMED.

## Pieces (CONFIRMED from decompile/strings)
- Pictures: gui/ingame/textbubble_top|center|bottom|spitz.tga (0xa17fc..0xa1864), pointer table 0x100c65c0..cc.
- **TextBubble builder `FUN_1002df90(bubble, String text, fontParam, colorParam)`** (stdcall, thiscall-like; callers: only 0x1002a1b0 and 0x10012f50).
  Loads the four pictures into the bubble object (fields +4..+0x30), makes a text block (field +4 -> block; text set by 0x1002d0f0(block, text); width limit 400, line layout 0x1002d450/0x1002c8d0), computes body height in `center` tiles.
  This is the ONE common entry that turns a String into a bubble: the natural `text_shown` interception point.
- Two users:
  1. **In-game GUI hover caption** `FUN_10012f50(String*)` (member of InGameGUI-like class: engine at +8, bubble ref at +0x3c0, position at +0x3c4/+0x3c8). Called from 0x1001..(item/slot hover code, flag 0x4000 case) with the text taken from the engine's StringMgr (`engine->vt[+0x44]` -> map, lookup by key). NULL clears it. This is the inventory-item caption.
  2. **Scene bubble over an object** `FUN_1002a1b0(this=sceneBubbleHolder, String* text, fontParam, colorParam)`, `this+0x34` = bubble ref; NULL text clears it. Called by `FUN_10028ac0(msg)`.
- `FUN_10028ac0(msg)` = **slot 59 (vtable 0x100a1928) / slot 55 (vtable 0x100a1c10)** of a command visitor whose other slots are the stock scene commands (0x10028a40 move/anim, 0x100289f0, 0x100289a0, 0x10028900 ...; default no-op 0x1000ec10). It looks the object up by name `msg+0xc` in the scene registry (0x1002b980 on `FUN_10025750()->...`), reads the text from `msg+4`/`msg+8` (both must be non-null; otherwise it clears the bubble) and calls 0x1002a1b0 with the font/colour from the scene's defaults (0x10025770 / 0x10027a50). So **the owner of a bubble is just the object name in the command**: a bubble over any object/actor is a matter of sending this command with another name.
- Name "ingame_bubble" (0xa34b0) is the layer/animation tag used by both users.

## Not yet known (needs RE before any code)
1. Who posts the bubble command (game.exe / Loader.dll logic) and the exact message class: layout of msg+4, +8 (text String? key String?), +0xc (owner name), how the key from strings.xml becomes the text (StringMgr lookup happens before or inside).
2. Bubble lifetime (what removes it: timer 96? clear command?) and its position source (object anchor).
3. Whether Loader.dll builds the same command for the neighbor thought bubble.

## Plan (next)
- A: find the poster: search game.exe/Loader.dll for vtable of the message class whose handler slot is 59/55 (visitor `accept` index) and its creators; read how key/text/time are set.
- B: interception: wrap `FUN_10028ac0` and `FUN_10012f50` by swapping the visitor vtable slots (per-table, no code patch) -> emit `text_shown(source, key, text)`; answer false = cancel (do not call original), a table = redirect (rewrite object name msg+0xc or send the command for another actor).
- C: `bubble.show(actor, key|text [,{time}])` by sending the same command through the scene; `bubble.hide`.
- Images inside text: the text block (0x1002d0f0) is plain text; pictures would need a custom draw step after the bubble body (possible later via our own picture element placed over the bubble; not part of the first version).

## Poster side (Loader.dll / game.exe), found afterwards
- Commands are small message objects with `accept(visitor)` = vtable slot 2, which does `visitor->vt[slot*4](msg)`. The message whose accept calls **visitor +0xec (slot 59)** is Loader.dll `0x9aa0` (game.exe `0x4cb60`, which calls +0xec too); its class vtable is Loader `0x10027558` (slots: 0 `0x100029c0`, 1 `0x100029d0`, 2 accept `0x10009aa0`), constructed by the factory at Loader `0xb490` (alloc 0xc bytes, fields +4/+8 set to 0, vtable store at 0xb4a3). That is the bubble command IF slot 59 of the GFX visitor (FUN_10028ac0) is what it reaches; the field mismatch (GFX handler reads +4, +8 and +0xc, this object is 0xc bytes) is NOT resolved: either a subclass/another factory builds the bubble command or the handler reads a wrapper. Do not code against it yet.
- Next: callers of the factory 0xb490 / of ctor sites storing 0x10027558 (Loader refs at 0xb4a5 only), then trace the field values (key vs text String, owner name) at one real call; then decide the hook (visitor vtable slot swap, no code patch).

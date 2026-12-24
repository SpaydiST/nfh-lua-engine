# Build 84 episode UI: scope and checks

This is an implementation in the rebuilt host, not a claim that the original
dialog manager or every front-end screen has been recovered. It uses the
mounted game and art packs, not screenshots, embedded replacements or a
launch of the original executable.

## Controls

* Startup: the first screen changes logos after three seconds and waits
  for a key or mouse button change. Press Enter or click Start game in
  the main menu for episode selection. Options uses the existing draft;
  Credits loops until a key or left-button release. Esc or Quit game
  requests confirmation. System window close is separate.
* Episode selection: double-click a playable tile, click it and then the
  green arrow, or use arrows and Enter. Esc / the cross returns to the
  main menu. A dialog
  tile by itself never adds a level to the game catalog.
* Play: left-click a visible object, floor or room region. Right-click
  to approach on tiptoe, including supported object and use-with actions.
  The original `sn0..3` speeds and noise rules are used. F8 opens the
  named actions menu; normal right-click does not. See
  [cross-room routing](WORLD_POINTER_B84.md) and [cursor states](CURSOR_B84.md).
  The selection clears on an accepted world release; a rejected action
  does not spend the item. Unknown combinations are not inferred.
* Click an inventory icon to select it, again to clear it. Tab cycles items
  and empty hands. A five-slot strip scrolls for additional items.
* In play, ordinary left releases inside the world are filtered by the
  system double-click interval. Menu, HUD and camera-owned releases
  do not arm this gate. A move or use does not force the camera to follow.
* Esc or the upper-right mission button opens the pause/briefing page.
  Esc / Enter resumes the previous clock state. R requests a restart.
  Restart, another episode and return to main menu require confirmation;
  click Yes or No, or press Esc to cancel. F7 toggles output. Space freezes
  or restarts world stepping separately from the menu.
* From the picker press O, or use Options in the pause menu. The speaker
  / M toggles master mute, and the Time Limit checkbox / T affects the next
  start or restart only. OK / Enter commits; Cancel / Esc discards the
  draft. Neither action unpauses the run. Changes last only in this process;
  the dialog never reads or writes the original gameoptions.xml.
  See [Display settings](DISPLAY_OPTIONS_B84.md) for the separate
  read-only startup flag and optional borderless mode.
* The result screen offers restart (R) or return to selection (Enter).
  Only the session's terminal report determines the outcome, quota and
  trick count. Drawing a result does not trigger a save. The result
  covers the scene but leaves the HUD and its stopped timer visible.
  Underlying inventory, pause and scene controls cannot receive clicks.
* F2 toggles the diagnostic view. The isolated Pie probe still starts
  separately in diagnostic mode. A missing or incompatible required dialog
  resource takes the host back to diagnostics instead of inventing content.

## Data boundary

* The supplied Lua mod's native notes (`decompile/script-engine-notes/ingame-gui-re.md`,
  B1–B2) distinguish selection from double-click activation (flag 0x2000).
  They also trace the retained level name through 0x40ff00 to the later
  application dispatch at 0x40ff90. The rebuilt host uses one owned request,
  consumed by the outer message loop after DispatchMessage returns, not
  inside a button callback or on a world timer. Restart uses this same
  boundary. Page change, focus loss and minimizing cancel pending input;
  at dispatch the selection or active episode, scene generation and
  playability are checked again. Windows supplies double-click timing;
  both clicks must identify the same enabled tile. This is not a full
  reproduction of the native message list or frame cadence.
* The picker reads enabled catalog rows, set state and the actual
  `dialogs/newgameleft.xml` slot order. Briefings use `newgameright`,
  `dialogs/briefing/<stage>.xml` and the matching `gui/main/<stage>.tga`.
  Pause uses `mainmenuwhilegame` and `mmwhilegameright`. The result panel
  uses `gameover` and authored string tables. The generic XML helper is the
  same attribute-only reader as for object definitions; it resolves UTF-16
  and character references without fetching external resources.
* The world occupies 800×512 of an 800×600 logical surface. Dialog and
  inventory positions come from the supplied dialog XML. Overlay zones
  take precedence over scene clicks, including the portions protruding
  above row 512. The display and hit tests use the same centered viewport.
  The original desktop mode requests an 800×600 surface (0x411e60
  startup path) and a fixed window (0x428af0, style 0x80c80000).
  The Win32 host now copies that frame at 1:1 physical pixels and keeps
  the native window style, including on high-DPI displays. If the usable
  monitor area is physically smaller, both painting and clicking use the
  same reduced 4:3 viewport. Monitor work-area clamping and the fallback
  scale are host accommodations, not original behavior. Legacy exclusive
  fullscreen and display-mode switching are not implemented.
* The inventory shows session-owned stock. Image keys are resolved from
  each episode's actual inventory definitions. For example, the supplied
  Peep data gives its `egg` key cable art, unlike Mail. Never infer the
  image name from the item key or silently pick an ambiguous binding.
* Options are limited to the supported `dialogs/options.xml` controls:
  `mute_master` (including its distinct hover/checked sprites), `timelimit`
  (entire caption included in the authored click area), `ok` and `cancel`.
  The original writer at 0x40a920 distinguishes `ingame.timelimit` (+5)
  and `sfx.mastermute` (+0x10). The rebuilt representation is explicitly
  separate. The UI never writes to the world timer; the host passes the
  committed time-limit preference at stage construction.
  The option captions use the control's font entry, a positive Win32 cell
  height, the measured text width and edge overhangs inside the actual
  field. Time Limit has only 17 pixels of height. Shortcut hints use the
  status row. Windows may substitute an unavailable font; neither the
  exact rasterization nor the host contrast outline is native parity.
* Other text follows the native block (`text_layout.hpp`, see
  [the static notes](../../recreation_b84/TEXT_BLOCK_B84.md)): authored
  face, size, colour and alignment, a shared line height and half-height
  empty lines. Only briefings and confirmations wrap softly. The
  confirmation box takes its height from the text in whole middle bands.
* The episode page shows the saved record as the original does: ten dot
  slots, red up to the score, pale up to the reachable count, then rating.
* HUD and result composition: GFXEngine 0x1000f230 attaches six panels;
  0x1000e48d adds gameover via the same GUI slot +0x34 (0x10009d10),
  distinct from removal via +0x38. The list walk at 0x10009e40 uses
  insertion order. The stock 550x400 result panel at (125,70) ends
  above the 458x89 center HUD at (123,511). Preserving the bottom strip
  is intentional, not extra text over a black background.
* Host decisions, not verified original parity: font fallback, key bindings,
  hints, button hit boxes, static portrait, no simulated thoughts, rage or
  bonus meter, no profile reset or medals. The
  pause button presents the mission and menu together. No new episode
  behavior or saved-game conversion is implied.

## Verification

Run the portable target with a private copy of the supported data:

```sh
python3 verify_three_stage_runtime.py /path/to/data --episodes engine_ui
```

The test covers authored briefings, double-click and ordinary launches,
one-shot ownership, invalidated requests, locked slots, resized viewport bounds,
real scene composition, clock stop/resume, item selection, scrolling,
pointer projection, live pickup and use, the Mail result via additional
named actions, actual Mail capture through the FAILED panel, unchanged
HUD pixels from y=470, inactive underlying controls, bounded option
captions, options draft/apply/cancel, active versus restarted timer
limits for all three catalog entries, and restart without stale stock. It tests portable labels
and controls, not Win32 GDI rasterization or hardware input. It asserts an identity
transform for all 480,000 normal pixels, no desktop-window upscaling up to a
4K monitor width, bezel rejection, the HUD boundary, centered downscaling
and opt-in borderless projection. On Windows,
repeat the controls above in the rebuilt executable, including clicks near
the world / HUD boundary at normal and high DPI, transitions during an active
animation, pause/resume audio, exit and result persistence with a separate
test profile. Keep the original program and saves out of that test.

## Empty-hand floor input: source boundary

* The analysis addresses are preferred VAs in the supplied PE32 `game.exe`,
  SHA‑256 `21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`.
  After GUI and retained-camera ownership, 0x407ee3–0x407f08 rejects a left
  release iff `uint32(last + GetDoubleClickTime()) > GetTickCount()`. Equality
  passes, and only accepted releases update the stamp, before target lookup.
  This port scopes the zero-initialized stamp (0x4062d2) to one scene.
* 0x40807c–0x4080a7 passes 1 on a right release, 0 on a left release. Pick
  with both local coordinates, then copy only X, clear Y, and select the
  non-door branch: 0x407c04, 0x407c41, 0x407c57–0x407c66. GoToPosMsg's
  visitor 0x405e20 calls sink slot +0x78. Both 0x4e07b8 and 0x4e1638 point
  to 0x43fa70 there. The receiver checks +0x15, replaces Y with path1.y
  and clamps X (0x43fb4a–0x43fbc5), then passes +0x14 to 0x472dc0.
* Via 0x472c30 → 0x472be0 → 0x472b30 the flag reaches job+0x16.
  In vtable 0x4e529c, +8 selects 0x472e90. First execution writes actor+0x38
  from that flag (0x472ed2); both 0x473007 and 0x473078 call the clear
  at 0x472cb0 (write at 0x472d75).
* This bounded host maps start/end onto its existing WalkJob, not a new
  native message queue or exact nested-job timing. A replacement walk,
  terminal result or restart cannot retain the previous sneak mode. Missing
  or nonpositive sneak speeds reject the request before replacing a target.
  It does not port deferred native requests, item-on-floor, cross-room
  clicks, or sneak-use on objects. See `test_real_pointer.cpp` (portable
  `--episodes pointer`) and `test_actor_lab.cpp`; native window input still
  needs manual verification.


### Dialog resources from other archives

The developer screen is a fallback if the presentation cannot bind.
A root error now names the archive member, the expected XML tag, and the
actual tag or root count. These XML members come from `gamedata.bnd`,
not the graphics archive. This diagnostic does not automatically accept an
unknown document shape or promise gameplay for every modified catalog.

### Fan mods: what the readers accept

Checked on three released mods (their data is not in this repository). The rules
below are the original's own, with the function that shows each one.

Level files (`game.exe`):

- text between tags is ignored, and a comment ends only at `-->`;
- a repeated object, item or action overwrites the earlier one (0x4435c0,
  0x4436e0, 0x447520, 0x447630, 0x447a00, 0x43f190), also hotspots (0x4475b0);
- a missing action is skipped (0x439fe0 gives no script for an unknown neighbour).

Dialogs (`GFXEngine.dll`):

- 0x10005b20 hangs every element on the dialog, wherever its tag stands;
- a missing element or image is left out; a button without a state image keeps
  its picture (0x3200), and an authored `size` is its hit area (0x33b0);
- `<animation>` is a flip-book of 83 ms a picture that starts over (0x16c0);
- levels find their menu button by set and level number, not by name
  (0x1001d970), and a level beyond the slots has none.

Our own choices, not taken from the original:

- pictures of one dialog are limited to 96 MB;
- the mod's fonts are loaded under a marked family name (`font::makePrivate`),
  so an installed font of the same name without Cyrillic cannot replace them;
- the three lessons are played by `RouteStockHost::Director` (Build 84's HAL,
  0x45b600, 0x45a550, 0x459520): signs, dummy doors, the adviser's panel
  (`dialogs/tutorial.xml`), the arrow and the held camera. Their neighbor walks
  the routes of `lessonRoute()`. A mod's lesson without a neighbor just runs out
  its clock.

`test_menu_pages.cpp` draws every menu page of a data folder and starts every
level of it as the game does.

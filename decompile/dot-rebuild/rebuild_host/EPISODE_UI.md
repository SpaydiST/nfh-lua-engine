# Build 84 episode UI: scope and checks

This is an implementation in the rebuilt host, not a claim that the original
dialog manager or every front-end screen has been recovered. It uses the
mounted game and art packs, not screenshots, embedded replacements or a
launch of the original executable.

## Controls

* Episode selection: double-click a playable tile, click it and then the
  green arrow, or use arrows and Enter. Esc / the cross exits. A dialog
  tile by itself never adds a level to the game catalog.
* Play: click an object or the floor. Click an inventory icon to select it,
  again to clear it. Tab cycles items and empty hands. A five-slot strip
  scrolls for additional items. Right-click or F8 offers verified named
  actions for the current state; this also provides a fallback for targets
  that cannot yet be picked visually.
* Esc or the upper-right mission button opens the pause/briefing page.
  Esc / Enter resumes the previous clock state. R restarts; the menu can
  return to selection or quit. F7 during play toggles output. Space freezes
  or restarts world stepping separately from the menu.
* From the picker press O, or use Options in the pause menu. The speaker
  / M toggles master mute, and the Time Limit checkbox / T affects the next
  start or restart only. OK / Enter commits; Cancel / Esc discards the
  draft. Neither action unpauses the run. Changes last only in this process;
  nothing reads or writes the original gameoptions.xml.
* The result screen offers restart (R) or return to selection (Enter).
  Only the session's terminal report determines the outcome, quota and
  trick count. Drawing a result does not trigger a save.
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
  reproduction of the native message list, frame cadence or confirmation
  dialogs.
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
* Host decisions, not verified original parity: Segoe UI text, key bindings,
  hints, button hit boxes, static portrait, no simulated thoughts, rage or
  bonus meter, no volume sliders, trick camera option, profile reset,
  credits, medals or previous-best display. The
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
named actions, options draft/apply/cancel, active versus restarted timer
limits for all three catalog entries, and restart without stale stock. It tests portable labels
and controls, not Win32 GDI rasterization or hardware input. It asserts an identity
transform for all 480,000 normal pixels, no upscaling up to a 4K monitor
width, bezel rejection, the HUD boundary, and centered downscaling. On Windows,
repeat the controls above in the rebuilt executable, including clicks near
the world / HUD boundary at normal and high DPI, transitions during an active
animation, pause/resume audio, exit and result persistence with a separate
test profile. Keep the original program and saves out of that test.

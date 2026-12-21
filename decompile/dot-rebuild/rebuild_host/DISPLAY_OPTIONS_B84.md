# Build 84 screen settings and host presentation

The default rebuilt host still opens a fixed **800 × 600** client (smaller
only if the work area cannot fit it). The client is centered before adding
the window borders, then clamped to the work area. No settings file is
discovered or read automatically.

For a borderless window on the current desktop, use one of these forms:

```text
NFH84DevHost.exe --borderless "C:\NFH\build\data"
NFH84DevHost.exe --screen-options "C:\test\gameoptions.xml" "C:\NFH\build\data"
```

The optional graphics, sound and separate rebuilt-profile paths follow
the data directory as usual. These prefixes are for normal presentation,
not the separate Pie diagnostic. The second form reads **only**
`gameoptions/screen@fullscreen` from the specified regular file, for example:

```xml
<gameoptions><screen fullscreen="true" bitdepth="16" backbuffer="0"/></gameoptions>
```

`true` requests borderless; `false` requests the desktop window. The import
is read-only and deliberately stricter than the game's defaults: a single
root, one direct leaf `screen`, an explicit lowercase boolean, the shared
attribute-only XML grammar (UTF-8 or BOM-marked UTF-16), at most 64 KiB.
A bad or ambiguous request fails before opening a run. Other fields, even
`bitdepth` and `backbuffer`, do not configure the rebuilt renderer.

**Not exclusive fullscreen.** The opt-in popup covers the monitor, not just
its work area. It is not pinned above other apps. GDI displays the original
logical frame centered in a 4:3 rectangle with black bars. The same transform
maps clicks; the bars do not dispatch actions. No DirectDraw cooperative
level, monitor resolution, refresh rate, palette or desktop color depth is
changed. There is therefore no display mode to restore on exit.

## Evidence (static PE32 addresses)

* `game.exe` SHA-256 `21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`.
  Constructor `0x40a8c0` initializes +0x19 to 1, +0x1c to 16, +0x20
  to 0. Startup `0x412141–0x412151` loads `gameoptions.xml`.
  `0x49b380/0x49a960/0x49b5e0` intern `screen/fullscreen/true`.
  `0x40a025–0x40a08e` compares the attribute with that literal and stores
  the result at +0x19. `0x413780 → 0x413610 → 0x413460` compares code
  units exactly. The writer `0x40aa4e–0x40aa8d` emits this boolean under
  `screen`; the following fields include literal bitdepth 16 and backbuffer 0.
* `0x4121bc–0x412207` passes +0x20 as the backbuffer count and requests
  800 × 600. Surface format is 0 for windowed, 14 for fullscreen with
  bitdepth 8, 6 for other fullscreen requests. `0x41b1b0 → 0x41b040 →
  0x41a280` constructs the DirectDraw context. Windowed `0x41a45a`
  uses a normal cooperative level and, for the matching window handles,
  `0x428af0` centers the client using screen metrics before AdjustWindowRect
  (style 0x80c80000). This corrects centering the *outer* frame on the
  work area, which shifts the client when caption and taskbar heights differ.
* Native fullscreen `0x41a3bb → 0x428be0` is a topmost popup at (0,0).
  `0x41a3d0` requests cooperative flags 0x11. `0x419cb0` maps format
  14 to 8 bpp and 6 to 16 bpp before SetDisplayMode at `0x41a3fb`.
  The teardown call `0x41adac → 0x419f40` tests context +0x4b0 and,
  for fullscreen, calls RestoreDisplayMode (`0x419f72`), restores normal
  cooperative flags 8 (`0x419f8f`) and shows the cursor before release.
* `GFXEngine.dll` SHA-256 `d7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f`.
  The game copies +0x19 to an options message +0x1c at `0x4018e3`.
  GFX `0x10020fdf–0x10020feb` copies it to +0x24 and +0x25; the
  restoration path `0x1002054d` copies +0x24 back to +0x25. Game
  `0x402608–0x40260b` reads +0x25 back to +0x19. This round trip is
  not evidence of a live mode switch. The supplied `gamedata.bnd` member
  `dialogs/options.xml` (SHA-256 `414180339c2414fc26fb2aaab67e64af6eea4c61a21f6b58cd47a20e1be0beb8`)
  has buttons for sound quality, time limit, autoscroll, colored cursors,
  music/master mute, reset, cancel and OK, but none for fullscreen.

## Checks

`python3 verify_three_stage_runtime.py /path/to/data --episodes engine_ui`
covers strict XML selection, both UTF-16 byte orders, centered client origin,
wide/portrait/odd and reduced viewports, bar rejection, HUD boundary and
actual picker tile/start hits. On Windows, check both startup prefixes,
desktop centering and click alignment at different DPI, alt-tab, display
changes and exit. A cross-link does not verify physical display behavior.

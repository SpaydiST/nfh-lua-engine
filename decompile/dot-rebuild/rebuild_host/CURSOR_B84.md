# Build 84 cursor bank and presentation

Static evidence, not a Windows playthrough. Run from the engine directory:
`python3 -BO rebuild_host/verify_cursor_b84.py DIR_WITH_GAME_EXE_AND_GFXENGINE_DLL`.
The verifier pins both image hashes, checks call targets, key strings and
hotspot stores, and does not execute either image. See also
[NATIVE_POINTER_B84.md](NATIVE_POINTER_B84.md) for the click and hit rules.

## Native paths (preferred virtual addresses)

* In game.exe the default options constructor selects **colored**:
  `0x40a8d1` loads 1, `0x40a90b` stores DL at +0x2d. The screen parser
  reads `coloredcursors` at `0x40a202` and stores its result at `0x40a29f`.
  This constructor default is not a claim about a specific saved XML.
  `0x404e15–0x404e2d` tests that byte; false goes to the alternative resource
  bank at `0x4059a6` instead of loading the TGA bank. Wait (resource 125) is
  registered independently at `0x404de5`.
* The 12 TGA registrations at `0x404e53–0x405980` pass an image and a pair
  copied by `0x404a7b–0x404a8a`. In 32×32 source pixels the hide hotspot
  is (17,25), camera (3,4), four door directions and nocombine (0,0);
  arrow, use, usewith, move and look (1,1). See `native_cursor.hpp` for names.
* `0x407240`: wait, GUI, retained camera, illegal, object, floor, room goto,
  arrow. An object with an item selected gets usewith before door/hide/look
  checks. The HUD slot +0x3c at GFXEngine.dll `0x100a3908` points to
  `0x1000ffe0`: inventory hover gives use, otherwise an item selected gives
  nocombine, otherwise arrow. This describes the icon, not action success.

* GFXEngine.dll: the coloredcursors key (0x10074ee0) is read on a click
  at 0x1001fc3e. 0x10020fb2 duplicates the entry value into saved +0x26
  and draft +0x27. 0x1001fc68 toggles the latter; 0x1001fc7a updates the
  button, 0x1001fcb2 also sends the value in event +4. The event vtable
  0x100a21d8 dispatches via 0x1001f780 to slot +0x3c. Game.exe 0x4028d3
  copies +4 to options +0x2d, clears and reloads the bank at 0x402901 and
  0x40290a, then selects arrow. This is a live change, not just an OK flag.
* Cancel (GFX 0x1001fb18) restores +0x26 to +0x27 at 0x10020532 before
  returning the settings. Game.exe 0x4025f6 copies +0x27 back to +0x2d.
  The additional cursor event created at GFX 0x100206e6 does not show
  the regular explicit +4 payload store before dispatch at 0x1002073f.
  The restored setting is proven; the exact transient OS icon on Cancel
  remains unverified. The host restores the prior bank deterministically.

## Rebuilt behavior and limits

The coloured bank comes from the user's graphics archive. The optional
second bank comes from **game.exe immediately beside the data directory**,
only if the whole 1,265,664-byte file passes the verifier's Build 84 SHA-256.
No executable is mapped or run; the host reads bytes into memory once and
sends only 308-byte RT_CURSOR data blocks to CreateIconFromResourceEx.
No cursor bits are added to the repository. No other directories are searched.
The pinned .rsrc file offset is 0x114000, RVA 0x11f000. Starting at 0x114a98
with stride 0x150, leaf n is at base + (n-1)*stride. The verifier checks the
RT_GROUP_CURSOR -> RT_CURSOR edges independently of the host.

| Shape | Group | Leaf | Monochrome hotspot |
|---|---:|---:|---:|
| hide | 147 | 14 | 15,25 |
| camera | 140 | 11 | 3,4 |
| door up / right / down / left | 139 / 142 / 138 / 141 | 10 / 13 / 9 / 12 | 0,0 |
| arrow / use / move / look | 115 / 120 / 119 / 121 | 1 / 3 / 2 / 4 | 1,1 |
| usewith | 124 | 6 | 1,3 |
| nocombine | 127 | 8 | 0,0 |
| wait (independent of toggle) | 125 | 7 | 16,16 |

With all 12 pairs installed, the authored checkbox previews the selected
bank immediately. Cancel/Esc discards changes and OK keeps them for this
process. Handles are cached instead of re-created at every change. If the
PE is absent or unrecognized, or any of the twelve pairs cannot be created,
the row stays checked, exposes hover help only and accepts no command.
A missing coloured sprite falls back to the system arrow; missing wait uses
the system wait cursor. Menus use the normal arrow, not a claim of
every native dialog's individual state. Look and hide require unambiguous
logical definitions; the resolver never invents them from sprite names.

A Win32 cursor uses the unscaled bitmap and hotspot. Only its client point
is mapped to the 800×600 presentation and 800×512 scene before camera
translation. Neither icon size nor hotspot is multiplied by host window
zoom. WM_SETCURSOR and post-paint updates share the current hit test, so
a camera pan can change the icon without a mouse move. No cursor hiding or
mouse warp is used.

`engine_ui` exercises alpha conversion, all 12 sprites, state ordering and
a real scene: a stationary point goes from a door to a remote wall after
a camera pan, then a different point hits a remote object. Hover issues
no commands. These portable checks and Win32 cross-compilation do not
validate OS-level cursor appearance, DPI, or interactive event timing.

For a real layout with GAME_DIR/game.exe and GAME_DIR/data, run:
```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
  rebuild_host/test_resource_cursors.cpp -o /tmp/nfh84-cursor-test
/tmp/nfh84-cursor-test GAME_DIR/data
```
This verifies all 13 resource signatures, hotspots, selection and rejection
of modified or truncated images without calling any PE code. The separate
engine_ui test simulates availability of a complete pair of handle banks
and checks real options.xml hits, hover, check state and draft rollback.
On Windows compare the live arrow, hide/usewith hotspots, wait, Cancel/Esc
and OK both with and without the recognized adjacent file.

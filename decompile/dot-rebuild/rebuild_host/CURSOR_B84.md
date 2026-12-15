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

## Rebuilt behavior and limits

The host loads the **default colored bank only** from the user's graphics
archive once; no assets or native PE resources are bundled. The alternate
bank / coloredcursors toggle is not implemented. Missing, malformed or
fully transparent images fall back to the system arrow; the loading screen
uses the system wait cursor. Menus use the normal arrow, not a claim of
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

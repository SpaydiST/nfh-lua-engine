# Build 84 world text bubbles

The floating text above Woody is not the lower-left thought-icon panel. The
ordinary object inspection uses a world message and the lifetime of the
authored `Use` job. This reconstruction does not infer a sentence from an
object ID or run a second, wall-clock timer.

## Original static chain

- Right-release inspection `game.exe:43f8cb → 473690 → 473240`. The latter
  queues the physical Approach; `4732d0` runs after contact and checks the
  current target's `0x20` flag. `4734c5..47351a` supplies the logical identity
  and `description` category (global `51aa3c` from UTF-16 `4e8a44`) to
  `478120`, which attaches them to its Use job via `4769b0`.
- `477968 → 476bb0` publishes that text at Use entry. `477ada → 476da0`
  and the Use cancellation path at `476fa5` clear it for the same actor.
  The payload is visitor vtable `4e5448`; `476960` dispatches slot `+dc`.
  The stage StringMgr is reset at `409169`; it reads generic strings at
  `40917a/4091b1`, then the level book at `4091fc/409228/409286`.
- `GFXEngine.dll:100a1938+dc → 10028ac0` finds the speaker via payload
  offset `+c`, resolves the string via the scene StringMgr returned by
  `10027a70` (the `+4` and `+8` arguments are jointly required), and passes
  `ingame_bubble` to `1002a1b0`. That function replaces the actor's current
  bubble pointer or clears it when the incoming text is empty.
- `1002a923..1002a961` draws a present bubble with the actor's projected
  graphic extent origin plus the current camera translation. The
  `1002df90..1002e210` composite places the TGA top, repeated center,
  bottom, and tail above that point. All four are 200 pixels wide in
  the supplied pack. Heights are 21, 4, 21, 24 respectively; the text
  wraps in a 190-pixel box with 5-pixel side insets. The count of center
  strips is `max(0,(4-21-21+textHeight+20)/4)`, integer truncation.
  The tail ends at the original actor extent, not the mouse location.
- The four TGAs are in `gui/ingame/textbubble_*.tga`; `fonts.xml` defines
  `ingame_bubble` as A.C.M.E. Secret Agent, 12, normal. The host measures
  and draws using the same installed face and size, clips to 800×512,
  and composes the HUD later. The GDI glyph raster isn't claimed
  pixel-identical to the original glyph renderer.

## Test and scope

The real Mail mailbox uses the episode book; Mail's microwave description
is shared from the generic book. A genuinely absent key produces no art.
The UI test checks both those books, asset bounds, wrap parameters,
camera motion, and the moment the Use child finishes. No original binary
is executed. Headless checks and Win32 cross-compile do not substitute
for manually checking font rasterization on Windows.

The original has another text producer, `4404ba → 478120`, for rejected
placement (`wrong` category, `declinetext` animation). This implementation
specifically wires ordinary object Look; it does not claim that every
placement rejection or scripted string is reconstructed by this patch.

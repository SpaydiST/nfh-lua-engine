# Build 84: common-engine parity checklist

Reference: stock PE32 Build 84, SHA256
`21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`.
Original binary examined statically; no native side-by-side run yet.
Do not infer original behavior from a running reconstructed episode.

| Boundary | Original evidence | Reconstruction / acceptance |
|---|---|---|
| Desktop window and presentation | `0x411e60` passes 800 and 600; `0x428af0` uses style `0x80c80000` and adjusts the outer frame from that client size. | Fixed desktop window, pixel copy at 1:1, smaller 4:3 view only when the work area cannot fit. Rendering and clicks share one rectangle. Check 100% and elevated DPI and cross-monitor dragging on Windows. The desktop-area clamp is a host accommodation. |
| Exclusive display mode | `0x428be0` configures popup at (0,0); the DirectDraw context requests exclusive fullscreen and restores display mode. | Not equivalent. Do not equate the fixed desktop window with restored fullscreen or legacy device mode selection. |
| Pointer and job dispatch | `0x412ad0` creates the mouse event including changed button; `0x407dc0` uses button-up events and per-left-release timing, then `0x406fb0 → 0x407240 → 0x4077a0` builds context, resolves cursor and dispatches. Native branches distinguish walk, look, use, item interactions and an illegal-action cue. | Basic pick/walk/use; the Win32 named-action popup is a diagnostic fallback, not original right click. Trace and compare hit order, priority with held item, separate button releases, look and blocked cursor, and repeated clicks before replacing it. The geometry test is not a native input-parity test. |
| Front end and transitions | `0x40f490 → 0x401b00` switches menu modes; `0x40ff90` drains deferred requests. `0x401e50`, `0x402100`, `0x402380`, `0x401f70` cover quit/exit/restart confirmation paths. | Existing episode selector, options subset, pause, briefing and results use original assets but approximated behavior. Needed: front-end mode sequence, modal confirm/cancel, options and authored cursor/font behavior. Test transitions with active jobs and focus loss. |
| Runtime lifecycle | World/actor/door job paths and resource loader are documented per subsystem; native music manager has separate normal/slow/fast slots. | Portable coverage exists for load, pause/restart, job contention, time limits, and full Peep/Mail/Sofa victories. Remaining checks include native clock/event ordering, actor interruption and state restoration, dynamic music, and Windows playback. Three episode replays are not general engine equivalence. |

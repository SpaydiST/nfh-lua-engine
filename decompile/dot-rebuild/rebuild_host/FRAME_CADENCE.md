# Win32 gameplay and graphics cadence

The common game logic stays at its existing 83 ms deadline (nominal 12 Hz), the
strict greater-than gate and at most one World step for each poll. The 8 ms
graphics/camera clock advances on its own, in up to four substeps; a longer
stall abandons the excess camera backlog. An earlier logic deadline can be
handled without waiting for the next graphics quantum. The old 16 ms
`WM_TIMER` polling period is not used for gameplay.

The Win32 client waits for either an input/message or whichever deadline comes
first. It uses a high-resolution waitable timer when available and a message
wait timeout otherwise. The client samples a monotonic millisecond clock;
that is an adaptation for Win32 scheduler precision, not a reconstruction of
DirectDraw's Present or a claim that the original used QPC here. When neither
the world nor camera changes, the cached frame avoids redundant drawing.
Actual compositor timing and older Windows timer resolution remain separate.

Every World advancement processes its sprite and audio transitions at most
once. A camera-only redraw never advances a sprite cursor, plays a gameplay
cue or changes the World clock. There is no actor interpolation introduced by
this change. Menus/resizing/destruction/popup input stay on the one window
thread. Entering a modal world menu or pause suspends the pacer, resets the
graphics clock and avoids catch-up on resume.

Source evidence: see decompile/recreation_b84/RENDER_CADENCE_B84.md in the same
repository. For the portable deadline/cap/wrap check, build
`test_frame_cadence.cpp` under C++17 and run it without launching the native PE.

## Rendering budget and timed UI

The Win32 build now compiles with optimization enabled. The logical 800×600
GDI surface is retained across paints, including resizes that only change the
final blit. A camera-only render reuses the most recent subject binding;
the 83 ms World step still synchronizes activations and advances sprites.
The presentation loop flushes pending paint after a world/graphics/menu pass,
so mouse traffic cannot defer frames indefinitely.

Splash, credits and episode cards sample the same monotonic clock as the
presentation loop. They do not use coalesced window timer messages or the
actor clock. Their authored paths/durations are unchanged; a late wake
samples the current pose rather than replaying pending intermediate frames.
The final compositor/display rate and hardware timing still require a
native Windows run.

The scene keeps a bounded, per-archive decoded texture cache. Per-pass limits
still apply to cached entries. Composition blends directly into the checked
target rows without allocating a temporary full-frame image. The panning
benchmark (`verify_three_stage_runtime.py DATA --episodes engine_render_perf`)
checks that camera-only samples do not advance actors or replay cues. In the
optimized Linux render-only benchmark, median scene composition across Peep,
Sofa and Mail fell from 1.87–2.10 ms to 0.37–0.49 ms; the old and new frame-sequence hashes
matched across all 603 frames. That does not measure Windows GDI, monitor FPS or user-visible frame pacing.

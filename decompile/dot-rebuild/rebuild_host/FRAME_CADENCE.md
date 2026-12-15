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

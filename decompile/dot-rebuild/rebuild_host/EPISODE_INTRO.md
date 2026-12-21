# Build 84 episode loading and intro

Scope: presentation opt-in for RunSession, not a change to any episode script.
See EPISODE_INTRO_B84.md in the static decompile tree for the PE verification
program, preferred-image addresses, message slots and call sites.

- The visual host selects the deferred gate when graphics, fonts.xml, the
  archived logos and the chosen briefing are available. Immediate headless
  opens do not wait for GUI messages. Missing intro media retains gameplay;
  timer or paint failure releases the pending gate instead of hanging.
- GFX 1002c240 uses loading.tga, 1002c0aa sets the 372×51 progress origin
  (214,473). 1002bf83–97 gives the loading caption box (0,530,800,70).
  This host is synchronous and only knows analysis, bind start and successful
  completion. It does NOT fabricate an intermediate MsgList item count.
  The 250 ms completion hold is asynchronous rather than sleeping the UI.
- World 43b238–43b2dc posts music/jingle_levelstart.mp3 on frame zero.
  The separate logic pacer advances the disabled WorldTick, not the queue of
  jobs or level clock. 4417a0 marks ready only on acknowledgment, with the
  scene serial guarding against stale UI work. An independent 16 ms timer
  updates the movie with elapsed milliseconds, not a fixed frame count.
- GFX 10011ff0 uses two images and three pairs of texts, not one static
  picture per episode. All positions, fonts, strings and indices are driven
  by data or by the verified timing table. Shared cue strings come from
  generic/strings.xml and titles from dialogs/briefing/<active-key>.xml.
  The 800×600 layer uses opacity 0x80 and color bytes 22 23 21 (GFX globals
  100c65f0/100c6614); the current stage projection supplies its backdrop.
- Skip: release of a non-modifier key or left mouse button; ignore Tab, the modifier/
  lock keys listed at GFX 10011f51 and clicks on the progress screen. The
  same input is consumed rather than passed through to the HUD or actors.
  Timeout is strict unsigned now > start + 8000, not >=.
- Limits: no claim of pixel equivalence. GDI requests the archived family
  and styles but Windows can substitute a local font. The outline, antialiasing,
  compositing and visibility of the underlying frame are not PE capture tested.
  The message round trip is a serial-guarded direct callback, not a full native
  replay or the entire GUIEngine. No native Windows playback was tested.

Run verify_three_stage_runtime.py DATA --episodes engine_ui from the rebuild
tree. test_episode_ui.cpp checks the loading pictures, the actual three titles,
key and mouse filters, stale serials, timer boundaries, jingle, and first
enabled update, then continues with the existing live HUD replay.

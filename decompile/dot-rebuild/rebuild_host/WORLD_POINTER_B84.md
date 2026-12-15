# World-space clicks in the shared host

Normal input uses the renderer’s 800 × 512 viewport and camera transform once.
The developer’s room-local probe stays separate. Panning is never an instruction
to move the actor or change its logical room.

## Static evidence (stock Build 84; no PE execution)

* GFXEngine.dll 10025910 / 100259b0: worldwide object search, descending
  layers, registration order inside one layer, inverse room translation.
  10025890 chooses the first inclusive region. Unknown equal-layer order is
  rejected rather than sorted by object name.
* game.exe 406fb0 / 4070a2–40719a: an empty-handed remote door hit goes
  through region classification, preserving the object parent. Door identity
  comes from logical definitions, not a slash in the object name.
* 407bfd / 407c9f and 43fa70–43fba5: a floor supplies room-local X and zero
  to the path projector. A remote wall requests a room without a final
  point. A wall with an item is illegal. World coordinates are not waypoints.
* 475940 / 475a40 and 4471a0: reuse the existing weighted room walk planner,
  filtering links for actual placed endpoint pairs and live 0x20 gates.
  Each segment uses the existing adjacent-door command with its own lease,
  animation and commit. Arrival checks the target room, incarnation and
  currently available command before inventory or object mutation.

## Scope of verification

Run the portable runner with `--episodes world_pointer pointer engine_lifecycle actions`
and a release data directory. The world test accepts explicit repacked media as
well. Peep checks four door commits and a container take at scene frame 347
after mouse panning, an arrow pan in transit, a held-item install from another
room, a two-door sneak with exact floor endpoint, wall arrival, and a scene
replacement in mid-crossing. It also checks that sneak mode survives the
door-to-door and door-to-floor commits without a false normal-music sample,
and that a new left click on the final floor cancels the previous sneak
pace. Mail and Sofa also replay a remote fridge take followed by the
microwave action. None of those tests edits the episode resources.

This is not full instruction parity: a busy actor is not interrupted by a new
remote route, ambiguous geometry is not guessed, and unknown recipes (including
held-item floor combinations) do not silently become walks. The host checks
live state again at each leg; no claim of native mid-route replanning or live
Win32 mouse testing is implied. For the native nocombine context the host
uses the registered `sfx/illegal.wav` in the mounted archive. No sound is
invented for a route refusal; the original extra PCM parameters are not
recreated.

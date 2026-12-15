# Build 84 classic stock Neighbor movement

The bounded `ClassicStockMover` binds to `level_sofa` and `level_mail` in the
supplied data only. It does not replace the independently verified Peep adapter
or own the episode switch, scoring, catch policy, engagement registry or game UI.

## Evidence and contracts

* `level_sofa/level.xml` L67–77 places the stock `neighbor` in LIR at (500,420);
  `level_mail/level.xml` L49–61 places it in KIT at (400,420). Layer 4 and
  Loader's absent-animation default `ms2` both match. None of these initial
  positions is derived from the actor's sprite pivot. Loader's absent object
  position becomes (0,0), not an implicit offset from the room origin
  (`Loader.dll` 0x10008ad5–0x10008b2c).
* Build 84 Loader invokes generic scope first (0x100048d9–0x100048e9) and the
  scenario scope immediately afterward (0x100048ee–0x10004901). Duplicate
  `CreateGLObjMsg` reuses the already registered actor; each emitted speed
  writes its own key (game 0x43ee80 → 0x447520). Both use the same actor
  identity/gfx key. In these two cases there is no conflicting key: generic
  has 4 `mg*` + 4 `mr*`, Sofa adds 4 `mrwc*`, and Mail emits no speed
  override. Pose starts at `ms2`; mode 0 normal is default. Runtime mode
  writes follow original SetMotion (0x479660/0x479667); mode 3 is enabled
  only for Sofa, where all four native direction rows exist.
* `authoredContact(name)` retains the exact base marker and its original
  anchor; `liveContact({name,room,anchor})` instead projects a real World
  observation, including a replacement's actual anchor. Never substitute
  the variant point because the base is inactive. Known variant-to-room
  bindings come from their supplied replacement declarations
  (`level_sofa/combine.xml` L3–25, `level_mail/combine.xml` L3–45).
  Room-targeted soap positions are externally observed; no fake coordinates
  come from this adapter. Both contact forms require the named
  `neighbor` hotspot, and add in wrapped 32-bit coordinates (0x445aa0).
* Sofa's original marker resolves to LIR (335,410), broken sofa to LIR
  (335,420) when its ordinary replacement anchor is (0,0). At Enter,
  0x473830 checks actor occupancy (0x47388a), chooses the active
  primary/fallback (0x4738d8–0x47394d), writes the used target at 0x473975
  and runs `enter` timing; it does not move the actor's XY.
  `canEnter` validates that the mover already reached the scheduled marker
  and the supplied selected target is a real candidate; it never mutates.
  `applyLeave` models 0x473b8e / 0x473bf6 / 0x473c4a / 0x473c9f:
  confirm the actual previously used record at the host, clear engagement
  there, and write **the LeaveJob subject's** anchor + named `neighbor_out`
  before `leave`. Native 0x473b11 uses engagement as a nonnull guard;
  0x473b32/0x473b60 and 0x473c76 use the job's explicit name. Automatic
  Leave names the used record (which may be retained/inactive, e.g.
  trapped mailbox after restore). The narrower modeled explicit exception
  allows Sofa's laxative child to name the ordinary base while the actor
  occupies the broken sofa. Neither API writes an animation or changes room.
  The host owns the activity/lifetime of the object.
* `goToObjectX` resolves target X and preserves the actor's current Y
  (0x47a550 same-room gate; 0x47a5b5 → 0x445aa0, 0x47a62c →
  0x44b9f0). This is not a floor click or a full named approach with
  its target Y. Actual movement still uses the native single-axis
  WalkStep rules.
* `makeApproach` plans via the tested shared directed route algorithms.
  Room-only goals retain the arrival endpoint rather than inventing
  a last in-room target. Every door edge checks both activity masks
  0x20, obtains stable named entity IDs and a host RAII lease, writes
  the arrival-side `neighbor_out` with no live room while the two
  animations run in parallel, then commits arrival and releases
  (0x4741e0, 0x474317, 0x4743d1 and 0x4749a2).
  Native departure busy 0x08 selects `ms3` frame 0 (0x47471d,
  0x4748fc/0x474917; 0x51963c initialized at 0x4a74b0 from
  UTF-16 literal 0x4e18c8); a conservative host may also wait for a
  held arrival lease. The eight supported directed edges are LIR↔KIT,
  LIR↔ANC, KIT↔ANC, ANC↔TOI. The FRO branch is deliberately excluded:
  it is a leaf accessible to Woody, and this stock subset lacks its
  named neighbor actions/geometry. An absent flag observation fails closed.

## Portable validation

Build and run against the exact supplied archive (no original executable run):

```sh
g++ -std=c++17 -O1 -fsanitize=undefined -fno-sanitize-recover=all -Wall -Wextra -Wpedantic -Werror \
  rebuild_motion/{classic_stock_mover,test_classic_stock_mover,interaction_reach,actor_motion}.cpp \
  rebuild_loader/level_config.cpp rebuild_assetmap/asset_map.cpp \
  rebuild_core/room_routing.cpp rebuild_bnd/bnd.cpp -lz -o /tmp/test_classic_stock_mover
/tmp/test_classic_stock_mover /path/to/gamedata.bnd
```

The real-data regression covers both placements, all authorized mode
families, safe entry/exit rejection, real branch anchors, an exact busy
door wait, seven paired crossings, re-route on a disabled direct KIT→ANC
edge, unknown gate refusal and room-only arrival. Synthetic inputs in that
test only exercise observed conditions (held lease, missing/disabled
gate, and a sample live soap position). This test is a movement/geometry
boundary, not evidence that either complete episode can be played.

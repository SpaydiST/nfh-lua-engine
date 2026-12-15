# Stock glue reaction execution bridge

**Runtime component, not yet plugged into the live actor host.** The bridge
receives only resolved runtime inputs; it owns the ordered jobs and scorer
invocation, without a public mark-use-finished or award command. The source
and test neither execute the old binary nor import user saves. Test
durations verify sequencing, not the native live Loader timings.

## Host bindings

`buildGlueReactionBatch(npcId, glueRuntime, scorer)` supplies the exact four
children for `StockPeepJob`'s fifth constructor argument (`ResolveGlue`).
Use it only for the stock neighbor selected by the native stage/actor
factory. A provided batch resolver that cannot bind does not fall back to
individual glue/reaction requests. Construction validates an active exact
object identity and the runtime UseJob binding; it does not score anything.
The world remains authoritative for live actor identity, world object
registration, placement generations, actual animation timing, combo clocks,
music/SFX playback, and removal. Do not pass in a synthetic action-completion
child in the live application. The glue and shout actions in the provided
archive both have `time="auto"`; obtain real action definitions and timings
from the actual live-Loader evidence, not from this component.

Keep original and glued binoculars as separate type-1 GLObject records.
`0x438c80` on a nonactor clears the active bit 0x20 and animation, but
doesn't delete the registration or change room +0x1c / position +0x28/+0x2c.
`0x448bf0` still finds it by name (filter is virtual type, not visibility);
state-3 ApproachJob deliberately aims at that preserved original marker
when either variant is active. The real Showcase original keeps
`room1/(837,-50)` with stock Neighbor offset (736,466) → (1573,416), even
while the replacement is visible at room1/(0,0). After reaction, retain
the inactive glued record as well, but expose neither inactive object to
the active scene or player-hit layer. Registering exactly named definitions
and loading authored data never implies active scene membership.

## Ordering and typed effects

| Native evidence | Runtime bridge |
|---|---|
| `0x470d73`, `0x47b350`, `0x479b00` | Send a typed prelude notice for message class 0x4e5798 / sink slot +0x68. The following conditional 0x4e7990 actor message goes through slot +0xb0. The predicate really reads one byte of Room+4 (name pointer stored at `0x44beef`), so the portable default emits an unresolved-condition notice, not an invented camera flag. Presentation handlers are not implemented here. |
| `0x470dcf`, `0x4772f0` | Queue the real `kit/binoculars_glue:peep_glue` UseJob, wait for the queue to complete it. No fabricated child duration or public success signal. |
| `0x470dfd–0x470e15`, `0x47c290→0x47ba80` | Args are result, trick key, selector argument 2, mode 0. Object fields are normalized selector 1 at +0x10 and mode 0 at +0x14 (not mode 2). There is no authored nested action at +0x18. |
| `0x47bdb4–0x47bdfc`, `0x47be01–0x47be4f` | Only at the ReactionJob execution add the authored next quota and conditional +3 if the real combo remainder is nonzero. Emit typed HUD award, combo extension request (authored angrytime or World +0x84), event SFX ID, and `music/jingle_joke.mp3` cue. Native first glue quota is 30. A zero quota advances the trick index only, without score, combo, audio, shout or dirty signals. |
| `0x47be81–0x47bff9`, `0x4618b0→0x479610` | Nonzero mode-0 branch queues its own child sequence: `shout` topic, then stock Neighbor's `shout2` (selector-1 entry in all three noncombo tables) or `shout2_extra` when already in combo, then callback 0x47bc90. The scorer marks dirty only in that callback, not at score addition. |
| `0x470e4c`, `0x451e80→0x479560→0x438c80` | Outer queue then retires the glued object through identity-checked deactivation; it does not delete the registered record. |

The reconstruction conservatively blocks on an unknown authored trick, combo
fact, unavailable real action, or mismatched installation incarnation, instead
of allowing partial synthetic completion. In particular it prepares a genuine
shout job before mutating score, a fail-closed integration guard rather than
a claim that the original checks action validity before raw score addition.
If an earlier action was physically interrupted or the actor/target was
replaced, the host must cancel its pending actor jobs as appropriate. Visual
notices do not assert camera movement or audio playback. Combo mutation, HUD
rendering, and final world mode consumption remain the runtime owner's job.

## Reproduce the component tests

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined -O2 \
  rebuild_result/peep_glue_reaction.cpp rebuild_result/peep_glue_reaction_test.cpp \
  rebuild_result/peep_stock_neighbor.cpp rebuild_episodes/episode_states.cpp \
  rebuild_result/reaction_scorer.cpp rebuild_loader/level_config.cpp \
  rebuild_bnd/bnd.cpp rebuild_assetmap/asset_map.cpp -lz -o /tmp/nfh84-glue-reaction-test
/tmp/nfh84-glue-reaction-test /local/Showcase/gamedata.bnd
```

The optional archive verifies actual stock action names and quota; the test
harness uses actual rebuilt `UseTimingJob` with artificial test durations to
verify ordering. No playable result, no old executable run, and no completion
or save conversion is claimed.

## Real fallback and prior sofa exit

The actual Showcase `level_peep/level.xml` supplies `angrytime="280"`.
Loader.dll instruction `0x10008483` fetches the key initialized by
`0x1001bb70` from literal `0x10028484`. It initializes the level-size
message field +0xc to 120 at `0x1000849d`, writes a parsed existing
attribute at `0x100084c2`, and emits the message at `0x100084d7`.
The message vtable `0x1002760c` dispatches via `0x10008240`/sink slot
+0x14c; game receiver tables `0x4e07b8` and `0x4e1638` both map that
slot to `0x4409f0`, storing the field at World +0x84 (`0x440a13`).
World constructor `0x43bae7–0x43baed` clears the combo remaining, baseline
and delay, before the layout updates the fallback. Glue's omitted
trick-local angrytime supplies -1, so a first noncombo reaction publishes
base 30, bonus 0, combo duration/baseline 280 and delay 60. The host can
provide authoritative `{world.timers().combo_remaining, layout.angryTime}`
after startup, and uses those live timer fields thereafter; it must not
hard-code zero at every reaction.

Before launching the stock Neighbor's state-3 route, EnterJob writes used
object name via `0x473975`. Approach queues its MoveJob at `0x44aa22`;
that MoveJob checks used object at `0x475cc6` and schedules LeaveJob
at `0x475ce6–0x475d0d` with immediate start, before route search at
`0x475d50`. LeaveJob `0x473ae0` clears the used marker, sets position from
the leaving object's `neighbor_out` (here lir (685,395)) and queues the
real leave action. Resume MoveJob only after that child retires. Approach
itself has a second used-object check at an exact reached contact
(`0x44a8d9→0x44a922`); neither path grants permission to fake an unoccupied
actor or skip the get-up action.

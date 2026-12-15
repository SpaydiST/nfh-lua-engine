# Build 84 level_sofa (supplied archive only)

This is a portable data / queue compatibility component, not a complete game,
playable Sandbox release, original state dump, or original Windows launch.
All values below were audited against the supplied archive and static game or
Loader references. The full stock switch plans are inert; only the runtime
built jobs may produce side effects.

## Archive binding and player route

`bindProvidedProfile` authenticates nine raw file members spanning stage
metadata, both levels of object/animation definitions, the stage layout, and
its combinations, tricks and trigger. No guide or retail rules supplement the
files. The exact BND reference used by the tests has SHA-256
`075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42`.
For live use duration semantics see
[`../rebuild_start/live_action_duration.hpp`](../rebuild_start/live_action_duration.hpp);
the binder retains the 122 action rows for the two placed actors. Literal
time is retained; auto uses signed max of two beginning one-shot animation
counts, then max(time−1, 0), as recovered from Loader. Known loop duration
−1 is not an unresolved record and does not override a positive partner.

Campaign key `level_sofa` has authored alias `level01`: declared reachable
4, minimum quota 50, time 3600, combo duration 240. Woody starts in
`fro(380,218)`, neighbor in `lir(500,420)`, both layer 4 and `ms2`.
The actual intro routes through literal room `anc`; unlike supplied Peep,
this room exists. The exit-from-fro approach is `(56,218)`, then enter18,
leave23, paired arrival `anc(840,420)` with pose `ms3`, then authored
`start` duration 8. Outer door default action is `end`; do not turn this
scripted cross-room movement into an ordinary door click. The separate
`classic_woody_intro` adapter exercises that progression. The supplied
rooms have ten directed Woody legs and eight interior neighbor legs. The
`anc/bas` and `lir/bed` placements are not authored routing edges.

| Item | Genuine source / Woody contact | Authored default | Take |
|---|---|---|---:|
| saw ×1 | anc/ark (640,390) | open | 18 |
| egg ×1 | kit/fridge (640,390) | open | 18 |
| laxative ×1 | toi/firstaid (405,420) | open | 14 |
| toiletpaper ×1 | toi/paperbracket (530,397) | examine | 18 |

All four are real containers with authored open/close at time 0 and a
take action. The paper bracket's examine default is distinct: this table
does not assert that a plain mouse click instantly transfers the item.
Open/inspect inventory, count checks and mutation belong to the World host.

| Ingredient | Object → replacement | Woody use ticks | Reaction 1 quota |
|---|---|---:|---:|
| saw | lir/sofa → lir/sofa_broken | 180 | 25 |
| egg | kit/microwave → kit/microwavedirty | 23 | 10 |
| laxative | kit/beer → kit/laxativebeer | 23 | 18 |
| toiletpaper | toi/toilet → toi/toiletstuffed | 23 | 10 |
| no item | lir/tv → lir/twistedantenna | 23 | 15 |

The TV is a separate single use. `toiletpaper` is also an independent
authored trick on the neighbor's observed paperless branch, quota 10.
There are therefore six authored trick rows although the level catalog
declares four reachable. A recipe's application alone does not award score.

## Native queues and states

| Static Build 84 evidence | Recovered behavior |
|---|---|
| game vtable 0x4e4f90; run 0x46f650; jump table 0x4705b8 | Episode state +0x0c, resume +0x10, sit count +0x14; ordinary case 5 falls through without rewriting the state before the shared sofa branch. |
| calls 0x46f9aa and 0x470068 → 0x479f10; 0x473830 | Approach to base sofa / toilet marker, Enter with active fallback, not an approach to a descendant with a different contact. Sofa base and broken contacts are (335,410) and (335,420). |
| 0x44a739, 0x479f58–0x479faa, 0x44a970–0x44a989 | The script's value 1 is Approach+4 (interruption byte), outer Actor enqueue is non-immediate. Once approach proves room and both coordinates and disengagement, its next Enter is enqueued **immediately**; generic Enter queues its Use immediately too. Repair approach byte is 0. |
| 0x46f4c0, 0x46f709, 0x46f74b | Normal sit order beer, remote, plain, plain, beer. Route marker is kit/beer (550,395), even if inactive. Take is selected independently; the replacement hotspot (555,395) is not approached by case 3. Timings 31/26/31 and 15 respectively. |
| 0x46fbee, 0x46fcea, 0x46fd48, 0x46fda3 → 0x47c3b0 | Laxative sequence: prelude, surprise (6), reaction factory raw selector 0 / flags 3 with a nested base sofa Leave then Spit (18). The outer plan does not clean or restore beer here. |
| 0x46f945 and 0x46fee5…0x46fff8 → 0x47dc70 | TV discover3 (6), then mode2 / approach / mode0. After return: common reaction, optional authored approach, repair (23), restore base layer1. |
| 0x470034, 0x47010b…0x47040d, 0x470532 → 0x47d9e0 | Toilet mode3 uses real mrwc0–3 rows; case 11 mode0 and reads paper **bracket** slot. With paper: Use, grabpaper (5), dirty callback. Without paper: prelude, Use, raw selector2/flags2 reaction with nopaper (14) child. State and resume both become 12. Leave then inspect stuffed state; stuffed helper may do X-only hop/doubletake, reaction, clean (47) and restore. |
| 0x46faf2…0x46fb86, 0x47c320, 0x47ae70 | Broken sofa: prelude, raw selector0/flags2 reaction with fall (78) child; optional approach, repair (47), then restore base. |
| 0x46f2d0 → 0x47e120 → 0x47d780; level_sofa/trigger.xml | Accepted dirty_microwave nearobj once dispatch restores resume. Prelude, X-only move, doubletake by motion class, common reaction, optional authored approach, clean (23), restore base. This handler does not itself stand in for trigger acceptance. |

Where repair helper `0x47ae70` chooses an optional approach, it tests exact
position when **building the queue**, not after an earlier reaction moves
the actor. X-only motion `0x47a4a0` takes the current Y and within-room
authored contact's X; it is not a room walk. Native `GoToObjXJob` can no-op
outside the target room; the runtime adapter deliberately blocks that
mismatched observation instead of advancing the typed plan by teleportation.

## Host contract and remaining gaps

1. Bind the exact archive and store the profile plus stage queue state.
   Keep the inactive base marker's incarnation, room and anchor available
   when a variant is installed. Preserve the replacement's own hotspot.
2. On native stock dispatch, call `prepareStock` with observed identities;
   do not advance the switch again before its materialized job retires.
   Emit the declared topic and apply any immediate actor mode or context
   at acceptance. Push the prepared job non-immediately in the shared
   ActorJobQueue. Keep the outcome; on blocked, stop rather than continuing
   with a presumed successful previous step.
3. The host supplies same-state movement (including actual door routes and
   clearance), enter/leave engagement, and guarded reaction jobs, not
   state-setting stand-ins. Movement proof requires return of the actual
   child and exact final coordinates; entering retains an engagement to the
   selected target. The supplied timing job drives ordinary Use begin/wait/
   end. A replacement callback cannot run without a retired repair Use,
   the same known active variant, and the original inactive base identity.
   A reaction that accepts an explicit child cannot report successful retirement
   unless that actual queued child has retired.
4. Trigger dispatch, reaction scoring/timers, prelude behavior, normal
   GUI action reachability, game-over rules, rendering and full original
   timing are separate integrations. No score, event or movement occurs
   in either planning function. Stale identities, unproved route completion
   and unavailable world observations fail closed. Only the exact forms of
   Use bound here are implemented. The stock adapter is separate from the
   player-side saw noise integration below.

Strict test uses authoritative archive content and real portable head queue /
Use timing. External leaves are deliberate test stand-ins that retire in
separate actor updates; this is not a native input trace or full Host test.

```sh
tmp=$(mktemp -d)
c++ -std=c++17 -Wall -Wextra -Wpedantic -Werror \
  rebuild_sofa/test_sofa_profile.cpp rebuild_sofa/test_sofa_neighbor_plan.cpp \
  rebuild_sofa/test_sofa_neighbor_runtime.cpp rebuild_sofa/sofa_profile.cpp \
  rebuild_sofa/sofa_neighbor_plan.cpp rebuild_sofa/sofa_neighbor_runtime.cpp \
  rebuild_episodes/episode_states.cpp rebuild_bnd/bnd.cpp \
  rebuild_assetmap/asset_map.cpp rebuild_loader/level_config.cpp \
  rebuild_motion/interaction_reach.cpp -lz -o "$tmp/sofa"
"$tmp/sofa" reference_b84/real-data/gamedata.bnd
```

## Portable host proof

`rebuild_host/sofa_stock_host.*` supplies the logical scene registry and
ClassicStockMover, real door leases, Enter/Leave and idle/cleanup uses, and
an owned ReactionScorer/timer. Use the same ledger as Woody for the paper
bracket count; an unbound count will block the toilet branch. The installed
variant layer attribute is absent in all five Sofa combination records.
Loader defaults it to 1 (0x10009f8d); activation uses `ms`, frame zero.
Native repair restores its explicit layer 1 and increments the retained base
record's activation generation. Renderable object lookup never uses the
generation receipt as a substitute for actually activating a model.

`rebuild_host/test_real_sofa_stock_host.cpp` uses the real WorldTick,
strict archive, actual scene registry and motion/door/timing jobs, with
isolated preregistered installs. C++17 with strict warnings and UBSan:

- Ordinary sofa, beer round trip and second intact visit dispatch: tick 398.
- Broken sofa: score 25 at tick 35, dirty at 117, repair/restore at 170.
- TV: discover at tick 399, ordinary shout at 447, restored at 500, score 15.
- Laxative + missing paper + stuffed toilet: true spit and toilet running,
  destroyed variant restored at 866 with three distinct reactions,
  score 44 including two +3 combo bonuses.

These are results of the portable actor host from fixed initial state, not
measurements from executing the original Windows binary and not a test of
player-side GUI collection or install entry points. The separate session
test below uses the integrated microwave detector and player commands.

## Player saw: verified named-command path

`SofaStockHost::bind` additionally authenticates `generic/trigger.xml`
(440 bytes, SHA-256 `6119ab2609e1a9c655735dc8e67695c51ea535bbc3b3addfaa47ed0d9ffdf479`).
`sofa_noise.hpp` installs the three numeric watches in the world's actual
`ScriptQueue`. Loader 0x1000bc2e…0x1000bd24 reads the threshold and
defaults an omitted probe to the actor. Room, house and always are
0x1, 0x4, 0x2000 at 0x1000bd99, 0x1000bdc9 and 0x1000be5c. Receiver
0x440890 → 0x4727d0 registers a rule with no target.

Loader 0x1000492e / 0x10004946 reads the generic triggers before the level
file. The fourth watch is Sofa's sole authenticated local object trigger:
`neighbor / dirty_microwave / kit/microwavedirty`, nearobj + once
(0x1000bdf9, 0x1000be2a; 0x440862 → 0x4726c0). It uses the real World
ScriptQueue, not a separate pre-input poll. The neighbor hotspot is
resolved against the live replacement. At frame 276 the actor is at
(295,420), versus the target (298,395): the next update consumes the
watch despite the different Y. Delivery can retire only the verified
beer-walk prefix or use the bare script. While waiting it retains the
name, not a generation: it binds the active same-name microwave when
the prefix can yield, without a second nearobj test. The resulting job
guards that concrete incarnation. No active same-room target means a
consumed ticket and no repair in the bounded host; that fallback is not
a claim about the original. See [queued-target evidence](../../recreation_b84/QUEUED_TARGET_B84.md). The native Sofa vtable 0x4e4f90 routes acceptance
through 0x46f450 → 0x47d410 and delivery through 0x46f2d0 → 0x47e120
→ 0x47d780. This does not generalize to other stages or other messages.
The session regression verifies the fourth rule before tick 277, only
the original three afterwards, +10 at 297, repair at 381, no duplicate
through 900 and re-registration on restart.

Only the pinned Woody `lir/sofa:saw` accepts a positive use key here.
UseJob 0x4772f0 inserts (lir/sofa, 1, 0) on begin, then removes the first
entry for that name on resume. This is a gameplay signal, not a PCM cue.
The house alarm threshold is 2 (0x472459 breaks on a lower key); room
listeners dog/chili require the source's room (0x471bc0), but neither
actor has a placement in this layout. Their roomless records are queried,
not silently mapped to Woody or the neighbor. No alarm/wakeup behavior
execution, generalized noise handling or other layout is inferred.

`rebuild_host/test_real_sofa_session.cpp` uses normal catch rules. Take the
saw from the ark after intro, wait until tick 390, fetch and use the egg
in the kitchen, return to anc, then leave for lir at 612. Start the saw
command at 692. The queue contains key 1 at ticks 706–886. The 180-tick
wait retires on its 181st check, and tick 887 debits the item and activates
the broken sofa at layer 1, generation 1, without awarding any points.
Exit to anc. The stock reaction at 1007 raises 10 to 38 (25 + 3 combo),
followed by fall at 1009, repair use at 1093 and restoration at 1142.
The test checks the first saw texture and a `sfx/wod_saw2.wav` cue with
and without media. A second route without the egg gets caught at 399
before the debit; reopening discards the frozen job and its noise.

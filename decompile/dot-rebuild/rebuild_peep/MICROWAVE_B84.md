# Build 84 Peep microwave: recipe, trigger and native job order

This is the bounded path for the supplied modified Peep archive, not a claim
that every archive with a Peep level contains the same behavior. The original
binary and DLLs were disassembled, not launched.

## Installation and action times

`level_peep/combine.xml` lists `kit/microwave` then `egg`, both removed,
as inputs to `kit/microwavedirty` (`trick="true"`, without explicit layer
or animation override). The normal object is registered in `kit`; `anc/ark`
authors the egg inside its own inventory, not Woody's. The portable Adapter
requires the exact archive profile and live existing input/absent output/held
egg. After approaching the named input and executing Woody's `egg` action,
`Combination::apply` at `0x449f80` removes the normal object, debits one held
egg, places the variant at the generic combination placement, and requests
install SFX. No score is awarded by the installation.

The native level-action reader is in the delivered Loader.dll (SHA-256
`14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f`),
not the game.exe replay-log parser. `0x1000a84b` reads attributes, compares
`auto` at `0x1000a865`, and calls `0x10005340` for actor and object lengths
(`0x1000a8fd`, `0x1000a982`). The flag passed is 1, so at
`0x1000547a–0x10005489` loop/missing animation yields -1 instead of a
duration. Parsed frames increment the count even with no gfx
(`0x10001b62`, `0x10001bb1`); on closing the anim, `0x1000201c–42` and
`0x100052f1–f3` store the count and loop marker. `0x1000a98f–0x1000aa05`
takes the larger accepted count and emits `max(0, count - 1)`.
Numeric time is emitted directly at `0x1000aa1b–23`. In game.exe,
`0x44126b` → `0x447630` copies AddActionMsg +0x28 to ActionRecord +0x24.
`UseJob` uses that resolved time, subtracts its separate start offset, and
queues the actual wait for positive remaining time.

| Action owner : name | Authored clips | Resolved logic delay at offset 0 |
|---|---|---:|
| Woody via `kit/microwave:egg` | `use_mid → smile`, object `cook` | 9 (`use_mid` is a loop, `cook` is a 10-frame oneshot) |
| Neighbor self `doubletake1` / `doubletake3` | 15-frame named oneshots | 14 |
| Neighbor self `shout0` / `shout2_extra` | 26 / 92-frame oneshots | 25 / 91 |
| Neighbor via `kit/microwavedirty:clean` | `use_mid → ms0` | 23 (explicit) |

These are action-delay values, not total elapsed wall-clock frames. A
positive timed wait finishes on the N+1th check (`0x47e500`), and
`SequenceJob::run` `0x476530` queues each child non-immediate. A zero-delay
Use still needs its separate resume call. The cook frames have no authored
gfx in this archive; their existence does not prove a rendered clip.

## Trigger registration, dispatch, and movement

- `level_peep/trigger.xml` authors stock actor `neighbor`, behavior
  `dirty_microwave`, trigger object `kit/microwavedirty`, position
  `nearobj`, type `once`. The loader maps nearobj to 0x2 at
  `0x1000bdcf–0x1000bdfc`, and once to 0x1000 at `0x1000be00–2a`.
  The AddObjectTrigger emitter `0x1000bb78–0x1000be72` does not send the
  raw attribute `reaction="dirty_react"`; that string is not an executable
  use action. The separate Woody always-near `stuck` path and non-stock
  `neighbor2` remain outside this component.
- Receiver `0x4407f0 → 0x4726c0` registers the rule. World runs
  `ScriptQueue::update` `0x472390` before updating actor jobs. Nearobj
  resolves actor and target registration, requires target active 0x20, no
  target flag 0x4, the same exact nonnull room and
  `abs(actor.x - resolvedDirtyHotspot.x) < 15`
  (`0x471bc0`, `0x471df1–0x471e1a`). The once rule is removed on spatial
  match, not only after dispatch. Pending messages are routed separately
  at `0x472620 → 0x448180`; retry does not resample proximity.
- Actor pause causes message consumption without a reaction. Native
  `0x447d90` scans jobs from the head, querying vtable +0x14 at
  `0x447e0d`. A preceding nonaccepting child with byte +4 = 0 blocks
  interruption and leaves the pending trigger; no accepting job consumes
  it. Stock Peep vtable `0x4e5164` uses `0x470770 → 0x47d410`,
  whose exceptions are unrelated soap/toilet cases. The dirty trigger is
  accepted. On dispatch it calls +0x10 `0x470700`: state +0xc ← saved
  +0x10. Resume and sit count do not change before the shared handler.
- Usual Approach, Move, WalkStep and Use jobs reject the trigger query
  (vtable +0x14 → `0x44a700`). The normal state-3 binoculars/window
  approaches pass interruption byte 1 (`0x470cb0` / `0x470c4f`, stored
  at Approach+4 by `0x44a739`), then construct and immediately enqueue a
  point Mover at `0x44aa22` / `0x44aa3b`. The Move constructor itself
  sets interruption byte 1 (`0x475561`–`0x475563`), as does WalkStep
  (`0x47c7b6`–`0x47c7b8`), regardless of the choice of intermediate
  (`0x4760a5`, mode 0) versus final (`0x476140`, mode 1) WalkStep.
  The mode is a separate field at +0x15, not the interruption byte.
- Each popped job gets +0xc cleanup (`0x447ee0`), with returned jobs
  requeued. Approach (vtable `0x4e19e8`) and Move (`0x4e53d0`)
  both return no replacement via `0x44a6b0`. WalkStep (`0x4e59e8`)
  returns no replacement at `0x47cb38`; it removes a room-keyed queue
  entry (`0x47cae5 → 0x472120`) only if its noise-registration byte
  +0x16 is set. This starts cleared (`0x47c7de`) and is set at
  `0x47cf79` only with positive noise metadata from `0x4459c0`, after
  registration at `0x47cf36 → 0x4729c0`. Supplied Peep stock movement
  `mg0..mg3` has `noise="0"`. This proves the zero-noise ordinary
  movement prefix, not any door, seat, or alternate movement prefix.
  The glue UseJob passes byte 0 (`0x470da7`), blocking dispatch while
  present; its own cleanup is `0x476f50`.
- `GoToObjXJob` `0x47a4a0` explicitly names `kit/microwavedirty`,
  not the preserved original microwave anchor. It compares current rooms
  (`0x47a550–60`), gets the dirty object's resolved hotspot
  (`0x47a5b5 → 0x445aa0`) and retains the neighbor's current Y before
  `0x47a62c → 0x44b9f0`. The later optional repair approach uses full
  X/Y. Its omission gate is exact position and room at sequence
  construction, not the 15-pixel trigger check
  (`0x47ae70 → 0x47aa90`).
- `0x47c7f0` uses current animation and movement index actor+0x38 to
  match one of four families, in the order 0,1,2,3. Default is class 1.
  The stock normal index 0 yields classes by `mg0..mg3` or
  `ms0..ms3`; standby `msN` maps to N independent of index. The
  mode tables are at `0x51b5f0 / 0x51b648 / 0x51b90c / 0x51b628`.
  Repeated skating/bowling aliases match the first family, not the last.
  `motionClass` fails closed if no animation or the unknown movement
  index would cause ambiguities; never infer class from facing.

## Actual reaction / restoration

`0x470758 → 0x47e120` compares the behavior at `0x47e1ae` and calls
`0x47d780` at `0x47e1d4`. Its outer non-immediate job
(`0x47d99a–0x47d9b0`) has this child order:

1. Prelude `0x47b350` through the function callback at `0x47d7f0`.
2. Named dirty-variant `GoToObjX` at `0x47d84d`.
3. Use stock neighbor `doubletake1` if motion class is 1, otherwise
   `doubletake3` (`0x47d885–e1)).
4. `TrickReactionJob` for `kit/microwavedirty`, selector argument 0,
   mode 0, no nested authored action (`0x47d910–28`). It consumes the
   next authored quota only when this job runs after the doubletake.
   First quota is 16. The shared body `0x47bd00` records the trick,
   awards the base plus +3 if combo already active, extends combo with
   the applicable timer (fallback 280 in this layout), requests event
   SFX 3 noncombo / 4 combo and the joke music cue. It then queues a
   nested sequence: shout topic, real `shout0` or `shout2_extra` UseJob,
   then marks result dirty (`0x47bc90`). A zero quota still records
   execution without points/extension/feedback/dirty.
5. `AddRepairJobs` (`0x47d992 → 0x47ae70`) appends optional full
   approach, `repair` if present else `clean` (this archive has
   `clean` only), and the switch callback. `0x47d957–71` passes dirty
   key, ordinary replacement, and the explicit restore layer **1**. The
   layer is retained by `0x47b0a2 → 0x47add0 → 0x479230` at callback +0x0c
   and loaded through `0x47938c` into AddObjectMsg +0x10 at `0x43acb5`
   (same layer field as Loader `0x10008b98`). The separate active byte is
   set to 1 at `0x43ac78`. The callback `0x4792c0` checks dirty active,
   gets its room, removes dirty via `0x479387`, then places the ordinary
   registered object at `0x4793bc → 0x43ab40`. It reads the **ordinary**
   object's retained point, (365,1), at `0x43ac9c`, not the dirty
   placement, and requests idle `ms`. It does not award another score and
   does not restore the spent egg.

`OnceNear` checks the trigger file in addition to the four-member recipe
fingerprint. `preview` lets the host build and validate this whole job
before accepting. At a real stock dispatch boundary, use
`preview → buildLiveReaction → resolve → restore state from resume → push`.
The conservative `safeAtStockHead` helper covers only an empty prefix;
the host must validate any active stock movement prefix according to the
native evidence above, before mutating its queue.
`buildLiveReaction` is a consumer, not an external award command: it
requires genuine unstarted movement/Use children, verifies active dirty
incarnation and stock actor, and awards through the shared scorer only
after doubletake retires. It validates the dynamic shout before consuming
the quote. Result-dirty and restoration wait for the real shout and
clean children respectively. The host owns routes, exact actor observations,
clock/audio/UI, and the atomic object-registry swap. A successfully built
standalone job is not evidence that a complete episode or native Windows run
works.

## Reproduce

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
  microwave_runtime.cpp microwave_queue.cpp microwave_reaction.cpp \
  container_flow.cpp peep_adapter.cpp ../rebuild_episodes/episode_states.cpp \
  ../rebuild_bnd/bnd.cpp ../rebuild_result/reaction_scorer.cpp \
  ../rebuild_loader/level_config.cpp test_microwave_reaction.cpp -lz -o test_microwave_reaction
./test_microwave_reaction /path/to/your/gamedata.bnd
```

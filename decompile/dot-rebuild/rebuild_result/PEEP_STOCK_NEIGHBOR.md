# Stock Peep neighbor: authored route and queue projection

**Not wired to the live actor host.** This component projects a bounded part
of the native job selection and sequence ordering. It neither mutates the real
world nor claims native timing or a played reaction. The portable harness
tests causal order with instrumented child jobs. A separate acceptance port
requires a real walk, animation completion and reaction in the rebuilt host.

The native executable was inspected statically only (PE32 Build 84, SHA-256
`21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`).
The exact archive fixture is the read-only local Showcase `gamedata.bnd`,
SHA-256 `075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42`.

| Native evidence | Required behavior |
|---|---|
| `0x439fe0`, `0x43a2fb`, `0x43a313` | On `level_peep`, the **primary** actor named `neighbor` gets the persistent Peep job. Do not select or alias `neighbor2`. |
| `0x4708ca–0x47092a`, `0x479f10` | States 0/1 post the sofa topic, reset sit index, queue approach to `lir/sofa` with EnterJob continuation (alternate `lir/sofa_fartbag`), set state 2. `0x437f70` is a topic/event, not a walk. |
| `0x470b79–0x470b8a`, `0x4707e0` | State 2 queues `sit, sit_remo, sit, sit_remo, sit` if no existing fartbag reaction, then state 3. |
| `0x470c0a–0x470cce` | State 3 posts binoculars topic. If **either** variant is active, ApproachJob target is original `kit/binoculars`; if neither is active, target is `kit/window`. Always transitions to state 4, not directly to a reaction. |
| `0x479ff0`, `0x448bf0`, `0x438c80`, `0x44a800–0x44a859` | Presence is active flag `0x20` on a resolved object. Clearing a nonactor GLObject removes activity/animation but keeps the lookup record, room and coordinate. Global typed lookup does not filter activity. The ApproachJob can therefore resolve the retained original marker's room and hotspot even after glue has replaced it visually. |
| `0x470d2b`, `0x470d73`, `0x470dcf`, `0x470e15`, `0x470e4c` | State 4 tries active glue first. On that branch queue callback `0x47b350`, UseJob `kit/binoculars_glue/peep_glue`, ReactionJob keyed to the glued object, then deferred removal. Otherwise request ordinary object `peep` or window `peep_no_binoculars`. |
| `0x4772f0` and `0x445d30/0x445ba0` | Exact requested object and actor-qualified action are looked up globally; this UseJob branch is not another MoveJob and does not add a room/proximity comparison. A faithful **live** integration still has to execute the preceding room/point approach. |
| `0x470f7f–0x470fdc`, static initializer `0x4b6b80` | State 5 posts sofa topic and queues WalkToRoomJob with literal `lir`; state 6 goes to 1 if antenna remains normal. The projection stalls rather than guessing unsupported antenna/fartbag branches. |
| `0x470bc3`, `0x444db0`, `0x476530` | Persistent script returns running. Sequence promotes one child and yields; subsequent siblings cannot run while an earlier job remains busy. Glue award belongs to the actual ReactionJob invocation (`0x47bd00`), not to state selection, installation or queue creation. |

Actual stock NPC metadata: spawn `lir (167,429)`, sofa contact `lir (685,395)`;
first two authored door legs approach/exit are `lir/kit (763,420)` →
`kit/lir (279,420)`, then `kit/room1 (869,409)` →
`room1/kit (287,416)`. Stock neighbor enter/leave are explicitly 19/19;
this is not proof of initial live flags or reroute decisions. The retained
normal marker contact is `room1 (1573,416)`; it differs from the glued
product's own contact (736,466) after installation at (0,0). Some authored
points sit outside UI floor-click bounds; do not make NPC ApproachJob use
the player floor-click clamp.

`peep_glue` is scoped to `neighbor` and requests actor `burn → ms1` and
object animation `inv`. Its authored live `time="auto"` and the stock
sofa actions' `auto` durations are **not resolved** here. `0x44df00` is
the replay XML AddActionMsg reader, not the live external loader path;
replay conversion of nonnumeric time to zero does not establish a native live
duration. Neither hard-code zero nor count sprite frames. Resolve the real
loader output, callback side effects, active door gates and actual action
completion before claiming a real 30% from a live install. Rejecting an
unresolved child leaves the persistent job in its original state and does
not execute any part of the batch.

Portable regression, from `nfh-b84-work`:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined -O2 \
  rebuild_result/peep_stock_neighbor.cpp rebuild_result/peep_stock_neighbor_test.cpp \
  rebuild_result/reaction_scorer.cpp rebuild_episodes/episode_states.cpp \
  rebuild_loader/level_config.cpp rebuild_bnd/bnd.cpp \
  rebuild_motion/interaction_reach.cpp rebuild_assetmap/asset_map.cpp \
  -lz -o /tmp/nfh84-stock-neighbor-test
/tmp/nfh84-stock-neighbor-test /local/Showcase/gamedata.bnd
```

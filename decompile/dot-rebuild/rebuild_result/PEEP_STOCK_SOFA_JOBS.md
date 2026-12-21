# Stock Neighbor sofa jobs

`peep_stock_object_jobs.{hpp,cpp}` materializes the stock sofa part of the
existing stock Peep program. The live runtime supplies exact object/actor IDs,
position observations, a real room-aware approach child, and resolved
`UseTimingJob` children. No completion event is accepted from a player, test
driver, or UI. `SofaUsage` owns the native used-object projection for one
stock Neighbor; other actors and behavior interruptions stay outside this scope.

| Native path | Implemented contract |
|---|---|
| `0x479f10` makes `0x44ad10` Approach with Enter continuation; `0x44a882`, `0x44a8b4` check room/point; `0x44a989` queues continuation | `enterAfterApproach` schedules genuine Approach, then only proceeds if the stock actor actually reached the ordinary sofa's exact `neighbor` point in the same room. |
| `0x473830`, mask `0x140` at `0x473956`, used-name write at `0x473975`, and immediate Use scheduling at `0x4739a8` | On real Enter start, test the actual object mask (no implicit bit), bind the selected used sofa, and immediately start its real `enter` action. The retained normal marker always supplies the approach; an inactive normal selects the live fartbag variant at the moment Enter starts. |
| `0x4707e0`/ `0x470b79` | Stock Peep requests `sit, sit_remo, sit, sit_remo, sit`. Each child checks the real used marker, actor room, and current phase. A request doesn't finish the job. |
| `0x475cc6–0x475d0d`, `0x473ae0` | Before preparing a MoveJob from the seat, take its observed used sofa, resolve the still-registered marker (also if now inactive), clear used state, relocate to real `neighbor_out` within the same room, then start actual `leave`. |
| `0x473ae0` no-used continuation | On resume after the leave action, clear actor flag 4 and allow movement. If used binding or marker is unavailable/mismatched, do not move by assuming the actor is free. |

Actual Showcase room-local sofa point is (685,395) for both `neighbor` and
`neighbor_out` (base 330/−47 with offset 355/442, in `lir`). The stock
actor starts at (167,429). Live Loader-bound `enter / leave / sit / sit_remo`
durations are 10/10/17/1. This module does not hard-code those times; the
action binder applies them via the real `makeUse`. The real layout's startup
also overrides World combo fallback to 280 (see [Peep glue reaction](PEEP_GLUE_REACTION.md)).
This sofa adapter does not change combo or score.

Use from the stock runtime's resolver: `enterAfterApproach()` for the
ordinary sofa entry plan, `sit(request.actionOrFallback)` for the two sofa
uses. `leaveBefore(move)` can wrap a later native movement child when
starting from the seat; do not make a second leave step if the generic
movement host already implements it. Input route calculation must occur
after relocation, not while constructing the deferred MoveJob. Use
`leaveBefore(MoveFactory)` for a host where building a movement job reserves
actor state. Named fartbag Leave intentionally differs from a generic used-target
Leave; see [fartbag reaction](PEEP_FARTBAG_REACTION.md) for its explicit target.
The setup wrapper preserves queue/child ordering and native immediate action
start where verified; it is not an assertion of bit-for-bit native scheduling
or a complete stock actor model.

The optional archive test uses the scoped Loader timing binder on the actual
raw object/animation records. It uses a harness Approach job and real rebuilt
`UseTimingJob` actions to verify authority and chronology, not player or NPC
gameplay in an executable.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined -O1 \
  rebuild_result/peep_stock_object_jobs.cpp rebuild_result/peep_stock_object_jobs_test.cpp \
  rebuild_loader/level_config.cpp rebuild_bnd/bnd.cpp rebuild_assetmap/asset_map.cpp \
  -lz -o /tmp/nfh84-sofa-jobs-test
/tmp/nfh84-sofa-jobs-test /local/Showcase/gamedata.bnd
```

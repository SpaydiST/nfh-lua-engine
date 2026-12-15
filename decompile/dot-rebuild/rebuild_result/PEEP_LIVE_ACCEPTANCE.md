# Peep Showcase live acceptance contract

**Status: compiled contract, not executed.** There is no gameplay-port adapter
or runnable success fixture in this folder. Do not count this as an end-to-end
pass, include a stub in the test total, or substitute the scripted
`world_result_real_campaign_test` as evidence. Current portable/Win32 object
compilation establishes type/ABI portability only.

Input: read-only local Showcase `gamedata.bnd`, SHA-256
`075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42`.
No original executable or profile is used. A future adapter must bind
`PeepInputPort` to the **same gameplay entry points** as actual input, not
to a test-only dispatcher:

- `startPeep`: start a fresh run, without granting inventory or seeding scores.
- `travelDoor`: select a local directed doorway to the adjacent room; not
  remote path planning or inspector-room selection.
- `use` and `combine`: dispatch local target intents. No fake availability,
  accepted flags, approach claims, or animation-completion parameters.
- `advanceOneLogicUpdate`: execute one real run tick whether or not a movement
  job exists. It must keep the actual AI/actor/job/timer owner advancing.
- `observe` and `journal`: read-only, derived from authoritative live state
  and committed jobs, never from test expectations or merely queued requests.
  The journal records coordinate changes, inventory mutation, and score when
  those things happen, not when an adapter first predicts them. Raw gate
  state must still come from the runtime resolver. The contract does not
  provide APIs to set, work around, or assume door flags.

## Path and expected milestones

Authored reference coordinates are room-local. The paired time values are
explicit enter/leave action durations, treated as lower bounds before
completion, not claimed total door transit times. The inspected BND has
definitions/links but no placed endpoints for the tempting `kit ↔ ancy`
shortcut. Despite its ID prefix, `fro/anc` is actually placed in room4 at
`level_peep/level.xml:118`.

| Intended transition | Departure contact → named arrival exit | Enter / leave |
|---|---|---|
| room3 → room2 | room3/room2 (282,413) → room2/room3 (518,420) | 18 / 23 |
| room2 → room1 | room2/room1 (290,419) → room1/room2 (1570,415) | 18 / 23 |
| room1 → room4 | room1/room4 (944,363) → room4/room1 (1237,370) | 9 / 25 |
| room4 → ancy | fro/anc (290,413) → anc/fro (825,424) | 18 / 23 |
| ancy → room4 | anc/fro (825,424) → fro/anc (300,413) | 18 / 24 |
| room4 → room1 | room4/room1 (1237,370) → room1/room4 (944,363) | 9 / 25 |
| room1 → room2, if awaiting the reaction | room1/room2 (1570,415) → room2/room1 (300,419) | 15 / 24 |

1. Actual start in room3 at (364,375), empty inventory, unmodified binoculars
   in room1. Reject non-adjacent door and remote ark use. In room1 without
   glue, reject the same combine action that later succeeds.
2. Open `anc/ark` at Woody's authored contact (122,382) in ancy. Only after
   runtime open and take completion does native unnamed transfer grant one
   egg, fartbag, and superglue. Inventory acquisition itself must not award
   a reaction.
3. Return to room1 and use the acquired `superglue` on
   `kit/binoculars`; actual use starts from contact (1573,416), and waits at
   least the authored 23 logical updates before commit. Consume precisely one
   glue unit and remove the unmodified binoculars; place the result at
   the direct-combine message point (0,0) in that room. Reject duplicate
   combine after the inputs no longer exist.
4. Only a naturally scheduled neighbor `kit/binoculars_glue` reaction may
   award quota=30 and distinctTricks=1. The scorer entries must follow the
   actual installation *and* the actual neighbor reaction start. The adapter
   cannot force an AI transition, disable catch, or call the scorer directly.
   This is a scored **prank**, not an episode win; verify it did not award a
   completion, change Mode to won, or save a completed episode.

A real catch, unexpected third-room transfer, blocked door, unhandled
animation/behavior, stalled tick, no support for cabinet contents, runner
timeout, or no reaction is a test failure to diagnose. The tester never
repairs the state using private methods. The per-phase and total budgets are
test guardrails, not claims about the engine's exact clock.

Compile contract only, from this directory:

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -c peep_live_acceptance.cpp \
  -o /tmp/nfh84-peep-live-acceptance.o
```

Later attach the genuine runtime adapter, pin the archive and executable hashes,
then run the complete driver on Linux and Windows. An original-compatible
save or 17-episode campaign is not asserted by this contract.

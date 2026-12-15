# Peep: accepted World terminal state and rebuilt profile

`peep_terminal.hpp` connects the existing WorldTick, live ReactionScorer and
UserData. It **does not** choose a route, hide an actor, authorize a caught
exception, start or cancel actor jobs, render original game-over animation,
or report that the supplied game was played. Those belong to the simulation
host. Use only a profile directory deliberately wired by that host.

| Native path (Build 84 PE32, static only) | Consequence |
|---|---|
| `0x40a8d1..0x40a911`, GameOptions XML reader `0x409ef0` and writer `0x40a920` | `ingame timelimit` is a real option at +5, default **true**, not a guesstimate of seconds. |
| `0x43bc90..0x43bcc2 → 0x4357b0`; common init `0x43bad5`; loader level record `0x40d170` | Normal new World starts elapsed +0x58 = 0. Limit +0x5c is catalog level +0x20 `time` if enabled, otherwise 0. Actual Peep is time **3600**, minimum **50**, reachable **4**. |
| `0x4417a0..0x4417d9`; `0x43b2d0..0x43b2fc`; `0x438a80` | Before ready, frame may advance but actor jobs and elapsed do not. Once ready, order is script delivery → World actor update → timer increment. Timer reports old elapsed every 12 ticks, including 0; zero limit disables increments/reports. |
| `0x439c40` tail insertion; `0x439cd0..0x439d4c` snapshot; `0x439d63..0x439d91` | Snapshot uses native list order. Before each actor, while local candidate is 0 or 1, check mode, then run that actor even if candidate changed. Real archive ordinary `neighbor` is declared in `lir` before `woody` in `room3`; `neighbor2` is earlier, but not the named catch actor. Fourth dirty raised in stock Neighbor's update can be accepted at Woody's pre-update check in the same tick. If raised by the last actor, next tick evaluates it. |
| `0x47bc90`; `0x436c26..0x436c74` | Consume dirty on the check, not when points are awarded. Regular running threshold is 100; exact distinct pointer-table count equal to reachable is an alternate route. Explicit native mode 1 uses minquota and checks even without dirty. |
| `0x436c75..0x436d2c`; `0x405f10→slot +0xc4→0x440c10` | Resolve literal `woody` and `neighbor`, not camera, second neighbor or visible sprites. If both resolve to the **same non-null room**, neither actor has flag `0x4`, and actual Neighbor +0x78 is clear, return caught even when result is clean or winning. Actual PauseActorMsg toggles +0x78 at `0x440c87`; a queued idle or reaction is not freezing. Do not construct absent room for ordinary hiding/unknown observations. |
| `0x436c02..0x436c07` and end of `0x436bb0` | Priority: caught (3), qualifying dirty win (5), then nonzero limit with **elapsed > limit**. At time expiry, quota ≥50 wins, less times out (4). Boundary 3600 still running; next pre-actor check at 3601 can finish. At earlier 100/4 victory, do not wait for time. |
| `0x439dd6..0x439df3 → 0x437de0` | After the whole snapshot, commit changed mode and **enqueue** `GameOverAnimMsg(won = (mode==5))` on World+0x0c via MsgList +8 at `0x437e6d`, even for catch/timeout and a lower-than-best win. The portable notice includes the post-list score/count and pre-timer clock; it must not be emitted straight from an actor callback. |
| `0x43b9b0`; `0x43b148 / 0x43b162 / 0x43b1a3 → 0x435f30 → +0xac → 0x440d40` | World+0x0c is a queue. In normal live mode its visitor runs at the **next** tick’s input drain, not during the award or save tick. The receiver interrupts Woody/active Neighbor jobs into end presentation and requests caught, failed, or normal-success music. The portable bridge exposes a pending notice/music cue, not original cancellation, handler delivery, animation, or playback. |
| `0x437e91..0x437ee6`; UserData vtable `0x4e70ac+0x34 → 0x40c350` | Accepted win only, including equal best: update quota as percent, score as distinct count, perfect at ≥90 or finished at level minimum. Original opens/writes its userdata stream in that same call and holds it at World+0x20; destructor `0x439600` releases it. Rebuild uses atomic `userdata.rebuild.xml` replacement when caller supplies directory. No original save is opened. |

## Host integration

Bind `PeepTerminal::begin(world, catalogRecord, timeLimitEnabled)` before
`mark_level_ready`. Call `evaluate` from **before-actor**
`TickHost::evaluate_terminal_mode` with that tick's actor observations, and
`onModeChanged` from **post-list** `TickHost::on_terminal_mode_changed`.
If observation is unavailable, the entire pair is absent; the case blocks the
terminal evaluator without clearing dirty or inventing actor flags. Explicit
null room is only a fact from an authenticated roomless/absent state. Preserve
ordinary Woody intro spawn room even when a pose is not yet materialized.

Treat the notification passed to the optional post callback as enqueue
intent during the result tick. Its named music cue is pending; a live host
needs its own next-tick delivery before attributing playback to this result.

The report confirms whether a save was actually written, unavailable, or
failed. In-memory win and notice still hold on a failed write; do not report
disk persistence based on score or notice alone. A worse-than-best win
shows the notice but does not touch the previous profile. An external
caller cannot force a write by passing mode 5 without the internally
recorded same-frame candidate actually committed by the bound WorldTick.

## Test

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined -O1 \
  rebuild_result/peep_terminal_test.cpp rebuild_result/reaction_scorer.cpp \
  rebuild_result/world_result.cpp rebuild_app/UserData.cpp rebuild_loader/level_config.cpp \
  rebuild_integration/campaign_catalog.cpp rebuild_bnd/bnd.cpp \
  -lz -o /tmp/nfh84-peep-terminal-test
/tmp/nfh84-peep-terminal-test /local/Showcase/gamedata.bnd
```

Actual metadata is read from the archive and no original binary or user profile
is run or opened. The test drives the real rebuilt WorldTick with deterministic
actor fixtures that represent completed reactions, not a purported path through
Peep. Tests demonstrate same/next-frame readiness, catches without any
suppression, explicit native exemptions, strictly timed wins/failures, a
notice enqueue before profile changes, atomic profile reopening, and that a
harmless `userdata.ngh` sentinel in the isolated test directory stays untouched.

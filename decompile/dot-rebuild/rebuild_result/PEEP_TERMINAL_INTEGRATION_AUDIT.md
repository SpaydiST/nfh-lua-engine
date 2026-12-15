# Peep terminal integration audit

This is limited to the rebuilt named-input host on the existing, SHA-checked
Showcase data. Independently compiled and ran the host's portable real-archive
test with strict GCC warnings and UBSan. It reproduced four scored reactions
(94/100) in the separate **catch-disabled** rehearsal and a genuine same-room
caught outcome (no score/save) in the **catch-enabled** branch. These two
observations are not together a won playthrough. The original executable and
Windows developer executable were not started.

A separate live-host regression in `peep_terminal_actual_timeout_test.cpp`
also passed with the opt-in rebuilt profile directory: idle Woody remains in
his genuine `room3`, timeout commits at world frame 3602 / elapsed 3601, no
progress file is created, restarting the episode resets the clock, and a
malformed rebuilt profile is rejected without overwrite. This test never
uses a fabricated hide, a pause, or preset elapsed time. It does not cover
a persisted win, which requires the full catch-enabled route. To run it,
substitute this test translation unit for
`rebuild_host/test_real_peep_bridge.cpp` in the same `verify_showcase_data.RUN`
build recipe and pass the pinned archive's parent directory.

## Verified wiring

- A bound `RunSession(data,true)` initializes stage time before readiness;
  actual Peep default limit is 3600 logic ticks. Both the portable test and
  input host sample clock before actor updates and increment it once after the
  actor snapshot. The checked tick path does not advance when the host never
  established readiness.
- During the verified missing-room intro, Woody is still observed in his
  actual `room3`, not made absent just because the renderer/movement seed
  is not ready. During real door use he is roomless for the measured paired
  transition; the resident room is observed at all other successful states.
  Stock Neighbor +0x78 stays false in this bounded host (there is no
  PauseActorMsg), and the native bit-4 seat state is carried separately.
  No distance, viewport or replacement-actor rule is used to bypass catch.
- Snapshot ordering is Stock Neighbor before Woody, as in the two observable
  stock entries of this archive. Fourth dirty raised by Stock Neighbor can
  be seen at Woody's pre-update check on the same tick, and the result is
  published after Woody's final update. Component test also covers reversed
  ordering and catches that remain selected even if the last actor moves.
- After reporting the result the developer host stops advancing gameplay.
  Live commands guarded by `commandPending()` reject while it is terminal.
  Reset destroys old World jobs before StockHost and LiveDoors: job-held
  reservations are safely released when a new stage replaces that timeline.
  Unfinished terminal actions/leases are deliberately frozen until reset,
  rather than replaced by the original post-terminal animation jobs.

## Remaining coverage

1. **Accepted sequence.** Catch-enabled full path must reach mode 5 with
   four distinct reactions, quota below 100 and elapsed at most 3600 to prove
   the reachable-4 route, not a time-limit success at quota ≥50. Assert the
   accepted profile result separately. Do not require a later outer reaction
   sibling to finish after an accepted terminal snapshot; native game-over
   delivery can interrupt it on the next tick.
2. **Presentation.** `0x437e6d` enqueues GameOverAnimMsg in accepted tick N;
   it does not play the jingle. Native delivery runs at the following input
   phase from World+0x0c (`0x43b148/0x43b162/0x43b1a3`), then interrupts jobs
   and requests the cue. A frozen developer screen and pending cue are not
   the original end scene. Current old Win32 developer entrypoint still
   requests no terminal enforcement and exposes no player named interaction.
3. **Durable save.** An in-memory accepted result is sufficient to prove mode,
   rank and record mapping in an isolated test. A player-facing claim of saved
   progression needs an explicitly configured app-owned writable directory,
   actual `PeepSaveStatus::written`, and reopen/restart of the rebuilt profile
   through the user's entrypoint. Reject invalid/corrupt existing profile
   rather than silently resetting. Only the separate
   `userdata.rebuild.xml` file may be used. The campaign menu must use the
   loaded/updated profile rather than its raw catalog to claim unlocks.
4. **Blocked observations.** If the stock subordinate failed after it had
   nulled its room (e.g. post-door pose mismatch), this is an unresolved host
   state, not evidence that the game actor is safely roomless indefinitely.
   Only resolved source/destination or authentic timed door transit is a
   sufficient sampling authority. A real timeout remains a legitimate
   terminal route only while the necessary actor-presence facts are valid.

Current result-source contract and exact addresses:
[PEEP_TERMINAL.md](PEEP_TERMINAL.md).

# Stock Peep fartbag reaction, Build 84

Static proof from the unchanged, local PE32 Build 84 executable plus exact
Showcase metadata. No original executable or DLL was run. This module owns
only stock Neighbor occupancy and reaction scheduling; a live host must
supply real input, item consumption, exact action metadata, placement, queue,
physical movement, time, events and persistence.

| Native path | Portable behavior |
|---|---|
| `0x4708ca…0x47092a → 0x479f10` | Approach retained **ordinary** `lir/sofa` marker. Its continuation is Enter with normal plus fallback. State becomes 2. |
| `0x473830…0x473975` | If no existing used reference, Enter checks ordinary presence/active bit `0x20`, falls back to `lir/sofa_fartbag` when needed, writes **the selected** used name at Actor+0x30, then runs its named `enter`. It does not reposition onto the replacement hotspot. |
| `0x470962 → 0x47a130 → 0x47a0b0` | Variant predicate tests whether preferred **ordinary** sofa was inactive; if both flags are active, normal wins. Native preference falls back by name even if both are missing. This adapter instead blocks a malformed pair without a live, placed replacement. |
| `0x4709a4…0x470a22` | Outer sequence first publishes callback `0x47b350`; then the real replacement UseJob `surprise` (`0x51a65c ← 0x4e195c`). No award on installation, pose selection or animation start. |
| `0x470a48 / 0x470a7f → 0x47c3b0 → 0x47bc00` | Reaction carries the named `LeaveJob(lir/sofa_fartbag)` at +0x18. Args are selector 0, mode 0. Real Use completion precedes reaction. |
| `0x47bd00…0x47bfef` | On a positive quota, commit score/combo/SFX/music before scheduling nested sequence: explicit Leave, shout topic, actual shout Use, then `0x47bc90` dirty. Selector-0 tables select `shout0_light` / `shout0_medium` / `shout0` by quota range; base 25 uses the last. Active World combo uses `shout2_extra` and +3. Zero quota advances the use index but queues **only** the carried Leave and no combo/shout/dirty. |
| `0x473b11 / 0x473b60 / 0x473b8e / 0x473bf6 / 0x473c4a / 0x473c9f` | Named Leave tests that **some** used reference exists, resolves the explicit target independently, clears used, relocates to that target's `neighbor_out`, starts real `leave`. It may be the replacement or (if installed after Enter) the still-registered ordinary marker that is occupied. No retention of a stale used name after real departure. |
| `0x470abc → 0x451de0`, table `0x4e1bd0+8 → 0x4792c0` | After the whole reaction (including named Leave and any shout/dirty), remove variant and add ordinary sofa to the variant's room. `0x43ac9c` reads X/Y from the **destination** record; do not copy the departing variant position. Restored idle `ms` at `0x43ae31` via `0x5195fc` initialized `0x4a74d0 ← 0x4e18d0`. Keep both registered identities. Layer **1** comes from `0x451e18 → callback+0x0c → 0x47938c → 0x43acb5` (AddObject msg+0x10, corroborated by the Loader placement-layer write `0x10008b98`); this differs from ordinary spawn layer 2. |

The supplied archive places ordinary sofa at `lir (330,-47)`, and the two
definitions' `neighbor` and `neighbor_out` offsets are each `(355,442)`.
Thus ordinary approach/exit are `(685,395)`. The variant is not initially
placed. For the direct input CombineJob that passes a zero point
(`0x44b401…0x44b41f` forwards payload; `0x44a20f` writes its point before
`0x44a243` placement), a variant at `(0,0)` exits at `(355,442)`, **not**
the retained ordinary contact. Preserve both point sources. When switching
back, restore ordinary at `(330,-47)` on layer 1 and leave actor at the
replacement exit until its next movement. A same-position-only relocation is insufficient.

The actual stock authored action times are: replacement `enter=10`,
`surprise=17`, `leave=10`; `shout0=25`, `shout2_extra=91`. They were independently
rebound from the local object/anim XML through the statically verified live Loader
rule; they are not hard-coded in production reaction jobs. Actual trick quota is
`25,0,0,0`; no local anger override, so World fallback from the level header
is 280. Whether another reaction created a live combo is sampled when this job
runs, so first recorded fartbag can give 25 or 28.

Caller uses optional `StockPeepJob::ResolveFartbag` and
`ObserveNormalSofa`. Absence of a materialized fartbag batch stalls before
partial execution; individual synthetic resolver callbacks cannot substitute
a reaction award. Runtime pair and generations must match until retirement.
A missing mandatory action leaves the score unchanged. Legacy prelude
condition remains explicitly unknown unless runtime can supply it. NPC
visibility and authored behavior interruption, graphics/audio playback,
and complete-game panel effects are beyond this component.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined -O1 \
  rebuild_result/peep_fartbag_reaction.cpp rebuild_result/peep_fartbag_reaction_test.cpp \
  rebuild_result/peep_stock_object_jobs.cpp rebuild_result/peep_stock_neighbor.cpp \
  rebuild_result/reaction_scorer.cpp rebuild_episodes/episode_states.cpp \
  rebuild_loader/level_config.cpp rebuild_bnd/bnd.cpp rebuild_assetmap/asset_map.cpp \
  -lz -o /tmp/nfh84-fartbag-reaction-test
/tmp/nfh84-fartbag-reaction-test /local/Showcase/gamedata.bnd
```

The regression runs the stock scheduler and real rebuilt UseTimingJob with the
archive-bound action times, including alternate versus already seated original,
25/28, zero-quota repeat, missing successor, stale generation and ordered
restore. Its movement/placement harness does not claim whole-game input or
graphics/audio execution.

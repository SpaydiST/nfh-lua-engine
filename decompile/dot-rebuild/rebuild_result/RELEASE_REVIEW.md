
# Independent release-gate review

The documented "not ready as a game" label is correct. The original-loader and newer-component evidence should not be combined into a claim of a newer native game run.

- **Build gate:** The existing LLVM-MinGW logs prove several isolated PE32 builds and the DevHost console/window experiments, not a clean linked game from an immutable source revision. Bind a source revision, compiler, per-resource hashes and final EXE hash to a single final-release report. The README's fixed "seven components" is stale as the suite has expanded; counts alone do not measure playable coverage.
- **Native runtime gate:** The earlier Windows resource check (8/8 component tests, 5/5 archives) belongs to its older hash-pinned diagnostic. The native leveldata correction and new result bridge are tested/cross-linked independently, not proven on that same current Windows executable.
- **Input, state ownership and rendering gate:** The newer `RunSession` owns projected walks and Peep requests; `HostWin32.cpp` uses a timer for due walk updates and Left/Right inspector selection. Its `WalkOnlyHost` still has no live objects or behavior routing. In-room walks and GDI preview do not prove room-to-room gameplay, rendering parity or audio playback, and the standalone scoring and Peep models do not by themselves run gameplay in the window.
- **Equivalence gate:** `compare_trace.py` compares formatted event streams. It does not generate an original game's trace or certify reconstructed native inputs. The guide-derived Peep walk fixture proves actor math over modeled data, not a synchronized original-versus-rebuild replay. The documented `verify_rebuild.py --release` still deliberately returns 2.
- **Persistence scope:** The rebuilt profile is now wired to a verified result-record model, not to the developer host window, and is intentionally not an original .ngh compatibility path. No code should use manual commands or substitute fixture-only transitions to mark completion.

## One next joint step

Make **one real-resource Peep vertical slice** share a single portable run-session state between the Windows input/render host and a headless deterministic test. Feed native BND spawn definitions, actual player movement, one door transition, one verified trap/reaction, World score/mode and this result bridge, then save and reload the rebuilt profile. Keep the queue, camera/asset lookup and audio observation in the same trace; release the fixture only once IDs and sequence are resolved, not guessed. Bind results to the tested PE32 hash and exact resource hashes. This reduces the main risk (several correct component models with no shared ownership) rather than adding another unconnected module. Native Windows playability and original parity are subsequent gates, not inferred outcomes.

## Supplemental review on the actual Showcase archive

Archive SHA-256 `075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42`.
Independent strict recompile of `inspect_catalog_cli` opens Peep, Sofa and Mail
(3/3 with zero failures). Before the narrow loader fix each selected layout
failed because a single-byte apostrophe in a raw XML comment was validated as
UTF-8; each layout now parses directly without extracting or changing the
archive. The full file set contains 17 resource directories, independently
counted at 109 rooms, 216 directed links and 124 trick definitions (Guide
projection: 108/213/124). This Showcase catalog makes only the following
playable:

| Episode | Rooms / links / tricks | First room |
|---|---|---|
| Peep | 8 / 16 / 4 | room3; Woody (364,375) |
| Sofa | 5 / 10 / 6 | fro |
| Mail | 5 / 10 / 7 | fro |

The other levels are not locked menu entries; they are absent from this
catalog, even when there are corresponding files in the BND. Tutorial has no
level entries; set02 and set03 start locked and empty. There is no proof of
17 playable episodes, and a previous Guide walk beginning in `lir` cannot
stand in for actual Showcase movement. Native Peep uses a `superglue` item
from `anc/ark` and places standard binoculars in room1. The sofa replacement
actually consumes `fartbag` and the live `lir/sofa`. These differ materially
from the older Guide's flattened rows.

GCC + UBSan passed `world_result_test`, `reaction_scorer_test` and the new
actual-BND test with synthetic reaction events. That last test verifies 91
quota / 4 distinct / perfect on Peep; 63 / 4 and 65 / 4 / finished on Sofa
and Mail. It exercises two real disk saves/reloads of a new temporary
`userdata.rebuild.xml`. These facts don't prove a win in the developer
window, original profile compatibility, any replay on Windows, or source-to-
source behavioral parity.

**Updated next milestone:** From the actual room3 spawn, perform real
`room3 → room2 → room1` door jobs with live object membership. For the
unseeded glue slice, continue via `room4` to `ancy`, execute the native
`anc/ark` open/take path at local Woody point (122,382), and return via
`room4` to `room1`. The `kit ↔ ancy` links lack placed endpoints.
Then perform the timed `superglue` modification and
corresponding neighbor reaction. The four first Peep values are
30 (binoculars), 25 (sofa), 20 (antenna), 16 (microwave) and sum to 91
without bonuses. One verified reaction is a useful score milestone, **not**
a completion: the immediate unchained win requires all four distinct
reactions and a real dirty callback with no intervening catch, since this
catalog sets reachable=4 and 91 is below the normal running threshold 100.
Alternatively score ≥50 and World clock >3600 can produce a time-based win in
the verified mode model, e.g. after 30 and 25, but only when gameplay actually
produces the score, clock and eligibility. Keep this alternative separate
from the immediate-win parity test. Do not insert synthetic achievement events
into the Win32 path. Only once the runtime itself enacts wins should its
profile state be saved/reloaded and included in a logged native Windows run.

The [live acceptance port](PEEP_LIVE_ACCEPTANCE.md) specifies that complete
input-driven route independently from the host. It compiles, but is not yet
bound to enough genuine runtime functionality to execute. The earlier
component test with scripted reactions may not substitute for it.

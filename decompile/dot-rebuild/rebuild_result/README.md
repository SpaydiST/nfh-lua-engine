
# World result → rebuilt profile

Use `commitWorldResult(profile, activeLevelId, {mode, score, scoreTag})` on the simulation thread after it has resolved the result. The host supplies the active level ID and the game state; the bridge does not accept a button or UI assertion as proof of victory. Do not feed real user saves into this module. This is an in-memory commit into the new profile only. The caller decides when to call `UserData::save()` on the **rebuilt** profile directory.

## Verified correspondence

| Item | Original PE32 Build 84 evidence |
|---|---|
| Gate | `0x437e70–0x437e75` branches past record update unless the result byte was set by comparing World mode +0x80 with 5 (win); `0x437e7b–0x437e91` looks up the current World stage ID via UserData vtable +0x10. |
| Best percent | `0x437e98–0x437ea9` compares World +0x60 with record +0x18, unsigned; a smaller result leaves the previous record intact and equality is accepted. Record +0x18 is serialized as `quota` at `0x40c5d1–0x40c5e8`. |
| Distinct trick count | `0x437eac–0x437eb8` reads World trick table +0x04 via `0x416690` and stores it in record +0x14. Record +0x14 is serialized as `score` at `0x40c5b6–0x40c5ca`. The live scorer below derives this count from verified Reaction jobs. |
| Rank | `0x437ebe–0x437ed5` sets +0x0c to 4 at 90 or higher, else to 3 at the level minimum in +0x1c, otherwise leaves it unchanged. The profile writer at `0x40c54f` serializes these as perfect and finished. |
| Flush | `0x437ee6` calls UserData +0x34, the original writer, which recalculates episode status at `0x40c381`. The new bridge recalculates episode status in memory and leaves disk I/O to its host. |

The bridge calls `nfh84::rules::updateRecord`; it does not duplicate that comparison logic. Bad/unknown modes, impossible percentages, unknown levels and inaccessible catalog entries are rejected without changing the profile. The 0–100 consistency guard for existing quota and the supplied level minimum is a rebuild input invariant; the original function trusts its native record. Ties refresh the independent tag. A win through the alternate goal below minimum can improve best quota without marking the level complete.

## Build and tests

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 \
  ../rebuild_app/UserData.cpp world_result.cpp world_result_test.cpp -o world_result_test
./world_result_test
```

GCC compiled and ran this test and the unchanged userdata regression tests on Linux. An LLVM-MinGW compile also produced a PE32 i386 test binary; that new binary was not run on Windows. The synthetic test resolves valid win/caught cases through `computeMode`, checks loss/no-mutation, first run and best ties, levels unlocked by the set pass, medal progression, and a rebuilt XML round-trip. No application host input, renderer, sound, original executable, or original save I/O was exercised.

## Reaction score projection and real-catalog regression

`ReactionScorer` consumes an actual verified **Reaction job entry** with an exact
authored trick ID and the existing active-combo fact. Do not feed recipe
installation, trigger scheduling, animations, or UI assertions to this API.
If a UI click causes the original `UseJob` and then `CombineJob`, those prepare
the trap; neither awards reaction points. One job can be polled repeatedly, so
the caller forwards the qualifying first execution only.

- `0x4360f0` loads `tricks.xml` into World +0x14. `0x47bd3c` retrieves it,
  `0x47bd5b` finds the named record, `0x47bdb4–0x47bdb7` selects that
  record's current quota, and only then `0x47bdc8` calls `0x4439d0`.
- `0x4439dc` increments the table's **distinct** count +0x04 if the prior
  record index +0x18 was zero. The record index increases through 0,1,2,3
  and then stays at 3. A zero quota still changes count/index, but branches
  away from score addition; it never grants a combo bonus.
- `0x47bdd7` reads World +0x70 through `0x4357e0`. The signed quota and
  conditional +3 are passed to `0x438070` at `0x47bdfc`; that routine
  clamps progress to [0,100] and increments bonus count for a nonzero bonus.
- Awarding points does not set the result dirty marker. The nonzero job
  branch can queue `0x47bc90`, which marks World +0x8a later. The host
  owns that scheduling and calls `markResultDirty` only when applicable,
  and `acknowledgeResultCheck` after the mode evaluator consumes it.
- After the count/score advance, `matchesReachable` means **equality**
  with level +0x10, populated by the `reachable` branch in `0x40d170`.
  `0x436c26–0x436c74` tests this as an alternative to the percent threshold
  within the relevant dirty branch. This scorer doesn't simulate catch,
  mode changes, timers, combo extension or result callbacks.

Run the optional test against a private local `gamedata.bnd` (never copied to
this folder; independent from user save data):

```sh
cmake -S . -B /tmp/nfh84-result-build -DNFH84_REAL_CAMPAIGN_ARCHIVE=/path/to/gamedata.bnd
cmake --build /tmp/nfh84-result-build
ctest --test-dir /tmp/nfh84-result-build --output-on-failure
```

This also builds the synthetic `nfh_rebuild_reaction_scorer_test`. The equivalent
strict GCC build without CMake, from this directory:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined -O2 \
  ../rebuild_app/UserData.cpp world_result.cpp reaction_scorer.cpp \
  world_result_real_campaign_test.cpp ../rebuild_bnd/bnd.cpp \
  ../rebuild_integration/campaign_catalog.cpp ../rebuild_loader/level_config.cpp \
  -lz -o /tmp/nfh84-showcase-result-test
/tmp/nfh84-showcase-result-test /path/to/gamedata.bnd
```

The test reads the exact native grouped catalog and native trick XML via the
archive reader. It then supplies synthetic successful reactions, uses the
exact authored values and the distinct-count alternative, verifies that early
events don't write a profile, and persists the resulting profiles only in a
test-created temporary directory. No raw resources, real saves, or original
program are needed beyond the read-only local archive. Three such directed
runs are a component round trip, **not** three played or replayed episodes.

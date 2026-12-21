# Archive-backed Showcase terminal/profile owner

`ShowcaseCampaign` owns the effective `UserData` view and a single bound `StageTerminal`/`ReactionScorer`. It does not own level loading beyond the metadata, actor schedules, animation, movement, UI or music. The original executable and DLLs were inspected statically only. The new owner is not yet attached to the application or Win32 host; no full Sofa/Mail run is implied.

## Identities and opening policy

Validated local `gamedata.bnd` SHA-256 `075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42`. Native grouped `leveldata.xml` has four ordered sets, but only three rows in `set01`, all initially playable. All three are independently selectable at startup, not gated Peep → Sofa → Mail. All have `reachable=4`, `minquota=50` and `time=3600`.

| Exact catalog/profile/archive prefix | Layout's internal alias | Stock actor placements as authored |
| --- | --- | --- |
| `level_peep` | `level13` | `neighbor2`, `neighbor`, `woody` |
| `level_sofa` | `level01` | `woody`, `neighbor` |
| `level_mail` | `level01` | `woody`, `neighbor` |

`level01` cannot identify a run or profile row. Assets for unlisted levels (e.g. `tutorial_1/level.xml`) do not make those levels selectable. `fromArchive` checks the three known keys against the real catalog and parses each corresponding exact `level.xml`/`tricks.xml` entry. Progress is overlaid on that catalog; profile XML cannot replace identities, room metadata, thresholds or timer. The schema-specific profile filename is `userdata.rebuild.xml`. For an explicit disk directory, the owner requires an existing directory and refuses a final-component symlink; `UserData` refuses nonregular/corrupt target files. It never uses `userdata.ngh` or modifies the archive.

The native GUI retains effective `UUserData` (`GFXEngine.dll` `0x1001c130`). Its matching-name lookup (`0x1001c1f0`, virtual slot +0x10 → `game.exe` `0x40ba60`) returns the current level record's state at +0x0c, or 0 if absent. `0x1001ed26 → 0x1001ed9f → 0x1000ac60` marks **only 0/1 disabled**; `0x1001d665–0x1001d688` independently excludes just those values in the current-stage handler. Among native states this leaves 2 playable, 3 finished and 4 perfect eligible, including replay. By contrast the set-state getter (`0x1001ea0a → 0x1001c4f0 → 0x40bf30`) drives medal decoration for 4/5/6 in `0x1001ea23–0x1001ea38`; it is not evidence that the GUI does a second set-state lookup on click. In `game.exe` `0x40bdb0–0x40be74`, promotion of a set to playable also changes only its locked member levels to playable. The rebuilt owner additionally denies a playable/finished/perfect member of a locked/illegal set, a conservative consistency check for manually edited rebuilt XML; it does not change ordinary native-supported progression.

## Runtime contract

1. `fromArchive(archive, optional_directory)` loads effective profile once. Read `catalog()`, `availability(key)` and `layout(key)` for menu/support; an available row is not a gameplay certification.
2. Before native-equivalent ready and frame 1, `begin(world,key,timerEnabled)` binds that world, a fresh stage-specific scorer, and an owned exact key. Invalid keys, an active prior run, or an already advanced/ready world do not mutate clocks or profile. Actor logic uses `scorer(world)` only for observed Reaction job events, never for a recipe-installation action or caller-provided reward.
3. Feed `evaluate` at the ordinary pre-actor callback and `onModeChanged` after the same frame's actor snapshot. Use the actual pair of main actors, with flags and real Neighbor frozen state; `neighbor2` is not a substitute. Missing observations preserve pending score-dirty state, not synthetic hiding. The fourth reaction from the final actor in a snapshot is evaluated in the next frame; stock `neighbor` precedes `woody` in Peep but follows him in Sofa/Mail. All three use the verified shared World ready gate, constructor clock and strict `elapsed > limit`, not a wall clock.
4. `onModeChanged` requires the candidate, same world/frame/mode and actual mode commitment. It reports the pending `GameOverAnimMsg` enqueue separately from playback, then applies the same best-or-tie native `quota`/`score` record logic. Caught/timeout losses are nonmutating; preserve profile on lower replay; stage an isolated rebuilt file only for a valid new/tied accepted win. Save status records local I/O failure explicitly; an in-memory update is not disk success. The existing Peep facade remains Peep-only.
5. Retire the old world and its callbacks, then `end(world)`, before starting another run. A missing original UI, audio or scripted job must not be substituted by forcing an outcome. No migration to or from native `.ngh` is implemented.

Result boundary static addresses are shared as in [PEEP_TERMINAL.md](PEEP_TERMINAL.md), including `0x4357b0`, `0x436bb0`, `0x439cd0`, `0x439df3 → 0x437de0` and the separate next-tick event consumer.

## Test scope

`showcase_campaign_test.cpp` operates on the validated local archive and an isolated disposable test profile. The fixture emits observed-reaction inputs, so it checks replay eligibility, score lookup, terminal phase ordering, clocks, win/catch/lower-result persistence, profile lock overlays, corrupt rebuilt file rejection and reopen across the three levels, **not gameplay**. Its test profile arrives at Peep 94 (one fixture combo), Sofa 63 and Mail 65; distinct score=4 for each. The native-named sentinel remains byte-identical. The previously integrated real Peep run is a separate acceptance path, not this test.

CMake: pass `-DNFH84_REAL_CAMPAIGN_ARCHIVE=/path/to/gamedata.bnd` and test `nfh_rebuild_showcase_campaign_test`. No proprietary fixture lives in the source/test tree. In the current cloud environment CMake was unavailable; strict `g++` C++17 `-Werror -fsanitize=undefined` direct compilation and execution passed this component and both actual-archive/portable Peep compatibility cases. i686 MinGW cross-compilation of the new source/test produced i386 COFF objects. Neither is native Windows playthrough proof.

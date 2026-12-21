# Peep Ark container: bounded native job projection

The supplied, modified archive places `anc/ark` in `ancy` (`level_peep/level.xml`). The direct children of `level_peep/objects.xml`'s `object name="anc/ark" gfx="anc/ark"` declare `flag name="container"`, `stdaction name="open"`, Woody hotspot `640/390`, and Woody `open / take / close` actions. Its direct `content name="…" count="1"` children are `fartbag`, `egg`, `superglue` in file order. Initialize the container ledger from those source children once per fresh stage. For this object's `Contents` snapshot, map the keys to `egg,fartbag,superglue`, but do not refill a live container or give its initial items to Woody. This object data does not author an initial Woody inventory grant. The asset defines `ms`, `empty` and `open`, but does not supply usable frame sequences for them here. The adapter does not invent an animation duration or route. Enable it only with the four-member `recognizeProvidedRecipeSet` archive guard.

## Static chain by native address

| Phase | Evidence |
|---|---|
| Player ingress | `Input::onMouseEvent` calls the click handler `0x4077a0` at `0x4080a7`. The branch for ordinary Use, with no selected item and no flag-0x80 special use, allocates `UseObjectMsg` (`0x4079ed → 0x4097a0`), writes the target at offset +4, localized text at +8, sneaking at +0xc, then posts at `0x4079da`. XML replay reading at `0x44f950` constructs the same vtable `0x4e77e4`. Its dispatch entry `0x405dd0` invokes sink vtable +0x7c; the LevelScript entries `0x4e0834` and `0x4e16b4` both point at `0x43f5b0`. Thus this flow starts on Use, not an inventory-selected Combine or a direct Take input. |
| Dispatch | `0x43f5b0` looks up Woody at `0x43f610` and target at `0x43f633`. Interruptibility at `0x43f659` (priority 1) and transition-route compatibility at `0x43f694` can defer the message to a single retained pending slot, world +0x50. `World::tick` re-dispatches this slot at `0x43b0fd–0x43b120`; the handler clears the old reference before rechecking. The route guard returns true directly if actor current-room +0x1c is set; during transitions it compares the two path lengths strictly at `0x4484d0`, so it is not proof of arrived-at-target. After the guards, container bit 0x10 selects the OpenObjectJob factory at `0x43f712 → 0x4753e0`, wraps it with the approach continuation at `0x43f90d → 0x44ad10`, and calls priority-1 actor interruption/install at `0x43f98b`. The first-content lookup at `0x43f6e8` does not gate the container branch: the same open job remains reachable on a second use with no contents. No extra key predicate is established for this known object. |
| Approach and open | At the accepted hotspot, `0x475223` creates the `open` use job and `0x47524c` queues it. On a later resume, `0x47529d` creates transfer with a null item, amount +1, and close flag zero. Its vtable 0x4e5c00 slot 2 is 0x47ee40. The transfer constructor seeds phase 1 for this flag. |
| Check and take | Phase 1 calls `0x47eb20` at `0x47efc9`. The unnamed branch checks for at least one positively counted content key. On success it queues `take` (0x47f007) and enters phase 2. On failure it queues Woody's own `surprise` (0x47f079) and never enters the transfer phase. |
| Commit | Phase 2 with null item calls `0x47ec60` at `0x47f139`. `0x447b10` enumerates positive keys from the ordered tree; `0x4486da → 0x410d1b → 0x413818 → 0x4136aa` compares UTF-16 code units. For this archive: egg, fartbag, superglue. Each positive key receives the paired updates `0x47ed94` (+1 to Woody) then `0x47edba` (-1 to container). One unit per key, even if its quantity is larger than one. |
| Finish | The zero close flag makes transfer state 4 at `0x47f148`, skipping the state-3 `close` action. The parent vtable callback `0x475050` checks remaining content and requests `empty` or `ms` at `0x47511e`. This is a new post-commit observation, not an animation guarantee. |

Submit the four current access facts to `ark::Flow::requestUse`. Then provide actual host acknowledgements in order: `approachFinished`, `openFinished`, `takeFinished`, `parentFinishes`; take the `surpriseFinished` path instead if empty. `openFinished`, `takeFinished` and `parentFinishes` require fresh complete snapshots. Apply each delta batch in order exactly once to the authoritative live container and actor ledgers before publishing held-item observations or asking for the next step. Opening and selecting a `take` job leave both ledgers unchanged. Reopening the exhausted ark yields `open → surprise → empty` and no inventory changes. If a positive stack survives one-unit-per-key transfer, final animation is `ms` and subsequent uses can take more. Unexpected positive item keys, negative counts, wrong phase, and unavailable access facts yield no effects. `cancel` stops this projection only; it is not the native scheduler's cleanup.

The host still needs to drive real geometry/routing, resolve the native gates, observe completed animation jobs and mutate inventory before starting a prank recipe. This model does not itself pick a route, advance time, watch clips, grant items, or schedule the neighbor. The regression uses a small persistent test ledger: both recipes reject until transfer is applied, glue is then spent on the binoculars, reopening cannot restore it, and the still-earned fartbag can be spent on the sofa. This proves the interface, not full gameplay.

The subsequently validated Loader.dll resolves live `auto` to
`max(0, eligibleOneShotFrameCount - 1)` across the named actor/object
animations; see [MICROWAVE_B84.md](MICROWAVE_B84.md) for the code path.
For this archive and offset 0: Woody open 0, take 18, and self-surprise
13 (animations: open 1, take0 19, lose 14, all oneshots; ark open has
zero frames). At actor-update granularity, parent opens immediately;
open completion queues transfer non-immediate. Transfer starts take
immediately, commits in the same update as take completion, then becomes
done on the next update when the parent requests `empty` or `ms`.

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
    container_flow.cpp peep_adapter.cpp ../rebuild_episodes/episode_states.cpp \
    container_flow_test.cpp -o test_container_flow
./test_container_flow
```

# Peep: bounded Build 84 scenario adapter

This is a portable C++17 host adapter and a standalone console executable for the selected Peep script. It wraps `rebuild_episodes` and projects named actions, callback structure, and fingerprinted Woody interactions into an ordered event stream. It runs without a game binary or assets. It is not a game, animation playback, or a full scheduler. Unresolved calls are exposed as opaque markers rather than assigned invented behavior.

## Build and run

From this directory:

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic -Werror peep_adapter.cpp \
    ../rebuild_episodes/episode_states.cpp peep_cli.cpp -o nfh_peep
c++ -std=c++17 -Wall -Wextra -Wpedantic -Werror peep_adapter.cpp \
    ../rebuild_episodes/episode_states.cpp test_peep_adapter.cpp -o test_peep_adapter
./test_peep_adapter
python3 test_peep_cli.py ./nfh_peep
./nfh_peep < example.events
./nfh_peep --recipes=guide-projection < binoculars.events
./nfh_peep --recipes=provided-archive < provided_archive.events
# Optional exact profile check against your local archive:
c++ -std=c++17 -Wall -Wextra -Wpedantic -Werror test_recipe_origin.cpp ../rebuild_bnd/bnd.cpp -lz -o test_recipe_origin
./test_recipe_origin /path/to/gamedata.bnd
```

On Windows use the corresponding x86/x64 C++17 compiler and executable suffix. There is no dependency on the game ABI. The CLI accepts ASCII-valued protocol tokens separated by spaces or tabs, up to 255 bytes per line; blank lines and lines beginning with `#` after indentation are ignored. Invalid framing exits with status 2. A validly framed but unsupported input emits `invalid_input` and changes nothing.

## Host API and input

Call `Adapter::handle({target, operation, value})`. The output is a by-value snapshot of state, resume and sit index plus a fixed array of at most eight ordered events. The default `RecipeSet::none` allows neighbor traces and observations, but no Woody recipes. A host should read the four raw XML members (`combine.xml`, `objects.xml`, `tricks.xml`, `level.xml` in `level_peep/`) and pass their exact byte views in that order to `recognizeProvidedRecipeSet` from `recipe_fingerprint.hpp`. The helper checks sizes and SHA-256 digests, returning `none` on any mismatch; pass the result to `Adapter(checkpoint, recipes)`. A matching level name, a normalized XML copy, or an executable version is not a recipe match. The CLI flags are explicit fixture modes, not an archive verifier.

| Target | Operation | Value |
|---|---|---|
| `script` | `step` | none; one original switch invocation, not a time unit |
| `script` | `restore-shared` | none; restores only the known resume field before the shared dispatcher would run |
| `lir/sofa` | `variant` | `lir/sofa` or `lir/sofa_fartbag` |
| `lir/tv` | `variant` | `lir/tv` or `lir/twistedantenna` |
| `kit/binoculars`, `kit/binoculars_glue` | `present` or `absent` | none |
| `bin`, `superglue`, `fartbag` | `present` or `absent` | none; at least one unit in Woody's inventory |
| Any observed target | `unknown` | none; invalidate previous observation |
| `kit/binoculars` | `combine`, `approach-ready`, `action-finished`, or `cancel` | `superglue` in supplied archive, `bin` in Guide projection only |
| `lir/sofa` | same four operations | `fartbag` in supplied archive only |

The caller controls step timing and stale observations. If a necessary fact is unknown, the result is `waiting` with a `need_observation` event and the state is unchanged. Deferred replacement/removal requests **do not** update observations inside the adapter. A host should apply them at the corresponding point in its queue and send a fresh observation before use. The adapter does not validate accepted interrupts, run common behaviors, or attempt to reproduce score/trick side effects.

The CLI streams one TSV result header per input: `status<TAB>state<TAB>resume<TAB>sitIndex<TAB>count`, followed by exactly `count` rows of `kind<TAB>target<TAB>action<TAB>value`. `branch` rows are trace metadata. `opaque` is an observed request without a host implementation. `reaction_begin`/child rows/`reaction_end` form one nested reaction, not separate immediate commands.

## Supplied archive vs Guide projection

The supplied `gamedata.bnd` (SHA-256 `075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42`) is a modified installation: its Peep briefing title is *Job Effect*, it includes an extra actor `neighbor2`, and the trigger data has extra conditions. It is not stock Build 84 content. The Guide reflects a different installed data snapshot.

| Profile | Recipe (both listed ingredients removed) | Action and placement |
|---|---|---|
| Supplied archive | `lir/sofa + fartbag → lir/sofa_fartbag` | Woody `fartbag`, XML time 11; no recipe layer or animation override |
| Supplied archive | `kit/binoculars + superglue → kit/binoculars_glue` | Woody `superglue`, XML time 23; no recipe layer or animation override |
| Guide projection | `kit/binoculars + bin → kit/binoculars_glue` | Woody `bin`; explicit recipe layer 3 and animation `ms2` |

Both supplied items are registered inventory records. One fartbag, one egg and one superglue are in the `anc/ark` container in `ancy`. Its Woody `open / close / take` actions use duration `auto`. The normal acquisition path is supported statically: container flag 0x10 selects 0x4753e0 at 0x43f712 under an approach continuation; 0x475223/0x47524c queues `open`, then 0x47529d requests the transfer job with no named item, delta +1 and close flag zero. Table 0x4e5c00's execution slot is 0x47ee40, whose normal continuation checks positive contents via 0x47eb20, queues `take`, then calls the unnamed-item branch 0x47ec60. Its 0x47ed94/0x47edba calls add one unit to Woody and remove one from the container for each positive content key. Opening alone is not the transfer; the host still needs to run the jobs or observe their real completion. The adapter does not grant postulated inventory.

The starting base sofa is in `lir`; the raw binoculars are in `room1` despite the `kit/` object namespace. The individual raw Woody actions use `use_mid` then `smile`, and the numeric durations are data values, not assumed milliseconds.

`combine ITEM` requests an approach. `approach-ready ITEM` asserts the verified host approach and emits Woody's original use action. `action-finished ITEM` asserts its completion and projects these effects: remove the base object, debit one item, place the result in the removed object's room, apply the optional recipe animation, then request installation sound event 0. An empty `place_object` value indicates no explicit layer override. The host supplies the placement point. The sound helper gates and selects clips, so the trace emits an event, not an asserted audio clip.

The adapter records the modeled variant and invalidates the inventory-presence observation (a debit does not tell how many remain). A subsequent eligible neighbor step selects the existing explicit reaction: fartbag `surprise → nested leave → deferred replace`; binoculars `peep_glue → reaction → deferred remove`. The verified archive also enables `kit/microwave + egg → kit/microwavedirty` through the same approach/Use/commit contract. Its independent once/nearobj trigger, reaction and repair path are documented in [MICROWAVE_B84.md](MICROWAVE_B84.md); installing it is not itself a reaction. Apply each batch before stepping again. The neighbor's deferred changes need a new host observation.

Missing facts yield `waiting`. An impossible starting state, duplicate/out-of-order phase event, or false fact on recheck yields `rejected` and emits no gameplay effects. Explicit cancellation stops the adapter's pending interaction without adding an effect; the host manages any already running approach/animation. The host must correlate acknowledgements to its single active request (the line adapter does not generate asynchronous request IDs). No authentic geometry, control device, interrupt policy, frame timing, scoring, or inventory acquisition is asserted.

**Evidence:** Raw `combine.xml` supplies both ordered recipes, `objects.xml` their use and reaction actions, and `level.xml` actual object/room placements. `tricks.xml` lists first quota fields 25 and 30 respectively, not guaranteed final scores. Build 84 PE calls 0x477f60/0x444d30 at 0x44b093/0x44b0ba, then 0x449f80 at 0x44b41f on the later `+0x1c` branch. 0x44a5e9–0x44a602 appends ingredient rows and 0x44a10e follows their forward order. 0x44a0d5 and 0x44a03c are the world-removal and inventory-debit branches; 0x44a20f copies the job point to the result object. 0x44a224 forwards the layer argument into placement at 0x44a243, followed by conditional animation at 0x44a280 and event sound at 0x44a2a3. The loaded room graph, action timing/animation completion, container transfer, arbitration and remaining custom triggers must be wired and validated separately. No raw archive or XML fixture is included.

## Evidence for ordered output

- The Peep script at 0x470860 and its sit helper at 0x4707e0 establish the sit counter, named actions and branching. State projection and observation precedence are in the sibling `rebuild_episodes` module.
- **Fartbag:** `Level_Peep.cpp:125–157` and the PE at 0x4709ca–0x470b3d show the initial callback (0x47b350), `surprise`, reaction factory with a `LeaveJob` child, and a switch callback. 0x451de0 initializes that callback through 0x479230; PE table 0x4e1bd0 slot +8 points to 0x4792c0, which removes the old object and adds the new one. The final switch request explicitly goes from `lir/sofa_fartbag` to `lir/sofa`.
- **Glue:** `Level_Peep.cpp:203–237` and the PE around 0x470dcf–0x470e9f show `peep_glue`, a reaction descriptor (0x47c290) keyed by the same object, then a removal callback. 0x451e80 installs table 0x4e1bdc, whose slot +8 is 0x479560; it invokes the same remove-object helper as the switch callback.
- **Antenna:** 0x479ba0 passes the running actor's name and `discover3` to the use-job factory; the Peep script is the neighbor role selected in 0x439fe0. The state-8 helper 0x47dc70 and various internal callbacks are left opaque. No unsupported action is needed to exercise state or trace assertions.

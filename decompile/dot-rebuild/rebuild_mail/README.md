# Build 84 Mail episode slice

This C++17 component uses the supplied private Build 84 reference archive
read-only. It does not contain original assets, launch the game, implement
a complete stage host, or synthesize successful play.

## What is bound

- Catalog ID `level_mail`, internal layout label `level01`, five rooms,
  `reachable=4`, `minquota=50`, `time=3600`, layout anger fallback 180.
  The catalog count is not the number of authored formulas. There are seven
  authored result records; four simple prerequisites are exposed here.
- Woody begins in FRO at (380,218), layer 4, and the stock neighbor in KIT
  at (400,420), layer 4. FRO connects only to ANC, with Woody's real
  `fro/anc` and `anc/fro` entrance/exit bindings. The separately ported
  classic intro owns the actual startup queue and entrance.
- Normal Ark contains one each of marker, mousetrap and boom. The KIT fridge
  contains one egg; there is no Ark egg in this stage. The two TOI shelves
  hold one toilet-paper and one soap item respectively.

| Item source | Inputs to authored combination | Product | First quota |
|---|---|---|---:|
| ANC Ark | `kit/candlebox` + `boom` | `kit/candlebox_boom` | 25 |
| ANC Ark | `anc/mailbox` + `mousetrap` | `anc/mailbox_trap` | 20 |
| ANC Ark | `anc/mum` + `marker` | `anc/mum_smeared` | 10 |
| KIT fridge | `kit/microwave` + `egg` | `kit/microwavedirty` | 10 |

Both ingredients have `remove="true"` for all four. Product layer 2 is
explicit only for the microwave. The checks profile exact raw catalog,
layout, objects, combinations, trick/trigger records and animation data,
plus shared action/animation assets. An unattributed projection with the
same level ID or coordinates cannot opt in. Marker and microwave are shared
once-near reactions, separately implemented by `mail_behaviors`.

## Native stock loop and queue boundary

| Native switch state | Evidence and order |
|---|---|
| 0/1 | `0x45e7c3..0x45e819`: candle topic, Approach flag 1 targeting retained ordinary candlebox, next 2. |
| 2 | `0x45e81e..0x45e9d6`: select live candlebox variant, remember boom boolean, use `take`, restore original if boom; next 3. |
| 3 | `0x45e9f8..0x45ea4c`: cake topic, Approach to cake, next 4. |
| 4 | `0x45ea53..0x45ef35`: normal `put_candle→light_candle→celebrate→take_candle`; first boom `prelude→put_tnt→light_tnt→celebrate_boom→reaction`, sets permanent dead-cake byte; later dead-cake variant uses three dead-specific action names and ordinary `celebrate`. Then 5. |
| 5 | `0x45ef50..0x45efa4`: mail topic, Approach to retained ordinary mailbox marker, next 6. |
| 6 normal | `0x45f21d..0x45f3b2`: real mailbox EnterJob then search/read/return; next 1. |
| 6 trapped | `0x45f021..0x45f211`: prelude, trapped EnterJob, search, mailbox reaction with nested `take_trap`, restore ordinary; next 7. |
| 7/8 | `0x45f3be..0x45f550`: first-aid topic, set movement mode 2, Approach; after arrival reset mode 0 and use `take3→put_plaster`; next 1. |
| 9 | `0x45ef3a`: context+0x80 receives 1, no fabricated UI behavior. |

`0x45e640` records current and resume, while `0x45e690` restores current
from resume before the shared dispatcher. The host now routes the two
verified near-object interrupts below through WorldTick. The queue retains the stock
job and wraps each actual child. The ordinary Approach is direct; the
other stock batches use non-immediate children. A failed movement, missing
binding or stale incarnation fails closed rather than changing the scene
or fabricating a score.

The Mail pair uses raw shout selector 2, normalized to class 1 by
`0x47badc / 0x47bb60`, and flags 0. With positive quota, `0x47bd00`
awards at the reaction job and queues nested use (mailbox only), shout
topic, `shout2` or combo `shout2_extra`, then result-dirty. Restoration
follows the reaction, not its first animation. The boom candlebox has
already been restored when celebration later scores: the local port
requires the exact consumed then restored variant incarnation, rather than
demanding an active trap or trusting a caller's bare reaction name.

Both switches call `0x451de0→0x479230` with restore layer 1, including
the ordinarily layer-2 mailbox. EnterJob `0x473830` calls `0x444a70` to
record the mailbox as currently used before the immediate real enter action
at `0x4739cb`. Switching only deactivates the old nonactor record
(`0x479387→0x438c80`); the actor used reference (actor+0x30) persists.
The next Approach sees it at `0x44a8d9` and queues Leave before moving.
Leave clears that reference, sets the old record's `neighbor_out` point
(both mailbox variants: 820,410), and immediately runs the actual leave
action, even for the retained inactive replacement. There is no extra
explicit Leave sibling in the state-6 script.

## Duration and scope

Logic values are Build 84 Loader.dll's native action delay field, not file
frame rate or wall time. It compares eligible one-shot **begin** animation
counts, skips `inv`/missing operands and excludes loops, then takes
`max(count-1,0)` (`0x1000a8fd / 0x1000a982 / 0x1000aa05`).
`UseTimingJob` still has a separate resume for zero. Representative delays:
Ark/fridge open 0, take 18; boom install 11; mousetrap install 16; marker
install 23; Mail egg install **23** (not Peep's 9); candle pickup 15; cake
placement/lighting 3; celebrate 56, boom 32; mailbox enter/search/read/
return 2/14/39/5; trap take 17; ordinary leave 2, trap leave 0; first
aid 2/23. The trap aliases the ordinary mailbox graphics key.

`Profile::bind` supplies named proofs. `StockScript` requires a concrete
scene port for live identity/room movement, true Enter/Leave, real
`UseTimingJob` bindings, atomic restore and presentation. It does not
give the host permission to award on a plan or install, and it does not
fake inventory acquisition. The test scene supplies bounded motion and
atomic swap doubles; actions, waits, awards and queue ordering use actual
portable implementations. Tests do not establish original-binary parity.

## Mail's two shared once-near reactions

The exact Mail trigger record registers `mum_smeared` on
`anc/mum_smeared` and `dirty_microwave` on `kit/microwavedirty`, both
for primary `neighbor`, `type="once"`, `position="nearobj"`. It does
not name an authored trigger Use. The Loader flag and rule paths are
`0x1000bdcf..0x1000be2a → 0x4407f0 → 0x4726c0`. The update
`0x472390` runs before actor queues; `0x471bc0` requires the target
active (0x20), target 0x4 clear, exact shared room, and a strict X delta
under 15 from the target's resolved actor-named contact. It does not
compare Y. The once rule is removed on the spatial hit, before the
pending dispatch pass `0x472620 → 0x448180`. A blocked prefix keeps the
pending message; pause or no accepting job consumes it.

Mail's acceptor queries the shared gate through `0x45e700→0x47d410`,
which has no disqualifier for these two names. Its dispatch wrapper copies
resume to current at `0x45e690` then invokes `0x47e120`. Pending dispatch
requires every nonaccepting prefix job to allow interruption
(`0x447e0d`, flag byte +4) before removing it with its cleanup
(`0x447ee0`). Ordinary Mail's approaches 0/1, 3, 5 and 7 request
flag 1; underlying Move/WalkStep independently use flag 1. The supplied
generic normal and mr movement definitions for Mail's stock neighbor have
zero noise. This proves an ordinary local motion prefix, **not** a
door/Enter/Leave/Use prefix or forced scene transition.

| Child | Mum | Microwave |
|---|---|---|
| Factory | `0x47e186→0x47d520` | `0x47e1d4→0x47d780` |
| Prelude, GoToObjX | `0x47d590 / 0x47d5ed` | `0x47d7f0 / 0x47d84d` |
| Doubletake, award | `0x47d625 / 0x47d6c8` | `0x47d885 / 0x47d928` |
| Optional approach, clean, restore | `0x47d732→0x47ae70`, return to `anc/mum`, restore layer 1 | `0x47d992→0x47ae70`, return to `kit/microwave`, restore layer 1 |

`0x47a550..0x47a62c` preserves actor Y and uses the active variant's
contact X for the initial movement; do not project this destination to
the floor. The optional later approach uses both coordinates and is
omitted only if the actor was exactly on contact **at dispatch**, not
merely near or aligned after the first child. The motion family at
dispatch (`0x47c7f0`) chooses `doubletake1` for class 1, otherwise
`doubletake3`; both actions take 14 ticks. Award then uses selector 0,
flags 0, and both base quotas are 10: noncombo means SFX 2 and
`shout0_medium` (44 ticks), combo means SFX 4, +3 points and
`shout2_extra` (91 ticks). Result dirty follows the actual shout; restore
waits for the correct neighbor `clean` (23 ticks, different authored
animations). Both swaps restore the ordinary object's retained position
and idle `ms`, independent of the replacement's installation layer.

`OnceNear::prepare` only prepares a ticketed job and never scores. The host
must observe a verified stock queue boundary before `accept`, then restore
the stock state and queue it. A queued portrait or microwave message is
keyed by names. At delivery, after the prefix can yield, the host binds the
currently active same-name object, without checking nearobj a second time.
Only then does the accepted job pin a generation to guard against later
changes. A missing/inactive or off-room target on delivery is consumed
without repair or score as a bounded host policy, not native parity.
See [queued-target evidence](../../recreation_b84/QUEUED_TARGET_B84.md).
`BehaviorRuntime` must observe the exact target flags/rooms/points and
provide successful actual local movement, real Uses and atomic restores.
Cross-room dispatch parity is not asserted. The active World ScriptQueue
also loads the authored kitchen/bathroom soap and blocked-toilet watches
in file order. Details: [MAIL_NEIGHBOR_HAZARDS_B84](../../recreation_b84/MAIL_NEIGHBOR_HAZARDS_B84.md).
The active TOI pair is built as soap then toilet at receipt. Soap reaction
uses the nested Slip and the selector-1 shout, then removes only the soap.
The toilet uses the usual repair exchange; it retains the original contact
and restores layer 1. An inactive secondary pending TOI target is rejected
by the proved receiver gate and consumed. Other episodes are not affected.

The portable scene exercises all four combinations using player controls:
kitchen soap alone, bathroom soap alone, clog alone, and both together.
In the last run both TOI watches are removed on frame 775; the queue
retains a single blocked toilet message during the chained reaction.
The soap awards at 778, the toilet at 927, then resolves the duplicate
and resumes the first-aid route. Repeating the simulation for 500 additional
ticks does not score either reaction again. To repeat with actual media:

```sh
python3 -B verify_three_stage_runtime.py data --episodes mail_hazards
```

These are deterministic reconstruction observations, not measurements from
running the original Win32 files.

### Host queue and regression checks

The host registers these two rows, in XML order, only after the profile's
exact `level_mail/trigger.xml` check. Both use the tuple
`(message, neighbor, neighbor, target, -1, 0x1002)`. No new generic noise
listeners or soap/toilet watches are installed. This is a bounded adapter,
not a general XML interpreter. There is no longer a separate pre-input
poll for Mail: WorldTick performs the gate and pending pass before actors
(`0x43b2ee / 0x43b2f5`). The first delivery locks the observed identities.
Only the bare script or its own authenticated local walk prefix can yield.
A blocking prefix defers. Actor pause (`0x448199..0x4481a8`) or absence
of the accepting stock job (`0x447dd1..0x447e33`) consumes without
scoring. This actor pause is not the application pause menu. The host
does not invent a gameplay event that pauses the neighbor.

The unmodified player-input route reaches the portrait gate at
342→343, (442,420) vs (435,390), then the microwave at 766→767,
(306,420) vs (298,395). Watch counts drop 2→1→0. Awards are still
267/362/786/982; win 1079, quota 71, four distinct tricks. The separate
`mail_queue` harness inserts a blocking job, tests delivery outside the
original X range, swaps out the accepting script, pauses the actor and
checks stale replacement rejection. These forced cases are not claimed
as native gameplay recordings. Run from repository root:

```sh
python3 verify_three_stage_runtime.py /path/to/data --episodes mail mail_queue engine_negative
```

## Reproduce

From workspace root `nfh-b84-work`:

```sh
sources="rebuild_mail/mail_profile.cpp rebuild_assetmap/asset_map.cpp rebuild_loader/level_config.cpp rebuild_bnd/bnd.cpp rebuild_episodes/episode_states.cpp"
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
  $sources rebuild_mail/test_mail_profile.cpp -lz -o /tmp/mail-profile-test
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
  $sources rebuild_mail/mail_runtime.cpp rebuild_result/reaction_scorer.cpp \
  rebuild_mail/test_mail_runtime.cpp -lz -o /tmp/mail-runtime-test
/tmp/mail-profile-test reference_b84/real-data/gamedata.bnd
/tmp/mail-runtime-test reference_b84/real-data/gamedata.bnd
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
  $sources rebuild_mail/mail_behaviors.cpp rebuild_result/reaction_scorer.cpp \
  rebuild_mail/test_mail_behaviors.cpp -lz -o /tmp/mail-behaviors-test
/tmp/mail-behaviors-test reference_b84/real-data/gamedata.bnd
```

The profile test optionally accepts a second archive and expects it to be
rejected. Tested with the same-length authored microwave-layer change.

### Authored near-object trigger addresses

The Mail host registers the supported local near/once watches from trigger.xml
in file order. Proximity, movement, and soap removal use the target's live
room rather than the stock descriptor room; an accepted job pins room and
object incarnation. The combined soap/clog sequence requires both live
objects in the same room and does not consume a watch in a different room.
The behavior unit test can read the trigger file from an alternate BND and
exercise a renamed, relocated soap target. Stock Mail scene, recipes, and art
still have independent compatibility checks; this does not enable arbitrary
mod archives at the presentation or scene entry points.

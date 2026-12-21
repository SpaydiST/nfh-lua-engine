# Build 84: mouse orders while Woody crosses a door

Static findings for the supplied `game.exe` (SHA-256
`21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`).
This is an evidence note, not a claim that the rebuilt host runs these
native branches. No original executable or DLL was loaded as code.

Verify from the rebuild root:

```text
python3 verify_native_door_input.py game.exe data/gamedata.bnd Loader.dll
```

The optional data path checks timing pairs in real, physically placed doors.
The verifier checks both PE identity and relevant machine instructions; this
is not a dynamic equivalence test.

## Receiver and priority order

1. The mouse release can create `GoToPosMsg` (floor or room-only),
   `UseObjectMsg`, or `CombineMsg`, with the same L/R sneaking field as
   ordinary actions. An empty click or immediate nocombine/audio context
   never creates one of those movement/action messages. A same-room door
   exception at `406fb0` reads Woody's graphics parent via GFX +0x30.
   While native Woody is **roomless**, it does not guess the arrival room
   as his current room.
2. Movement, UseObject and Combine release/clear `World+0x50` on entry
   (`43faa7, 43f5e7, 43fd37`). Their scheduled paths call
   `4454a0(..., priority=1)` then `4484d0` before replacing a job
   (`43fb0f/43fb39`, `43f659/43f694`, and the two combine branches at
   `440359/44037f` and `440418/440442`). A false gate branches to
   `43fc84, 43fa47, 4406d7` respectively, retaining the **actual message**
   in the single `World+0x50` slot. It does not merely discard the click
   or turn it into a general queue. Uses and combinations still have their
   own validation/decline branches; "latest valid host recipe" is not
   the native slot rule.
3. `43b0fd–43b12c` retries the retained message at the start of a World
   tick, before draining fresh messages from `World+0xc` (`43b148`).
   A blocked replay can retain itself again. A new received order clears
   the earlier one even if the new order exits through a non-scheduling
   validation branch. A click that never generated a world order cannot
   do that.
4. `4454a0` scans past jobs whose priority is at least the request's and
   whose interrupt byte is set; a remaining equal/higher-priority job
   with the byte clear blocks normal input. A lower-priority cut point or
   end of queue admits it. `447730` makes the corresponding mutation:
   invoke virtual interrupt slot +0x0c, detach old jobs, install the new
   order and returned continuations. Simply clearing the job list omits
   those continuations.

## Why the last blocked order wins

The optional third argument pins the supplied Loader.dll, SHA-256
`14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f`.
World constructs +0x0c via Loader!createMsgList at 43ba18/43ba60/43ba85.
The concrete list (vtable 100275c4) appends *before* its sentinel at
10009076–100090a8 (slot +8), takes *sentinel.next* at 100090f3–10009134
(slot +0x0c), and checks size at 100091a0 (slot +0x10). This is FIFO,
not a stack. The retry at 43b120 precedes the 43b148→43b1d6 drain;
43b2d9 increments the frame, 43b2f5 updates actors **after** input.
Thus two blocked movement orders received in one drain overwrite +0x50
in order. This does not imply that every mouse release becomes an order,
nor that a previously accepted interrupt can be coalesced away.

For a regular container, Open explicitly passes two zero arguments
(4751fb/4751fd → 475223 → 477f60 → 477ed0 → 477d50); +4 is zero and
+8 is 2. Transfer also receives a zero interruption byte
(475274 → 47529d → 47ea40 → 47e9b0 → 47e910 → 47e650), priority 3.
Take and the empty-case Surprise copy that byte into their Use jobs
(47efe5 and 47f03e). These block priority-1 movement and ordinary Use;
the approach alone does not. After positive transfer at 47f139 the
no-close job enters state 4 and still needs its completing update.

The portable host coalesces supported GoToPos / regular container or Look
orders while the stock container child owns Woody. It stores a value
snapshot, not a command that re-picks at a new camera offset. It stages the
winner when the old queue retires, without running a movement step until
the next tick. Stage replacement, terminal outcome and caught reset drop
the value. The projection deliberately does **not** implement a native raw
message list, per-tick re-dispatch while blocked, held-item combinations
during container use, or all mixed accepted/blocked releases within a tick.
The normal `world_pointer` tests check blocked replacement in a door and
a container, an outside pixel, previous pace, a single transfer, an
ordinary Use after Surprise and restart isolation.

### Empty is not unclickable

On the ordinary no-item path, 43f6e8 looks up the first content, but
43f6f1–43f6ff tests the object's **container bit 0x10**, not that result.
43f712 still makes OpenObjectJob. Only Transfer checks stock at
47efc9; the zero branch at 47efd0 leads to Surprise at 47f079, with
no second credit. See the [transfer evidence](../rebuild_peep/container_flow.md).

The host distinguishes pointer lookups from the diagnostic menu. Reusing
an empty, already bound stock container schedules its original Open and
Surprise; it neither reseeds stock nor adds a Take hint to the menu.
The pointer regression reopens anc/ark in Peep, Mail and Sofa, asserting
two openings and completions, one surprise and one transfer. Pie's
diagnostic profile and unsupported objects are not enabled by this rule.

## Door approach, waiting and crossing are different states

* A route's MoveJob walks to the authored approach if Woody isn't there.
  At that point `475c80` schedules RoomTransitionJob through
  `476057 → 474a20` and runs it immediately via `476070 → 444d30`.
  RoomTransitionJob starts at priority 2 with byte +4 clear (`474075`).
  Its first run sets that byte **true for Woody** at `47470e`,
  **before** testing departure's busy flag (`474723`) and before setting
  its own started flag +0x25. A busy departure waits in `ms3`;
  interrupting a *not started* RoomTransitionJob returns no reverse
  continuation (`474b14–474b1f → 474f99)). No active pair needs undoing.
* The paired enter/leave branch sets +0x25 and both busy flags
  (`47420e, 474212, 474221`). It records destination in Actor+0x20
  (`474270`) and origin in Actor+0x24 (`4742e8`), then clears the
  actual room (`474317`). `474385/4743de/474418 → 477ed0 → 477d50`
  builds a paired UseJob, setting its interrupt byte from the
  RoomTransitionJob, and priority 2. Its timed child inherits those
  traits. Thus priority 2 by itself is **not** a hard barrier to
  Woody's mouse interruption while the pair is running.
* With an actual room, `4484d0` accepts immediately. When roomless,
  it runs the native room-only route search twice, from local `(0,0)`:
  Actor+0x24 (origin) and Actor+0x20 (destination) to the clicked
  order's target room (`4485c5/4485f4 → 448270`). Its decision uses
  **unsigned route list lengths**, including both endpoints, not
  distance from the cursor, accumulated weights or animation progress.
  The lists are initially empty if search doesn't produce a route.
  Only **origin count < destination count** (`448605 SETB`) allows
  immediate interruption and reversal. Equal counts and a better route
  from the destination retain the new order for retry instead. Missing
  room/transition references also fail this gate. A natural, uninterrupted
  finish commits to destination and clears both busy flags
  (`4749a2, 4749d7, 4749e4`).

## Reversal continuation and exact offset

The paired UseJob's interrupt hook `476f50` restores the animation state
saved per active node and removes its saved timeline entry. It isn't the
normal completion path, which selects after-animations. RoomTransitionJob's
+0x0c slot is `474af0` (table `4e5370`). If started, it swaps the paired
door names +0xc/+0x10 and room names +0x14/+0x18, releases both busy flags,
constructs a new RoomTransitionJob, remembers the swapped origin and
updates Actor+0x24. The scheduler retains this replacement above the
newly requested action. The transition therefore can return to the
original room **without first committing a visit to the destination**.

At launch, `47449b–4744a3` stores
`effectiveStart = currentWorldFrame - launchOffset`. On interruption,
`474df8/474e64` look up *swapped* door actions for this actor:
enter on the original arrival door; leave on the original departure
door. Reverse duration is the maximum of those timing fields, accumulated
from zero. If stored effectiveStart is 0, the offset stays 0; otherwise:

```text
reverseOffset = max_signed_32(0, effectiveStart - interruptWorldFrame + reverseDuration - 1)
```

The machine performs the 32-bit subtraction/addition before the signed
clamp (`474e99–474ec3`). It writes the resulting start offset to the
returned transition's +0x20 by the same setter. At the new paired UseJob
the object animations receive that offset and the maximum positive
duration-minus-offset becomes the timed wait. This is not a reversed
rendered movie and does not use half the current animation as a decision.
A later reversal derives its calculation from the new launch's adjusted
effectiveStart, not the very first click.

For example, the supplied Peep room3→room2 pair has authored durations
18 and 23 ticks; the reverse room2→room3 pair has 15 and 24. Interrupting
at world tick 106 after a forward launch at tick 100 with offset 0
produces reverseOffset 17 and a maximum remaining authored delay of 7.
The real commit also uses the existing UseJob/timed-wait scheduler, so
those 7 ticks alone are not a promise of the exact screen commit frame.
Across the three supplied levels, 34 directed placed links use paired
durations with maxima 23, 24 or 25. No invisible/missing door was inferred
from its name.

## Immediate reversal: exhausted short presentation track

The two door textures themselves contain Woody. The player's separate
drawable remains roomless during the pair, so checking for a duplicated
logical actor does not catch duplicated artwork.

The shared reversal offset can already exceed the shorter enter clip. For
Mail/Sofa `anc/toi → toi/anc`, an immediate reverse supplies offset 23;
the mirrored doorright enter has 16 frames, while doorleft leave has 25.
GFXEngine's `1002a054–1002a05a → 100298c0–100298fa` subtracts one and
sets the invalid cursor to −1, so ordinary advancing playback restarts
that shorter track at its first picture. In the reconstructed host this
can briefly show the actor baked into each door.

For the known exhausted reversed-enter tracks only, the renderer samples
the authored bare terminal frame immediately, without entering its cue.
The guarded tracks are doorright (16, `w_enter_0000.tga`), doorleft (19,
`w_enter_0024.tga`), and doorback (10, `w_leave_0009.tga`). Counts, one-shot
type and exact terminal image must match; ordinary and unknown tracks keep
native rewind semantics. The reverse action's logical offset and wait,
object restore, leases, and later commit are unchanged. This narrow
presentation safeguard is intentionally not a claim about a fixed
native renderer.

## Ported reciprocal quiet-pair slice

The normal world release uses roomless classification while the handoff is
in progress and can reverse a reciprocal, placed quiet pair when the
origin-route count wins. The run session verifies its exact UseJob/wait
prefix, restores old animation slots, releases the old reservation, and
relaunches the swapped pair with the mirrored offset. It does not commit
Woody to the discarded destination. The selected new intent runs from the
committed room at the end of that reversed crossing.

The `world_pointer` acceptance tests use normal releases in Peep, Mail and
Sofa. They inspect the restore packets at the interrupted frame, the
real swapped enter/leave names and reversed offsets, lease ownership and
the single final room commit. They also cover an arrival-side room-only
order completing the first crossing without reversing. A new accepted
order can also replace the recognized approach leaf or the waiting
transition before the pair starts. Those cancellations have no player
lease to release; the Pie contention fixture checks the neighbor's
reservation survives.

This remains a shared-engine reconstruction, not the native generic virtual
interrupt and message system. Unsupported/custom pairs and other pending
messages retain the conservative path. Native `World+0x50` retry/overwrite
for every receiver, decline branches, exact ordering of multiple input
messages within one world tick and interactive Windows parity are not
verified by these tests.

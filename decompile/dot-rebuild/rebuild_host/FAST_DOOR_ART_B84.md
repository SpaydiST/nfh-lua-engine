# Fast reversal and the baked Woody door frames

The supplied side-door `enter` and `leave` actions set Woody to `inv`.
Both door TGAs are independent, and each sequence can contain a baked
Woody. Checking for only one logical actor does not catch two silhouettes.

Reproduction in the uncorrected host, actual Mail or Sofa resources:
normal start, advance to tick 56 with Woody in anc, choose world floor
(190,600) in toi, wait for the crossing to start, then give floor
(510,600) on the origin side before the next tick. With the viewport
translation (0,-104), at tick 102 the render submits:

| Door | Before | After |
| --- | --- | --- |
| anc/toi, exit side | `doorleft/w_enter_0001.tga` | unchanged, one visible Woody |
| toi/anc, exhausted enter side | `doorright/w_enter_0015.tga` | `doorright/w_enter_0000.tga` (bare door) |

Tick 103 previously showed `doorright/w_enter_0014.tga`; after correction
it still shows the bare door. At 104 the ordinary Woody actor is visible
in the committed room. Portable composed frames were inspected under the
actual media paths rather than inferred from the single actor record.

`traces` turns the same Mail crossing back after every elapsed tick 0–22 and
checks both clips, their WAV cues and the length on each tick.

The original 0x4776b8 sends the same requested offset to both quiet
door animations, then subtracts the offset from each action duration.
GFX 0x10029fe0 / 0x100298ec resets an out-of-range one-shot cursor to its
pre-advance position. That general graphics rule is retained. For the
verified stock reversed pair only, the reconstructed presentation holds
the exhausted, bare terminal frame immediately, silently, including
repaints between ticks. It does not shorten either authored action, alter
the mirrored offset, transfer rooms early, or change ordinary activation
semantics. This is a targeted visual correction, not a claim that the
original GFX globally clamps out-of-range frames.

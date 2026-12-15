# Build 84 episode control flow: Peep, Mail, Sofa

This C++17 module models the state transitions in one invocation of each recovered episode script. It does **not** link to the original game, execute game jobs, load resources, or evaluate links, movement, animation, timing, scoring, or object ownership. A host must provide fresh object comparisons for the applicable branch. Unknown observations are not silently treated as false; a missing observation or unsupported state leaves the modeled state untouched.

The C++ structs are portable value objects, not ABI structs, and not a drop-in for the Ghidra declarations. The outputs identify a branch and some directly evidenced requested actions, not the complete queue or an observed playback. `actorField38` and `writesContext80ToOne` expose explicit numeric writes without guessing their wider purpose. `restoreForSharedBehavior` reproduces only the assignment immediately before the common dispatcher, not the wrapper's validation or dispatch.

## Evidence

Paths below are relative to `decompile/recreation_b84/src/levels/` in the baseline.

| File and address | Modeled behavior |
|---|---|
| `Level_Peep.cpp:7–62,110–349` · 0x4706a0 / 0x470700 / 0x4707e0 / 0x470860 | Current state +0x0c, resume +0x10, sit index +0x14. Five distinct sit slots, the fartbag interruption, glued-binoculars precedence, the normal binoculars/window choice, and the two-step antenna reaction. Both branches of case 3 converge on the same state and helper. |
| `Level_Mail.cpp:7–38,95–314` · 0x45e640 / 0x45e690 / 0x45e770 | Current state +0x10 and resume +0x14. +0x18 records the selected boom-candle variant; +0x19 is set in the boom-celebration branch and checked first later. Normal mailbox returns directly; trapped mailbox goes through both first-aid states. |
| `Level_Sofa.cpp:51–163,224–477` · 0x46f2d0 / 0x46f4c0 / 0x46f650 | Indexed sofa actions; first sit branches to the laxative reaction without incrementing. The no-twist branch of state 5 jumps into state 0's code *without* changing the saved state from 5 first. State 11 explicitly sets both fields to 12. See the binary cross-check for the nested `spit` action. |

### Binary cross-check: reaction child jobs

Static x86 data flow in the supplied Build 84 PE32 (SHA-256 `21f845de109cb17698a6b55ed3b483cab2c4bcab42f53b5f12a7879c2388560f`) resolves the arguments omitted by the decompiler for 0x47c3b0:

- **Sofa, case 7:** 0x46fcc4 creates a local sequence. Appends at 0x46fd08 and 0x46fd66 add `LeaveJob(lir/sofa)` and the use action `neighbor/spit`. At 0x46fd7c–0x46fda3 the sequence is copied into the last stack argument of the reaction factory, with `kit/laxativebeer` as its trick key. At 0x46fdbf that reaction is appended to the outer sequence, which 0x46fe00 queues. The child is therefore not discarded and is not an immediate sibling of `surprise`.
- **Peep, case 2:** 0x470a48 creates `LeaveJob(lir/sofa_fartbag)`. At 0x470a4d–0x470a7f that job is passed as the last argument to the same reaction factory, keyed by `lir/sofa_fartbag`; 0x470a9b appends the reaction to its parent.
- Factory 0x47c3b0 forwards the child through 0x47c1e0; the constructor retains it at +0x18 (0x47bc57–0x47bc5e). The reaction takes that reference at 0x47be63–0x47be7c or 0x47c04a–0x47c06c, depending on its runtime branch. The model exposes the payload in `nestedReaction` without simulating that scheduler.
- UTF-16 literals were corroborated via static initializers: 0x4af350 → `lir/sofa` at 0x4e4fa8, 0x4af3d0 → `kit/laxativebeer` at 0x4e5008, 0x4a74f0 → `neighbor` at 0x4e84c8, 0x4b6b00 → `spit` at 0x4e586c, and 0x4b0df0 → `lir/sofa_fartbag` at 0x4e517c. No original executable was run.

Build and run only the authored portable test harness:

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic -Werror \
    episode_states.cpp test_episode_states.cpp -o test_episode_states
./test_episode_states
```

The test covers the modeled branch decisions and state/resume pairs, including observation failures; it is not a game integration test.

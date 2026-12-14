# Build 84 game.exe: prank score, goal, win decision, result/stars

Static analysis (capstone via capture\rev.py, scan.py, xr.py). Base 0x400000, all addresses are VAs (RVA = VA-0x400000).
Tags: [V] read in the disassembly and it says so. [I] inferred from code shape / stack layout. [G] guess, untested. Nothing was run.
All functions are MSVC __thiscall (ecx = world) unless noted. world = the object in capture-re.md (+4 level, +8 shell sink, +0x14 profile?, +0x18 campaign db, +0x58 clock, +0x5c limit, +0x80 mode).

## 1. World fields (Build 84)

| off | meaning | evidence |
|---|---|---|
| +0x60 | **score = "progress" 0..100 (percent)**. int, clamped | [V] addScore 0x4380ab..ce clamps sum to [0,0x64]; ctor 0x43bade zeroes it; computeMode 0x436c52 reads it via getter 0x4357d0 (`mov eax,[ecx+0x60]; ret`) |
| +0x64 | counter, ++ whenever addScore arg2 != 0 (combo-bonus awards) | [V] 0x4380d3; copied into score event +0x18. Purpose name [G] |
| +0x68 | level key (refcounted string/path handle, = SecondNeighbor `world(0x6c)`) used to look up the level record | [V] pushed as key at 0x436bcd, 0x437e7c, 0x4380d6 |
| +0x6c | countdown, calls 0x437f70 when it reaches 0 (HUD) | [V] 0x438a9b; role [G] |
| +0x70 | combo/"hot streak" counter; raised by 0x438b90 (`max(old,arg)`), decremented per tick in 0x438a90..; getter 0x4357e0 | [V] |
| +0x74/+0x78/+0x7c | combo helpers (+0x74 = [+0x84], +0x78 = 0x3c, +0x7c flag) | [V] 0x438b90 |
| +0x80 | mode (0 run, 1 ?, 2, 3 caught, 4 time over, 5 won) | [V] capture-re.md |
| +0x84 | init 0x78, combo length (copied to +0x74) | [V] ctor 0x43baf0, 0x438b90 |
| **+0x8a** | byte **"score dirty"**: win/goal test only runs when set (or mode==1); computeMode clears it | [V] 0x436c26..3a; set to 1 only by 0x47bc90 |
| +0x8b | byte, "HUD/anim enabled" (0x4357f0 getter, 0x435800 setter `ret 4`) | [V] |

Level record ("cfg") = object returned by `[world+0x18]->vtbl[+0x10]` (campaign/profile database), key [world+0x68]. [I] call shape:
`__thiscall(db, key=[world+0x68] (by value, stack), Ref* out)`, callee pops 8 (0x437e7c..91, 0x436bd0..f4). cfg fields:
+0x0c medal/rank (3 or 4), +0x10 compared with `[world+0x14]->+4` (0x416690 getter) = profile/difficulty id [I], +0x14 copy of that id,
+0x18 best score, +0x1c level target percent. All [V] by use; names [G]. They are persistent profile data, not per-run state.

## 2. How score changes

**addScore = 0x438070** `void __thiscall(world, int points, int bonus, int x)`, `ret 0xc`. [V] 0x4380ab..ce, ret at 0x4381b5.
- new = points + bonus + [+0x60]; if new<0 -> 0, if new>=100 -> 100 (cmp 0x64). Stored to +0x60.
- if bonus != 0: `++[+0x64]` (bonus is simply added too).
- then posts a score event (vtable 0x4E09F8, 0x24 bytes: +4 new total, +8 points, +0xc bonus, +0x10 x, +0x14 cfg+0x10, +0x18 [+0x64], +0x1c cfg+0x1c) to the shell sink `[world+8]->vtbl[2]` (HUD updates the % bar from it). [V]
- **It does NOT set the dirty byte +0x8a** and does not decide anything. [V]
- Prologue `6a ff 68 78 bd 48 00 64 a1 ...` (SEH 0x48BD78), hook-helper compatible. 3 stack args, so a hook is `void __fastcall(void* world, void*, int points, int bonus, int x)`.

Callers (only 3 direct) [V]:
1. 0x47bdfc inside the prank "use" job run 0x47bd00 (`bool __thiscall(job, ...)`, job+0x0c object name, job+0x1c done byte). Points `ebp` = entry from a per-object table (`[entry + [entry+0x18]*4 + 8]`, found via 0x443920/0x4439d0); bonus = `(world+0x70 != 0) ? 3 : 0`; x = `[ctx+4]`. After it: 0x438b90(world,...) combo, sound index 4 / (points>10 ? 3 : 2) via 0x438550, and it registers callback 0x47bc90 (see below) through 0x47c6c0. So a prank = points from object table (+3 in combo) added to +0x60.
2. 0x45bb25: `addScore(world, 100, edi, ebx)` followed immediately by `0x47bc90(world)` (0x45bb40). This is a "give 100%" reward = game's own instant-win pattern. [V code, purpose [I]]
3. 0x440a26: level-script handler 0x4409f0: stores event+0xc into `[world+0x84]` then `addScore(0,0,0)` = pure HUD refresh. [V]

**0x47bc90 setDirty** = `void __cdecl(world)`: `mov eax,[esp+4]; mov byte [eax+0x8a],1; ret` (no SEH prologue, 12 bytes, NOT helper-hookable). [V] Used as a callback (pushed at 0x47bfdd) and called directly at 0x45bb40. It is trivially replaced by writing the byte.

## 3. Goal and win decision (computeMode 0x436bb0, already hooked as modeHook)

Local flags in computeMode [V from 0x436bc5..0x436f81]: `g`=[esp+8] goal reached, `c`=[esp+9] caught, `t`=[esp+0xa] time over, `m1`=[esp+0xb] mode==1.
1. t = (`[+0x5c]!=0 && [+0x58] > [+0x5c]`) (0x436bf7..0c). m1 = (mode==1).
2. **Goal test only if `[+0x8a]!=0 || mode==1`** (0x436c26..34): clears +0x8a, `thr = cfg[+0x1c]` if mode==1 else **100 (hard-coded imm 0x64 at 0x436c4b)**; `g = ([+0x60] >= thr)`; else `g = (cfg[+0x10] == [world+0x14]->+4)` (0x436c5b..70). So with mode 0 the goal is exactly 100%, not cfg+0x1c.
3. If woody+neighbor exist: same room, neither flag 4, neighbor frozen byte +0x78==0 -> **return 3** (capture-re.md). Catch has priority over g only when both exist.
4. else if g -> **return 5** (0x436e0b). else if t -> `[+0x60] < cfg[+0x1c] ? 4 : 5`. else if m1 -> 2, else 0.
Consequences: the check is edge-triggered by +0x8a (set only after a prank job callback); a plain write to +0x60 with no +0x8a/mode 1 is NOT noticed. [V]

World::update 0x439cd0 stores the returned mode (0x439ded) and calls notifyMode 0x437de0 -> reaction 0x440d40 -> EndJobs -> GameOver event (won = mode==5) [V capture-re.md].

**Instant finish API already in the game:** world vtable (0x4E0A78) slot 13 (+0x34) = **0x438510 finish(bool won)** `__thiscall(world, bool)`, `ret 4`. [V] won: mode=5, **[+0x60]=0x5a (90)**, notifyMode; else mode=4, notifyMode. No direct callers found (only vtable slots at 0x4E0AAC and 0x4E0CEC); who calls it (script/cheat/GUI) not traced. No SEH prologue (not helper-hookable) but callable (fn pointer / vtable).

## 4. Result / stars (notifyMode 0x437de0, `__thiscall(world)`, `ret 0`) [V 0x437e52..ee]
Builds event vtable 0x4E09D4 (+4 = mode==5), sends to `[world+0xc]`. If won (+4 set): fetch cfg (see 1); **only if `cfg[+0x18] <= [+0x60]`** (unsigned `ja` skip) then:
`cfg[+0x18] = [+0x60]` (best); `cfg[+0x14] = [world+0x14]->+4`; `if [+0x60] >= 0x5a(90): cfg[+0x0c] = 4; else if [+0x60] >= cfg[+0x1c]: cfg[+0x0c] = 3` (else unchanged); then `[world+0x18]->vtbl[+0x34]` (probably save/unlock) result stored in `[world+0x20]`. So rank/stars = 3 for >= level target, 4 for >= 90%; value 100 (normal win) gives 4. Star icons/names: [G]. Lose (mode 4/3) updates nothing. GameOver event (0x478870) copies +0x60 (progress) and clock [V capture-re.md].
Note: finish(true) leaves +0x60=90 so it yields rank 4 and best >= 90.

## 5. Proposed host commands (to Lua via the existing bridge)
Common: `world` from ScriptActors::Live / modeHook's ecx; all values on the game thread inside a hook (same rule as catchRequested). Build 84 only.

| command | implementation | status |
|---|---|---|
| score_get | `*(int*)(world+0x60)` (0..100). Also optional: `+0x64` count, `+0x70` combo | [V] |
| score_add(n) | call 0x438070 `(world, n, 0, 0)` via thiscall pointer (updates HUD, clamps 0..100), then `*(byte*)(world+0x8a)=1` so computeMode evaluates it next frame. Negative n is fine (clamps at 0) | [V] fields, call shape [V]; effect untested |
| score_set(v) | `score_add(clamp(v,0,100) - score_get)` (keeps HUD event consistent). Raw write to +0x60 + addScore(0,0,0) + dirty also works | [V]/[I] |
| goal_get | `goalOverride >= 0 ? goalOverride : 100` (mode 0); real level target `cfg+0x1c` is only used for mode 1, time-over and medal | [V] |
| goal_set(p) | **Do not patch cfg or the imm.** Add to modeHook: after `r = modeOriginal(world)`, `if(goalOverride>=0 && (r==0||r==1||r==2) && score >= goalOverride) return 5;` (mirrors catchRequested; runs every frame so no dirty flag needed). goal_set(0) = immediate win next frame; goal_set(-1) clears. Optional: raise score to goal before so rank is sane | [I], mechanism verified by 0x436bb0/0x439cd0 flow |
| level_win | preferred: `winRequested` flag in modeHook, `if(winRequested&&(mode==0||mode==1)){winRequested=false;return 5;}` right next to the catchRequested line. Pre-set score: `score_set(100)` for rank 4 (a win at score 0 gives no best-score/rank update; at 90..99 rank 4 too). Alternative: `((void(__thiscall*)(void*,bool))*(void**)(*(void***)world)[13])(world,true)` = finish(true), sets +0x60=90, mode 5 immediately and notifies (skips the update/modeHook path; fine from a tick hook, not from inside computeMode) | [V] hook path; finish call [V] code, untested |
| level_lose | `loseRequested` -> `return 4` in modeHook (fail path: "lose" animation, failed jingle), or finish(false) [vtable slot 13]. Return 3 is "caught" (existing level_catch) | [V] 4 semantics from capture-re.md |

Hook points: **0x436bb0 computeMode** (already `modeHook`, prologue helper-compatible, SEH 0x48BAF8) for goal_set / level_win / level_lose; **0x438070 addScore** (SEH 0x48BD78, `6a ff 68` form, helper-compatible) as an observer to emit a Lua `score_changed(points, bonus, total)` event and to veto/scale pranks (modify args before calling original); **0x437de0 notifyMode** (SEH 0x48BD20) to observe final result (won/lost, final +0x60). Do not hook 0x47bc90/0x438510 (no SEH prologue); no mod hooks any of 0x438070/0x438510/0x437de0 today (grep of mod\ shows only GameBuild.h table entries).
Event idea for Lua: `score_changed`, `level_won`/`level_lost` (from notifyMode with `field(world,0x80)`).

## 6. Open questions / caveats
- Meaning of mode 1 (set by the 16 routine run functions, e.g. 0x452008, 0x454eaa, 0x4619f5) and why its threshold is cfg+0x1c instead of 100. [unknown]
- cfg getter call convention is [I]; avoid calling it. `cfg+0x10` "match" alternate win (profile id equals) not explained.
- Who calls vtable slot 13 finish(bool) not found; arg3 `x` of addScore only goes to the HUD event.
- Medal/star names and what the shell does with cfg+0x0c are not traced (consumer = campaign/level-select GUI, probably in GFXEngine).
- Time-over with score >= cfg+0x1c wins (mode 5), below loses (4): relevant if goal_set should also override that branch (not done in the proposal).

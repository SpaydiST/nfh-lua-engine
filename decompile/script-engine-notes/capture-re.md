# Build 84 game.exe: how "the neighbor catches Woody" works

Static analysis only (capstone, `capture\rev.py`, `xr.py`, `scan.py`). Image base 0x400000. All addresses are Build 84 VAs.
CONFIRMED = I read the disassembly and it says so. HYPOTHESIS = inferred.
All functions below are MSVC `__thiscall` (ecx = this) with the `6a ff 68 <seh>` SEH prologue unless noted.

## 1. Call chain

World object (this = `world`): +4 level, +8 shell sink, +0xc GFX message sink, +0x30 actor list, +0x54 frame counter,
+0x58/+0x5c time elapsed / time limit, +0x60 progress, +0x80 mode, +0x84 (init 0x78), +0x8a/+0x8b flags.
(Build 84 = Build 78 offsets minus 4 after 0x38; `GameBuild::world(0x84)` = 0x80.)

Mode values at world+0x80 (CONFIRMED from computeMode / finish / reaction jump table):
0 running, 1 (see open questions), 2 (result of 1), **3 = caught**, 4 = failed/time over, 5 = won.

Per frame:

1. `0x43af30` World::tick (world vtable 0x4E0A78 slot 2, `ret 0`). CONFIRMED: increments [world+0x54], calls `0x472390`
   (script event pass, PetAlarm already hooks it), then `0x439cd0`, then `0x438a80` (time limit; every 12 ticks sends a timer message to [world+8]).
2. `0x439cd0` World::update (`ret 0`, ecx=world). CONFIRMED: loops the actor list [world+0x30] calling `0x444db0` (actor update);
   then, if the current mode is 0 or 1, calls `0x436bb0` to compute the new mode (call at 0x439d72). If it differs from [world+0x80]:
   `mov [ebp+0x80],ebx` (0x439ded) then `call 0x437de0`.
3. **`0x436bb0` computeMode** (`__thiscall(world)`, no stack args, `ret 0`, returns mode in eax). This is the catch decision. CONFIRMED:
   - looks up "woody" (global string 0x519628) and "neighbor" (0x5195ec) in the level ([world+4]) via `0x448bf0`.
   - Both must exist, and `byte [neighbor+0x78] == 0` (that byte is a "frozen" flag: `0x444db0` update and `0x448180` trigger return early when it is set; 0x440c10 toggles it).
   - Both actors' room (`actor+0x1c`, getter `0x444b00`) must be the same non-null room.
   - Neither actor may have bit 0x4 in `actor+0x14` (test `0x43c2b0(mask)`, setter `0x43c280(mask,on)`). Bit 4 is set at 0x473965 inside the Enter job (0x473830) and cleared at 0x473cd2 inside the Leave job (0x473ae0). HYPOTHESIS: "Woody is inside/hiding in an object".
   - If all hold it returns **3**. Otherwise, in order: goal reached (progress `world+0x60` >= level target `[cfg+0x1c]`, or the cfg+0x10 match) returns 5; time over (`world+0x5c != 0 && world+0x58 > world+0x5c`) returns 4 if progress < target else 5; mode==1 returns 2; else 0.
   - There is no distance, line-of-sight or "notice" test: being in the same room is the catch. The only side effect on the world is clearing byte +0x8a.
4. **`0x437de0` notifyMode** (`__thiscall(world)`, `ret 0`; prologue starts `64 a1 00 00 00 00`). CONFIRMED: builds a small event (vtable 0x4E09D4, byte +4 = mode==5) and sends it through [world+0xc] vtable slot 2. Also called by `0x438510` finish(won) (sets mode 5 and [+0x60]=0x5a, or mode 4) and by PetAlarm's anger code after it writes mode=3 itself.
   The event's accept (`0x435f30`) calls visitor slot 43 (+0xac). CONFIRMED receivers of slot 43:
   - `0x43de20`: sends GFX message "GameOverAnimMsg" with field "won" = event+4 (so a catch sends won=false to the graphics layer).
   - `0x440d40` (default level-script handler, `ret 4`, ecx=script, [script+0x14]=world): the reaction, see 5.
5. **`0x440d40` reaction handler.** CONFIRMED: looks up woody, neighbor (kept only if its flag 0x20 is set; 0x20 is set on the aggressor in level setup, 0x43a096), and "HAL" (0x519618). Calls `0x447730(HAL, world, 0, 0)` (interrupt), then for Woody and for the neighbor creates an EndJob with `0x4787d0(&out, 0)` and passes it to `0x447730(actor, world, job, prio)` (interrupt, which clears priority>=2 jobs and queues the job through `0x444d30`). Then calls world vtable slot +0x28, and by world mode plays a jingle through `0x438690`: mode 3 `music/jingle_caught.mp3`, modes 2 and 4 `jingle_failed.mp3`, mode 5 `jingle_success_normal.mp3` (jump table at 0x440fbc). It does not read the event argument; it reads the mode from the world.
6. **EndJob** (vtable 0x4E549C, slot 2 = run `0x478ca0`, `ret 8`, run(world, actor); factory `0x4787d0` is cdecl `(EndJob** out, int)`, allocates 0x14 bytes, byte +0xc and +0xd are phase flags). CONFIRMED structure of run: looks up woody and neighbor (the "caught neighbor" lookup return is 0x478d44; the second lookup site `0x440de0` is in the reaction handler). If `actor == neighbor` calls `0x478870` (when +0xd set or no Woody) or `0x4782c0`; otherwise (Woody's own EndJob) calls `0x478500` (if +0xd set) or `0x4782c0`.
   - `0x4782c0` (`ret 0xc`): marks +0xd, computes a position next to Woody clamped to the room and queues a move job (approach).
   - `0x478500` (`ret 0xc`): in mode 3 picks `rand(world,3)` (`0x435810`, with `[0x512d9c]`=3) as index into names kill1/kill2/kill3 (table 0x51B3D4) and queues the "use" job built by `0x477f60` through `0x444d30`; the return address of that queue call, **0x4786b6**, is exactly what `prepareCaptureAction` in SecondNeighbor tests (Build 78 0x46f906). Woody-side names fear1/fear3 (0x519620/0x5195cc) appear in `0x478870`.
   - `0x478870` (`ret 0xc`): first call (+0xc==0): by mode 3/4/5 queues the end animation (mode 4 = "lose", mode 5 = "triumph", mode 3 = fear1 or fear3 chosen by comparing two values). Second call: builds the **GameOver event** (vtable 0x4E54B4: byte +4 = won (mode==5), byte +5 = mode==4, +8 = progress, +0xc = clock, +0x10), posts it to the shell sink `[world+8]` (`0x42d7b0` gets it, vtable slot 2), and plays sound index 6 with `0x438550`.
7. GameOver event accept `0x478270` (`ret 4`, `bool __thiscall(event, visitor)`) calls visitor slot 63 (+0xfc). CONFIRMED by CustomLoading, which hooks it: "+4 is won; caught/time-over events leave it false". So a catch = GameOver event with +4 == 0 and +5 == 0. HYPOTHESIS: the shell/GUI then shows the GFXEngine `gameover` dialog (gui-re.md lists `gameover` in GFXEngine). I did not trace the class that implements slot 63, so the retry/life accounting is NOT traced.

## 2. Hook points (84 VA, prologue)

Hook helper accepts `[64 a1 00 00 00 00] 6a ff 68 <imm32>`.

| Purpose | VA | first 16 bytes | helper-compatible | notes |
|---|---|---|---|---|
| (a)+(b)+(c) best | `0x436bb0` computeMode | `6a ff 68 f8 ba 48 00 64 a1 00 00 00 00 50 64 89` | yes, prefix 0, SEH handler 0x48BAF8 | `unsigned __fastcall hook(void* world, void*)`. Call original (`__thiscall(world)`), get r. If r==3 you have the "catch about to happen" event (world mode still 0/1, nothing changed yet). Cancel: return `field(world,0x80)` (current mode, 0 or 1): update then sees no change and does nothing. Replace: return another mode (4 = fail path with "lose" animation and failed jingle; 5 = win, avoid). It is called every frame while mode is 0/1, so a cancelled catch re-fires every frame while both are in the same room (add your own debounce). Side effects of the original are minimal (clears byte +0x8a), safe to call. Does not catch the PetAlarm anger path, which writes mode=3 directly. |
| observe, also covers PetAlarm anger | `0x437de0` notifyMode | `64 a1 00 00 00 00 6a ff 68 20 bd 48 00 50 64 89` | yes, prefix 6, SEH 0x48BD20 | `void __fastcall hook(void* world, void*)`, `ret 0`. Mode already stored: when `field(world,0x80)==3` the catch is committed. To cancel here: set `field(world,0x80)=0` and return without calling the original (the caller does nothing else with the mode after the call). Caveat: computeMode will immediately re-detect it next frame, so combine with the first hook. To replace the reaction, call the original only after changing the mode, or skip it and run your own sequence. Also fires for 4 and 5. |
| replace the reaction only | `0x440d40` | `6a ff 68 00 cd 48 00 64 a1 00 00 00 00 50 64 89` | yes, SEH 0x48CD00 | `bool __fastcall hook(void* script, void*, void* event)`, `ret 4`, return al=1 as the original. Skipping it skips the jingle, the interrupts and the EndJobs, therefore no kill animation and no GameOver event: the level would hang in mode 3 unless the mod finishes it (e.g. queues EndJobs through `0x4787d0` + `0x447730`, or calls finish `0x438510`). Only the default script class vtables 0x4E07B8 and 0x4E1638 use this function at slot 43. |

Do not hook `0x478270` (GameOver accept): CustomLoading already does.
Other possible spots (all helper-compatible, none hooked by any mod): `0x4787d0` EndJob factory (observe each EndJob), `0x478500`/`0x478870` (EndJob steps), `0x43de20` (GFX GameOverAnimMsg). `0x438510` finish(won) has no SEH prologue (`8a 44 24 04 84 c0 74 19 ...`): not supported.

## 3. Fields that change on a catch (CONFIRMED unless noted)

- world+0x80: mode 0/1 -> 3 (set at 0x439ded). In 78 terms `world(0x84)`.
- no counter, score or "tries" field in world is changed by the catch itself; +0x60 progress is only set to 0x5a on a win (0x438522).
- EndJob objects: +0xc/+0xd phase bytes, queued onto Woody's and neighbor's job queue (`actor+0x18`, sentinel +8).
- GFX gets "GameOverAnimMsg won=0"; later GameOver event posted to [world+8].
- Actor: jobs of priority>=2 are interrupted (`0x447730`); the Woody/neighbor then play fear/kill actions through "use" jobs (kill1..3 chosen by `0x435810`).
- Lives/tries/score persistence: not found (open).

## 4. Overlap with existing mods (Build 84 VAs)

Hooked by SecondNeighbor: 0x439fe0, 0x444db0, 0x444d30, 0x447730, 0x447d90, 0x448bf0, 0x473830, 0x4772f0, 0x473ae0, 0x4792c0, 0x47ae70, plus the 16 routine run functions (0x470860, 0x46f650, 0x46d6a0, 0x46c530, 0x468c40, 0x454e50, 0x4659a0, 0x463670, 0x461940, 0x45f9c0, 0x451fb0, 0x4576b0, 0x45e770, 0x45caf0, 0x45acd0, 0x459b10).
Hooked by PetAlarm: 0x439cd0, 0x439600, 0x47a690, 0x472390, 0x448180 (+ script vtable patches).
OffsetFix: 0x449f80, 0x43ab40, 0x43ea50, 0x442f50, 0x442d60. CustomLoading: 0x406970, 0x408c50, 0x4066c0, 0x40f1c0, 0x40f2c0, 0x4063d0, **0x478270**. WASD uses vtable slots.
None of 0x436bb0, 0x437de0, 0x440d40, 0x4787d0, 0x478ca0, 0x478870, 0x478500, 0x4782c0, 0x43de20 is hooked, and none overlaps the first 13 bytes of a hooked function. Existing mods only observe the catch indirectly: SecondNeighbor's `lookupHook` (0x448bf0) rewrites "neighbor" lookups returning to 0x440de0 and 0x478d44 (84 of 78's 0x42b6a0 / 0x46ffb4) using PetAlarm's `captureNeighbor`; its `queueHook` (0x444d30) tests mode==3 (`world+0x80`) and the EndJob run function 0x478ca0 / use-job 0x4772f0 with return address 0x4786b6. A computeMode/notifyMode hook coexists with these and should run before them (it does, being earlier in the call chain).

## 5. Open questions

- Who implements visitor slot 63 for the GameOver event (shell/GUI), and where "retry/lives" is handled. Not traced.
- Meaning of mode 1 and mode 2 (computeMode returns 2 when mode was 1; 1 is set elsewhere).
- Exact semantics of actor flag 0x4 (assumed hiding in an object) and 0x20 (assumed "aggressor/can catch"), and of actor byte +0x78 (frozen/paused).
- Third argument (priority) passed to `0x447730` from `0x440d40` was not decoded exactly.
- Whether cancelling in computeMode leaves a neighbor already mid-approach animation (the stock path has no approach before mode 3, the approach starts after) - untested; nothing was run.
- Mid-function mode write (0x439ded) is not hookable; use computeMode.

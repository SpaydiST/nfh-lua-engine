# In-game GUI and main-menu message handling (Build 84)

Targets: `bin84\game.exe` (base 0x400000, VAs below) and `bin84\GFXEngine.dll` (base 0x10000000; "RVA" = VA - base).
Method: static only. Disassembly with capstone (`ingame-gui\common.py`), the decompile `recreation_b84\src\app\*.cpp` of game.exe, and `ghidra-gfx84\all-decompile.c`. The game was not run.
CONFIRMED = I read the disassembly at the address given. HYPOTHESIS = inferred.
Several decompile outputs of game.exe are wrong in details (for example the jump-table order of the App dispatcher); every claim here was rechecked in the raw bytes.

Calling convention notation: "this=ECX" is thiscall. "RET n" is the callee-popped byte count. cdecl = the caller pops.

---------------------------------------------------------------------------
## 0. Object model in game.exe (CONFIRMED)

| object | how found | fields used |
|---|---|---|
| **Window** W, a static global at **0x51c110** | static initialiser at 0x4a13c0 (`mov esi,0x51c110; call 0x411c90`). Vtable 0x4e6d44. Only the ctor and the atexit dtor reference it | **W+4 = ref<App>**, stored at 0x4122c3 (`mov [edi+4],eax`) in W::init 0x411e60 |
| **App** (0xa8 bytes, vtable 0x4e6e80 over base 0x4e6e78), factory 0x410a40 | called from 0x410210, called from 0x411e60 | +4 pending level name (ref String), +8 pending level int, **+0xc pending request code**, **+0x10 current state**, +0x14 stashed state, +0x18 LoadingScreen, +0x1c SFXEngine, +0x24/+0x20 video Context, +0x28 GameLoader, +0x2c GameOptions, +0x30 userdata, +0x34 FontMgr |
| **State base class** (vtable 0x4e8e58), ctor **0x404bc0** | creates the state's own GUIEngine | +4 ref<App>, **+8 ref<GUIEngine>** |
| **MenuState** (0x24 bytes, vtable 0x4e8e34 over 0x4e8e7c), ctor 0x401170, factory 0x401ca0 | calls createMainMenuGUI at 0x401421 | +8 GUIEngine, +0x10 InputQueue, +0x14 MsgQueue, **+0x18 ref<MainMenuGUI>** |
| **InGameState** (vtable 0x4e799c), ctors 0x4060e0 (with level name) and 0x4063d0 (without); factory 0x409cb0 (vtable 0x4e79c0, 0x60 bytes) | both call base ctor 0x404bc0, then 0x406970 | +8 GUIEngine, +0x24 GFXEngine, +0x30 level logic, **+0x34 ref<InGameGUI>**, +0x4c level name String, +0x51 "loading" flag, +0x54 "rebuild GUI" flag |
| **Menu target** (0xc bytes, vtable 0x4e8ca0) | created in MenuState::update 0x401610 via 0x401c10 | +4 ref<MenuState> (owner), +8 refcount |

The App pointer: `App = *(void**)(0x51c110 + 4)`, that is the dword at **0x51c114**. It is null until W::init runs (0x4122c3).
The W object is the only owner I found; nothing else in game.exe references 0x51c114 as a literal. The mod must therefore read it at run time.

---------------------------------------------------------------------------
## GOAL A: in-game GUI

### A1. Who creates and destroys GUIEngine, and when

Only ONE call site of `createGUIEngine` exists in game.exe: **0x404c85**, inside the state base ctor 0x404bc0. So **every state creates its own GUIEngine** and the engine lives exactly as long as its state. CONFIRMED.
- createGUIEngine is imported at 0x4dc038; callers of the IAT slot: only 0x404c85. Arguments come from App getters (+0x34 FontMgr, +0x24 FS, +0x20 Context). The result is stored at `state+8` (0x404c95..0x404cb0).
- **Menu**: MenuState ctor 0x401170 -> 0x404bc0 (call at 0x4011a7), then createMainMenuGUI (0x401421, cdecl, `add esp,0x1c`) stored at `MenuState+0x18` (0x40144d).
- **In-game**: InGameState ctors 0x4060e0 / 0x4063d0 -> 0x404bc0 (calls at 0x406114 and 0x406402), then 0x406970. Inside 0x406970:
  - it first calls `GUIEngine->vt[+0xc]` (clearDialogs 0x9c30) at 0x4069c5,
  - creates/refreshes the GFXEngine (createGFXEngine at 0x406a6f, stored at state+0x24),
  - calls **createInGameGUI at 0x406ecc** with the state's GUIEngine and stores the result in **state+0x34**.
- **Destruction**:
  - Level start request: App dispatcher 0x40ff90 case 4 -> **0x40f1c0** (by name) or 0x40f2c0 (by int). They call `setCursor(L"wait")` (vt+0x1c) on the old state's engine, then `oldState->vt[+0xc]` (0x40f228 for the stash), then replace `App+0x10` with the new state. For a MenuState vt[+0xc] is 0x401590 which jumps to **0x404d60**. That function calls `0x405cc0` (setCursor "wait"), releases state+4, **calls `GUIEngine->vt[+0xc]` (clearDialogs) and Releases state+8**. So the menu engine and all its dialogs die at the very start of a level load. This matches the crash seen. CONFIRMED.
  - InGameState shutdown is `vt[+0xc]` = **0x406900**: it calls 0x404d60 (same as above), then releases `+0x34` (InGameGUI) and `+0x28`.
  - **The in-game GUI is rebuilt during a level**: 0x408c50 (InGameState::update) checks `state+0x54`; if set it clears it and calls **0x406810**, which calls `setCursor`, then **0x406970 again**. That runs clearDialogs on the SAME GUIEngine and creates a NEW InGameGUI on it (the old +0x34 is released after the new one is stored). The flag is set by 0x406800 (called from 0x40fe80 and the "back to game" path). So a mod dialog on the in-game engine can be destroyed while the level continues. CONFIRMED (the flag path), the exact triggers are HYPOTHESIS (resolution change, returning from the pause menu).
- The in-game engine object itself is stable between `clearDialogs` calls (the same GUIEngine pointer at `state+8`). It is freed only when the state is destroyed. CONFIRMED.

### A2. Obtaining the live in-game GUIEngine

**Field**: `InGameGUI+0x28` is a `ref<GUIEngine>` (AddRef'd copy of the argument). CONFIRMED in the base ctor 0xec20 (`mov [esi+0x28],ebx` at 0x1000eca1 after `call [eax]` = AddRef, `ebx` = the createInGameGUI argument). Released in the base dtor 0xed10 (last release at the end).
Also `InGameGUI+0x68` is its refcount (ctor 0x10910 sets it to 0; AddRef 0x10b00, Release 0x10b40).
Also `InGameState+8` = GUIEngine and `InGameState+0x34` = InGameGUI (state found as `App+0x10` when its vtable word is 0x4e799c).

`createInGameGUI(out, engine)`: GFXEngine RVA **0x101e0**, **cdecl** (plain `ret`, game.exe call site 0x406ecc is followed by `add esp,8`), two stack args: `ref<InGameGUI>* out` (hidden return, returned in EAX) and `GUIEngine* engine`. It constructs (0x10910 -> base 0xec20) and then calls `InGameGUI->vt[+0x10]` (init, 0xf230) at 0x10246 before it returns.

InGameGUI vtable 0x100a3908 (CONFIRMED slots, bytes read):

| slot | RVA | purpose | RET |
|---|---|---|---|
| +0 / +4 | 0x10b00 / 0x10b40 | AddRef / Release (refcount at +0x68; Release -> 0x10bb0 -> dtor 0xed10) | 0 |
| **+8** | **0xf010** | **update(out ref<MsgList>*, a1, a2)**, called every frame | **0xc** |
| +0x10 | **0xf230** | init (loads menu*.xml, adds the in-game dialogs) | 0 |
| +0x1c | 0xf550 | called by the state when the mouse was consumed by the GUI | 8 |

#### Hook candidates

| # | function | RVA | first 16 bytes | supported prologue | convention |
|---|---|---|---|---|---|
| 1 | **InGameGUI::update** (vt+8) | **0xf010** | `6a ff 68 57 8e 05 10 64 a1 00 00 00 00 50 64 89` | YES (`6a ff 68` handler 0x10058e57) | thiscall, ECX = InGameGUI, 3 stack args, **RET 0xc**, returns `ref<MsgList>*` (EAX = out) |
| 2 | **InGameGUI::init** (vt+0x10) | **0xf230** | `6a ff 68 38 66 05 10 64 a1 00 00 00 00 50 64 89` | YES (handler 0x10056638) | thiscall, ECX = InGameGUI, no args, plain `ret` |
| 3 | **InGameGUI base dtor** | **0xed10** | `64 a1 00 00 00 00 6a ff 68 65 47 05 10 50 64 89` | YES with the 6-byte `64 a1` prefix (handler 0x10054765) | stdcall, one stack arg `this` (the Release thunk 0x10bb0 does `push eax; call`), RET 4 |
| 4 | **GUIEngine::clearDialogs** (vt+0xc) | **0x9c30** | `6a ff 68 48 3a 05 10 64 a1 00 00 00 00 50 64 89` | YES (handler 0x10053a48) | thiscall, ECX = GUIEngine, no args, plain `ret` |
| 5 | createInGameGUI export | 0x101e0 | `6a ff 68 af 8d 05 10 64 a1 00 00 00 00 50 64 89` | YES | cdecl `(out, engine)` |
| 6 | createGUIEngine export | 0xa440 | `6a ff 68 0f 88 05 10 64 a1 00 00 00 00 50 64 89` | YES | cdecl, 5 args (out + Context, FS, FontMgr, SFX) |

Notes:
- (1) is the right "learn the pointer" hook. `engine = *(void**)((BYTE*)this + 0x28)`. It fires every frame from InGameState::update (call sites 0x408e31 and 0x408f65; in both ECX = state+0x34 and the stack carries `out`, `state+0x18`, and a third value that is `NULL` in steady state and the LoadingScreen while loading). The hook must pass all three args through and return the original's EAX. A mod can detect a new/rebuilt GUI by comparing `this`.
- (2) fires once per (re)build, before `createInGameGUI` returns, so it is the point to add a mod dialog AFTER the original init (the original init adds its own dialogs; clearDialogs ran just before in 0x406970). Re-add the dialog on every call.
- (4) tells the mod "all dialogs on this engine are about to be destroyed" (called by 0x406970 on rebuild and by 0x404d60 on state shutdown, for menu and in-game engines alike). A mod must forget its dialog pointers (they die with the engine's list) and must NOT call removeDialog afterwards.
- (3) tells that the InGameGUI is gone (final release). The engine itself may already be gone via (4); use `InGameGUI+0x28` only before calling the original.
- game.exe teardown 0x406900 and update 0x408c50 do not start with `6a ff 68` (0x406900 starts `56 8b f1 e8`; 0x408c50 does start with `6a ff 68 da 6b 49 00` and could be used, fastcall/ECX = InGameState, plain `ret`; arg count 0). 0x408c50 is the best game.exe hook for per-frame access to the state (`this+8` = engine, `this+0x34` = InGameGUI) - it is supported by the helper (handler imm 0x00496bda). CONFIRMED prologue, thiscall by `mov edi,ecx` at 0x408c6c.
- Never hold the pointer across frames without comparing `this`/engine with the current `App+0x10` state (vtable word 0x4e799c, then `state+8`).

### A3. Can a generic Dialog be added to the in-game engine, and what does input do?

Yes. The in-game GUIEngine is the same class (vtable 0x100a41f0 slots, `addDialog` = vt+0x34, RVA 0x9d10; `removeDialog` = vt+0x38, 0x9da0; both RET 4, borrowed argument). CONFIRMED by `InGameGUI` using the same engine for its own `LoadDialogXml` pages (0xf230 loads the menu*.xml files). Dialog ctor 0x4e20, LoadDialogXml 0x4f60 and vtable 0xa3b8c work on any engine (they only use `engine->vt[+0x3c]` Context and the FS at +0x18). HYPOTHESIS that nothing in the in-game list assumes only its own dialogs; the in-game GUI does keep its own pages in the same list, so the list handles several dialogs.

Input routing (CONFIRMED in 0x407dc0 = InGameState vt+0x10, the mouse handler, and in 0x9fa0):
- 0x407dc0 (thiscall ECX = state, one stack arg `MouseEvent*` in ESI, RET 4) stores x/y at state+0x38/+0x3c, returns early if `state+0x51` (loading) is set, then **first calls `GUIEngine->vt[+0x14]` (GUIEngine::onMouse, 0x9fa0) with the event** (0x407e0c).
- **0x9fa0 returns AL = 1 if some dialog rectangle contained the cursor (or a message box is up), AL = 0 otherwise** (`mov al,1` at 0x1000a22c, `xor al,al` at 0x1000a25c). It dispatches `dialog->vt[+0x1c]` (onMouse) to the top-most dialog whose own rectangle contains the point.
- If AL != 0, the world is skipped: the state calls `InGameGUI->vt[+0x1c]` (0xf550), sets `state+0x40 = 1`, and the level logic gets a zeroed event (no click). If AL == 0, the level logic (state+0x30) sees the click.
- So a mod dialog is clicked like the stock in-game menus. It must have a non-zero `size` (or a background gfx) covering the hit area, because only the dialog rectangle counts. The button listener (dialog vt+0x20) receives (name, flags) from `Button::onMouse` unchanged.
- Keys: the state's key handler is vt+0x14 = 0x408340 (it is the game's shortcut handler; HYPOTHESIS that it also sends the key to GUIEngine::onKey vt+0x10 first, not verified).
- Drawing: `GUIEngine::render` (0x9e20) is called from the frame code through the GFXEngine; HYPOTHESIS, not traced.

---------------------------------------------------------------------------
## GOAL B: what game.exe does with main-menu messages

### B1. The message chain (CONFIRMED)

`MainMenuPage::onEvent` (GFX 0x19990) builds message objects and posts them to the list at `GUIEngine+0x34`. The list is returned by `MainMenuGUI::update` (vt+8, 0x1afb0, RET 8). **MenuState::update = state vt+0x1c = game.exe 0x401610** (thiscall, ECX = MenuState, plain `ret`, returns AL=1):
1. creates a Menu target (0x401c10: `operator new(0xc)`, ctor 0x401de0, vtable 0x4e8ca0, `+4` = ref to the MenuState, AddRef by `[state]->vt[0]`),
2. `createMsgList` (0x401671),
3. `MainMenuGUI(state+0x18)->vt[+8](out, state+0x10)` (0x401692),
4. loops `while(!queue->vt[+0x10]())` { `queue->vt[+0xc](out)`; `msg->vt[+8](target)` } (0x4016ed..0x401711).

Every message `execute(Target*)` (GFX, RET 4) does `target->vt[+K](msg)`, thiscall, `msg` as the only stack arg, callee pops 4 (the target methods end `ret 4`).

Message vtable (GFX) -> target slot -> game.exe function (the slot table is at 0x4e8ca0; CONFIRMED by the `ff 50 K` call at each message `execute`):

| message (vtable) | slot | game.exe function | what it does |
|---|---|---|---|
| startother / start (0x100a2f44; byte +4: 0 start, 1 startother) | +0x5c | **0x402100** (RET 4) | byte==0: `0x401990` = `MainMenuGUI->vt[+0x24]` (the new-game page); byte!=0: message box `mm_exitlevel` |
| options (0x100a2f78; byte +4 = whilegame) | +0x4c | **0x4024c0** (RET 4) -> **0x401840(owner, byte)** | opens options: builds a 0x30-byte options-edit object (vtable 0x4e8c94) from the real options, `MainMenuGUI->vt[+0x14]()` shows the options page, `state+0x10 ->vt[+8]` |
| credits (0x100a2ff8) | +0x50 | 0x402480 -> 0x401970 | `MainMenuGUI->vt[+0x1c]` (showCredits) |
| quit (0x100a2f2c; byte +4) | +0x48 | **0x401e50** (RET 4) | byte==0: **0x4017e0** (App request 7 = quit); else message box `reallyquit` |
| backtomain (0x100a2f38) | +0x44 | 0x402220 | message box `mm_exitlevel` |
| backtogame (0x100a2fb8) | +0x58 | **0x402320** | App request 5 (`0x40fe70`), see B2 |
| restart (0x100a2fec) | +0x54 | 0x402380 | message box `mm_restartlevel` |
| endscreen (0x100a2fac) | +0x40 | 0x402550 -> 0x401780 | end screen |
| **level chosen** (vtable 0x100a2464, built in GFX 0x1d620; `msg+4` = ref<level name>) | **+0x18** | **0x402bd0** | `0x4019a0` (`MainMenuGUI->vt[+0x28]()` then `0x401ac0` = `MainMenuGUI->vt[+0x10](0)`, plus title music) then **`0x4017f0(App, msg+4)` -> `0x40ff00` = App request 4 with the level** |
| (other level-page messages) | +0x14 (0x402b90), +0x1c (0x402b50), +0x10 (0x402c80), +0x0c (0x402c30) | page navigation (mm vt+0x28/0x20 etc.) | |
| options-page messages | +0x20..+0x3c | 0x402a50, 0x4029f0, 0x402960, 0x402790, 0x402670, 0x402590, 0x402890 | reset userdata, apply sound/cursor/timelimit/etc. to App+0x2c |

The new-game page (GFX listener 0x1f070): a click selects a level; a **double click (flag 0x2000)** or the page's "start" button (0x1d780) posts the +0x18 message when the level is playable (state not 0/1).

### B2. App request mechanism: how levels start (CONFIRMED)

The game does not start a level inside the click. It stores a **request code at App+0xc** and the main loop acts on it. App tick **0x410070** (called from the window loop 0x4124f0) calls the dispatcher **0x40ff90** first. 0x40ff90 is `usercall(EAX = App)`, no args, plain ret; jump table at 0x410048 (read from bytes):

| code (App+0xc) | action | set by |
|---|---|---|
| 1 | `0x40f490(0)` show main menu (mode 0/1/2) | `0x40fde0` (EAX=App; startup) |
| 2 | `0x40f490(1)` | 0x40fdf0 |
| 3 | `0x40f3c0` menu mode 4 | 0x40fdf0 |
| **4** | if `App+4 != 0`: **`0x40f1c0(App+4)`** (start level by name); else **`0x40f2c0(App+8)`** (start by int, used for the command-line level) | **`0x40ff00` (name) / `0x40ff60` (int)** |
| 5 | `0x40f600` (stash the current state in App+0x14, open the in-game menu state) | `0x40fe70`, 0x40fe80 |
| 6 | `0x40f740` (back to the stashed state) | 0x40fe60 (from 0x408340 shortcut handler, 0x40b340) |
| 7 | `0x40f7d0` (drop both states, `0x411ad0(0)`) = quit | `0x40ff80` (EAX=App) |

(The decompile swaps 5 and 6; the jump table above is authoritative. I could not identify the exact meaning of 5 vs 6 beyond these lines: HYPOTHESIS that 5 = open pause menu, 6 = resume.)

**Level start**: `0x40f1c0(String* level)` is `usercall(EDI = App)`, one stack arg (a pointer; the code pushes the pointer slot `[App+4]`), `ret 4`, SEH prologue `6a ff 68 c8 71 49 00 ...`. It stops music (`App+0x1c ->vt[+0x28](-1)`), shuts the old state (clearDialogs/release engine as in A1), calls `0x409560` (-> factory 0x409cb0 -> InGameState ctor 0x4060e0 with the level name stored at `state+0x4c`; then `0x409110` loads `generic\strings.xml`) and stores the new state at `App+0x10`.

The level argument is a refcounted `core::String`-style object (AddRef = vt[0], Release = vt[1]). Evidence: 0x40ff00 AddRef/Release it at `[esi+4]`; the name is compared with `L"tutorial_1"` in the level factory (0x439fe0, `wstring`-compare at +0x68). The GFX page builds it from the level button name (newgameleft.xml names: `tutorial_1..3`, `level_suntan`, `level_mail`, `level_art`, `level_DIY`, `level_barbecue`, `level_pie`, `level_fitness`, `level_hunter`, `level_laundry`, `level_pig`, `level_bath`, `level_piano`, `level_sofa`, `level_peep`; strings are also in game.exe at 0x4e4a92..0x4e4c24). That the payload is exactly this button-name String is HYPOTHESIS (strongly supported, not traced to the page's `+4` field).

### B3. Callable functions for the mod

`App = *(void**)0x51c114` (see section 0). All calls must be made on the game thread, from a hook that runs inside the frame (for example the MenuState/InGameGUI update hooks or the App tick), and never from inside the dispatcher.

**start_level(name)** (HYPOTHESIS for end-to-end, CONFIRMED for each step):
1. Make a String: game.exe `0x413f70(String** out, const wchar_t* text)`, **cdecl** (caller pops 8), prologue bytes `51 8b 4c 24 0c 66 83 39 00 c7 44 24 00 00 00 00` (no SEH prologue). On return `*out` holds the String pointer (refcount 1). (Alternatively GFX 0x31930, same pattern.)
2. Call **`0x40ff00`** with **ESI = App** and the String pointer as the one stack argument, `ret 4` (SEH prologue `64 a1 00 00 00 00 6a ff 68 68 60 49 00 50 64 89`, prefix form). It AddRefs the String, Releases the old `App+4`, sets `App+0xc = 4`, `App+8 = 0`. Equivalent and register-free: do the same writes by hand (`AddRef(str)` via `[str]->vt[0]`, `Release(App+4)`, `App+4 = str`, `App+8 = 0`, `App+0xc = 4`).
3. Release your own reference (`[str]->vt[1]`). The next App tick (0x410070 -> 0x40ff90) runs `0x40f1c0`.
It works from the main menu; from inside a level it replaces the in-game state (same code path, HYPOTHESIS that nothing else needs resetting). Do not call 0x40f1c0 directly from a hook (it destroys the calling state's GUI engine while the engine may be mid-dispatch).

**open_options()**: with the MenuState `S = *(void**)((BYTE*)App+0x10)` (check `*(void**)S == (void*)0x4e8e34`): call **`0x401840(S, 0)`**, stdcall RET 8 (`push whilegame_byte; push S; call`; prologue `6a ff 68 a8 55 49 00 64 a1 00 00 00 00 50 64 89`, `ret 8` at 0x401a5b). The second argument is the `whilegame` byte of the options message (0 from the main menu, 1 from the pause menu, HYPOTHESIS). Not an App request, so it runs immediately: call it from the menu's update. Alternatively call `MainMenuGUI(S+0x18)->vt[+0x14]` directly (shows the page without creating the options-edit object; the OK button then applies a missing object, so not recommended).
Prefer posting the same message the page would: that needs the GFX message class, not worth it.

**quit()**: eax = App, call `0x40ff80` (sets code 7) - game-thread, any time. CONFIRMED the store; effect of 7 (`0x40f7d0`: drops states, `0x411ad0(0)`) is HYPOTHESIS for a clean exit.

**credits()**: `MainMenuGUI(S+0x18)->vt[+0x1c]` (GFX 0x1aab0), HYPOTHESIS on args (the game calls it with no args: `0x401970` is `mov ecx,[eax+0x18]; mov edx,[ecx]; jmp [edx+0x1c]`... precisely `8b 48 18 8b 11 ff 62 1c`-style tail jump with EAX=owner).

**Back to game / pause**: `0x40fe70` (code 5, EAX=App) and `0x40fe60` (code 6, EAX=App). Prologue-less 8-byte leaves (`c7 40 0c 05 00 00 00 c3`), not hookable; call only.

### B4. Hook table (game.exe)

| VA | role | first 16 bytes | `6a ff 68` form | convention |
|---|---|---|---|---|
| 0x401610 | MenuState::update (every menu frame; drains message list) | `6a ff 68 20 5e 49 00 64 a1 00 00 00 00 50 64 89` | yes (handler 0x00495e20) | thiscall ECX = MenuState, no args, ret AL=1 |
| 0x408c50 | InGameState::update (every level frame) | `6a ff 68 da 6b 49 00 64 a1 00 00 00 00 50 64 89` | yes (0x00496bda) | thiscall ECX = state, no args |
| 0x407dc0 | InGameState::onMouse | `55 8b ec 6a ff 68 5b 6c 49 00 64 a1 ...` | no (starts with `push ebp; mov ebp,esp`) | thiscall, 1 arg MouseEvent*, RET 4 |
| 0x40f1c0 | start level by name | `6a ff 68 c8 71 49 00 64 a1 00 00 00 00 50 64 89` | yes | usercall EDI = App, 1 stack arg, RET 4 (needs a naked shim; hooking is not needed) |
| 0x40ff90 | App request dispatcher | `51 56 8b f0 8b 46 0c 48 83 f8 06 57 0f 87 98 00` | no | usercall EAX = App |
| 0x410070 | App tick | `6a ff 68 01 74 49 00 64 a1 00 00 00 00 50 64 89` | yes (0x00497401) | no register args seen (EDI = App set by the caller, usercall), plain ret returning the "needs redraw" byte |
| 0x404bc0 | state base ctor | `6a ff 68 be 67 49 00 64 a1 00 00 00 00 50 64 89` | yes | stdcall-like `(this, App*)`, RET 8 |

---------------------------------------------------------------------------
## Summary table of recommended points

| need | what | where | notes |
|---|---|---|---|
| learn the in-game engine each frame | hook InGameGUI::update | GFX RVA 0xf010 | thiscall RET 0xc; `engine = *(this+0x28)` |
| add the mod dialog after each in-game GUI build | hook InGameGUI::init, run original, then add | GFX RVA 0xf230 | thiscall, no args |
| know the engine's dialogs are dying | hook GUIEngine::clearDialogs | GFX RVA 0x9c30 | thiscall no args, covers rebuild and state shutdown |
| in-game GUI destroyed | hook base dtor | GFX RVA 0xed10 | stdcall(this) RET 4, `64 a1` prefix form |
| main-menu engine | `MainMenuGUI+0xc`, or `MenuState+8` | | menu engine dies in 0x40f1c0 -> 0x404d60 |
| start level | App request 4 via 0x40ff00 | game.exe 0x40ff00, App at `*(0x51c114)` | needs a String (0x413f70) |
| open options | `0x401840(MenuState, 0)` | game.exe | stdcall RET 8 |
| quit | `0x40ff80` EAX=App | game.exe | |
| per-frame menu/level pump | 0x401610 / 0x408c50 | game.exe | supported prologues |

## Open questions
1. Exact types: is the String made by game.exe 0x413f70 layout-identical to the GFX `core::String` that the page posts (begin +4, end +8)? The game compares them with its own helpers, so almost certainly yes, but I did not read 0x413bd0.
2. Whether the payload of the +0x18 message is the level-button name or a wrapper object around it (code in GFX 0x1d970/0x1c1c0). The level factory compares it to `L"tutorial_1"`, which favours the name.
3. Codes 5 and 6 meaning, and the semantics of `0x401840`'s second argument (whilegame flag) - not verified at runtime.
4. Whether a mod-added dialog on the in-game engine is drawn by the state (render call path not traced) and whether key events also go through GUIEngine::onKey first in 0x408340.
5. `App+0x10` identity during the pause menu: `0x40f600` stashes the in-game state at `App+0x14` and puts a MenuState (mode 3) at `App+0x10`; in that period the in-game GUI engine is NOT cleared (only the active state is), so `App+0x14` is where the in-game engine lives. HYPOTHESIS from the decompile, not rechecked in bytes.
6. 0x406970's calling convention (state in EBP/EDI by register); not needed for hooks.

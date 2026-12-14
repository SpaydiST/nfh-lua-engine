# GFXEngine.dll (Build 84) — reverse engineering of the GUI and menu code

Target: `C:\Users\belig\Documents\NFHTEST\bin84\GFXEngine.dll`, 913408 bytes, sha256 `D7365CA2FBA834A81648B225DC3C78C77AE0CF480204CCB857DD9626B8A7505F`.
Image base `0x10000000`. **All RVAs in this file are relative to that base** (RVA = VA − 0x10000000).
Sections: `.text` 0x1000..0x9ed3a, `.rdata` 0x9f000.., `.data` 0xb1000.. (raw offset equals RVA for .text/.rdata).

Method: a new Ghidra 12.1.4 headless project in `script-engine\ghidra-gfx84` (opened through the 8.3 path `C:\Users\belig\CODEX~1\CHATGP~1\...`, because Ghidra rejects path elements that start with "."). Full decompile of all 4361 functions → `ghidra-gfx84\all-decompile.c`. Symbols → `symbols.txt`. Strings with xrefs → `strings-xrefs.txt`. Vtable dumps → `vtables.txt`. The helper scripts are in `script-engine\scripts\` (`DumpAllGfx.java`, `Q.java` with the dis/dec/xref/vt/bytes query commands, `Rets.java`, `fn.py`, `annot.py`, `globals.py`, `prologue.py`, `match78.py`, `gh.cmd`, `q.sh`). Nothing was written outside `script-engine\`. The game was not run.

Labels: **CONFIRMED** means I saw it in the disassembly or decompile at the RVA given. **HYPOTHESIS** means it is inferred and not proven.

Important general facts:
- **No RTTI for the GUI classes.** Type descriptors exist only for exception classes (`gui::InvalidCreditsException`, `xml::sax::*Exception`, ...). The class names below are mine. They come from the exported signatures (`gui::GUIEngine`, `gui::MainMenuGUI`, `gui::InGameGUI`) and from behaviour. (CONFIRMED: `symbols.txt` has no `vftable` symbols for the gui classes.)
- **Every object is intrusively ref-counted** (`core::ref<T>`). Vtable slot 0 is AddRef and slot 1 is Release (Release frees when the count reaches 0). Objects are allocated with GFXEngine's own `operator_new` (RVA **0x47ef0**) and freed with its own CRT `_free`. (CONFIRMED in the factories, for example 0x7dd0, and in Release 0x10a40.)
- **Strings are `core::String`, a ref-counted UTF-16 string object.** It is passed as a 4-byte pointer. The XML tag and attribute names are global `core::String` objects built from UTF-16 literals in per-translation-unit static initialisers (pattern `push L"x"; push &global; call 0x31930; push dtor; call _atexit`). Each name has 25 copies (one per TU). The GUI parser TU uses the copies around `0x100cf3xx..0x100cf5xx`. The full map is in `ghidra-gfx84\tag-globals.json`. String compare: `0x30fa0(String a, String b)` and `0x31060(String, const wchar_t*)`. (CONFIRMED)
- `0x100482fd` = `_purecall` (it appears in the abstract base vtables). `0x1e50` = `ret 8` (a no-op slot). (CONFIRMED: bytes `c2 08 00`)

---

## 1. Dialog loading

### 1.1 Loader
**`0x4f60` LoadDialogXml(Dialog* dlg, const char* path)**, `__stdcall`, `RET 8` (the RET is in the tail at 0x100050b5). CONFIRMED.
- It creates an `xml::sax` parser (`0x322f0`) and a SAX handler `DialogXmlHandler` (factory `0x58c0`: 0x30 bytes, vtable `0x100a50f4`, base ctor `0x5aa0` with base vtable `0x100a4404`). The handler holds `ref<Dialog>` at +4.
- It opens `path` through the GameFileSystem (`FUN_10001e30()` → fs, `fs->vt[+0x14](out stream, path)`; the path is a narrow `char*` relative to the data root, for example `"dialogs\\mainmenu.xml"`), then calls `parser->vt[+0xc](handler)` and `parser->vt[+0x10](stream)`.
- An exception is caught by the catch funclet at 0x5057, which calls `0x2e750(path)` (HYPOTHESIS: an error log or report; the load then simply stops).
- Callers (CONFIRMED): 0x1a750 (MainMenuGUI::setState: splasher, mainmenu and options), 0x1a310 (mainmenuwhilegame), 0x1a1a0 (mmwhilegameright), 0x1aab0 (creditsdlg), 0x1ad40 (victory*_dlg), 0x1aea0 (endscreen), 0x1c510 (newgameleft/right), 0xa310 (message boxes), 0xde00 (gameover), 0x100b0 (tutorial), 0xf230 (InGameGUI: menu*.xml).
- The credits *text* (`dialogs\credits.xml`, `<credits speed>`, `<format>`, `<string>`, `<image file format>`, `<pause time>`) is **not** dialog XML. It has its own parser: `0x17c60` (attributes speed, format, name, image/file, font, color, align, indent, space, left/center/right, pause/time, string/text). Loading happens in `0x169c0` and `0x16810` (creditstext.xml). CONFIRMED by the string xrefs.

### 1.2 SAX handler (vtable `0x100a50f4`)
| slot | RVA | meaning |
|---|---|---|
| +0x00 | 0x5950 | AddRef |
| +0x04 | 0x5960 | Release |
| +0x18 | **0x5b20** | **startElement(String name, Attributes* attrs)**, thiscall, `RET 8` (CONFIRMED) |
| +0x1c | **0x79f0** | **endElement(String name)**, thiscall, `RET 4` (CONFIRMED) |

`attrs->vt[+0x14](out String*, String attrName)` returns the attribute value. A missing attribute gives a null String. (CONFIRMED from the call pattern.)
Handler state fields (CONFIRMED in 0x5b20 and 0x79f0): +4 the Dialog, +8 resizedialog element, +0xc current button/levelbutton, +0x10 slider, +0x14 frame, +0x18 text, +0x1c editcontrol, +0x20 listbox, +0x24 progressbar, +0x28 animation.

Parsing helpers: `0x31660` parses "x/y" into a point. `0x31790` parses "r/g/b". `0x31210` converts a string to an int. `0x31060` compares with a literal.

### 1.3 Tags and attributes understood by `0x5b20` (CONFIRMED; the order of the tests is the order in the code)
Line numbers refer to `gui-decompile\parser_10005b20.asm.txt`.

| tag | attributes read | effect / object |
|---|---|---|
| `dialog` | `gfx`, `size`, `offset` | `gfx` → background image loaded and stored at Dialog+0xc (via 0x5330); `size` → Dialog+0x18/+0x1c (0x50d0); `offset` → Dialog+0x10/+0x14 (0x50c0) |
| `resizedialog` | `offset` (read twice) | creates a resizable background element held at handler+8 (HYPOTHESIS: a 9-slice box) |
| `top`, `bottom`, `mid` | `gfx` | images for the resizedialog (0xd980 / 0xdae0 / 0xda30), then 0xd220 |
| `button` / `levelbutton` | `offset`, `name`, `size` | Button: factory **0x7dd0** (0x5c bytes, vtable `0x100a4348`, ctor 0x2c10). LevelButton: factory 0x7d40 (0x60 bytes, vtable `0x100a4484`, ctor 0xac10). The element is added to the dialog with `dlg->vt[+0xc]` |
| `frame` | `offset`, `name` | Frame: factory 0x29e0 (0x24 bytes, vtable `0x100a51d0`, ctor 0xc9a0). A static image holder |
| `animation` | `offset`, `name` | Animation: factory **0x7e60** (0x48 bytes, vtable `0x100a442c`, ctor 0x1340) |
| `sfx` (only inside a button) | `file`, `name` | `button->vt[+0x2c](name, file)` = addSfx (0x2dc0, RET 0xc) |
| `image` | inside button/levelbutton: `text`, `color`, `gfx`, `name`; inside slider: `gfx`, `name`; progressbar: `gfx`, `name`; frame: `gfx`; animation: `gfx` | button: `button->vt[+0x30](...)` = addStateImage (0x2f70, RET 0x18). `text` is a string-table key (looked up through the StringMgr with category `string`). `color` is "r/g/b" (default 255/255/255). slider: 0xc270(back/down...). progressbar: 0xbb40 (back/front/hover). frame: 0xca00 = setImage. animation: **0x1540 = appendFrame** |
| `text` | `offset`, `size`, `name`, `halign`, `valign`, `color`, `resize`, `multiline` | Text: factory 0x7ef0 (0x3c bytes, vtable `0x100a5228`, ctor 0xc6c0). `halign` center/right (default left), `valign` center/bottom (default top), `resize`=="true", `multiline`=="true" |
| `font` (inside text/button/editcontrol/...) | `name` | the font is looked up in the FontMgr (`GUIEngine->vt[+0x4c]`, i.e. getFontMgr) and assigned to the current element |
| `caption` (inside text) | `text` | string-table lookup → text caption (0xc7f0 / 0x8980) |
| `slider` | `offset`, `name`, `direction` (`vertical` → true) | Slider: factory 0x7f80 (0x60 bytes, vtable `0x100a4380`) |
| `range` | `min`, `max`, `steps` | applied to the slider (0xc480) or progressbar (0xbd40) |
| `editcontrol` | `offset`, `size`, `name`, `halign`, `valign`, `color` | factory 0x8010 (0x5c bytes, vtable `0x100a4458`) |
| `listbox` | `offset`, `size`, `name` | factory 0x80a0 (0x5c bytes, vtable `0x100a43ac`) |
| `progressbar` | `offset`, `name`, `direction`, `mouse` (=="true" → draggable slider-like) | factory 0x8150 (0x60 bytes, vtable `0x100a43d8`) |

- Not handled by the dialog parser: `checkbox`. In options.xml a "checkbox" is a `<button>` with `std/hover/down/hover_down/disabled` images and a `size` hitbox. CONFIRMED: there is no "checkbox" string in the binary.
- `sfx` outside a button, `image` outside a known container, and any unknown tag are silently ignored. CONFIRMED by the fall-through branches to 0x100079d5.

endElement `0x79f0` (CONFIRMED):
- On `</button>` it calls `0x3200(L"std")` on the current button (the default state image). On `</levelbutton>` it calls `0x3200(L"playable_std")`.
- On `</text>`, `</slider>`, `</editcontrol>`, `</listbox>`, `</progressbar>`, `</frame>` and `</animation>` it clears the corresponding handler slot.
- On `</top>`, `</mid>` and `</bottom>` it calls 0xd220(0). On `</resizedialog>` it calls 0xd790.

### 1.4 In-memory objects
**Element base** (ctor `0x9140(this, String name, Point* pos)`, base vtable `0x100a42f0`). CONFIRMED:
- +0x00 vtable
- +0x04 `ref<String>` name
- +0x08 x, +0x0c y (the XML `offset`, relative to the parent dialog)
- +0x14 `visible` (byte, default 1; setVisible = slot +0x28 0x91d0; the dialog skips tick/draw/mouse when it is 0)
- +0x15 blink phase (default 1; draw only when it is 1)
- +0x16 blink enabled
- +0x18 last blink time. 0x92a0 toggles +0x15 every 167 ms (0xa7) when blinking is enabled.

Element vtable, 11 slots. CONFIRMED by the Text vtable `0x100a5228`, which has exactly 11 slots before the next table:
| slot | off | base impl | meaning |
|---|---|---|---|
| 0 | +0x00 | — | AddRef |
| 1 | +0x04 | — | Release |
| 2 | +0x08 | 0x92a0 | tick(uint timeMs, Dialog* parent) (RET 8) |
| 3 | +0x0c | pure | draw(Context* ctx, Point* parentPos) (RET 8) |
| 4 | +0x10 | 0x1e50 nop | onKey(evt, parent) (HYPOTHESIS: by analogy) |
| 5 | +0x14 | 0x1e50 nop | onMouse(MouseEvent* evt, Dialog* parent) (RET 8) |
| 6 | +0x18 | pure | getSize(Point* out) |
| 7 | +0x1c | 0x35010 | getName(out ref<String>) (returns +4) |
| 8 | +0x20 | 0x9210 | getPos(Point* out) (+8/+0xc) |
| 9 | +0x24 | 0x9230 | setPos(Point*) |
| 10 | +0x28 | 0x91d0 | setVisible(bool) |

**Button** (0x5c bytes, vtable `0x100a4348`, **14 slots**; the slider vtable starts at +0x38) — CONFIRMED:
- Fields:
  - +0x10 font
  - +0x1c..+0x24 `map<String, {img, textSprite}>` of state images (head at +0x20)
  - +0x28..+0x30 `map<String, sfxId>` (head at +0x2c)
  - +0x34 current image, +0x38 current text sprite
  - +0x3c left pressed, +0x3d right pressed, +0x3e "checked" latch, +0x3f hovered, +0x40 disabled
  - **+0x44/+0x48 explicit size** (from the XML `size`)
  - +0x4c auto-repeat timer, +0x50 last click time (double-click), +0x54 hover start time
- Overrides:
  - +0x08 tick = 0x34c0
  - +0x0c draw = **0x3300**
  - +0x14 onMouse = **0x3580**
  - +0x18 getSize = **0x33b0**
  - +0x28 setVisible = 0x3400 (also clears hover and checked)
  - +0x2c addSfx = 0x2dc0
  - +0x30 addStateImage = 0x2f70
  - +0x34 updateStateImage = 0x3430
- State-image selection 0x3430 (CONFIRMED): `disabled` if +0x40; `down` if pressed; `hover_down`/`down` if checked (+0x3e) depending on hover; otherwise `hover`/`std`. `0x3200(String state)` looks up the map and sets +0x34/+0x38. If the state is missing, the image stays unchanged.
- Duplicate `<image name="std">` entries in mainmenu.xml: the map is keyed by name. HYPOTHESIS: the later one wins or is ignored (not verified).

**Animation** (0x48 bytes, vtable `0x100a442c`, about 11 slots) — see section 5.
**Frame** (0x24 bytes, vtable `0x100a51d0`, 11 slots): +0x1c image. draw = 0xcab0.
**Dialog** (base ctor **`0x4e20(Dialog* this, GUIEngine* eng)`**, stdcall `RET 8`, abstract vtable `0x100a511c`) — CONFIRMED:
- +0x04 Context (from `eng->vt[+0x3c]`), +0x08 `ref<GUIEngine>`
- +0x0c background image
- +0x10/+0x14 position (`offset`), +0x18/+0x1c size (`size`)
- +0x20/+0x24 `std::list<ref<Element>>` children (head pointer at +0x24)
- +0x2c refcount (in the concrete 0x30-byte pages)
- Find a child by name: **`0x5170(Dialog*, out ref<Element>*, String name)`**, stdcall `RET 0xc` (it iterates the children and compares `vt[+0x1c]` getName).

Dialog vtable, 10 slots (generic in-game dialog `0x100a3b8c`; main-menu page `0x100a2af4`) — CONFIRMED:
| slot | off | generic impl | meaning |
|---|---|---|---|
| 0 | +0x00 | 0x5950 | AddRef (++ +0x2c) |
| 1 | +0x04 | 0x10a40 | Release (--; at 0 calls dtor 0x1ba70 and then `_free`) |
| 2 | +0x08 | **0x5440** | render() (RET 0): draws the background at +0x10, gets the time via `eng->vt[+0x60]`, then for each visible child calls `child->tick(time, this)` and `child->draw(ctx, &this->pos)` |
| 3 | +0x0c | 0x50e0 | addElement(ref<Element>) (RET 4) |
| 4 | +0x10 | 0x5240 | removeElement(String name) (RET 4) |
| 5 | +0x14 | 0x54d0 | getSize(Point* out) |
| 6 | +0x18 | 0x5540 | onKey(KeyEvent* e) → bool. The main-menu page uses 0x19fc0: ESC (`type==1 && key==0x1b`) posts the "quit" message |
| 7 | +0x1c | **0x5690** | onMouse(MouseEvent* e) (RET 4): forwards to every visible child's `vt[+0x14]` and hit-tests the children (see section 4) |
| 8 | +0x20 | 0x1e50 (nop) | **onEvent(String name, uint flags)** — the button listener (RET 8) |
| 9 | +0x24 | 0x4ef0 | destroy/detach (drops +4, +8, +0xc and the children) |

---

## 2. Button clicks → actions

The chain, CONFIRMED by the asm in `gui-decompile\button_mouse_tick.asm.txt`:
1. game.exe → MainMenuGUI::update (vt+0x08, **0x1afb0**, RET 8). It pops the input events from the queue argument (`q->vt[+0x10]` isEmpty, `q->vt[+0xc]` pop) and calls `event->vt[+8](...)`. HYPOTHESIS: this is a visitor that ends in `GUIEngine::onMouse` and `onKey`.
2. **GUIEngine::onMouse 0x9fa0** (vt+0x14, RET 4). If a message box is up (+4), it gets the event. Otherwise it walks the dialog list from back (topmost) to front and picks the **first dialog whose own rectangle (pos +0x10, size from `vt[+0x14]`) contains the mouse** (helper 0x5500). If the captured dialog changed, the old one receives a mouse event with the position zeroed. The chosen dialog is stored at +0x1c and gets `dlg->vt[+0x1c]` (onMouse).
3. **Dialog::onMouse 0x5690**. It calls every visible child's `child->vt[+0x14](evt, dialog)`.
4. **Button::onMouse 0x3580(MouseEvent* evt, Dialog* parent)**, thiscall `RET 8`:
   - It does the hit test (section 4), updates the hover/pressed flags and builds a flags word.
   - It plays the matching sfx (`down`, the second literal at `0x100a5198`, or `hover`) through `SFXEngine` (`parent ctx->vt[+0x50]`...`+0x2c`).
   - It then calls **`parent->vt[+0x20](String this->name, uint flags)`** at 0x100038aa.

   MouseEvent layout: +4 current button bits (1 = left, 2 = right), +6 changed bits, +8 x, +0xc y.

   Flag bits (CONFIRMED):

   | flag | meaning |
   |---|---|
   | 0x1 | mouse entered |
   | 0x2 | mouse left |
   | **0x4** | **left click** (released inside after a press inside) |
   | 0x8 | right click |
   | 0x80 | left down inside |
   | 0x200 | left up inside |
   | 0x100 | right down |
   | 0x400 | right up |
   | **0x2000** | **double click: replaces 0x4** when the second click comes within `GetDoubleClickTime()` |
   | 0x800 | auto-repeat while held (first after 300 ms, then every 83 ms, from tick 0x34c0) |
   | 0x4000 | hovered for more than 1000 ms (tooltip, from tick 0x34c0) |

   The tick 0x34c0 sends 0x800/0x4000 through the same `parent->vt[+0x20]`.
5. **The page's onEvent** (Dialog slot +0x20). For the main menu (and the whilegame right page), this is **0x19990 MainMenuPage::onEvent(String name, uint flags)**, thiscall `RET 8`:
   - It returns unless `flags & 4`. Note: a fast second click (0x2000) is therefore ignored by the original code.
   - It compares the name with the literals `start`, `startother`, `backtogame`, `restart`, `credits`, `options`, `optionswhilegame`, `quit`, `backtomain`, `endscreen`.
   - For each match it creates a small **message object** and posts it: `this->eng(+8)->vt[+0x48]()` returns the GUIEngine message list (+0x34), and `list->vt[+8](msg)` posts.

   Message vtables (CONFIRMED). Slot +8 is `execute(Target* t)`, which calls one target-interface slot:

   | msg | vtable | target slot called |
   |---|---|---|
   | start | 0x100a2f44 (byte +4: 0 = start, 1 = startother) | +0x5c |
   | backtogame | 0x100a2fb8 | +0x58 |
   | restart | 0x100a2fec | — |
   | credits | 0x100a2ff8 | — |
   | options | 0x100a2f78 (byte +4: whilegame flag) | +0x4c |
   | quit | 0x100a2f2c | +0x48 |
   | backtomain | 0x100a2f38 | +0x44 |
   | endscreen | 0x100a2fac | — |

   The message list is handed back to game.exe by MainMenuGUI::update (0x1afb0 returns a `ref<MsgList>`; `createMsgList` is imported). **What "start"/"options"/"quit" finally do is decided in game.exe** (the target interface whose slots are +0x44..+0x5c). That is HYPOTHESIS: I did not trace it in `recreation_b84`. MainMenuGUI only switches pages when the host calls back into it (for example `setState`, slot +0x10, or the slots that create the credits/victory/endscreen pages).
   - Other listeners: options page **0x1f9c0** (ok, cancel, soundquality1, coloredcursors, autoscroll, timelimit, mute_music, mute_master, reset_userdata, mastervolume, musicvolume); endscreen 0x19100; the in-game left menu **0x147d0** (any click → message vtable 0x100a33a8 carrying L"neighbor"); the in-game big menu 0x144c0 and 0x15d40.
6. Ownership (CONFIRMED by the asm at both ends):
   - Button pushes `this->name` with no AddRef (0x1000389b).
   - 0x19990 never releases `param_1`. So the name is a **borrowed** `in<String>`, and a hook must **not** release it.

**Recommended click hook:** you do not need a hook. Give your own dialog a vtable whose slot +0x20 is your handler: `void __fastcall OnEvent(Dialog* self, void* edx, core::String* name, uint32_t flags)`, which acts as a thiscall with `RET 8`. If you want to observe or extend the *existing* main menu instead, hook **0x19990**. Its prologue `6a ff 68 [18 44 05 10] 64 a1 00 00 00 00 50 64 89` has relocated bytes 3–6. A safe stolen length is 7 bytes (`push -1; push imm32`); relocate the imm32.

---

## 3. Page lifecycle

**GUIEngine** (0x4c bytes; ctor 0xa850 → base 0x92d0; vtable `0x100a41f0`, 25 slots). Fields: +4 modal message box, +8/+0xc `std::list<ref<Dialog>>` (back = topmost), +0x10 count, +0x14 Context, +0x18 FileSystem, +0x1c mouse-captured dialog, +0x24/+0x28 cursor map, +0x30 current cursor name, +0x34 message list, +0x38 overlay sprite, +0x3c FontMgr, +0x40 SFXEngine, +0x44 last time, +0x48 refcount. Section 7 lists the slots.

- **Create**: allocate a Dialog subclass (pages are 0x30 bytes: base ctor 0x4e20(this, eng), then set your own vtable and `+0x2c = 0`, then AddRef). Then call `0x4f60(dlg, "dialogs\\x.xml")`.
- **Show / stack**: `eng->vt[+0x34]` **addDialog(Dialog*)** = 0x9d10, RET 4. It appends to the list, so the new dialog is the topmost one: it gets keyboard focus (0x9ed0 sends keys to the *last* dialog) and is drawn last (0x9e20 renders in list order). The argument is borrowed (the caller 0x1a7eb does no AddRef; the callee takes its own reference). CONFIRMED.
- **Hide / destroy**: `eng->vt[+0x38]` **removeDialog(Dialog*)** = 0x9da0, RET 4 (borrowed), then `dlg->vt[+0x24]` destroy, then Release. This exact sequence is in 0x1a750 case 1 (0x1001a817..1001a82b). CONFIRMED.
- **Modal message box**: `eng->vt[+0x54](out ref, int type 0=ok, 1=yesno, 2=tutorial, ...)` = 0xa310. There is one at a time (+4). It captures all input.
- **MainMenuGUI switching**: MainMenuGUI vtable `0x100a2df8`, object 0x34 bytes. +0xc GUIEngine, +0x10 main page, +0x14 options page, +0x20 splash page. **setState(int) = slot +0x10 = 0x1a750**:
  - 0 = splash: page 0x1b3d0 + `splasher.xml`
  - 1 = main menu: remove and destroy the splash, then page 0x1b460 + `mainmenu.xml` + version text 0x19720
  - 2/4 = main menu
  - 3 = while-game: page 0x1b4f0 + mainmenuwhilegame / mmwhilegameright via 0x1a310

  After that, the options page (0x1b5a0 + options.xml) is created once and kept at +0x14 (shown on demand). Credits = slot +0x1c, 0x1aab0 (creditsdlg.xml + credits scroller). Victory = slot +0x2c, 0x1ad40. Endscreen = slot +0x38, 0x1aea0. CONFIRMED that these functions load those XMLs. Which slot the host calls for "options" is HYPOTHESIS (game.exe side).
- **Least invasive way for a mod** (HYPOTHESIS, but built only from the confirmed primitives above):
  - (a) Get the `GUIEngine*`: it is the first argument of the exported factory `createInGameGUI`/`createMainMenuGUI`, `MainMenuGUI+0xc`, or `MainMenuGUI->vt[+0xc]` (0x1a720 getGUIEngine). Allocate 0x30 bytes **with GFXEngine's operator_new (0x47ef0)**, or override Release (slot +4) so that your own allocator frees it. Call 0x4e20(dlg, eng), install a copy of vtable `0x100a3b8c` with slot +0x20 replaced, set +0x2c = 0, AddRef, call 0x4f60(dlg, "dialogs\\mymenu.xml"), then call `eng->vt[+0x34](dlg)`.
  - (b) Clicks arrive in your slot +0x20 with (name, flags). Test `flags & (4|0x2000)`. Use 0x5170 to find elements by name (for example to setVisible, `vt[+0x28]`, or setPos, `vt[+0x24]`).
  - (c) Close: `eng->vt[+0x38](dlg)`, then `dlg->vt[+0x24]()`, then Release. The previous page is still in the list underneath, so it is "returned to" automatically.
  - **Caveat**: input goes only to the topmost dialog *whose rectangle contains the mouse*. A full-screen modal page needs `size` (or a background gfx) covering 1280x... Otherwise the clicks fall through to the page underneath. CONFIRMED in 0x9fa0.

---

## 4. Rendering and hit-testing

- **Draw**: `GUIEngine::render(time)` 0x9e20 (slot +8) → each `Dialog::render` 0x5440 → each visible child `draw(ctx, &dialog->pos)`.
  - **Button::draw 0x3300** (thiscall, RET 8): if +0x15, it draws the image (+0x34) at **(x + parent.x, y + parent.y)** through 0xab00, and the text sprite (+0x38) at the same point through 0x2d470.
  - 0xab00 (RET 8; `ctx->vt[+0x38](pos)`, then `img->vt[+0xc]`) is the generic "blit image at point" used by Button, Frame (0xcab0), Animation (0x1470), the slider (0xbef0) and the dialog background. CONFIRMED.
  - The image is drawn at its natural size. The rect is `offset + parent offset` with the image width/height. There is no scaling.
- **Hit test, Button 0x3580**: `p = parent->pos (0x54f0)`; `r.x = this.x + p.x`, `r.y = this.y + p.y`; `size = this->vt[+0x18]()` (= **0x33b0**: returns `+0x44/+0x48` when non-zero, otherwise the current image's size via 0xac00). Inside means `r.x <= mx <= r.x+w && r.y <= my <= r.y+h` (inclusive). CONFIRMED by the asm at 0x100035c4..0x10003606.
- The Dialog level 0x5690 does the same test on each child (`vt[+0x18]` size, `vt[+0x20]` pos), only to decide whether any child was hit. GUIEngine 0x9fa0 tests the dialog rectangles.
- **Separating the drawn graphic from the hitbox**:
  - **The size is already separable in data.** `size="w/h"` on a `<button>` sets the hit size independently of the image (options.xml uses it for checkbox + label).
  - **The offset is not separable in data.** Draw and hit test both use +8/+0xc.
  - Option A (no hook, CONFIRMED mechanics): use a `<button>` with *no images* plus `offset` and `size` as the invisible hitbox, and a `<frame>` or `<animation>` at another `offset` as the graphic. Swap the frame image on flags 0x1/0x2/0x80 in your onEvent (Frame setImage 0xca00, or setVisible).
  - Option B (one hook): hook **Button::draw 0x3300**. Look up a per-button draw offset (keyed by the Button* or its name). Temporarily add it to `this+8/+0xc`, or call the original with a shifted `Point*` (param 2). The hit test (0x3580/0x33b0) is unchanged.
  - Option C: hook 0x33b0 (getSize) or 0x3580 to change the hit rect instead. 0x33b0 is a tiny leaf: `8b c1 8b 48 44 ...` (it uses EAX=this, mov eax,ecx). Hooking it is safe with a 5-byte stolen `mov eax,ecx; mov ecx,[eax+44]`.
  - Note: Option B and Option C each need a single hook. The hitbox must stay inside the parent dialog's rectangle (see section 3).

---

## 5. Animations in dialogs

- **`<animation name offset>` with `<image gfx>` children** is a GUI-only flip-book. It is completely separate from `generic\anims.xml` (that format is parsed in Loader.dll/game.exe; none of its vocabulary is used by this parser). CONFIRMED.
- Object (ctor 0x1340): +0x1c..+0x24 `map<String gfx, image>` cache (identical gfx are loaded once), **+0x2c..+0x34 `vector<image*>` frames**, **+0x38 current index** (-1 = none), **+0x3c frame period = 0x53 = 83 ms (hard-coded)**, +0x40 last-advance time.
- appendFrame **0x1540** (RET 0x10) pushes a frame and sets the index to 0 on the first frame. CONFIRMED.
- tick **0x16c0** (`mov eax,[ecx+3c]; add eax,[ecx+40]; ... RET 8`): when `now > last + 83`, it advances and **always loops** to 0. CONFIRMED.
- draw **0x1470**: draws frames[idx] at offset + parent (only if visible and in the blink phase). getSize 0x1500 = the current frame's size.
- **No XML attributes for timing, loop, play/stop or per-frame duration.** The only way to slow a frame down is to repeat `<image>` entries, which is exactly what mainmenu.xml and splasher.xml do (frames repeated 3–28 times). CONFIRMED: the parser reads only `offset`/`name` on `<animation>` and `gfx` on its `<image>`.
- The animation is ticked by `Dialog::render` with `GUIEngine::getTime` (`vt[+0x60]`, the time passed to `GUIEngine::render`). A mod can change the speed per instance by writing `+0x3c` after loading (CONFIRMED field; the effect is HYPOTHESIS), or set `+0x38` to pick a frame manually.
- splasher.xml has `<animation>` elements **outside** `<dialog>` (several top-level elements). Whether the SAX parser tolerates that or stops with ImproperNesting/InvalidDocument is an **open question**. Only the frame `image` at 9990/... (offscreen) is inside the dialog.

## 6. Mouse cursors

- GUIEngine owns a named cursor registry (CONFIRMED):
  - registerCursor(String name, int id) = slot +0x28, 0x9910 (`map[+0x24][name] = id`; calls `ctx->vt[+0x50](id)`). The wide-string overload is slot +0x24, 0x99a0.
  - unregister = +0x30, 0x9a20 (`ctx->vt[+0x58]`). Overload +0x2c.
  - **setCursor(String) = slot +0x20, 0x97b0** (looks the name up, stores +0x30, calls **`ctx->vt[+0x44](id)`**). The wide-string overload is +0x1c, 0x98a0.
  - getCursorName = +0x18, 0x9b70.
- The `cursor/*.tga` file names are in **game.exe**, not in GFXEngine. So the host registers and selects cursors (HYPOTHESIS: it draws them through `video::Context` as sprites).
- GFXEngine's Win32 cursor code at 0x34e5c..0x34f54 (`LoadImageA` of a resource → `SetCursor` + `SetClassLongA(GCL_HCURSOR)`; `ShowCursor` refcount; `SetCursorPos`) belongs to the video context. I did not verify that it is `ctx->vt[+0x44]` (open question).
- The GUI widgets never change the cursor on hover. CONFIRMED: there is no cursor call in Button/Dialog.

## 7. Exported interfaces and vtables

**GUIEngine** `0x100a41f0` (created by `createGUIEngine` 0xa440 → 0xa570 → ctor 0xa850). CONFIRMED by the decompile of each slot:
| off | RVA | purpose |
|---|---|---|
| +0x00 | 0xa640 | AddRef (+0x48) |
| +0x04 | 0xa650 | Release |
| +0x08 | 0x9e20 | render(uint time) |
| +0x0c | 0x9c30 | clearDialogs (destroys the box and all dialogs) |
| +0x10 | 0x9ed0 | onKey(evt,...) → bool (box, else topmost dialog) |
| +0x14 | 0x9fa0 | onMouse(MouseEvent*) |
| +0x18 | 0x9b70 | getCursorName |
| +0x1c | 0x98a0 | setCursor(const wchar_t*) |
| +0x20 | 0x97b0 | setCursor(String) |
| +0x24 | 0x99a0 | registerCursor(const wchar_t*, id) |
| +0x28 | 0x9910 | registerCursor(String, id) |
| +0x2c | 0x9b00 | unregisterCursor(const wchar_t*) |
| +0x30 | 0x9a20 | unregisterCursor(String) |
| +0x34 | 0x9d10 | addDialog(Dialog*) |
| +0x38 | 0x9da0 | removeDialog(Dialog*) |
| +0x3c | 0x9ba0 | getContext (+0x14) |
| +0x40 | 0x9bd0 | getFileSystem (+0x18) |
| +0x44 | 0x9c00 | get +0x20 (list created via 0x30a00, HYPOTHESIS: the string/locale manager) |
| +0x48 | 0x9780 | getMessageList (+0x34) |
| +0x4c | 0x9720 | getFontMgr (+0x3c) |
| +0x50 | 0x9750 | getSFXEngine (+0x40) |
| +0x54 | 0xa310 | showMessageBox(out, type, ...) RET 0xc |
| +0x58 | 0xa280 | showMessageBox wrapper → bool (RET 0xc) |
| +0x5c | 0x9e80 | set the overlay sprite (+0x38) contents (HYPOTHESIS) |
| +0x60 | 0xa430 | getTime (+0x44) |

**MainMenuGUI** `0x100a2df8`, 18 slots (from `createMainMenuGUI` 0x1b170 → 0x1b870, ctor 0x1a550; abstract base `0x100a2b48`):
- +0 AddRef 0x1a4b0, +4 Release 0x1ba00
- +8 **update(?, InputQueue*) → ref<MsgList>** 0x1afb0
- +0xc getGUIEngine 0x1a720
- +0x10 **setState(int)** 0x1a750
- +0x14 0x1aa50, +0x18 0x1aa80
- +0x1c showCredits 0x1aab0
- +0x20 0x1ab70, +0x24 0x1ac00, +0x28 0x1ad00
- +0x2c showVictory 0x1ad40 (gold/silver/bronze)
- +0x30 0x1ae60, +0x34 0x1abc0
- +0x38 showEndscreen 0x1aea0
- +0x3c 0x1af70, +0x40 0x9ba0, +0x44 0xeec0

The unnamed slots are HYPOTHESIS/unknown. createMainMenuGUI calls `vt[+0x10](state)` right after construction (CONFIRMED at 0x1b170).

**InGameGUI** `0x100a3908` (from `createInGameGUI` 0x101e0 → 0x10910, 0x6c bytes, base 0xec20; the vtable has ≥22 meaningful slots before the secondary tables):
- +0 0x10b00, +4 0x10b40
- +8 0xf010 (RET 0xc, update; HYPOTHESIS)
- +0x10 **init = 0xf230** (loads menucentertop, menuleft, menu_bubble, menuleft_bar, menuright and menu.xml, and adds the pages). createInGameGUI calls `vt[+0x10]` (CONFIRMED)
- +0x14..+0x50 setters for the in-game HUD (unverified)

**Element / Button / Dialog**: see section 1.4.

## 8. Build 78 (`bin\GFXEngine.dll`)

- 946176 bytes, sha256 `BB4B31BA...`. `.text` is 0xa301a bytes (Build 84: 0x9dd3a), so it is a **different build**: the code is larger and the RVAs are shifted by a non-constant amount.
- The first 16 bytes are **never** byte-identical, because the SEH handler `push imm32` differs. The exceptions are leaf functions, for example 0x16c0, which is identical at the same RVA.
- With relocation/absolute-address masking (`scripts\match78.py`), the B84 → B78 matches are:

| B84 | B78 | B84 | B78 |
|---|---|---|---|
| 0x4f60 | 0x5240 | 0x9fa0 | 0xa350 |
| 0x79f0 | 0x7d80 | 0x9e20 | 0xa1d0 |
| 0x3580 | 0x3900 | 0x97b0 | 0x9b90 |
| 0x3300 | 0x3680 | 0x9910 | 0x9cf0 |
| 0x33b0 | 0x3730 | 0x9140 | 0x94f0 |
| 0x34c0 | 0x3840 | 0x16c0 | 0x16c0 |
| 0x3430 | 0x37b0 | 0x1470 | 0x1470 |
| 0x3200 | 0x3580 | 0x1540 | 0x1540 |
| 0x2f70 | 0x32f0 | 0xab00 | 0xb000 |
| 0x2dc0 | 0x3140 | 0xa310 | 0xa6b0 |
| 0x5690 | 0x5970 | 0x1a750 | 0x1aa00 |
| 0x5440 | 0x5720 | 0x1afb0 | 0x1b180 |
| 0x5170 | 0x5450 | 0x147d0 | 0x15130 |
| 0x4e20 | 0x5100 | 0x1b170 | 0x1b340 |
| 0x9d10 | 0xa0c0 | 0xa440 | 0xa7e0 |
| 0x9da0 | 0xa150 | 0x101e0 | 0x10b60 |

  For 0x9d10 the masked match also hit 0x53c0; I picked the hit nearest the local shift. For 0x2dc0 there was also a hit at 0x23d10.
- **0x19990 (MainMenuPage::onEvent) and 0x5b20 (startElement) do not match.** The string `startother` is absent from the B78 DLL, so the main-menu listener differs. 0x5b20 probably maps to B78 0x5eb0 (HYPOTHESIS, based on the local shift of +0x390).
- Conclusion: hooks must use per-build RVAs or signature scans with masked absolute addresses.

---

## Recommended hook points (Build 84)

Prologue bytes: `[..]` are absolute addresses that the loader patches if the DLL is rebased (mask them in signatures and relocate them if you steal them). The "steal" column is the shortest whole-instruction length of at least 5 bytes.

| RVA | signature | first 16 bytes | steal | enables | confidence |
|---|---|---|---|---|---|
| 0x4f60 | `void __stdcall LoadDialogXml(Dialog*, const char* path)` | `55 8b ec 6a ff 68 [f0 4b 05 10] 64 a1 00 00 00 00` | 5 (`push ebp; mov ebp,esp; push -1`) | redirect or patch dialog XML paths; detect page creation; call it directly to load mod pages | CONFIRMED |
| 0x5b20 | `void __thiscall SaxHandler::startElement(String name, Attributes*)` RET 8 | `55 8b ec 83 e4 f8 6a ff 68 [68 79 05 10] 64 a1 00` | 6 (`push ebp; mov ebp,esp; and esp,-8`) | add new XML tags/attributes (pre-handle a tag, else call the original; `this+4` = Dialog) | CONFIRMED |
| 0x79f0 | `void __thiscall SaxHandler::endElement(String name)` RET 4 | `6a ff 68 [48 67 05 10] 64 a1 00 00 00 00 50 64 89` | 7 | finish custom tags | CONFIRMED |
| 0x19990 | `void __thiscall MainMenuPage::onEvent(String name /*borrowed*/, uint flags)` RET 8 | `6a ff 68 [18 44 05 10] 64 a1 00 00 00 00 50 64 89` | 7 | intercept or add main-menu button names (also used by the whilegame page) | CONFIRMED |
| 0x3580 | `void __thiscall Button::onMouse(MouseEvent*, Dialog* parent)` RET 8 | `6a ff 68 [30 59 05 10] 64 a1 00 00 00 00 50 64 89` | 7 | custom hit rect or offset for all buttons; see every button event | CONFIRMED |
| 0x3300 | `void __thiscall Button::draw(Context*, Point* parentPos)` RET 8 | `6a ff 68 [48 58 05 10] 64 a1 00 00 00 00 50 64 89` | 7 | draw offset separate from the hitbox; custom button visuals | CONFIRMED |
| 0x33b0 | `Point* __thiscall Button::getSize(Point* out)` (slot +0x18) | `8b c1 8b 48 44 83 ec 08 85 c9 75 2d 8b 48 48 85` | 5 | custom hit size | CONFIRMED |
| 0x16c0 | `void __thiscall Animation::tick(uint now, Dialog*)` RET 8 | `8b 41 3c 56 03 41 40 8b 74 24 08 3b c6 73 2a 8b` | 7 (`mov eax,[ecx+3c]; push esi; add eax,[ecx+40]`) | per-animation speed, one-shot, stop | CONFIRMED |
| 0x1a750 | `void __thiscall MainMenuGUI::setState(int)` RET 8 (as declared in the decompile; check the arg count) | `6a ff 68 [50 8c 05 10] 64 a1 00 00 00 00 50 64 89` | 7 | know when the main menu, splash or whilegame page is (re)built; inject a mod button or page | CONFIRMED (fn); args HYPOTHESIS |
| 0x9d10 / 0x9da0 | GUIEngine addDialog / removeDialog (vt +0x34 / +0x38), `(Dialog* borrowed)` RET 4 | `6a ff 68 [20 67 05 10] 64 a1 00 00 00 00 50 64 89` | 7 | no hook needed: call them through the vtable. Hook only to track the page stack | CONFIRMED |
| 0x97b0 | `void __thiscall GUIEngine::setCursor(String)` RET 4 | `6a ff 68 [50 59 05 10] 64 a1 00 00 00 00 50 64 89` | 7 | observe or override cursor changes | CONFIRMED |
| 0x1afb0 | `ref<MsgList>* __thiscall MainMenuGUI::update(out, InputQueue*)` RET 8 | `6a ff 68 [cf 41 05 10] 64 a1 00 00 00 00 50 64 89` | 7 | per-frame entry in menus (pump mod GUI logic) | CONFIRMED (fn); arg meaning HYPOTHESIS |

Direct-call helpers (no hook needed):
- `0x5170` `ref<Element>* __stdcall Dialog_FindChild(Dialog*, ref<Element>* out, String name)` RET 0xc
- `0x4e20` `Dialog* __stdcall Dialog_BaseCtor(Dialog*, GUIEngine*)` RET 8
- `0x47ef0` `operator new`
- `0x31930` `String* MakeString(String* out, const wchar_t*)` (cdecl, caller pops 8)
- `0x3200` `Button::setStateImage(String)` (thiscall-ish: the button is in EDI. **Do not call directly.** Use `vt[+0x34]` instead)
- `0xca00` `Frame::setImage`

## Open questions
1. What game.exe does with each main-menu message (target interface slots +0x44, +0x48, +0x4c, +0x58, +0x5c), and which MainMenuGUI slot it then calls (setState vs. the show* slots). Trace the message-list consumer in `recreation_b84`.
2. Does the SAX parser accept the top-level `<animation>` elements outside `<dialog>` in splasher.xml, or abort (ImproperNestingException)? This needs a runtime check or a trace of the parser at 0x322f0.
3. Whether `ctx->vt[+0x44]` (setCursor id) is the Win32 `LoadImageA/SetCursor` routine at ~0x34e5c, or a software cursor sprite. The Context vtable was not dumped.
4. Exact argument list of 0x1afb0 (MainMenuGUI::update) and of the event visitor in step 1 of section 2. The decompile is garbled by the ref<> temporaries.
5. Semantics of the unnamed MainMenuGUI slots (+0x14, +0x18, +0x20..+0x28, +0x30, +0x34, +0x3c) and of the InGameGUI slots +0x14..+0x50.
6. Behaviour when two `<image name="std">` entries are present in one button (map insert vs. overwrite in 0x3150).
7. What Dialog::onMouse 0x5690 passes to its own `vt[+0x20]` when no child is hit (a background event?). The decompile is unclear.
8. `resizedialog`/`top`/`mid`/`bottom` and `levelbutton` internals (0xd220, 0xd790, 0xac10, 0xaf00) were not analysed in detail.

## Files in `gui-decompile\`
`parser_startElement_10005b20.c`, `parser_10005b20.asm.txt` (annotated with tag names), `parser_endElement_100079f0.c`, `widget_factories.c`, `button.c`, `button_mouse_tick.asm.txt`, `dialog_base_methods.c`, `dialog_ctor_and_helpers.c`, `dialog_load_and_mainmenu_pages.c`, `element_base_and_messages.c`, `guiengine.c`, `mainmenu_listener_10019990.c`, `options_handler_ingame_init_msgbox.c`, `animation_frame.c`, `context_cursor.c`. The full decompile is in `..\ghidra-gfx84\all-decompile.c`.

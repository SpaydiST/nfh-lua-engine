# ScriptEngine — Lua modding engine for Neighbours From Hell (Build 84)

Русская версия: [README.ru.md](README.ru.md). Full per-feature reference with every argument (Russian): [REFERENCE.ru.md](REFERENCE.ru.md). Step-by-step guide (Russian): [GUIDE.md](GUIDE.md). Game file formats (Russian): [FORMATS.ru.md](FORMATS.ru.md).

`ScriptEnginemod.dll` embeds Lua 5.4 into the game (the SecondNeighbor mod is compiled into the same DLL; one DLL is all you install). Scripts drive menus, actors, objects, the camera, sound, input, scenes, scoring and level end, and extend the game's XML. 

- **Build 84 only.** On any other build the mod logs `REFUSED` and does nothing.
- A mod edits the game's own archives in `<game>\data\`: **`gamedata.bnd`** (XML, levels, dialogs), **`gfxdata.bnd`** (pictures), **`sfxdata.bnd`** / **`sfxdatahigh.bnd`** (sound), plus **`modloader.bnd`** for Lua scripts. Each `.bnd` is a plain zip. Loose files in `data` are ignored.

## Contents

1. [Install](#install) · 2. [Quick start](#quick-start) · 3. [Mod archive layout](#mod-archive-layout) · 4. [Core API](#core-api) · 5. [Game events](#game-events)
6. [Actors](#actors) · 7. [Objects, doors, new actors](#objects-doors-new-actors) · 8. [Actions and behaviours](#actions-and-behaviours) · 9. [Score and level end](#score-and-level-end)
10. [Scenes and dialogs](#scenes-and-dialogs) · 11. [Menus, text, Markdown, vector shapes](#menus-text-markdown-vector-shapes) · 12. [Camera, sound, input](#camera-sound-input)
13. [XML extensions](#xml-extensions) · 14. [Vision tracer](#vision-tracer) · 15. [Debug mode](#debug-mode) · 16. [Levels](#levels) · 17. [Limits](#limits)

## Install

1. Close the game. Copy `ScriptEnginemod.dll` to `<game>\bin84\` (keep your old DLLs somewhere).
2. Make a copy of `<game>\data\gamedata.bnd` `gfxdata.bnd`, sound archives and any existing `modloader.bnd` first. A `.bnd` is a plain zip: open it with any archiver (7-Zip, WinRAR) and work inside it:
   - `gamedata.bnd` — all XML (`level_*/level.xml`, `objects.xml`, `anims.xml`, `strings.xml`, `trigger.xml`, `tricks.xml`, `leveldata.xml`, `dialogs/`, `fonts.xml`). Open a file from the archive in any text editor, change it, save it back into the archive. Keep each file's encoding (`leveldata.xml` and `strings.xml` are UTF-16 with BOM; `level.xml` may be ANSI).
   - `gfxdata.bnd` — pictures (`.tga`: plain or the game's own ARGB4444 with encoded alpha). Replace a picture or add new ones in the same folder structure.
   - `modloader.bnd` — your Lua: `scripts/init.lua`, `scripts/levels/<level>.lua` (or `<level>/script.lua`); edit pages `dialogs/*.xml` in `gamedata.bnd`. 
   Use forward slashes in archive paths (7-Zip does this; PowerShell `Compress-Archive` does not). No Python is needed.
3. Start the game. **Ctrl+F5** in game re-reads every script. Errors go to `lastet.log` with file and line and never stop the game.

If `modloader.bnd` does not exist, create a work folder containing `scripts/levels/level_peep.lua`. In 7-Zip select the **scripts folder itself**, choose Add to archive, ZIP format, and name it `modloader.bnd` (without an extra `.zip`). Its root must contain `scripts/`, not the work folder. Update a copy of an existing archive while retaining all other entries. No `mods/` folder is needed. Reload the level after editing XML/declarations. See `GUIDE.md`, § 3, for a complete recipe.

## Quick start

`scripts/init.lua` runs once at game start; `scripts/levels/<level>.lua` (or `<level>/script.lua`) runs at the start of that level and is thrown away when the level ends.

```lua
-- scripts/levels/level_peep.lua
on("level_start", function(level) log("started " .. level) end)
run(function()                                   -- a "scene": wait() and wait_event() work inside
  wait(240)
  actor.walk("woody", "lir", 400, 420)
  wait_event("actor_done", "woody")
  score.add(10)
end)
```

Level scripts run in their own environment: globals, handlers, timers and scenes disappear with the level. `store` (persistent) and `state` (per level) keep data. Safety: no `io`, `os`, `package`, `dofile`; endless loops are interrupted; memory is capped at 64 MB.

## Where things go

| You change | Edit this | Inside the archive |
|---|---|---|
| level, objects, animations, texts, tricks, triggers | `data\gamedata.bnd` | `level_<name>/*.xml` |
| level list, availability, quotas | `data\gamedata.bnd` | `leveldata.xml` |
| pictures and sprites | `data\gfxdata.bnd` | `<group>/<name>/*.tga` |
| menu/dialog pages | `data\gamedata.bnd` | `dialogs/*.xml` |
| sound and music | `data\sfxdata.bnd`, `data\sfxdatahigh.bnd` | `sfx/*.wav`, `music/*.mp3` |
| Lua scripts | `data\modloader.bnd` | `scripts/init.lua`, `scripts/levels/<level>.lua`, `scripts/<module>.lua` |


## Core API

| Function | Does |
|---|---|
| `log(...)`, `print(...)` | Line in `lastet.log`, tagged `[ScriptEngine]` |
| `on(event, fn [, filter])` / `off(id)` / `emit(event, ...)` | Subscribe (filter = first argument), unsubscribe, custom event |
| `after(ticks, fn)`, `every(ticks, fn)`, `cancel(id)` | Level timers (game ticks) |
| `ui.after(ms, fn)`, `ui.every(ms, fn)`, `ui.time()` | Interface timers, also in menus |
| `run(fn)` with `wait(ticks)`, `wait_event(name [, filter])` | Cutscene coroutines |
| `store.get/set/save` | Persistent data in the player profile |
| `state` | Table cleared with the level |
| `require(name)` | `scripts/<name>.lua`, else a built-in module (`draw`, `tracer`, `debugmode`) |
| `game.level`, `game.build`, `game.ticks()` | Info |
| `game.start_level(name)`, `game.options()`, `game.quit()`, `game.read_data(path)` | Ask the game; read a file from `gamedata.bnd` |
| `game.logicfps()` / `game.logicfps(n)` | Read or set the logic ticks per second (stock 12; `n` is 1..96, same as the `speed_inc`/`speed_dec` keys). `wait`, `after` and `every` count ticks, so they speed up or slow down with it. Checked in game: 12 -> 24 doubled the tick rate. |
| `math.clamp/lerp/round/sign/dist/chance/pick`, `string.split/trim/starts/ends`, `table.copy/keys/count/contains/find/dump` | Helpers |

## Game events

`game_start`, `level_start(level)`, `level_end(level)`, `level_screen`, `object_setup(name, room, 1/0)`, `tick(n)`, `menu_state(n)`, `hover(name, action)` (return a cursor name to replace the cursor), `level_mode(mode)`, `key_down/key_up(key)`, `mouse_down/up(button, x, y)`, `mouse_move`, `wheel`, `text_shown/text_hidden`, `xml_element`, `tracer_spot/tracer_lost`. Actor and action events are in the next sections. Returning `false` from a cancellable event (`actor_action`, `actor_trigger`, `actor_job`, `woody_caught`, `splash_leave`, `text_shown`) cancels what the game was about to do.

## Actors

Names are the level XML names: `woody`, `neighbor`, `neighbor2` and any you define. Level code only (ticks, timers, `run`, level events); from `init.lua` or menu handlers wrap in `after(0, fn)`.

| Function | Does |
|---|---|
| `actor.room/pos/anim/using/busy/list/exists/info(name)` | Read state |
| `actor.walk(name, room, x, y [, run])`, `actor.go(name, object)`, `actor.use(name, object, action)`, `actor.act(name, action)` | Commands; `actor_done` follows |
| `actor.path(name, steps [, opts])` | Short routes: `{go=}`, `{use=, action=}`, `{walk={room,x,y}}`, `{act=}`, `{play=}`, `{wait=}` |
| `actor.through(name, door [, opts])` | Through one door into the next room with the door animations (a `leave` on the paired door `kit/lir`: the game walks through `lir/kit` itself); also the step `{door="lir/kit"}` of `actor.path`. A lone `actor.use(.., door, "enter")` leaves the actor hidden in the doorway |
| `actor.puppet(name [, false])` | Actor moves only by script; his route resumes afterwards |
| `actor.lock/unlock`, `actor.stop`, `actor.leave`, `actor.play(name, anim [, {next=}])` | Control |
| `actor.control(name)`, `actor.controlled()`, `actor.click_use(true)` | Hand the player control of another actor |
| `actor.catch_woody()` | The game's own caught scene; the level is lost |
| `actor.speed/set_speed/style`, `actor.item/give` | Walk steps, style, inventory |

Events: `actor_room`, `actor_use`, `actor_leave`, `actor_done(name, kind, ok)`, `woody_caught(neighbor, room)`, `actor_blocked`, `actor_job`.

## Objects, doors, new actors

Runtime (level code): `object.exists/room/pos/move/hotspot/place/remove/replace/state/spawn`, `object.follow(name, actor)` / `unfollow`, `object.tween(name, {x=,y=,dx=,dy=,time=,ease=,alpha=,...})`, `object.anim(name, anim, {next=, done=})`, `object.effect(name, {alpha=, tint=, add=, blend=})`, `object.crop(name, {...})`, `object.transform/animate(name, {scale=, rotate=, flip=})`, flags `object.flags/has_flag/set_flag/game_flag`, `object.set_hotspot`, `object.vector(name, shape)`.

Declarations (**`init.lua` only**, because a level reads its XML before its script runs):

```lua
gfx.define{ level = "level_peep", name = "lir/ghost", room = "lir", x = 420, y = 250, layer = 3,
            frames = { "ghost1.tga", "ghost2.tga" }, type = "loop", region = { x = 420, y = 250, w = 48, h = 64 } }
door.define{ level = "level_sofa", from = "kit", to = "bal", gfx = "doorleft", x = 300, y = 0, back_x = -250, back_y = 0 }
object.borrow{ level = "level_sofa", from = "level_peep:lir/tv", name = "kit/tv2", room = "kit", layer = 6 }
actor.define{ level = "level_peep", name = "guard", room = "lir", x = 300, y = 420 }   -- a copy of the neighbor, up to 6
```

A defined actor gets a route in the level's `neighbor_path.json` (`{"actor":"guard","paths":[...]}`) like `neighbor2`. Problems (missing frame, missing room) are logged with the reason; the declaration is skipped, the game never breaks.

## Actions and behaviours

```lua
action.define{ level = "level_peep", object = "lir/sofa", name = "use", actor = "woody", anim = "use_mid",
               time = 11, click = true, attrs = { behavior = "smoke_scare", behavioractor = "woody" } }
action.on("lir/sofa", "use", function(who, obj, name) end, "start")   -- return false cancels; "done" = finished
behavior.on("freeze", function(who, source, attr) return false end)
action.get / action.set(object, action, {time = 46, noise = 2}, actor)     -- change what the game holds in memory
```

Events `actor_action(actor, object, action)` and `actor_trigger(actor, behaviour, source)` can be cancelled. `actor.trigger` sends a trigger as the game does. Commands to a neighbour wait for his protected actions and resume his route afterwards.

## Weighted reactions with reacts.xml

Build 84 can read `<level>/reacts.xml` alongside the ordinary JSON schedule. Search order:

1. `mods/<mod>/gamedata/<level>/reacts.xml` inside `data/modloader.bnd` (normal named-mod priority: the last name in alphabetical order wins).
2. `<level>/reacts.xml` directly in `data/modloader.bnd` (or the configured schedule directory).
3. `<level>/reacts.xml` in `data/gamedata.bnd`.

Files are read at level setup. A selected malformed or unreadable file is logged and disables only the extension for that level; it does not fall back to another config or replace the route. Use UTF-8 (a BOM, XML declaration and comments are optional). There is no Lua registration and no offline compiler required with this DLL. If migrating an earlier compiler-generated route, restore its original JSON and remove the old generated Lua add-on before using `reacts.xml`.

### Copy-paste example: Peep, glued binoculars

Put this in `level_peep/reacts.xml`:

```xml
<reacts>
  <react anger="4" mode="0">
    <action name="shout_custom" score="3"/>
    <action name="shout_custom2" score="1"/>
  </react>
</reacts>
```

In the effective `level_peep/objects.xml`, **add** these actions inside the existing `<object name="kit/binoculars_glue" ...>`; keep its other actions. The stock Peep neighbor uses both of these animations:

```xml
<action name="shout_custom" actor="neighbor" actoranim="shout2_extra" actornextanim="ms3" time="auto" noise="0"/>
<action name="shout_custom2" actor="neighbor" actoranim="shout2" actornextanim="ms2" time="auto" noise="0"/>
```

In the first neighbor’s `use_binoculars_or_window` path in `level_peep/neighbor_path.json`, change only the existing reaction to:

```json
{"do":"react","object":"kit/binoculars_glue","anger":4,"mode":0}
```

Leave `peep_glue`, removal and all surrounding steps in place. Start Peep again, set up the glued binoculars prank and look for `reacts.xml: kit/binoculars_glue (4,0) -> …` in the NeighborPath log. Put the two `<action>` records on each actor/object that should use them; an action of the same name elsewhere is not selected.

- `anger` and `mode` are exact integer keys `0..100`, including values such as `4,0` or `17,5`. The alias `trick / shout_dir / flags` is supported through the JSON parser. This does not register new native emotion types. The original reaction still accounts for the prank, combo and jingle.
- `score` is an integer **weight** `1..10000`, not game points. `3 + 1` is 75% / 25% when both actions are available. At most 256 distinct rules and 32 actions per rule, with no duplicate pair or action name. Limit: 128 KiB. An invalid definition leaves original behavior in place.
- The interpreter waits for earlier queued steps before it chooses, then draws once per newly queued reaction attempt. It keeps existing `react.steps` and appends exactly one ordinary action on that reaction’s object. The action keeps its real name and action events. An interrupted attempt that is queued again can draw again.
- Unconfigured pairs and the special `react` form with an explicit `action`/`target` stay unchanged. Missing actions and actions already present as an identical authored child are excluded; the remaining weights are reused. With no eligible action, keep the original reaction. A later interruption or removal is handled by the existing queue, not by resubmitting the action.
- For a selected action the built-in second shout and its separate shout cue are suppressed. The original low mode bit governing the result check is preserved. Ordinary score and combo processing, the prank jingle, the authored steps and the route stay in the native reaction.

Pack a test build from an **x86** Visual Studio developer prompt with `source\mod\script-engine\build.cmd`; the Windows validation branch also runs the pure reaction tests (`source/mod/second-neighbor/test_react_rules.cpp`) and produces the x86 DLL separately. Close the game and back up the old `bin/ScriptEnginemod.dll` before replacing it. The original game files and existing releases are not modified by the build.

## Score and level end

```lua
score.get() / score.add(n) / score.set(n)   -- the level's prank percentage, 0..100
goal.set(n)                                 -- win as soon as score >= n; goal.set(0) wins at once; goal.set() = 100 again
game.win()   game.lose()                    -- end the level now
```

The score is the game's own percentage, so the HUD follows. Level scripts only.

## Scenes and dialogs

```lua
local scene = require("scene")
scene.play(function()
  scene.meet("woody", "neighbor", { room = "lir", object = "lir/sofa" })   -- both end up in the room
  scene.camera("woody")
  scene.dialog({ { "woody", "Lovely evening, isn't it?" }, { "neighbor", "For you it's the last one." } })
  scene.catch()                                                           -- the game's caught scene
end, { name = "duel" })
```

While a scene runs its actors are puppets, `woody_caught` is answered "no" and `scene.busy()` is true; puppets are released at the end, on error or on `level_end`. `scene.say(who, text [, ms])` is one line. `require("speech")` gives `speech.say(actor, text, {time=, mode=})`, `speech.hide`, `speech.dialog`, `speech.config`. `examples/scripts/duel.lua` is a complete scene: **F9** in a level plays it (`duel.play{room=, object=, neighbor=}` from code). The game's own bubbles: `bubble.show(actor, object, key)`, `bubble.hide(actor)`, event `text_shown(owner, object, key)`.

## Menus, text, Markdown, vector shapes

Pages are the game's `dialogs/<name>.xml`. `menu.open(page, "dialogs/file.xml")`, `menu.close`, `menu.is_open`, `menu.on(page, element, fn [, kind])` (`click`, `enter`, `leave`, `down`, `up`, `double`, `rclick`, `hold`, `hover`, `end`, `frame:name`), `menu.show/hide/move/place/pos`, `menu.tween(page, element, {x=,y=,dx=,dy=,time=,ease=,delay=,done=})`, `menu.alpha/fade`, `screen.fade_out/fade_in`, `menu.hover/glow`, `menu.crop`, `menu.transform/animate` (flip, scale, rotate; see below).

Sliders (`<progressbar>`, e.g. the volume bars): `menu.value(page, slider [, v])`, `menu.range(page, slider [, min, max, steps])`, event `menu.on(page, slider, fn, "change")`.

Extra XML attributes on pages: `<animation time= type=loop|oneshot|pingpong play=false button= state=>`, `<image sfx= offset= event= time=>`, `<button draw="x/y">`.

Text: `menu.text/color/font/align`, `menu.add_text(page, name, {x,y,w,h,font,text,color,align,multiline})`, `font.list/exists/define`.

**Markdown pages.** `menu.markdown(page, name, text [, {x,y,w,gap,size,colors}])` lays headings, paragraphs, lists, quotes, code and rules out as text elements; `examples/scripts/help.lua` + `examples/docs/help.md` is a help page, **F8** toggles it.

**Vector shapes.** `menu.vector(page, name, shape [, {x,y,w,h,color}])` returns a handle `{move, show, remove}`. Shape = library name (`star heart arrow cross check triangle circle square`), your own `vector.define(name, spec)`, an `.svg` file or SVG text, or a table `{ viewBox=, fill=, stroke=, {"rect",...}, {"circle",...}, {"polygon",...}, {"path", d=...}, {"line",...} }`. `object.vector` follows an object. `require("draw")` adds `draw.rect/circle/polygon/line/bars/plot/pie/svg`. The renderer builds shapes from coloured glyph rows, so **only vertical edges are crisp: horizontal outlines must be drawn as dotted ticks** (see `lua/debugmode.lua`).

The in-game console (`` ` `` or `ё`) runs Lua lines with Tab completion; `console.echo(true)` mirrors the log.

## Camera, sound, input

```lua
camera.pos() camera.size() camera.set(x, y) camera.move_to(x, y [, ticks, ease]) camera.center(obj [, now])
camera.follow(name) camera.shake(px, ms) camera.release() camera.screen(name)   -- screen position of an actor/object
sound.play(path [, volume, pan]) sound.stop(path) sound.jingle(path) music.play(path [, ms]) music.reset() music.stop()
input.capture({"w","a","s","d"}) input.mouse() input.held(key) input.warp(x, y)
```

Sounds and music come from `sfxdata` (add files to `sfxdata.bnd` / `sfxdatahigh.bnd`). Camera hold and object effects need Layers99 + WindowAlphaFix in 32-bit (windowed) mode.

## XML extensions

Write attributes the game does not know in `level.xml` / `objects.xml`; the loader strips them before the game reads the file and reports them to Lua.

```lua
-- init.lua
xml.attribute{ tag = "actor", name = "sight" }          -- <actor name="neighbor" sight="cone"/>
xml.attribute{ tag = "actor", name = "sight_*" }        -- a prefix: sight_range, sight_angle, ...
xml.on("actor", function(el) log(el.name, el.attrs.sight) end)     -- el = { file, tag, name, parent, attrs }
```

`xml.elements([level])` lists them all. `<scriptflag name=".."/>` in `objects.xml` adds a flag only scripts see. Declarations are `init.lua` only.

## Vision tracer

```lua
local tracer = require("tracer")
tracer.attach("neighbor", { shape = "cone", range = 400, angle = 50, eye = { x = 20, y = -150 },
  blockers = { "hidden" }, on_spot = "catch", on_lost = function(actor, target) end })
tracer.sees("neighbor")   tracer.detach("neighbor")   tracer.list()   tracer.hidden_in("lir/wardrobe")
```

Shapes: `ray`, `cone`, `box`, and `room` (sees everything in his room). `on_spot` is a function, `"catch"` or `{path = steps}`; events `tracer_spot` / `tracer_lost` are raised too. `shape="room"` detects same-room presence; `mode="present"` is ignored. Tracers do not disable native same-room capture; cancel `woody_caught` outside the state in which capture is allowed. XML form, attached at level start: `<actor name="neighbor" sight="cone" sight_range="400" sight_angle="50" sight_on="catch"/>` (also `sight_height`, `sight_eye_x/y`, `sight_hold`, `sight_blockers`, `sight_facing`, `sight_target`). Facing follows the last walk direction.

## Debug mode

`debug.mode()` in the console toggles an overlay; `debug.mode(true|false)` sets it; `debug.mode("actors"|"objects"|"tracers"|"hitboxes")` toggles one layer. It draws, over the level and following the camera: a cross and `name room x,y` at every actor; `name x,y` for the objects of Woody's room; the outline of every tracer (red while the target is seen); and **hitboxes** — the `<region>` of each object of Woody's room. A hitbox position is the anim region `position` + the room `offset` of `level.xml` + the object's own `position` when the room places it. It ends with the level.

## Levels

A new level is a folder `level_<name>/` inside `gamedata.bnd` with `level.xml`, `objects.xml`, `anims.xml`, `gfxdata.xml`, `strings.xml`, `trigger.xml`, `neighbor_path.json`; put Lua separately in `modloader.bnd` at `scripts/levels/level_<name>.lua`. Pictures go to `gfxdata.bnd`. Register it by adding a `<level .../>` line to a `<set>` in `leveldata.xml` (UTF-16 with BOM; keep the encoding), or set `state="playable"` on an existing one. Copy an existing level folder and change it — the formats are on the community wiki page "Моддинг".

## Limits

- Declarations (`gfx.define`, `door.define`, `object.borrow`, `actor.define`, `action.define`, `xml.attribute`) work in `init.lua` only; Ctrl+F5 re-reads them, new objects appear on the next level load.
- Actor commands from `init.lua` or menu handlers return `nil`; use `after(0, fn)`.
- The vector/draw renderer draws vertical strokes only (see above); text drawn by the engine is not faded by `menu.alpha`.
- Effects, alpha, camera hold: 32-bit windowed output with Layers99 + WindowAlphaFix.
- `leveldata.xml` cannot be changed from Lua (edit it in `gamedata.bnd`).


See `REFERENCE.ru.md`, section «Трассер: параметры, события и укрытия», for the full tracer contract and native capture interaction. `hidden_in` registers hiding objects; it is not a query. `FORMATS.ru.md` covers localization, the level-selection button, and game-compatible TGA encoding.
## Loading screen: `dialogs/loading.xml`

Not an official game page: the engine reads it itself. Put `dialogs/loading.xml` into `data\gamedata.bnd` (or `modloader.bnd`):

```xml
<loading>
  <background image="loading.tga"/>
  <progressbar offset="214/473">
    <image back="gui/progress_back.tga" front="gui/progress_front.tga"/>
  </progressbar>
</loading>
```

`background image` is a picture path inside `gfxdata.bnd`; `progressbar offset="x/y"` moves the bar (default `214/473`); `image back/front` set the empty and filled bar pictures. Omit any element to keep the game's own. It is re-read for each new loading screen. The caption text is still drawn by the game.


## Level buttons (`levelbutton`): `menu.level`

`menu.level(page, button)` returns `"disabled"`, `"playable"`, `"finished"` or `"perfect"`; `menu.level(page, button, state)` sets it and the picture changes at once. Other elements give `nil`/`false`.


## Input fields, tutorial boxes, credits

- `menu.edit(page, field [, text])` reads or replaces the text of an `<editcontrol>` (checked in the game on `dialogs/console.xml`).
- A page whose root is `<resizedialog>` (see `dialogs/tutorial.xml`) now opens with `menu.open` like any other page; `menu.text(page, "text", "...")` works for the text inside its `<mid>`.
- Credits are XML only: edit `dialogs/creditstext.xml` (`<string text=.. format=..>`, `<credits speed=..>`, `<pause>`, `<image file=..>`).

## Per-level loading, music and cutscenes (built into the engine)

`CustomLoadingmod.dll` and `Cutscenesmod.dll` are no longer needed: remove them from `bin`. Put these files into the level folder of `data\modloader.bnd` (`level_peep/...`): `loading.tga` (loading background), `loading.wav` (loading sound), `ingame.wav` / `ingame1_fast.wav` (level music), `intro.mp4` (clip before loading), `outro.mp4` (clip after a win). Clips are decoded in-process (MP4 H.264) and shown inside the game's own window, with no helper program; Esc skips. Store the MP4 uncompressed inside the archive.

## Cutscenes: `dialogs/cutscenes.xml`, Lua scenes, video and frames

A cutscene is declared in `dialogs/cutscenes.xml` (put it into `data\gamedata.bnd`; a copy in `modloader.bnd` wins) and is shown inside the game's own window. The old way still works: `intro.mp4` / `outro.mp4` in a level folder play when nothing in the XML covers that event.

```xml
<cutscenes>
  <cutscene name="peep_intro" type="video"  file="level_peep/intro2.mp4" on="level.intro" level="level_peep" once="true"/>
  <cutscene name="dream"      type="scene"  file="dream"                  on="menu.start"/>
  <cutscene name="titles"     type="frames" file="cutscenes/titles" fps="12" sound="sfx/titles.wav" on="menu.credits"/>
</cutscenes>
```

| Attribute | Meaning |
|---|---|
| `name` | letters, digits, `_` (up to 32); used by `cutscene.play("name")` |
| `type` | `video` (MP4 H.264 in `modloader.bnd`), `scene` (Lua script), `frames` (TGA pictures) |
| `file` | video: path inside `modloader.bnd` (`level_peep/intro2.mp4`; a bare name is looked up in the `level` folder). Scene: `scripts/cutscenes/<file>.lua` (default: the name). Frames: a folder with `0001.tga`, `0002.tga`, ... in `gfxdata.bnd` (or `modloader.bnd`); TGA 24/32 bit, uncompressed |
| `on` | when it plays by itself: `level.intro` (before the level loads), `level.start`, `level.win`, `level.outro` (after a win), `level.lose`, `menu.start`, `menu.credits`, `menu.<button name>` (any page). No `on` = only from Lua |
| `level` | only for this level (empty = every level) |
| `mode` | `freeze` (default: the player's mouse is blocked while a scene runs) or `live` (input stays) |
| `skippable` | `true` (default): Esc skips; `false`: cannot be skipped |
| `once` | `true`: shown once per profile; the game remembers it (profile folder, `cutscenes_seen.txt`) |
| `fps`, `sound` | frames only: speed (1..120) and a sound from `sfxdata.bnd` played with them |

Lua:

```lua
cutscene.play("peep_intro")                 -- plays and returns when it ends (true = it played)
cutscene.play("dream", { on_done = function(skipped) end })
cutscene.fire("menu.start")                 -- everything declared for that event
cutscene.seen("peep_intro")   cutscene.reset("peep_intro")   cutscene.reset()   cutscene.list()
```

**Scene scripts** (`type="scene"`) live in `scripts/cutscenes/<file>.lua` in `modloader.bnd` and return a function that gets the steps `c`. Waits count real time, so a scene works in a level and on a menu. Esc skips: every wait and speech is skipped and the script runs to its end.

```lua
return function(c)
  c.fade_out(0.5)
  c.camera_to(900, 0, 2)
  c.say("woody", "Lovely evening, isn't it?")         -- c.dialog({ {"woody","..."}, {"neighbor","..."} })
  c.move("neighbor", "lir", 450, 420)                 -- waits until it arrives; c.go(who, "lir/sofa")
  c.anim("neighbor", "fear1", 1)
  c.sound("sfx/applause.wav")   c.music("music/ingame1_fast.mp3", 500)
  c.title("Chapter one", 3)   c.fade_in(0.5)
  c.wait_until(function() return score.get() >= 10 end, 20)
  c.play("other_cutscene")
end
```

The other steps: `c.wait(sec)`, `c.camera_follow(who)`, `c.camera_release()`, `c.hide(object)`, `c.show(object)`, `c.skipped()`. A scene that fails is logged and ends cleanly. A scene started by `level.intro` begins while the level loads; use `level.start` for scenes that need actors.

## Flip, scale, rotation: `menu.transform`, `object.transform`, `*.animate`

Needs Layers99 with WindowAlphaFix. A picture turns and scales about its own centre (or a screen point `pivot`); flip mirrors it. Works for page buttons and animations, a whole page, level objects and actors (neighbor, Woody). Plain page images and text are not transformed one by one: transform the whole page.

```lua
menu.transform("main", "play", { scale = 1.2, rotate = 10, flip = "x" })   -- at once; flip: "x", "y", "xy" or false
menu.transform("main", nil, { flip = "x", pivot = { 400, 300 } })          -- the whole page mirrored about the screen centre
menu.transform("main", "play")                                              -- back to normal (nil element = whole page)
menu.animate("main", "play", { scale = 0.9, time = 120, ease = "out_quad" })  -- smoothly to the new values
object.transform("lir/sofa", { rotate = 20, scale = { 1.3, 0.8 } })       -- scale = number or { x, y }
object.animate("neighbor", { flip = "x", scale = 1.5, time = 500 })
```

`rotate` is degrees clockwise, `scale` 0..64. `time` (ms, default 300), `delay`, `ease` (a `ui.ease` name or a function), `from` and `done` work as in `menu.tween`. Flip is not interpolated: it keeps its old value during the animation and switches at the end. A new `transform`/`animate` on the same element replaces the running animation; clicks hit a transformed button where it is drawn.

### Level select pages and level buttons
The two pages of the level select are the pages `newgameleft` (the level buttons, `<levelbutton>`) and `newgameright` (the briefing). They exist while the screen is open (`menu.is_open`); `menu.tween`, `menu.place`, `menu.transform`/`menu.animate` (flip, scale, rotate), `menu.move` and `menu.pos` work on them and on every `<levelbutton>` and the `cancel`/`start` buttons. A page is 400 x 600; the right one does not sit at 0/0, read `menu.pos(page)` and fly to that place. A page that moves leaves trails (the game does not clear the screen): open a full-screen backdrop page under it (see `examples/showcase`, `showcase_levels.lua`). A flipped page flips its background only; move the buttons yourself to the mirrored place so the hit area matches the picture.

# Writing Lua scripts for Neighbours From Hell (Build 84): the full guide with examples

A practical guide, from the first line to complex scenes. Each section says briefly what a feature is and gives an example you can paste and run. For the exact meaning of every argument see `source/mod/script-engine/REFERENCE.ru.md` (Russian); for a short API table see `source/mod/script-engine/README.md`; for step-by-step recipes see `source/mod/script-engine/GUIDE.md`. Complete working examples are in `source/mod/script-engine/examples/showcase/scripts/`. The Russian version of this guide is `LUA-SCRIPTING.ru.md`.

## Contents

1. Where scripts go and how to run them
2. The main rules (read these)
3. Basics: events, timers, scenes
4. Time: ticks and milliseconds
5. Finding names: objects, rooms, actors, animations
6. The console: try things live
7. Actors: walking, actions, routes, doors
8. Objects: move, hide, replace, animate
9. Custom actions, behaviors, neighbor reactions
10. Score, win, lose
11. Camera
12. Sound and music
13. Input: keys and mouse
14. Menus and pages: open, move, text, Markdown, vectors
15. Bubbles, dialogs, scenes (`speech`, `scene`)
16. Effects: transparency, color, scale, rotation, crop
17. Custom objects, doors, actors (`init.lua`)
18. XML extensions and the sight tracer
19. Cutscenes
20. Mini-games (hold, crowbar)
21. Saving data
22. Whole examples: ready-made mini mods
23. Debugging and common mistakes
24. Cheat sheet

---

## 1. Where scripts go and how to run them

Scripts live in the archive `data\modloader.bnd` (an ordinary zip). Inside:

```
scripts/init.lua                    -- once, when the game starts
scripts/levels/level_peep.lua       -- when level_peep starts (or level_peep/script.lua)
scripts/myModule.lua                -- a module: require("myModule")
```

Two ways to edit:

**A. Through the showcase sources (convenient, recommended).** Edit the files in `source/mod/script-engine/examples/showcase/scripts/`, then, with the game closed:

```powershell
cd source\mod\script-engine\examples
python build_showcase.py <game folder that holds bin84 and data>
```

The script builds `modloader.bnd` (and the pictures in `gfxdata.bnd`) for you.

**B. Directly in the archive.** Open `modloader.bnd` in 7-Zip, edit `scripts/init.lua` or `scripts/levels/<level>.lua`, save. Paths inside the archive use forward slashes `/`.

**Ctrl+F5** in the game reloads all scripts without a restart. The log is `Documents\JoWooD\NFH1\modloader\lastet.log`; script lines are tagged `[ScriptEngine]`. An error in a script does not crash the game: the file and line are logged and everything else keeps working.

Levels: `level_peep` (peeping), `level_sofa` (sofa), `level_mail` (mail) and the others from the game. A level script runs when that level starts and is discarded when the level ends.

## 2. The main rules

1. **Actors, objects and the camera can only be controlled from level code:** the level file, timers, level events, `run` scenes, the console while a level is running. From `init.lua` at game start (no level yet) and from menu handlers these functions return `nil`. Workaround: `after(0, function() ... end)`.
2. **Declarations only in `init.lua`:** `gfx.define`, `door.define`, `object.borrow`, `actor.define`, `action.define`, `xml.attribute`. The level reads its XML before its script runs. After a change: Ctrl+F5 and load the level again.
3. **A level's globals, handlers, timers and scenes disappear with the level.** Keep long-lived data in `store` (on disk), and per-level data in `state`.
4. **Safety:** no `io`, `os`, `package`, `dofile`; an endless loop is interrupted; memory is limited to 64 MB.
5. **Build 84 only.** On any other build the engine logs `REFUSED` and does nothing.
6. **`actor_done` gives 1/0, not true/false.** In Lua `0` is truthy, so test `ok == 1` (or `ok ~= 0`).
7. **Never send the neighbor `enter` for a door by hand:** the door animation would play twice. Use `actor.through` for doors (section 7).

## 3. Basics: events, timers, scenes

### Subscribing to events

```lua
-- scripts/levels/level_peep.lua
log("my script loaded")                          -- a line in lastet.log

on("level_start", function(level) log("started " .. level) end)
on("level_end",   function(level) log("ended " .. level) end)

local id = on("tick", function(n) end)           -- every level tick
off(id)                                          -- unsubscribe

on("actor_room", function(name, room)            -- an actor entered a room
  log(name .. " is now in " .. room)
end)

on("actor_room", function(name, room)            -- third argument: filter on the event's first argument
  log("Woody entered " .. room)
end, "woody")
```

Main events: `game_start`, `level_start(level)`, `level_end(level)`, `level_screen`, `tick(n)`, `menu_state(n)` (0 splash, 1 main menu, 3 pause menu), `object_setup`, `actor_room`, `actor_use`, `actor_leave`, `actor_done(name, kind, ok)`, `actor_action(actor, object, action)`, `actor_trigger`, `actor_job`, `woody_caught(neighbor, room)`, `hover(name, action)`, `key_down/key_up(key)`, `mouse_down/up(button, x, y)`, `mouse_move`, `wheel`, `text_shown/text_hidden`, `tracer_spot/tracer_lost`, `anim_end`.

**Cancelling:** handlers for `actor_action`, `actor_trigger`, `actor_job`, `woody_caught`, `splash_leave` and `text_shown` may return `false`, and the game then skips what it was about to do.

```lua
-- The neighbor cannot watch TV
on("actor_action", function(actor_name, object, action)
  if actor_name == "neighbor" and object == "lir/tv" then return false end
end)

-- Custom events
on("my_event", function(a, b) log("got " .. a .. " " .. b) end)
emit("my_event", 1, 2)
```

### Timers

```lua
local t = after(48, function() log("about 4 seconds passed") end)   -- once, in ticks
local e = every(12, function() log("every second") end)             -- repeat
cancel(e)                                                           -- stop
```

### Coroutine scenes: `run`, `wait`, `wait_event`

The easiest way to write "first this, then that":

```lua
run(function()
  wait(24)                                    -- pause 24 ticks (~2 s)
  actor.walk("woody", "lir", 400, 420)
  local who, kind, ok = wait_event("actor_done", "woody")   -- wait for it to finish
  if kind == "walk" and ok == 1 then
    score.add(10)
    camera.shake(6, 300)
  end
end)
```

Inside `run` you can use loops, conditions and call other scenes:

```lua
run(function()
  for i = 1, 3 do
    actor.play("neighbor", "fear1")
    wait(20)
  end
end)
```

Helpers: `math.clamp/lerp/round/sign/dist/chance/pick`, `string.split/trim/starts/ends`, `table.copy/keys/count/contains/find/dump`, `dump(...)`.

```lua
local who = math.pick({ "woody", "neighbor" })
if math.chance(0.25) then log("lucky") end
log(table.dump({ a = 1, b = { 2, 3 } }))
```

## 4. Time

- **On a level, time is in game ticks** (like `time` in XML). A tick is about 83 ms, roughly 12 ticks per second: `wait(24)` is about 2 s. Pausing the game stops ticks.
- **The tick rate can be changed:** `game.logicfps()` returns it (stock 12) and `game.logicfps(24)` sets it (1 to 96, like the `speed_inc` / `speed_dec` keys). `wait`, `after` and `every` count ticks, so they speed up or slow down with it.
- **In menus and for pages time is in milliseconds:** `ui.after(500, fn)`, `ui.every(100, fn)`, `ui.time()`, `ui.cancel(id)`.

## 5. Finding names

- **Objects and actors** are named as in the level's `objects.xml`: `lir/tv`, `kit/fridge`, `woody`, `neighbor`, `neighbor2`. The easiest way to learn them is in the game: hover the mouse and the name goes to the log.
  ```lua
  on("hover", function(name, action) log("under the mouse: " .. name .. " / " .. action) end)
  ```
- **Rooms** are named as in `level.xml`: `lir`, `kit`, `bal`.
- **Animations** are named as in `anims.xml`: `ms`, `mg0`, `fear1`, `use_mid`.
- **Page buttons** use the `name` attribute in the page XML (main menu: `start`, `credits`, `options`, `quit`).
- Lists: `actor.list()`, `object.list([level])`, `action.list(object)`, `object.flags(name)`, `font.list()`.

## 6. The console is the main tool

The **`ё`** key or `` ` `` opens the console in the menu, on pause and on a level. Type a line of Lua; it runs and prints the result.

```
= actor.room("neighbor")
kit
= actor.pos("woody")
400  420
= object.list()
```

Tab completes names (inside quotes: objects, rooms and actors of the level), Up/Down is history, PageUp/PageDown scrolls, Ctrl+L clears. A function name without parentheses (`camera.set`) shows a usage example. `console.echo(true)` mirrors the log to the console. Globals are visible from the console, `local`s are not.

Try a command in the console first, then move it into a file.

## 7. Actors

Names: `woody`, `neighbor`, `neighbor2` and anything you declare with `actor.define`.

### Reading state

```lua
actor.room("neighbor")      -- "kit" or nil (nil while passing through a door)
actor.pos("woody")          -- x, y
actor.anim("woody")         -- current animation
actor.using("neighbor")     -- the object it occupies, or nil
actor.busy("neighbor")      -- does it have jobs
actor.exists("neighbor2")
actor.list()
actor.info("neighbor")      -- { name, room, x, y, using, anim, busy, locked, routine }
```

### Movement commands

All return `true` if the job was queued; when it ends the event `actor_done(name, "walk"|"go"|"use", 1|0)` arrives.

```lua
actor.walk("woody", "lir", 400, 420)             -- walk to a point in a room
actor.walk("neighbor", "kit", 300, 420, true)    -- running
actor.go("woody", "lir/sofa")                    -- go up to an object
actor.use("neighbor", "kit/fridge", "open")      -- go up and perform an action
actor.act("neighbor", "shout0")                  -- an action of the actor itself (shout, fright)
actor.play("woody", "fear1", { next = "ms0" })   -- an animation, then another
actor.stop("neighbor")                           -- drop all jobs
actor.leave("woody")                             -- release the object it occupies
```

The usual "go and wait" pattern:

```lua
run(function()
  if not actor.go("woody", "lir/sofa") then return end
  local who, kind, ok = wait_event("actor_done", "woody")
  if kind ~= "go" or ok ~= 1 then log("did not get there") return end
  score.add(10)
end)
```

`actor.go` works if the object has an approach point for that actor (Woody to "his" objects, the neighbor to "his"). For an arbitrary place use `actor.walk`.

### Through a door: `actor.through`

The right way to move an actor into the next room with the real door animation (one entry animation, one exit):

```lua
actor.through("neighbor", "lir/kit")                       -- from lir into kit
actor.through("neighbor", "lir/kit", { run = true, timeout = 300,
  on_done = function(ok) log("went through: " .. tostring(ok)) end })
```

The engine sends exactly one `leave` to the paired destination door `kit/lir` and the game does the rest. Do not send `enter` by hand.

### Multi-step routes: `actor.path`

```lua
actor.path("neighbor", {
  { go = "kit/fridge" },
  { use = "kit/fridge", action = "open" },
  { play = "fear1", wait = 24 },
  { walk = { "lir", 400, 420 } },
  { door = "lir/kit" },                 -- through a door
  { act = "shout0" },
  { wait = 48 },
}, { loop = false, run = false, timeout = 1800, on_done = function(ok) end })
actor.path_stop("neighbor")
```

A stuck or refused step is skipped and logged. A new route replaces the actor's old one; a route ends with the level.

### Puppet: full script control

```lua
actor.puppet("neighbor")           -- moves only by script; the normal routine waits
-- ... actor.walk / go / use commands ...
actor.puppet("neighbor", false)    -- release; the routine resumes from the same step
actor.is_puppet("neighbor")
```

Before `game.win()` / `game.lose()` / `actor.catch_woody()` release your puppets, or the level may hang waiting for jobs.

### Controlling another actor (the player plays the neighbor)

```lua
actor.puppet("neighbor", false)
actor.control("neighbor")          -- clicks and WASD now belong to the neighbor
actor.click_use(true)              -- left click on an object performs a random action of it
actor.controlled()                 -- who is controlled now
actor.control("woody")             -- give Woody back
```

### Catching, locks, items, speed

```lua
actor.catch_woody()                      -- the standard catch scene, level lost
on("woody_caught", function(neighbor, room) return false end)   -- forbid the catch

actor.lock("woody") actor.unlock("woody")
actor.item("woody", "egg")  actor.give("woody", "egg", 2)
actor.speed("woody", "mg0")  actor.set_speed("woody", "mg0", 6)
actor.style("neighbor", "sneak")          -- walk, sneak, run, toilet, bowling, skate, pie
```

### Commands to the neighbor

Commands to a neighbor (`neighbor`, `neighbor2`) work as a reaction: it drops the current step of its schedule, runs the command, then returns to the same step. If it is sitting it stands up first. Catching Woody and `actor.stop` cancel the command.

## 8. Objects

These work from level code.

```lua
object.exists("lir/tv")   object.room("lir/tv")   object.pos("lir/tv")
object.move("lir/tv", 100, 0)           -- offset from the original place (0,0 puts it back)
object.hotspot("lir/tv", "woody")       -- where the actor stands to use it
object.place("lir/tv", "kit")           -- put it in a room (with false: hidden)
object.remove("lir/tv")
object.replace("lir/sofa", "lir/sofa_fartbag")   -- like the pranks do
object.state("lir/tv", "state_name")
object.spawn("kit/tv2", "kit", 300, 420)         -- show an object declared in advance
```

### Attaching and smooth motion

```lua
object.follow("lir/tv", "woody", 40, 0)    -- rides along with Woody, changes rooms with him
object.unfollow("lir/tv")
object.tween("lir/tv", { dx = 100, time = 24, ease = "out_back",
  done = function(name) log("arrived") end })
object.tween("lir/ghost", { alpha = 0, time = 48, done = function(n) object.remove(n) end })
```

`ease` curves: `linear`, `in_quad`, `out_quad`, `in_out_quad`, `in_cubic`, `out_cubic`, `in_out_cubic`, `in_back`, `out_back`, `in_bounce`, `out_bounce`, `out_elastic`, or your own function `t -> fraction`.

### Animation, flags, properties

```lua
object.anim("lir/tv", "on")
object.anim("lir/ghost", "scare", { next = "ms", done = function(name, anim) log("scared") end })
local anim, frame, frames, loop = object.animation("lir/tv")
on("anim_end", function(name, anim) end)

object.flags("lir/tv")
object.has_flag("lir/tv", "spooky")
object.set_flag("lir/tv", "spooky", true)            -- a script-only flag
object.game_flag("lir/closet", "hideout", true)      -- a game flag: container, hideout, singleuse, doorup...
object.set_hotspot("lir/tv", "woody", 300, 420)      -- where the actor stands
```

An unknown animation returns `false` (otherwise the object would become invisible and unclickable).

### A custom cursor

```lua
cursor.define("ghost", "gui/cursor/ghost.tga", 4, 4)       -- init.lua
on("hover", function(name)
  if name ~= "" and object.has_flag(name, "spooky") then return "ghost" end
end)
```

Game cursors: `arrow`, `wait`, `hide`, `camera`, `doorup/right/down/left`, `use`, `usewith`, `move`, `look`, `nocombine`. Colored cursors must be enabled in the game options.

## 9. Custom actions, behaviors, reactions

### Declaring a new action (`init.lua`)

```lua
action.define{ level = "level_peep", object = "kit/window", name = "smoke", actor = "neighbor",
               anim = "look1", next_anim = "ms1", time = 48,
               attrs = { behavior = "smoke_scare", behavioractor = "woody", scare_anim = "fear1" } }
```

`name = "use"` with `click = true` is an action on Woody's ordinary click. An inventory item's name means using that item on the object. Any other name is an action only reachable from a script through `actor.use`.

### Reacting to an action

```lua
action.on("kit/window", "smoke", function(who, object, name) log(who .. " lit up") end)           -- start; false cancels
action.on("kit/window", "smoke", function(who) log(who .. " finished") end, "done")               -- end
action.on(nil, "use", function(who, obj) log(who .. " uses " .. obj) end)                         -- nil = any
```

### Behaviors and triggers

```lua
on("actor_trigger", function(who, behavior, source)
  if behavior == "freeze" then return false end    -- the actor will not get the trigger
end)
actor.trigger("woody", "smoke_scare", "kit/window")     -- send a trigger as the game would

behavior.on("smoke_scare", function(who, source, attr)
  after(0, function() actor.play(who, attr.scare_anim or "fear1") end)
  return false                                          -- the game's own reaction will not run
end)
```

Give actors new jobs through `after(0, ...)`, or the game is still processing the current one.

### Changing action data on the fly

```lua
action.get("kit/window", "peep_no_binoculars", "neighbor")
action.set("kit/window", "peep_no_binoculars", { time = 46, noise = 2 }, "neighbor")
action.set("lir/tv", "use", { actoranim = "use_low" }, "woody")
action.info("kit/window", "smoke")        -- attributes as in XML (including custom ones)
```

A change applies from the next start of the action and lasts until the level is reloaded.

## 10. Score and the end of a level

```lua
score.get()         -- the prank percentage, 0..100
score.add(10)       score.set(0)
goal.set(60)        -- win as soon as score >= 60 (goal.set(0) wins at once; goal.set() restores 100)
game.win()   game.lose()
```

The score is the game's own percentage and the interface follows it. To end a level, release puppets first, then call `game.win()` (best inside a `run` after a short pause):

```lua
actor.control("woody")
actor.puppet("neighbor", false)
run(function() wait(12) game.win() end)
```

Other: `game.level`, `game.build`, `game.ticks()`, `game.start_level("level_sofa")`, `game.options()`, `game.quit()`, `game.read_data("path inside gamedata.bnd")`, `game.logicfps()` (logic ticks per second, stock 12) and `game.logicfps(24)` (set it, 1 to 96, like the `speed_inc` / `speed_dec` keys; `wait`, `after` and `every` count ticks and run faster or slower with it).

## 11. Camera

The level screen is 800x512 and the camera moves over the whole level. Holding it needs Layers99 + WindowAlphaFix (a 32-bit window).

```lua
local x, y = camera.pos()
camera.set(400, 0)                         -- take position and hold
camera.move_to(800, 0, 48, "in_out_quad")  -- a smooth move over 48 ticks
camera.center("lir/tv")                    -- put an object in the middle (true: at once)
camera.follow("neighbor")                  -- track an actor or object
camera.shake(8, 600)                       -- shake: pixels, milliseconds
camera.release()                           -- give the camera back to the game
camera.screen("woody")                     -- screen position
```

When a level ends the camera returns to the game.

## 12. Sound and music

Files come from `sfxdata.bnd` by the paths in `sfxdata.xml`.

```lua
sound.play("sfx/applause.wav", 0.8, 0.5)     -- volume 0..1, pan 0..1
sound.stop("sfx/applause.wav")
sound.jingle("music/jingle_joke.mp3")        -- once, over the music
music.play("music/ingame1_fast.mp3", 500)    -- instead of the game's music (until music.reset)
music.reset()                                -- bring back the game's music
music.stop()
```

Level music without scripts: put `ingame.wav` in the level's folder in `modloader.bnd` (`level_peep/ingame.wav`).

## 13. Input

```lua
input.capture({ "f" })                       -- the game does not see the key, the script does
on("key_down", function(key) if key == "f" then camera.shake(6, 300) end end)
on("mouse_down", function(button, x, y) log(button .. " " .. x .. "," .. y) end)
local x, y = input.mouse()
if input.held("shift") then log("shift is held") end
input.warp(400, 300)                         -- place the cursor
```

Capturing `"mouse_left"` hides both the press and the release from the game. The console key cannot be captured. While the console is open, key events do not arrive.

## 14. Menus and pages

A page is an XML file `dialogs/<name>.xml` inside `gamedata.bnd`. You choose the page name.

`dialogs/hello.xml`:
```xml
<?xml version="1.0"?>
<dialog gfx="gui/ingame/messagebox_low2.tga" offset="20/20">
  <button name="ok" offset="13/18">
    <image name="std"   gfx="gui/ingame/messagebox_ok_std.tga"/>
    <image name="hover" gfx="gui/ingame/messagebox_ok_hover.tga"/>
    <image name="down"  gfx="gui/ingame/messagebox_ok_pressed.tga"/>
  </button>
</dialog>
```

```lua
on("menu_state", function(state)
  if state == 1 then                                   -- main menu
    menu.open("hello", "dialogs/hello.xml")
    menu.tween("hello", nil, { from = { y = -300 }, time = 600, ease = "out_bounce" })   -- drop in from the top
  end
end)
menu.on("hello", "ok", function() menu.close("hello") end)
```

On a level, open pages in the `level_screen` handler. `menu.open` queues the opening; a direct `menu.add_text` right after it may return false, so call it after `menu.is_open` through `ui.after(50, ...)`.

### Handlers and element control

```lua
menu.on(page, "btn", fn)                 -- click
menu.on(page, "btn", fn, "enter")        -- kinds: click, double, rclick, enter, leave, down, up, hold, hover, change, end
menu.on(page, nil, fn)                   -- any button of the page
menu.show(page, "el", true)  menu.hide(page, "el")
menu.move(page, "el", x, y)  menu.place(page, x, y)  menu.pos(page, "el")
menu.tween(page, "el", { x = 100, time = 400, ease = "out_back", delay = 200, done = function() end })
menu.alpha(page, 0.5)  menu.fade(page, 0, 500, "out_quad", function() end)
screen.fade_out(400, function() end)  screen.fade_in(400)
menu.hover("mainmenu", { "start", "quit" }, { dx = 5, glow = 0.25, time = 120 })
```

If a handler of a standard button (`mainmenu`, `options`) returns `false`, the game's action is cancelled.

### Text and fonts

```lua
menu.text("hud", "score", "Score: 42")
menu.color("hud", "score", 255, 200, 0)
menu.font("hud", "score", "menu_big")
menu.align("hud", "score", "center")
menu.add_text("hud", "noise", { x = 20, y = 10, w = 200, h = 20, font = "menu_normal", text = "Noise: 0" })
font.define("huge", "Arial", 40, true)       -- a system font; Cyrillic support depends on the font
font.list()  font.exists("menu_big")
```

Text does not fade with its page; hide it with `menu.hide`.

### Sliders, edit fields, level buttons

```lua
menu.value("options", "volume")            -- read
menu.value("options", "volume", 0.5)       -- set
menu.range("options", "volume", 0, 100, 10)
menu.on("options", "volume", function(v) end, "change")
menu.edit("console", "input", "text")      -- <editcontrol>
menu.level("levels", "level3", "finished") -- disabled, playable, finished, perfect
```

### Markdown and vectors

```lua
menu.markdown("my_help", "body", "# Heading\n\n- item 1\n- item 2\n\n**important**", { x = 20, y = 20, w = 400, size = 14 })
menu.markdown("my_help", "body", game.read_data("docs/help.md"), { x = 20, y = 20, w = 400 })
menu.vector("page", "star", "star", { x = 100, y = 100, w = 40, h = 40, color = { 255, 200, 0 } })
-- shapes: star heart arrow cross check triangle circle square; your own: vector.define; or SVG text/file
local draw = require("draw")   -- draw.rect/circle/polygon/line/bars/plot/pie/svg
```

The renderer draws only vertical edges crisply: draw horizontal outlines as a dashed line of short strokes.

### Your own splash screen

```lua
local ready = false
on("menu_state", function(state)
  if state ~= 0 then return end
  menu.tween("splash", nil, { from = { y = -600 }, time = 900, ease = "out_bounce" })
  ui.after(1500, function() ready = true end)
  ui.after(8000, function() menu.splash_continue() end)
end)
on("splash_leave", function(how) if not ready then return false end end)
```

### Loading screen

`dialogs/loading.xml` (in `gamedata.bnd` or `modloader.bnd`):
```xml
<loading>
  <background image="loading.tga"/>
  <progressbar offset="214/473"><image back="gui/progress_back.tga" front="gui/progress_front.tga"/></progressbar>
</loading>
```
Level files in `modloader.bnd`: `level_x/loading.tga` (background), `loading.wav`, `ingame.wav`, `intro.mp4`, `outro.mp4`.

## 15. Bubbles, dialogs and scenes

### Your own bubbles: `speech`

```lua
local speech = require("speech")
speech.say("neighbor", "Stop right there!", { time = 900 })      -- time in ms
speech.say("woody", "Hmm...")
speech.hide("neighbor")   -- speech.hide() removes all
speech.dialog({
  { "woody", "Good evening." },
  { "neighbor", "You again?!" },
  { fn = function() actor.go("neighbor", "lir/sofa") end },   -- a step with no text
  { wait = 800 },                                              -- a pause, ms
}, function() log("dialog finished") end)
speech.config{ time_min = 1500, time_per_char = 60 }
```

### The game's own bubbles

```lua
on("text_shown", function(owner, object, key)
  if owner == "woody" and object == "lir/sofa" then return false end   -- cancel
  -- return "neighbor" to show it over the neighbor instead
end)
bubble.show("neighbor", "lir/sofa", "description")   -- text from strings.xml (object + key)
bubble.hide("neighbor")
```

`bubble.show` works once at least one bubble has already been shown on the level.

### Scenes: `scene`

A copy of `examples/showcase/scripts/scene.lua`; put it in `scripts/`:

```lua
local scene = require("scene")
scene.play(function()
  scene.meet("woody", "neighbor", { room = "lir", object = "lir/sofa" })   -- both in the room
  scene.camera("woody")
  scene.dialog({
    { "woody", "A lovely evening, isn't it?" },
    { "neighbor", "Your last one." },
  })
  scene.say("neighbor", "Caught you!", 1500)
  scene.catch()                                  -- the standard catch, level lost
end, { name = "duel" })
```

While a scene runs its actors are puppets, `woody_caught` is blocked and `scene.busy()` is true; at the end, on an error or on `level_end` the puppets are released. `scene.wait_until(cond, ticks)` waits for a condition inside a scene.

## 16. Effects

These need Layers99 + WindowAlphaFix and the 32-bit window mode.

```lua
object.effect("neighbor", { alpha = 0.4 })                -- semi-transparent
object.effect("lir/tv", { tint = { 1, 0.4, 0.4 } })       -- reddish
object.effect("lir/tv", { add = { 1, 1, 1 } })            -- a white flash
object.effect("lir/ghost", { blend = "screen", alpha = 0.8 })
object.effect("lir/tv", nil)                              -- remove

object.transform("lir/sofa", { rotate = 20, scale = { 1.3, 0.8 }, flip = "x" })
object.animate("neighbor", { flip = "x", scale = 1.5, time = 500 })
menu.transform("main", "play", { scale = 1.2, rotate = 10 })
menu.animate("main", "play", { rotate = 360, time = 800, from = { rotate = 0 } })

object.crop("lir/tv", { circle = true, r = 40 })
menu.crop(page, el, { reveal = "bottom", amount = 0.4 })   -- a "liquid" level
menu.crop(page, el, { sweep = 0.25, from = 0 })            -- a clock hand
menu.crop(page, el, nil)                                   -- remove
```

An object with `alpha = 0` cannot be clicked.

## 17. Custom objects, doors, actors (`init.lua`)

```lua
-- an object with pictures (frames are in gfxdata.bnd: lir/ghost/ghost1.tga ...)
gfx.define{ level = "level_peep", name = "lir/ghost", room = "lir", x = 420, y = 250, layer = 3,
            frames = { "ghost1.tga", "ghost2.tga" }, type = "loop",
            animations = { scare = { frames = { "scare1.tga" }, type = "oneshot" } },
            region = { x = 420, y = 250, w = 48, h = 64 } }

-- a copy of existing graphics
gfx.define{ level = "level_peep", name = "kit/tv2", gfx = "lir/tv", room = "kit", layer = 3 }

-- a door between rooms
door.define{ level = "level_sofa", from = "kit", to = "bal", gfx = "doorleft", x = 300, y = 0, back_x = -250, back_y = 0 }

-- an object borrowed from another level
object.borrow{ level = "level_sofa", from = "level_peep:lir/tv", name = "kit/tv2", room = "kit", layer = 6 }

-- one more neighbor (up to 6 copies)
actor.define{ level = "level_peep", name = "guard", room = "lir", x = 300, y = 420 }
```

On a level: `object.place("lir/ghost", "lir")`, `object.move`, `object.spawn`. If a frame is missing from the archive the whole object is skipped and the reason is logged. A new actor's route goes into the level's `neighbor_path.json` (`{"actor":"guard","paths":[...]}`).

## 18. XML extensions and the sight tracer

### Custom XML attributes (`init.lua`)

```lua
xml.attribute{ tag = "actor", name = "sight" }       -- <actor name="neighbor" sight="cone"/>
xml.attribute{ tag = "actor", name = "sight_*" }     -- a prefix
xml.on("actor", function(el) log(el.name, el.attrs.sight) end)
```

`<scriptflag name="spooky"/>` in `objects.xml` gives a flag that only scripts can see.

### The sight tracer

```lua
local tracer = require("tracer")
local capture = false
on("woody_caught", function() return capture end)       -- catch only through the cone

tracer.attach("neighbor", { shape = "cone", range = 400, angle = 40, hold = 6,
  eye = { x = 20, y = -150 }, blockers = { "hidden" },
  on_spot = function() capture = true actor.catch_woody() end,
  on_lost = function() capture = false end })
tracer.sees("neighbor")   tracer.detach("neighbor")   tracer.list()
tracer.hidden_in("lir/wardrobe")                       -- register a hiding place
```

Shapes: `cone`, `ray`, `box`, `room`. The events `tracer_spot` / `tracer_lost` fire on the change "unseen -> seen" and back.

## 19. Cutscenes

`dialogs/cutscenes.xml` in `gamedata.bnd`:
```xml
<cutscenes>
  <cutscene name="peep_intro" type="video" file="level_peep/intro2.mp4" on="level.intro" level="level_peep" once="true"/>
  <cutscene name="dream"      type="scene" file="dream" on="menu.start"/>
  <cutscene name="titles"     type="frames" file="cutscenes/titles" fps="12" on="menu.credits"/>
</cutscenes>
```

```lua
cutscene.play("peep_intro")
cutscene.play("dream", { on_done = function(skipped) end })
cutscene.fire("menu.start")
cutscene.seen("peep_intro")  cutscene.reset("peep_intro")  cutscene.list()
```

A scene script `scripts/cutscenes/dream.lua`:
```lua
return function(c)
  c.fade_out(0.5)
  c.camera_to(900, 0, 2)
  c.say("woody", "A lovely evening, isn't it?")
  c.move("neighbor", "lir", 450, 420)
  c.anim("neighbor", "fear1", 1)
  c.sound("sfx/applause.wav")
  c.title("Chapter one", 3)
  c.fade_in(0.5)
  c.wait_until(function() return score.get() >= 10 end, 20)
end
```
Esc skips the clip; the scene then runs to its end instantly.

## 20. Mini-games

```lua
-- hold an item on a target
local hold = require("hold")
hold.start{ cx = 400, cy = 300, radius = 60,
            on_win = function() log("win") end,
            on_lose = function() actor.go("neighbor", "lir") end }

-- crowbar (dexterity): the mini-game runs BEFORE the action
local crowbar = require("crowbar")
crowbar.start{ on_win = function() actor.use("woody", "lir/tv", "use") end,
               on_lose = function() log("lose") end }
```

Sources: `examples/showcase/scripts/crowbar.lua` (see `level_peep.lua`: the click on the TV is taken over with `input.capture`).

## 21. Saving data

```lua
local wins = store.get("wins", 0)
store.set("wins", wins + 1)        -- a number, text, yes/no or a table of those
store.save()                       -- to disk now (otherwise at the end of the level)
state.counter = (state.counter or 0) + 1   -- only for the length of the level
```

## 22. Whole examples

### Example 1. The neighbor smokes at the window, Woody gets scared

`init.lua`:
```lua
action.define{ level = "level_peep", object = "kit/window", name = "smoke", actor = "neighbor",
               anim = "look1", next_anim = "ms1", time = 48,
               attrs = { behavior = "smoke_scare", behavioractor = "woody", scare_anim = "fear1" } }
```
`scripts/levels/level_peep.lua`:
```lua
after(480, function() actor.use("neighbor", "kit/window", "smoke") end)    -- after ~40 s

action.on("kit/window", "smoke", function(who) log(who .. " lit up") end)
action.on("kit/window", "smoke", function(who)
  actor.play("woody", "fear1", { next = "ms0" })
  score.add(5)
end, "done")
```

### Example 2. A chase: the neighbor chases Woody from room to room

```lua
local chasing = true
run(function()
  while chasing do
    local room = actor.room("woody")
    local cur  = actor.room("neighbor")
    if room and cur and cur ~= room then
      local door = cur .. "/" .. room
      if object.exists(door) then
        local finished = false
        actor.through("neighbor", door, { run = true, timeout = 300, on_done = function() finished = true end })
        for _ = 1, 150 do wait(3) if finished or not chasing then break end end
      else
        actor.walk("neighbor", room, 450, 420, true)
      end
    end
    wait(24)
  end
end)
on("level_end", function() chasing = false end)
```

### Example 3. The first catch is cancelled, a second player controls the neighbor

```lua
local state_ = "idle"
on("woody_caught", function()
  if state_ == "idle" then
    state_ = "control"
    run(function()
      camera.shake(12, 1500)
      score.set(0)
      actor.puppet("neighbor") actor.stop("neighbor")
      wait(24)
      actor.puppet("neighbor", false)
      actor.control("neighbor")           -- now the player catches Woody himself
    end)
    return false
  elseif state_ == "control" then
    actor.control("woody")
    run(function() wait(12) score.set(100) game.win() end)
    return false
  end
end)
```

### Example 4. A ghost after the sofa

`init.lua`: `gfx.define{ level="level_peep", name="lir/my_ghost", x=420, y=250, layer=3, frames={"ghost1.tga","ghost2.tga"}, type="loop", region={x=420,y=250,w=48,h=64} }`

```lua
run(function()
  if not actor.go("woody", "lir/sofa") then return end
  local who, kind, ok = wait_event("actor_done", "woody")
  if kind ~= "go" or ok ~= 1 then return end
  score.add(10)
  object.place("lir/my_ghost", "lir")
  object.tween("lir/my_ghost", { alpha = 0, time = 96, done = function(n) object.remove(n) end })
end)
```

### Example 5. A menu button during a level

```lua
on("level_screen", function()
  menu.open("tools", "dialogs/tools.xml")
end)
menu.on("tools", "boom", function()
  after(0, function()
    camera.shake(10, 500)
    actor.stop("neighbor")
    actor.play("neighbor", "fear1")
    score.add(5)
  end)
end)
```

### Example 6. A Markdown help window on F8

```lua
local open = false
on("key_down", function(k)
  if k ~= "f8" then return end
  if open then menu.close("help") open = false return end
  menu.open("help", "dialogs/help.xml")
  menu.markdown("help", "body", game.read_data("docs/help.md"), { x = 20, y = 20, w = 400, size = 14 })
  open = true
end)
```

## 23. Debugging and common mistakes

- **Debug mode:** in the console `debug.mode()` toggles an overlay (actors, objects, tracers, hitboxes); `debug.mode("hitboxes")` toggles one layer.
- **Read the log** `lastet.log`: script errors with file and line, and the reasons a declaration was skipped (no frame, no room).
- A function returned `false`/`nil`: a typo in a name, or the call is not from level code. Wrap it in `after(0, ...)`.
- A declaration does not work: it is not in `init.lua`, or the level was not loaded again (Ctrl+F5 reloads scripts only).
- A page does not open: the log says `menu.open(...): ... not found`; check `dialogs/name.xml` in `gamedata.bnd` and that there is no old same-named copy in `modloader.bnd`.
- Effects are invisible: they need Layers99 + WindowAlphaFix and the 32-bit window mode (the log shows `EFFECT FALLBACK` / `BLEND WAITING`).
- An actor is "stuck" in a door: you sent `enter` by hand. Use `actor.through`.
- The level hangs after `game.win()`: puppets or a controlled neighbor were not released (`actor.puppet(.., false)`, `actor.control("woody")`).
- Checking `actor_done` success: `ok == 1`, not `if ok then`.
- A neighbor with a schedule: do not cancel `actor_job` without need, the schedule may stop.
- The engine's Lua prelude (`ScriptPrelude.h` and others) is compiled into `ScriptEnginemod.dll`: after editing it rebuild with `build.cmd` and copy the DLL into `bin84` while the game is closed.

## 24. Cheat sheet

```
Events:    on(ev, fn[, filter]) off(id) emit(ev, ...)
Time:      after(t, fn) every(t, fn) cancel(id) | ui.after(ms, fn) ui.every(ms, fn)
Scenes:    run(fn) wait(t) wait_event(ev[, filter])
Actors:    actor.room/pos/anim/using/busy/list/exists/info
           actor.walk/go/use/act/play/stop/leave/through/path/path_stop
           actor.puppet/control/lock/unlock/catch_woody/trigger/item/give/speed/style
Objects:   object.exists/room/pos/move/place/remove/replace/state/spawn/hotspot
           object.follow/unfollow/tween/anim/animation/effect/transform/animate/crop
           object.flags/has_flag/set_flag/game_flag/set_hotspot
Actions:   action.define/on/get/set/info/list  behavior.on/info
Score:     score.get/add/set  goal.set  game.win/lose/start_level/logicfps
Camera:    camera.pos/size/set/move_to/center/follow/shake/release/screen
Sound:     sound.play/stop/jingle  music.play/reset/stop
Input:     input.capture/mouse/held/warp  events key_*/mouse_*/wheel
Menu:      menu.open/close/is_open/on/show/hide/move/place/tween/alpha/fade/hover
           menu.text/color/font/align/add_text/markdown/vector/value/range/edit/level
Text:      speech.say/dialog/hide  scene.play/meet/dialog/say/catch  bubble.show/hide
Data:      store.get/set/save  state  require("module")
Declarations (init.lua): gfx.define door.define object.borrow actor.define action.define xml.attribute cursor.define font.define vector.define
```

Full reference: `source/mod/script-engine/REFERENCE.ru.md` (Russian). How the game works and its file formats: `source/mod/script-engine/FORMATS.ru.md` and the `decompile/` folder.

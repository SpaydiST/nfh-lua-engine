-- In-game smoke test (require("smoke")). Started only by RunSmoke.ps1, which puts ["smoke"]=true
-- (and optionally ["smoke_level"]="level_peep") into the profile's store.lua for one run.
--
-- Walks: splash -> main menu -> game.start_level -> checks inside the level -> game.quit().
-- Every check writes "SMOKE ok <name>" or "SMOKE FAIL <name> <detail>" to the mod log, the end
-- writes "SMOKE RESULT pass=N fail=M". A check that raises an error counts as FAIL.
-- The level must be open in the player's profile (game.start_level refuses a locked one).
local smoke = { pass = 0, fail = 0, done = false }
local LEVEL = store.get("smoke_level", "level_peep")
local ENDING = store.get("smoke_end", "duel")   -- duel | win | goal | lose

local function check(name, ok, detail)
  if ok then
    smoke.pass = smoke.pass + 1
    log("SMOKE ok " .. name)
  else
    smoke.fail = smoke.fail + 1
    log("SMOKE FAIL " .. name .. (detail ~= nil and (" " .. tostring(detail)) or ""))
  end
end
-- check_call(name, fn): fn returns ok [, detail]; an error is a FAIL with the message.
local function check_call(name, fn)
  local ok, res, detail = pcall(fn)
  if not ok then check(name, false, res) else check(name, res == true, detail) end
end

local function finish(reason)
  if smoke.done then return end
  smoke.done = true
  if reason then check("run completes", false, reason) end
  log(string.format("SMOKE RESULT pass=%d fail=%d", smoke.pass, smoke.fail))
  game.quit()
end

-- The whole run is bounded: a stuck game is reported, then closed.
ui.after(240000, function() finish("timeout: stopped at '" .. tostring(smoke.stage) .. "'") end)

-- Menu part: no game ticks run here, so timers are interface timers.
smoke.stage = "splash"
on("menu_state", function(state)
  if smoke.done then return end
  if state == 0 then
    ui.after(2500, function() if menu.is_open("splash") then menu.splash_continue() end end)
  elseif state == 1 and smoke.stage ~= "level" then
    smoke.stage = "mainmenu"
    check("main menu reached", true)
    ui.after(1000, function()
      check_call("game.start_level accepted", function()
        local ok = game.start_level(LEVEL)
        if ok then smoke.stage = "level" end
        return ok, LEVEL .. " (is it open in the profile?)"
      end)
      if smoke.stage ~= "level" then finish() end
    end)
  end
end)

-- Level part: game ticks run, so run()/wait() work.
on("level_start", function(name)
  if smoke.done then return end
  check("level_start event", name == LEVEL, name)
  run(function()
    smoke.stage = "level checks"
    -- levels with a roaming neighbor: keep him from catching Woody during the checks
    if LEVEL ~= "level_peep" then pcall(actor.lock, "neighbor", true) pcall(actor.lock, "neighbor2", true) end
    wait(60)
    check_call("game.level", function() return game.level == LEVEL, game.level end)
    check_call("game ticks advance", function() return game.ticks() > 0, game.ticks() end)
    check_call("actors exist", function() return actor.exists("woody") and actor.exists("neighbor"), table.concat(actor.list(), ",") end)
    -- other levels: only the verdict (a roaming neighbor catches Woody within ~25 s, which ends a longer run)
    if LEVEL ~= "level_peep" then
      local m
      on("level_mode", function(x) m = x end)
      if ENDING == "lose" then check_call("game.lose", game.lose) else check_call("game.win", game.win) end
      for _ = 1, 600 do if m == "won" or m == "lost" then break end wait(1) end
      local want = ENDING == "lose" and "lost" or "won"
      check("level_mode " .. want, m == want, "got " .. tostring(m))
      finish()
      return
    end
    check_call("controlled actor", function() return actor.controlled() == "woody", actor.controlled() end)
    for _ = 1, 60 do local r = actor.room("woody") if type(r) == "string" and r ~= "" then break end wait(1) end
    check_call("actor room", function() local r = actor.room("woody") return type(r) == "string" and r ~= "", r end)
    check_call("camera", function() local x = camera.pos() return math.type(x) ~= nil, x end)
    for _ = 1, 400 do if #object.list() > 0 then break end wait(1) end   -- the object registry fills a moment after the start
    check_call("objects listed", function() return #object.list() > 0, #object.list() .. " / by name " .. #object.list(LEVEL) .. " / level " .. tostring(game.level) end)
    check_call("state table", function() state.smoke = 1 return state.smoke == 1 end)
    check_call("store round trip", function() store.set("smoke_probe", 7) return store.get("smoke_probe") == 7 end)

    -- Text bubble over Woody (key from the level's strings.xml).
    check_call("bubble.show", function()
      for _ = 1, 20 do                                   -- the scene may not be known right at the start
        if bubble.show("woody", "lir/sofa", "description") then return true end
        wait(30)
      end
      return false, "scene visitor unknown"
    end)
    wait(20)
    check_call("bubble.hide", function() return bubble.hide("woody") end)
    -- The game's own bubble with any text (native hook on the scene bubble).
    check_call("bubble.say", function() return bubble.say("woody", "Smoke test: any text in the native bubble") end)
    wait(30)
    check_call("bubble.say hide", function() return bubble.hide("woody") end)
    check_call("bubble.say cloud", function() return bubble.say("woody", "Smoke test: the cloud bubble assembled by the game from your sprites, longer text", { look = "cloud" }) end)
    wait(40)
    check_call("bubble.say cloud hide", function() return bubble.hide("woody") end)

    -- speech.say (the cloud assembled by the game): shows, stays active, goes away.
    check_call("speech bubble", function()
      local speech = require("speech")
      if not speech.say("woody", "Smoke test", { time = 600 }) then return false, "bubble.say refused" end
      return speech.active("woody"), "speech bubble not active"
    end)
    wait(18)
    check_call("speech bubble closes", function() return not require("speech").active("woody") end)

    -- Woody and the neighbor talk (speech.dialog): every line plays, then on_done runs. Nobody walks anywhere.
    local talked = false
    require("speech").dialog({
      { "woody", "Good evening.", time = 700 },
      { "neighbor", "You again?!", time = 700 },
      { "woody", "Just passing by...", time = 700 },
    }, function() talked = true end)
    for _ = 1, 400 do if talked then break end wait(1) end
    check("dialog played to the end", talked, "on_done never ran")

    -- A menu page over the level.
    check_call("menu.open page", function() return menu.open("mods", "dialogs/mods.xml") end)
    wait(30)
    check_call("menu page is open", function() return menu.is_open("mods") end)
    menu.close("mods")

    -- Scene layer: a short scene (one line of dialog) runs, reports busy, then releases.
    local scene = require("scene")
    local ran = false
    -- a scene releases the actors it held, which lets a roaming neighbor catch Woody: peep only
    if LEVEL == "level_peep" then
    check_call("scene.play", function()
      return scene.play(function() scene.say("woody", "Scene check", 700) ran = true end, { name = "smoke" })
    end)
    check("scene is busy while it runs", scene.busy(), "busy() false right after play")
    for _ = 1, 600 do if ran then break end wait(1) end
    wait(5)
    check("scene ran and released", ran and not scene.busy(), "ran=" .. tostring(ran))
    end

    -- Sound and music (the files are the game's own).
    check_call("sound.play", function() return sound.play("sfx/applause.wav", 0.4) end)
    check_call("sound.jingle", function() return sound.jingle("music/jingle_joke.mp3") end)
    check_call("music.play / reset", function()
      local ok = music.play("music/ingame1_fast.mp3", 200)
      wait(30)
      return ok and music.reset(), "music.play=" .. tostring(ok)
    end)

    -- Score and goal round trips (the score is the level's percentage).
    check_call("score.set/get/add", function()
      local a = score.set(25)
      local b = score.add(5)
      return a == 25 and b == 30 and score.get() == 30, tostring(a) .. "," .. tostring(b) .. "," .. tostring(score.get())
    end)
    check_call("goal.set/get", function()
      local was = goal.get()
      goal.set(40)
      local now = goal.get()
      goal.set()
      return was == 100 and now == 40 and goal.get() == 100, tostring(was) .. "," .. tostring(now)
    end)

    -- The ending (chosen by ["smoke_end"]; the level never goes on after it).
    local mode
    on("level_mode", function(m) mode = m end)
    if ENDING == "duel" then
      -- the whole duel scene: both meet, talk, scene.catch() starts the game's caught scene (fear, kill)
      check_call("duel.play", function() return require("duel").play() end)
      local seen = false
      for _ = 1, 4000 do
        if tostring(actor.anim("woody")) == "fear1" or tostring(actor.anim("neighbor")):find("kill") then seen = true break end
        wait(1)
      end
      check("duel ends in the caught scene", seen, "no fear/kill animation")
    elseif ENDING == "clone" then
      -- a new actor from actor.define (init.lua) walks the route written for it in neighbor_path.json
      check_call("guard exists", function() return actor.exists("guard") == true end)
      local rooms, x0, moved = {}, nil, false
      for _ = 1, 3000 do
        local r = actor.room("guard")
        if r then rooms[r] = true end
        local px = actor.pos("guard")
        if x0 == nil then x0 = px elseif px ~= x0 then moved = true break end
        wait(1)
      end
      check("guard walks its path", moved, "stayed at " .. tostring(x0))
      log("SMOKE guard room " .. tostring(actor.room("guard")))
    elseif ENDING == "draw" then
      check_call("open draw page", function() return menu.open("help", "dialogs/help.xml") end)
      for _ = 1, 120 do if menu.is_open("help") then break end wait(1) end
      check_call("draw bars", function()
        local d = require("draw")
        d.rect("help", "back", 0, 0, 470, 330, { 30, 30, 40 })
        d.bars("help", "bars", { 80, 50, 110, 30 }, { x = 20, y = 20, w = 200, h = 120 })
        d.pie("help", "pie", { 5, 3, 2, 1 }, { cx = 340, cy = 80, r = 60 })
        d.plot("help", "plot", { 10, 40, 25, 70, 55, 90 }, { x = 20, y = 180, w = 200, h = 120, fill = { 40, 70, 120 } })
        d.circle("help", "disc", 340, 240, 40, { 240, 200, 60 })
        d.polygon("help", "tri", { { 300, 300 }, { 380, 300 }, { 340, 250 } }, { 200, 50, 50 })
        return true
      end)
      wait(240)
    elseif ENDING == "vec" then
      -- vector pictures: own table shape on a page, a library shape that follows Woody, an svg file
      local follow
      check_call("object.vector follows woody", function() follow = object.vector("woody", "heart", { y = -150, x = -15, w = 30 }) return follow ~= nil end)
      check_call("menu.vector table shape", function()
        return menu.vector("vector_overlay", "flag", {
          viewBox = { 0, 0, 100, 60 }, fill = "#f0c040", stroke = "#603010", width = 2,
          { "rect", x = 0, y = 0, w = 100, h = 60 }, { "circle", cx = 50, cy = 30, r = 20, fill = "#c03030" },
          { "line", x1 = 0, y1 = 0, x2 = 100, y2 = 60, stroke = "#203060" },
        }, { x = 30, y = 120, w = 150 }) ~= nil
      end)
      check_call("menu.vector library + svg", function()
        menu.vector("vector_overlay", "star", "star", { x = 200, y = 120, w = 80 })
        menu.vector("vector_overlay", "logo", "docs/logo.svg", { x = 300, y = 120, w = 80 })
        return #vector.shapes() >= 8
      end)
      wait(300)
      check_call("overlay is open", function() return menu.is_open("vector_overlay") end)
      follow.remove()
    elseif ENDING == "xml" then
      -- <markdown file> and <vector file> inside dialogs/help.xml
      check_call("open page with <markdown>/<vector>", function() return menu.open("help", "dialogs/help.xml") end)
      wait(300)
      check_call("xml page is open", function() return menu.is_open("help") end)
    elseif ENDING == "ext" then
      -- custom XML attributes (xml.attribute in init.lua) written in level.xml by mods/demo reach the script
      local found
      for _, el in ipairs(xml.elements()) do if el.tag == "actor" and el.name == "neighbor" then found = el end end
      check("xml.elements finds the neighbor", found ~= nil, "nothing")
      check("attributes arrive", found and found.attrs.sight == "cone" and found.attrs.sight_range == "400" and found.attrs.sight_angle == "50",
        found and table.dump(found.attrs) or "-")
      check("room is the parent", found and found.parent == "lir", found and tostring(found.parent) or "-")
    elseif ENDING == "sight" then
      -- the cone from level.xml (mods/demo) is attached; put Woody in front of the neighbor and out of sight, expect spot / lost
      local tracer = require("tracer")
      check("tracer attached from XML", tracer.list()[1] == "neighbor", table.concat(tracer.list(), ","))
      local spot, lost = 0, 0
      on("tracer_spot", function() spot = spot + 1 end)
      on("tracer_lost", function() lost = lost + 1 end)
      local t = tracer.get("neighbor")
      if t then t.on_spot = nil end
      pcall(actor.lock, "neighbor", true)
      local room = actor.room("neighbor")
      local nx, ny = actor.pos("neighbor")
      pcall(actor.puppet, "woody", true)
      check_call("woody next to the neighbor", function() return actor.walk("woody", room, nx + 150, ny) end)
      for _ = 1, 600 do if spot > 0 then break end wait(1) end
      check("cone spots woody in front of the neighbor", spot > 0, "no spot")
      check_call("woody walks away", function() return actor.walk("woody", room, nx + 560, ny) end)
      for _ = 1, 600 do if lost > 0 then break end wait(1) end
      check("cone loses woody beyond its range", lost > 0, "no lost")
      pcall(actor.puppet, "woody", false)
    elseif ENDING == "debug" then
      -- debug.mode(): actors, objects and the neighbor's tracer drawn over the level, then switched off again
      pcall(actor.lock, "neighbor", true)
      pcall(actor.puppet, "woody", true)
      pcall(actor.walk, "woody", "lir", 400, 420)
      for _ = 1, 900 do if actor.room("woody") == "lir" then break end wait(1) end
      pcall(camera.center, "woody", true)
      wait(60)
      check_call("debug.mode on", function() return debug.mode(true) == true end)
      for _ = 1, 120 do if menu.is_open("debug_overlay") then break end wait(1) end
      check("overlay page is open", menu.is_open("debug_overlay"), "closed")
      wait(300)
      check("still on after 5 s", debug.mode() == false and debug.mode(true) == true, "toggle broken")
      wait(120)
      check_call("debug.mode off", function() return debug.mode(false) == false end)
      wait(30)
      check("overlay page is closed", not menu.is_open("debug_overlay"), "still open")
    elseif ENDING == "md" then
      -- a Markdown help page over the level, left on screen for a moment (the screenshot is taken from outside)
      check_call("help page (menu.markdown)", function() return require("help").show() end)
      wait(240)
      check_call("help page is open", function() return menu.is_open("help") end)
    else
      -- on levels where the neighbor roams, keep him from catching Woody before the verdict
      pcall(actor.lock, "neighbor", true) pcall(actor.lock, "neighbor2", true)
      if ENDING == "win" then check_call("game.win", game.win)
      elseif ENDING == "lose" then check_call("game.lose", game.lose)
      else score.set(10) check_call("goal.set(10) wins", function() return goal.set(10) end) end
      for _ = 1, 600 do if mode == "won" or mode == "lost" then break end wait(1) end
      local want = ENDING == "lose" and "lost" or "won"
      check("level_mode " .. want, mode == want, "got " .. tostring(mode))
    end

    finish()
  end)
end)

return smoke

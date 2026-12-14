-- Scene layer: small cutscenes (actors meet, talk, someone gets caught) in a few lines.
--
--   local scene = require("scene")
--   scene.play(function()                                   -- runs like run(): blocking helpers below are allowed
--     scene.meet("woody", "neighbor", { room = "lir", object = "lir/sofa" })
--     scene.camera("woody")
--     scene.dialog({
--       { "woody",    "Lovely evening, isn't it?" },
--       { "neighbor", "For you it's the last one." },
--     })
--     scene.catch()                                          -- the game's own caught scene, level is lost
--   end)
--
-- While a scene runs: actors it moved are puppets (they stand where told instead of following their routes),
-- the game's "woody_caught" question is answered "no", scene.busy() is true. When the scene ends (also on an
-- error or level_end) the puppets are released. Errors inside the scene are logged with the scene's name.
local scene = {}
local running, name, puppets, hold = false, nil, {}, false

on("woody_caught", function() if hold then return false end end)

function scene.busy() return running end

local function wait_until(cond, ticks)
  for _ = 1, ticks do if cond() then return true end wait(1) end
  return false
end
scene.wait_until = wait_until

local function need_scene(fn)
  if not running then error(fn .. ": call it inside scene.play(function() ... end)", 3) end
end

local function take(who)                      -- puppet an actor once
  if not puppets[who] then
    if not actor.exists(who) then error("scene: no actor '" .. tostring(who) .. "' in this level", 3) end
    actor.puppet(who)
    puppets[who] = true
  end
end

local function finish()
  for who in pairs(puppets) do pcall(actor.puppet, who, false) end
  puppets, running, hold, name = {}, false, false, nil
end

-- scene.play(fn [, { name = "..." }]): starts the scene; false when another one runs or no level is open.
function scene.play(fn, opts)
  if type(fn) ~= "function" then error("scene.play: the first argument must be a function", 2) end
  if running or game.level == nil or game.level == "" then return false end
  running, hold, name = true, true, (opts and opts.name) or "scene"
  run(function()
    local ok, err = pcall(fn)
    if not ok then log("scene '" .. tostring(name) .. "' failed: " .. tostring(err)) end
    if running then finish() end
  end)
  return true
end

-- scene.meet(a, b [, { room, object, side, timeout }]): a walks to `object` (or stands in `room`), b comes next to a.
-- Both end up in `room`. Returns true when both arrived, false after the timeout (ticks, default 1500 each).
function scene.meet(a, b, opts)
  need_scene("scene.meet")
  opts = opts or {}
  local room, object, limit = opts.room, opts.object, opts.timeout or 1500
  if not room and not object then error("scene.meet: give room and/or object", 2) end
  take(a) take(b)
  if object then
    actor.go(a, object, true)
    room = room or object:match("^(.-)/")
  else
    actor.walk(a, room, opts.x or 450, opts.y or 420, true)
  end
  if not wait_until(function() return actor.room(a) == room end, limit) then return false end
  wait(opts.settle or 70)                       -- a walks the last steps
  local ax, ay = actor.pos(a)
  local gap = opts.side or ((ax or 0) < 450 and 130 or -130)   -- stay on screen: step to the roomier side
  actor.walk(b, room, (ax or 400) + gap, ay or 420, true)
  if not wait_until(function() return actor.room(b) == room end, limit) then return false end
  wait(opts.settle or 100)
  return true
end

-- scene.camera(who [, instant]): camera on an actor (instant by default).
function scene.camera(who, instant)
  need_scene("scene.camera")
  camera.center(who, instant ~= false)
  wait(20)
end

-- scene.dialog(lines): { { who, text [, time = ms] }, ... }; returns when every line has been shown.
function scene.dialog(lines, timeout)
  need_scene("scene.dialog")
  local done = false
  local shaped = {}
  for i, l in ipairs(lines) do shaped[i] = { l[1], l[2], time = l.time or (1100 + 45 * #tostring(l[2])) } end
  require("speech").dialog(shaped, function() done = true end)
  return wait_until(function() return done end, timeout or 1800)
end

-- scene.say(who, text [, ms]): one line.
function scene.say(who, text, ms)
  return scene.dialog({ { who, text, time = ms } })
end

-- scene.catch(): puppets are released and the game's own caught scene starts (fear, kill, FAILED).
function scene.catch()
  need_scene("scene.catch")
  hold = false
  for who in pairs(puppets) do actor.puppet(who, false) end
  puppets = {}
  return actor.catch_woody()
end

on("level_end", function() if running then finish() end end)

return scene

-- Speech bubbles over any actor, with any text, and dialogs (require("speech")).
--
-- Both bubbles are drawn by the game's scene (like its own bubble): Woody gets the game's grey bubble,
-- the other actors the cloud assembled from your sprites (gui/ingame/cloud_*.tga, made by make_speech_art.py).
-- The text is any string, no strings.xml.
--
--   local speech = require("speech")
--   speech.say("neighbor", "Who is there?!")
--   speech.say("woody", "Hmm...", { time = 2500, on_done = function() end, mode = "cloud" })
--   speech.hide("neighbor")
--   speech.dialog({
--     { "woody", "Good evening." },
--     { "neighbor", "You again?!" },
--     { fn = function() actor.go("neighbor", "lir/sofa") end },          -- a step without text
--     { wait = 800 },                                                    -- a pause (ms)
--   }, function() log("dialog finished") end)
--
-- Options of say: time (ms), mode ("cloud" / "native"), on_done.
-- speech.config: actor_mode (per-actor look), mode (default look), time_min, time_per_char (show time = max(time_min, time_per_char * characters), ms).
local speech = {}

speech.config = {
  time_min = 1800, time_per_char = 70,
  actor_mode = { woody = "native" },   -- Woody: the game's grey bubble; the others: mode
  via = {},      -- actor -> another scene object that shows his bubble, e.g. { neighbor = "woody" } (moved over him each frame; tried, the game still draws it over Woody)
  mode = "cloud",                      -- "cloud": your sprites, assembled by the game; "native": the game's grey bubble
}

local live = {}

local function length(text) return utf8.len(text) or #text end

local function drop(b, finished)
  if live[b.actor] ~= b then return end
  live[b.actor] = nil
  if b.timer then ui.cancel(b.timer) end
  bubble.hide(b.real or b.actor)
  if finished and b.on_done then b.on_done() end
end

-- The level can hold two actors of one kind ("neighbor" and "neighbor2"); the one standing in Woody's room
-- is the one the player sees, so the bubble goes over him. actor.room() answers only on game ticks, while the
-- lines of a dialog are timed by interface timers, so the rooms are copied every game tick.
local rooms, ticker = {}, nil
local function track()
  for _, who in ipairs({ "woody", "neighbor", "neighbor2" }) do
    local r = actor.exists(who) and actor.room(who) or nil
    rooms[who] = type(r) == "string" and r ~= "" and r or nil
  end
end
local function ensure_tracking()
  if ticker then return end
  ticker = every(1, track)
end
on("level_start", function() rooms = {} ticker = nil ensure_tracking() end)
on("level_end", function() if ticker then cancel(ticker) ticker = nil end rooms = {} end)
pcall(ensure_tracking)

local function resolve(who)
  local here = rooms.woody
  if who == "woody" or not here or rooms[who] == here then return who end
  for i = 2, 2 do
    local other = who .. i
    if rooms[other] == here then return other end
  end
  return who
end

-- Shows a bubble over the actor (replacing his earlier one). Returns true when the scene showed it.
function speech.say(who, text, o)
  if type(who) ~= "string" or who == "" then error("speech.say(actor, text [, options]): actor name expected", 2) end
  o = o or {}
  text = tostring(text or "")
  local c = speech.config
  if live[who] then drop(live[who], false) end
  local mode = o.mode or (o.native and "native") or (c.actor_mode and c.actor_mode[who]) or c.mode
  local real = resolve(who)
  if not bubble.say(real, text, { look = mode == "cloud" and "cloud" or nil, via = c.via and c.via[who] }) then return false end
  local b = { actor = who, real = real, on_done = o.on_done }
  live[who] = b
  b.timer = ui.after(o.time or math.max(c.time_min, c.time_per_char * length(text)), function() b.timer = nil drop(b, true) end)
  return true
end

function speech.hide(who)
  if who == nil then
    local all = {}
    for _, b in pairs(live) do all[#all + 1] = b end
    for _, b in ipairs(all) do drop(b, false) end
  elseif live[who] then drop(live[who], false) end
end

function speech.active(who) return live[who] ~= nil end

-- Plays lines one after another. A line: { actor, text, time =, dx =, lift =, color = }, { fn = function },
-- { wait = ms }. Returns an object with :cancel(). on_done runs after the last line.
function speech.dialog(lines, on_done)
  if type(lines) ~= "table" then error("speech.dialog(lines [, on_done]): a list of lines expected", 2) end
  local d = { index = 0, cancelled = false }
  local function step()
    if d.cancelled then return end
    d.index = d.index + 1
    local line = lines[d.index]
    if not line then if on_done then on_done() end return end
    if line.fn then line.fn() end
    if line.wait then ui.after(line.wait, step) return end
    local who, text = line.actor or line[1], line.text or line[2]
    if who and text then
      if not speech.say(who, text, { time = line.time, lift = line.lift, color = line.color, on_done = function() ui.after(150, step) end }) then step() end
    else
      step()
    end
  end
  function d:cancel() self.cancelled = true speech.hide() end
  step()
  return d
end

-- Bubbles belong to the level: gone when it ends.
on("level_end", function() speech.hide() end)

return speech

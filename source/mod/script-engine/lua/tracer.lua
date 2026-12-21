-- Vision tracer ("eye"): an actor looks along a ray, a cone or a box, or watches a whole room, and scripts are told
-- when someone gets into sight or out of it. Level scripts only; everything ends with the level.
--
--   local tracer = require("tracer")
--   tracer.attach("neighbor", {
--     shape  = "cone",              -- "cone" | "ray" | "box" | "room"   (room: sees everything in the room he is in)
--     range  = 400,                 -- how far, room pixels
--     angle  = 50,                  -- cone: half-angle in degrees      (box/ray: see height)
--     height = 120,                 -- box: full height; ray: thickness
--     eye    = { x = 20, y = -150 },-- eye relative to the feet; x is flipped with the facing
--     target = "woody",             -- who is looked for (default woody)
--     facing = "auto",              -- "auto" (the way he walked last) | "left" | "right" | function(actor) -> -1|1
--     hold   = 1,                   -- ticks the target must stay in sight before "spotted"
--     blockers = { "hidden" },      -- "hidden" (target is inside a hiding object) | function(actor, target) -> true when the view is blocked
--     on_spot = "catch",            -- function(actor, target) | "catch" (actor.catch_woody) | { path = {steps} } (actor.path)
--     on_lost = function(actor, target) end,
--   })
--   tracer.sees("neighbor")                   -- true while the target is in sight
--   tracer.detach("neighbor")  tracer.list()  tracer.facing("neighbor")
--   tracer.hidden_in("lir/wardrobe", ...)     -- objects Woody hides in (used by the "hidden" blocker)
--
-- Guard modes: shape "room" with mode = "present" (default for room: caught as soon as both are in the room; he may walk
-- freely in other rooms) or shape "cone"/"ray"/"box" (caught only inside the tracer: Woody may walk in the room until seen).
-- Events (on("tracer_spot", fn(actor, target)), on("tracer_lost", ...)) are raised too, and the tracer shows in debug.mode().
--
-- XML: <actor name="neighbor" sight="cone" sight_range="400" sight_angle="50" sight_on="catch"/> attaches one at level
-- start (the attributes are declared by the module; sight_height, sight_eye_x, sight_eye_y, sight_hold, sight_blockers
-- (comma list), sight_facing, sight_target work as well).
local tracer = {}
local list = {}               -- actor -> tracer
local order = {}              -- actor names, attach order
local hiding = {}             -- object name -> true
local last = {}               -- actor -> { room, x, dir }
local owner_level            -- level the lists belong to
tracer.shapes = { cone = true, ray = true, box = true, room = true }

local tick_id, end_id
local function reset()
  list, order, last, hiding, owner_level = {}, {}, {}, {}, nil
  if tick_id then off(tick_id) tick_id = nil end
  if end_id then off(end_id) end_id = nil end
end
local function ensure_level()
  if owner_level ~= game.level then reset() owner_level = game.level end
  if not end_id then end_id = on("level_end", reset) end
end

function tracer.hidden_in(...)
  ensure_level()
  for _, name in ipairs({ ... }) do hiding[name] = true end
end

local function hidden(target)
  local using = actor.using(target)
  if type(using) == "string" and using ~= "" then
    if hiding[using] then return true end
    local tail = using:match("([^/]+)$") or using
    if tail:find("hid", 1, true) or tail:find("wardrobe", 1, true) or tail:find("closet", 1, true) then return true end
  end
  local anim = tostring(actor.anim(target) or "")
  return anim:find("^hide") ~= nil or anim:find("hidden", 1, true) ~= nil
end

local function direction(name, t, sampled)
  if type(t.facing) == "function" then
    local ok, d = pcall(t.facing, name)
    if ok and (d == 1 or d == -1) then return d end
  elseif t.facing == "left" then return -1
  elseif t.facing == "right" then return 1 end
  return sampled and sampled.dir or 1
end
local function sample(name, room, x)
  local s = last[name] or { dir = 1 }
  if room and x and s.room == room and s.x then
    if x > s.x then s.dir = 1 elseif x < s.x then s.dir = -1 end
  end
  s.room, s.x = room, x
  last[name] = s
  return s
end
function tracer.facing(name)
  local t = list[name]
  local s = last[name]
  return t and (t.dir or direction(name, t, s)) or (s and s.dir)
end

-- Is the target point inside the shape? Pure geometry: the eye (ex, ey), facing dir, target (tx, ty).
function tracer.inside(shape, t, ex, ey, dir, tx, ty)
  local dx, dy = (tx - ex) * dir, ty - ey            -- dx > 0: in front of him
  if shape == "room" then return true end
  if dx < 0 or dx > t.range then return false end
  if shape == "ray" then return math.abs(dy) <= (t.height or 20) / 2 end
  if shape == "box" then return math.abs(dy) <= (t.height or 120) / 2 end
  local half = math.rad(t.angle or 40)                -- cone
  if dx < 1 then return math.abs(dy) < 1 end
  return math.abs(math.atan(dy, dx)) <= half
end

local function blocked(name, target, t)
  for _, b in ipairs(t.blockers) do
    if b == "hidden" then if hidden(target) then return true end
    elseif type(b) == "function" then
      local ok, r = pcall(b, name, target)
      if ok and r then return true end
    end
  end
  return false
end

local function look(name, t)
  if not actor.exists(name) then sample(name, nil, nil) return false end
  local room = actor.room(name)
  local x, y = actor.pos(name)
  -- Facing tracks the watcher, even if the target is hidden or far away.
  local s = sample(name, room, x)
  t.dir = direction(name, t, s)
  if room == nil or not actor.exists(t.target) or room ~= actor.room(t.target) then return false end
  if t.rooms and not t.rooms[room] then return false end
  if blocked(name, t.target, t) then return false end
  if t.shape == "room" then return true end
  local tx, ty = actor.pos(t.target)
  if x == nil or tx == nil then return false end
  return tracer.inside(t.shape, t, x + t.eye.x * t.dir, y + t.eye.y, t.dir, tx, ty + t.aim)
end

local function react(handler, name, target)
  if handler == "catch" then actor.catch_woody()
  elseif type(handler) == "function" then
    local ok, err = pcall(handler, name, target)
    if not ok then log("tracer " .. name .. ": " .. tostring(err)) end
  elseif type(handler) == "table" and handler.path then actor.path(name, handler.path, handler.opts) end
end

local function step()
  for _, name in ipairs(order) do
    local t = list[name]
    if t then
      local seen = look(name, t)
      t.count = seen and t.count + 1 or 0
      if seen and not t.sees and t.count >= t.hold then
        t.sees = true
        emit("tracer_spot", name, t.target)
        react(t.on_spot, name, t.target)
      elseif not seen and t.sees then
        t.sees = false
        emit("tracer_lost", name, t.target)
        react(t.on_lost, name, t.target)
      end
    end
  end
end

function tracer.attach(name, def)
  if type(name) ~= "string" or type(def) ~= "table" then error("tracer.attach(actor, { shape = \"cone\", range = 400, ... }) expected", 2) end
  local shape = def.shape or "cone"
  if not tracer.shapes[shape] then error("tracer.attach: shape must be cone, ray, box or room, got " .. tostring(shape), 2) end
  if shape ~= "room" and (type(def.range) ~= "number" or def.range <= 0) then error("tracer.attach: range (room pixels) is needed for a " .. shape, 2) end
  local rooms
  if def.rooms then rooms = {} for _, r in ipairs(def.rooms) do rooms[r] = true end end
  local t = { shape = shape, range = def.range or 0, angle = def.angle, height = def.height, eye = def.eye or { x = 20, y = -150 },
    target = def.target or "woody", facing = def.facing or "auto", hold = math.max(1, math.floor(def.hold or 1)),
    blockers = def.blockers or { "hidden" }, on_spot = def.on_spot, on_lost = def.on_lost, rooms = rooms,
    aim = def.aim or -80, sees = false, count = 0 }
  t.eye = { x = t.eye.x or 0, y = t.eye.y or 0 }
  ensure_level()
  if not list[name] then order[#order + 1] = name end
  list[name] = t
  if not tick_id then tick_id = on("tick", step) end
  return t
end
function tracer.detach(name)
  if not list[name] then return false end
  list[name], last[name] = nil, nil
  for i, n in ipairs(order) do if n == name then table.remove(order, i) break end end
  return true
end
function tracer.sees(name) local t = list[name] return t ~= nil and t.sees end
function tracer.list()
  local out = {}
  for _, n in ipairs(order) do out[#out + 1] = n end
  return out
end
function tracer.get(name) return list[name] end

-- XML wiring: <actor sight="cone" sight_range="400" .../>
local function csv(s) local out = {} for w in tostring(s or ""):gmatch("[^,%s]+") do out[#out + 1] = w end return out end
local function from_xml(el)
  local a = el.attrs
  local shape = a.sight
  if not shape or shape == "" or shape == "none" then return end
  local def = { shape = shape, range = tonumber(a.sight_range), angle = tonumber(a.sight_angle), height = tonumber(a.sight_height),
    hold = tonumber(a.sight_hold), target = a.sight_target, rooms = a.sight_rooms and csv(a.sight_rooms) or nil }
  if a.sight_eye_x or a.sight_eye_y then def.eye = { x = tonumber(a.sight_eye_x) or 20, y = tonumber(a.sight_eye_y) or -150 } end
  if a.sight_facing == "left" or a.sight_facing == "right" then def.facing = a.sight_facing end
  if a.sight_blockers then def.blockers = csv(a.sight_blockers) end
  if a.sight_on == "catch" then def.on_spot = "catch" end
  local ok, err = pcall(tracer.attach, el.name, def)
  if not ok then log("tracer from XML (" .. tostring(el.name) .. "): " .. tostring(err)) end
end
function tracer.xml()
  xml.on("actor", from_xml)
end

return tracer

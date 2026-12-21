-- Debug mode: debug.mode() in the console (or from a script) switches an overlay on and off.
--   debug.mode()        toggle           debug.mode(true) / debug.mode(false)
--   debug.mode("actors") / ("objects") / ("tracers")   toggle one layer (all three are on by default)
-- What is drawn over the level:
--   actors   a cross at each actor's graphic position and a small label  name  room  x,y  (the label shows what the engine sees)
--   objects  a label  name  x,y  for the objects of the room Woody is in (up to 40 on the screen)
--   tracers  the outline of every vision tracer (cone / ray / box); it turns red while the target is in sight
-- Everything is drawn from Lua with the menu overlay, so it follows the camera; it is removed with the level.
--   hitboxes the <region position size/> of every object in the room Woody is in (level anims.xml; the object's own picture
--            size when it has none), as an outline. This is the area the game hit-tests.
local dbg = {}
local PAGE = "debug_overlay"
local layers = { actors = true, objects = true, tracers = true, hitboxes = true }
local on_now, opened, anchored, timer = false, false, false, nil
local end_id, generation
local labels = {}             -- id -> { text, x, y }
local marks = {}              -- actor -> vector handle
local shapes = {}             -- actor -> { dir, handle, seen }
local objects, objects_at = {}, -100
local serial = 0
local FONT = "debug_small"
local regions                 -- level -> { [object] = {x, y, w, h} } from anims.xml
local boxes = {}              -- object -> vector handle

-- Where a hit box is in the level: anim <region> position + room offset + the object's own position when the room
-- of level.xml places it (<object name="lir/sofa" position="x/y"/>).
local function load_regions(level_name)
  local out = {}
  local anims = game.read_data(level_name .. "/anims.xml")
  if not anims then return out end
  local rooms, placed = {}, {}
  local lvl = game.read_data(level_name .. "/level.xml") or ""
  for room, attrs, body in lvl:gmatch('<room%s+name="([^"]+)"([^>]*)>(.-)</room>') do
    local rx, ry = attrs:match('offset="(%-?%d+)/(%-?%d+)"')
    rooms[room] = { tonumber(rx) or 0, tonumber(ry) or 0 }
    for tag in body:gmatch('<object%s[^>]*>') do
      local name = tag:match('name="([^"]+)"')
      local px, py = tag:match('position="(%-?%d+)/(%-?%d+)"')
      if name and px then placed[name] = { tonumber(px), tonumber(py) } end
    end
  end
  for name, body in anims:gmatch('<object%s+name="([^"]+)"[^>]*>(.-)</object>') do
    local x, y, w, h = body:match('<region%s+position="(%-?%d+)/(%-?%d+)"%s+size="(%d+)/(%d+)"')
    if x then
      local room = name:match("^([^/]+)/")
      local r, p = rooms[room] or { 0, 0 }, placed[name] or { 0, 0 }
      out[name] = { tonumber(x) + r[1] + p[1], tonumber(y) + r[2] + p[2], tonumber(w), tonumber(h) }
    end
  end
  return out
end

local function ensure_font()
  if not font.exists(FONT) then font.define(FONT, "Arial", 11, false, false) end
end
local function label(id, text, x, y, color)
  local l = labels[id]
  if not l then
    if not menu.add_text(PAGE, id, { x = x, y = y, w = 220, h = 14, font = FONT, color = color or { 255, 255, 160 }, text = text, align = "left" }) then return end
    labels[id] = { text = text, x = x, y = y, visible = true }
    return
  end
  if not l.visible then menu.show(PAGE, id, true) l.visible = true end
  if l.text ~= text then menu.text(PAGE, id, text) l.text = text end
  if l.x ~= x or l.y ~= y then menu.move(PAGE, id, x, y) l.x, l.y = x, y end
end
local function hide_label(id)
  local l = labels[id]
  if l and l.visible then menu.hide(PAGE, id) l.visible = false end
end
local function hide_labels(prefix)
  for id in pairs(labels) do if id:sub(1, #prefix) == prefix then hide_label(id) end end
end

local function cone_shape(t, dir, hot)
  local R = t.range
  local colour = hot and "#ff3030" or "#40d0ff"
  if t.shape == "box" or t.shape == "ray" then
    local h = (t.shape == "ray") and (t.height or 20) or (t.height or 120)
    local x0 = dir == 1 and 0 or -R
    return { viewBox = { x0, -h / 2, R, h }, fill = false, stroke = colour, width = 2, { "polygon", points = { { x0, -h / 2 }, { x0 + R, -h / 2 }, { x0 + R, h / 2 }, { x0, h / 2 } } } }, x0, -h / 2, R, h
  end
  local a = math.rad(t.angle or 40)
  local px, py = R * math.cos(a), R * math.sin(a)
  local pts = { { 0, 0 }, { dir * px, -py }, { dir * R, 0 }, { dir * px, py } }
  local x0 = dir == 1 and 0 or -px
  return { viewBox = { x0, -py, px, 2 * py }, fill = false, stroke = colour, width = 2, { "polygon", points = pts } }, x0, -py, px, 2 * py
end

local function drop_shape(name)
  local s = shapes[name]
  if s and s.handle then s.handle.remove() end
  shapes[name] = nil
end

local function draw_tracers()
  local tracer = require("tracer")
  local alive = {}
  for _, name in ipairs(tracer.list()) do
    local t = tracer.get(name)
    local sx, sy = camera.screen(name)
    if t and sx then
      alive[name] = true
      local dir = tracer.facing(name) or 1
      if t.shape == "room" then
        drop_shape(name)
        label("trc_" .. name, "tracer " .. name .. " (room)" .. (t.sees and " SEEN" or ""), sx - 40, sy - 190, t.sees and { 255, 80, 80 } or { 120, 220, 255 })
      else
        local s = shapes[name]
        local hot = t.sees == true
        if not s or s.dir ~= dir or s.hot ~= hot then
          drop_shape(name)
          local spec, x0, y0, w, h = cone_shape(t, dir, hot)
          serial = serial + 1
          s = { dir = dir, hot = hot, x0 = x0, y0 = y0, handle = menu.vector(PAGE, "trc" .. serial .. "_" .. name, spec, { x = 0, y = 0, w = w, h = h }) }
          shapes[name] = s
        end
        s.handle.show(true)
        s.handle.move(sx + t.eye.x * dir + s.x0, sy + t.eye.y + s.y0)
        label("trc_" .. name, "tracer " .. t.shape .. " " .. name .. (hot and " SEEN" or ""), sx + t.eye.x * dir, sy + t.eye.y - 16, hot and { 255, 80, 80 } or { 120, 220, 255 })
      end
    end
  end
  for name in pairs(shapes) do if not alive[name] then drop_shape(name) end end
  for id in pairs(labels) do if id:sub(1, 4) == "trc_" and not alive[id:sub(5)] then hide_label(id) end end
end

local function draw_actors()
  local alive = {}
  for _, name in ipairs(actor.list()) do
    local sx, sy = nil, nil
    if name:match("^[%w_]+$") then sx, sy = camera.screen(name) end
    if sx then
      alive[name] = true
      local m = marks[name]
      if not m then marks[name] = menu.vector(PAGE, "mark_" .. name, "cross", { x = sx - 5, y = sy - 5, w = 10, color = { 255, 60, 60 } })
      else m.show(true) m.move(sx - 5, sy - 5) end
      local x, y = actor.pos(name)
      label("act_" .. name, name .. "  " .. tostring(actor.room(name)) .. "  " .. tostring(x) .. "," .. tostring(y), sx + 8, sy - 6)
    end
  end
  for name, m in pairs(marks) do
    if not alive[name] then m.show(false) hide_label("act_" .. name) end
  end
end

local function draw_hitboxes()
  local lv = game.level
  if not lv then return end
  if not regions or regions.level ~= lv then regions = { level = lv, data = load_regions(lv) } end
  local ox, oy = camera.pos()
  if not ox then return end
  local room = actor.room("woody")
  local live = {}
  if not regions.logged then
    regions.logged = true
    local n, first = 0, nil
    for name, r in pairs(regions.data) do n = n + 1 if not first and name:match("^([^/]+)/") == room then first = name .. " " .. r[1] .. "," .. r[2] .. " " .. r[3] .. "x" .. r[4] end end
    local wx, wy = actor.pos("woody")
    local sx, sy = camera.screen("woody")
    log("debug.mode woody pos " .. tostring(wx) .. "," .. tostring(wy) .. " screen " .. tostring(sx) .. "," .. tostring(sy))
    log("debug.mode hitboxes: level " .. tostring(lv) .. " woody room " .. tostring(room) .. " regions " .. n .. " cam " .. tostring(ox) .. "," .. tostring(oy) .. " first " .. tostring(first))
  end
  for name, r in pairs(regions.data) do
    if name:match("^([^/]+)/") == room then
      live[name] = true
      local h = boxes[name]
      if not h then
        local w, hh = r[3], r[4]
        -- the vector renderer draws vertical strokes only, so the horizontal sides are dotted with short vertical ticks
        local spec = { viewBox = { 0, 0, w, hh }, fill = "#ffd040", stroke = false,
          { "rect", x = 0, y = 0, w = 2, h = hh }, { "rect", x = w - 2, y = 0, w = 2, h = hh } }
        for x = 0, w - 2, 4 do
          spec[#spec + 1] = { "rect", x = x, y = 0, w = 2, h = 4 }
          spec[#spec + 1] = { "rect", x = x, y = hh - 4, w = 2, h = 4 }
        end
        boxes[name] = menu.vector(PAGE, "box_" .. name:gsub("/", "_"), spec, { x = 0, y = 0, w = w, h = hh })
        h = boxes[name]
      end
      h.move(r[1] - ox, r[2] - oy)
    end
  end
  for name, h in pairs(boxes) do if not live[name] then h.remove() boxes[name] = nil end end
end

local function draw_objects(now)
  if now - objects_at >= 30 then
    objects_at = now
    objects = {}
    local room = actor.room("woody")
    if room then
      for _, name in ipairs(object.list()) do
        if object.room(name) == room and #objects < 40 then objects[#objects + 1] = name end
      end
    end
  end
  for i, name in ipairs(objects) do
    local sx, sy = camera.screen(name)
    if sx and sx > -50 and sx < 850 and sy > -50 and sy < 560 then
      local x, y = object.pos(name)
      label("obj_" .. i, name .. "  " .. tostring(x) .. "," .. tostring(y), sx, sy, { 170, 255, 170 })
    else hide_label("obj_" .. i) end
  end
  for i = #objects + 1, 40 do hide_label("obj_" .. i) end
end

local last_error
local function frame()
  local current = menu._generation(PAGE)
  if not current then
    if generation then
      generation = nil
      opened = menu.open(PAGE, "dialogs/overlay.xml") == true
    end
    return
  end
  if current ~= generation then
    generation, anchored = current, false
    labels, marks, shapes, boxes = {}, {}, {}, {}
  end
  local ok, err = pcall(function()
    ensure_font()
    if not anchored then menu.hide(PAGE, "anchor") anchored = true end
    local now = game.ticks()
    if layers.actors then draw_actors()
    else for _, mark in pairs(marks) do mark.show(false) end hide_labels("act_") end
    if layers.tracers then draw_tracers()
    else for _, s in pairs(shapes) do s.handle.show(false) end hide_labels("trc_") end
    if layers.objects then draw_objects(now) else hide_labels("obj_") end
    if layers.hitboxes then draw_hitboxes()
    else for name, h in pairs(boxes) do h.remove() boxes[name] = nil end end
  end)
  if not ok and err ~= last_error then last_error = err log("debug.mode: " .. tostring(err)) end
end

local function clear()
  if timer then off(timer) timer = nil end
  if end_id then off(end_id) end_id = nil end
  for name in pairs(shapes) do drop_shape(name) end
  for _, m in pairs(marks) do m.remove() end
  for _, h in pairs(boxes) do h.remove() end
  boxes, regions = {}, nil
  marks, labels, objects, objects_at = {}, {}, {}, -100
  if opened then menu.close(PAGE) end
  opened, anchored, generation = false, false, nil
end

function dbg.mode(arg)
  if type(arg) == "string" then
    if layers[arg] == nil then error("debug.mode: actors, objects, tracers or hitboxes (or true / false), got " .. arg, 2) end
    layers[arg] = not layers[arg]
    log("debug.mode " .. arg .. ": " .. (layers[arg] and "on" or "off"))
    return layers[arg]
  end
  local want = arg
  if want == nil then want = not on_now end
  if want == on_now then return on_now end
  on_now = want == true
  if on_now then
    opened = menu.open(PAGE, "dialogs/overlay.xml") == true
    timer = every(3, frame)
    end_id = on("level_end", function() clear() on_now = false end)
    log("debug.mode on: actors, objects and tracers are drawn over the level")
  else
    clear()
    log("debug.mode off")
  end
  return on_now
end
function dbg.is_on() return on_now end

return dbg

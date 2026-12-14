-- Showcase, stage 3: the level select. Every time it opens the screen itself is different:
--   * the open levels are shuffled (the order of the buttons inside their season row),
--   * the two pages swap sides and sit a little higher or lower,
--   * the left page is sometimes mirrored (x, y or both); the buttons are moved so that what you see is what you click,
--   * the pages fly in some other way each time and the level buttons pop in with their own animation.
local L = { force = {} }          -- L.force.mirror = "x" ... : pin a choice (tests)
local LEFT, RIGHT = "newgameleft", "newgameright"
local W, H = 400, 600             -- a page is 400 x 600
local LEVELS = { "tutorial_1", "tutorial_2", "tutorial_3",
                 "level_1_1", "level_1_2", "level_1_3", "level_1_4", "level_1_5", "level_1_6",
                 "level_2_1", "level_2_2", "level_2_3", "level_2_4",
                 "level_3_1", "level_3_2", "level_3_3", "level_3_4" }
local LEVEL_W, LEVEL_H = 88, 64
local CANCEL_W, CANCEL_H = 54, 54

-- Lua has no wall clock here: the seed is the interface time (ms since start) and the mouse, new on every opening
local function reseed()
  local mx, my = 0, 0
  if input and input.mouse then local x, y = input.mouse() mx, my = x or 0, y or 0 end
  math.randomseed(math.floor(ui.time()) * 7919 + mx * 31 + my * 17)
  math.random() math.random() math.random()
end
local function pick(list) return list[math.random(#list)] end
local function choose(key, list) return L.force[key] or pick(list) end

-- a tween that waits off its start position: the delay is part of the easing (a plain delay leaves it at home)
local function waiting(opts)
  if not opts.delay then return opts end
  local d, total, ease = opts.delay, opts.time + opts.delay, ui.ease[opts.ease or "out_quad"]
  opts.time, opts.delay = total, nil
  opts.ease = function(t) local u = (t * total - d) / (total - d) if u <= 0 then return 0 end return ease(math.min(u, 1)) end
  return opts
end
local home = {}
local function fly(page, dx, dy, opts)
  local h = home[page]
  opts.from = { x = h.x + dx, y = h.y + dy }
  opts.x, opts.y = h.x, h.y
  return menu.tween(page, nil, waiting(opts))
end

-- ---- the layout -------------------------------------------------------------------------------
local layout = {}

-- open levels, grouped by the row (same y) they sit in
local function open_rows()
  local rows, order = {}, {}
  for _, name in ipairs(LEVELS) do
    local state = menu.level(LEFT, name)
    local x, y = menu.pos(LEFT, name)
    if state and state ~= "disabled" and x and y then
      local row = rows[y]
      if not row then row = {} rows[y] = row order[#order + 1] = y end
      row[#row + 1] = { name = name, x = x, y = y, w = LEVEL_W, h = LEVEL_H }
    end
  end
  return rows, order
end

local function collect(shuffle)
  local rows, order = open_rows()
  local list = {}
  for _, y in ipairs(order) do
    local row = rows[y]
    local slots = {}
    for i, e in ipairs(row) do slots[i] = { x = e.x, y = e.y } end
    if shuffle then for i = #slots, 2, -1 do local j = math.random(i) slots[i], slots[j] = slots[j], slots[i] end end
    for i, e in ipairs(row) do e.x, e.y = slots[i].x, slots[i].y list[#list + 1] = e end
  end
  return list
end

-- Mirror the left page. The background flips about the page centre, every button picture flips about its own
-- centre (it stays where it is), so each button is moved to the mirrored place: what you see is what you click.
-- Texts are not flipped; for a vertical mirror the season captions follow their (now upside down) bars.
local CAPTIONS = { { "tutseason", 27 }, { "season1", 27 }, { "season2", 27 }, { "season3", 27 }, { "canceltext", 30 } }
local function mirror_left(kind, buttons)
  local fx, fy = kind == "x" or kind == "xy", kind == "y" or kind == "xy"
  menu.transform(LEFT, nil, { flip = kind })
  for _, b in ipairs(buttons) do
    menu.move(LEFT, b.name, fx and (W - b.x - b.w) or b.x, fy and (H - b.y - b.h) or b.y)
  end
  if fy then
    for _, c in ipairs(CAPTIONS) do
      local x, y = menu.pos(LEFT, c[1])
      if x and y and y < H then menu.move(LEFT, c[1], x, H - y - c[2]) end
    end
  end
end

local function build_layout()
  layout = {}
  local swap = L.force.swap
  if swap == nil then swap = math.random(2) == 1 end
  layout.swap = swap
  layout.dyL, layout.dyR = L.force.dyL or math.random(-40, 40), L.force.dyR or math.random(-40, 40)
  layout.mirror = choose("mirror", { "none", "x", "y", "xy", "x" })
  layout.shuffle = L.force.shuffle
  if layout.shuffle == nil then layout.shuffle = math.random(3) > 1 end
  layout.entrance = choose("entrance", { "fly", "swapped", "drop", "unfold", "spin", "twirl" })
  layout.pop = choose("pop", { "none", "pop", "spin", "squash", "fall" })
end

local function apply_layout()
  -- 1. the order of the open levels
  local buttons = collect(layout.shuffle)
  for _, e in ipairs(buttons) do menu.move(LEFT, e.name, e.x, e.y) end
  layout.buttons = buttons
  local all = {}
  for _, e in ipairs(buttons) do all[#all + 1] = e end
  local cx, cy = menu.pos(LEFT, "cancel")
  if cx then all[#all + 1] = { name = "cancel", x = cx, y = cy, w = CANCEL_W, h = CANCEL_H } end

  -- 2. the pages: sides and height
  local lx, ly = home[LEFT].x, home[LEFT].y
  local rx, ry = home[RIGHT].x, home[RIGHT].y
  if layout.swap then lx, rx = rx, lx end
  home[LEFT] = { x = lx, y = ly + layout.dyL }
  home[RIGHT] = { x = rx, y = ry + layout.dyR }
  menu.place(LEFT, home[LEFT].x, home[LEFT].y)
  menu.place(RIGHT, home[RIGHT].x, home[RIGHT].y)

  -- 3. the mirror
  if layout.mirror ~= "none" then mirror_left(layout.mirror, all) end
end

-- ---- how the pages arrive -------------------------------------------------------------------
local entrances = {
  fly = function()
    fly(LEFT, -1300, 0, { time = 700, ease = "out_back" })
    fly(RIGHT, 1300, 0, { time = 700, delay = 120, ease = "out_back" })
  end,
  swapped = function()
    fly(LEFT, 1300, 0, { time = 800, ease = "out_cubic" })
    fly(RIGHT, -1300, 0, { time = 800, delay = 120, ease = "out_cubic" })
  end,
  drop = function()
    fly(LEFT, 0, 900, { time = 800, ease = "out_bounce" })
    fly(RIGHT, 0, -900, { time = 800, delay = 150, ease = "out_bounce" })
  end,
  unfold = function()
    menu.animate(LEFT, nil, { scale = 1, from = { scale = { 1, 0.02 } }, time = 750, ease = "out_back" })
    fly(RIGHT, 1300, 0, { time = 700, delay = 200, ease = "out_cubic" })
  end,
  spin = function()
    fly(LEFT, -1300, 0, { time = 650, ease = "out_quad" })
    menu.animate(RIGHT, nil, { scale = 1, rotate = 0, from = { scale = 0.05, rotate = -180 }, time = 800, delay = 200, ease = "out_back" })
  end,
  twirl = function()
    menu.animate(LEFT, nil, { scale = 1, rotate = 0, from = { scale = 0.05, rotate = 360 }, time = 800, ease = "out_back" })
    menu.animate(RIGHT, nil, { scale = 1, rotate = 0, from = { scale = 0.05, rotate = -360 }, time = 800, delay = 150, ease = "out_back" })
  end,
}

-- ---- how the level buttons arrive (after the pages) ------------------------------------------
local function buttons_arrive(kind, buttons, mirrored)
  if kind == "none" then return end
  if kind == "fall" and mirrored then kind = "pop" end      -- a mirrored page draws at the old place: moving it would tear the picture
  local base = 700
  for i, b in ipairs(buttons) do
    local delay = base + (i - 1) * 140
    if kind == "pop" then
      menu.animate(LEFT, b.name, { scale = 1, from = { scale = 0.01 }, time = 450, delay = delay, ease = "out_back" })
    elseif kind == "spin" then
      menu.animate(LEFT, b.name, { scale = 1, rotate = 0, from = { scale = 0.01, rotate = 360 }, time = 600, delay = delay, ease = "out_back" })
    elseif kind == "squash" then
      menu.animate(LEFT, b.name, { scale = 1, from = { scale = { 0.01, 1.6 } }, time = 500, delay = delay, ease = "out_back" })
    elseif kind == "fall" then
      menu.tween(LEFT, b.name, waiting({ from = { y = b.y - 700 }, y = b.y, time = 600, delay = delay, ease = "out_bounce" }))
    end
  end
end

-- The game does not clear the screen, so a page that flies around leaves trails. A dark backdrop page
-- opened while the start button is pressed (before the game builds the level select) lies under both pages.
function L.before_open()
  menu.open("sc_back", "dialogs/sc_back.xml")
  ui.after(2500, function() if not menu.is_open(LEFT) then menu.close("sc_back") end end)
end

local was_open = false
local function entered()
  reseed()
  for _, p in ipairs({ LEFT, RIGHT }) do
    menu.transform(p, nil)
    local x, y = menu.pos(p)
    home[p] = { x = x or 0, y = y or 0 }
  end
  build_layout()
  apply_layout()
  log(("SHOWCASE levels layout swap=%s mirror=%s shuffle=%s entrance=%s pop=%s dy=%d/%d"):format(
    tostring(layout.swap), layout.mirror, tostring(layout.shuffle), layout.entrance, layout.pop, layout.dyL, layout.dyR))
  -- every button waits invisible (scale 0.01) until its turn
  if layout.pop ~= "none" and layout.pop ~= "fall" then
    for _, b in ipairs(layout.buttons) do menu.transform(LEFT, b.name, { scale = 0.01 }) end
  end
  entrances[layout.entrance]()
  buttons_arrive(layout.pop, layout.buttons, layout.mirror ~= "none")
end

ui.every(60, function()
  local open = menu.is_open(LEFT) and menu.is_open(RIGHT)
  if open and not was_open then entered() end
  if was_open and not open then menu.close("sc_back") end
  was_open = open
end)

return L

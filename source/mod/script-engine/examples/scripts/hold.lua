-- "Hold the item" mini-game (require("hold")).
--
-- An item keeps drifting away from the centre of a target. While the left mouse button is
-- held the item is pulled towards the cursor, so the player steers it back. Inside the
-- target the progress bar fills; outside (touching the border and beyond) it drains. A full
-- bar is a win, an empty bar a loss.
--
--   local hold = require("hold")
--   hold.start{ on_win = function() ... end, on_lose = function() actor.go("neighbor", "lir") end }
--
-- hold.new{...} is the pure game logic (no menus), hold.start{...} puts it on a page.
local hold = {}

-- Options: cx, cy (target centre), radius, area (half size of the field), noise (random push),
-- kick (chance of a sudden shove per step), pull (cursor attraction), drag (0..1, speed kept),
-- gain / loss (progress per step inside / outside), progress, max, random (function returning 0..1).
function hold.new(o)
  o = o or {}
  local g = {
    cx = o.cx or 0, cy = o.cy or 0, radius = o.radius or 60, area = o.area or 200,
    noise = o.noise or 1.0, kick = o.kick or 0.03, pull = o.pull or 0.02, drag = o.drag or 0.93,
    gain = o.gain or 0.5, loss = o.loss or 2.0, progress = o.progress or 50, max = o.max or 100,
    random = o.random or math.random, vx = 0, vy = 0, state = "play",
  }
  g.x, g.y = o.x or g.cx, o.y or g.cy
  function g:inside() return (self.x - self.cx) ^ 2 + (self.y - self.cy) ^ 2 <= self.radius ^ 2 end
  -- One step. mx, my: cursor; pressed: left button held. Returns "play", "won" or "lost".
  function g:step(mx, my, pressed)
    if self.state ~= "play" then return self.state end
    local r = self.random
    self.vx = self.vx + (r() - 0.5) * 2 * self.noise
    self.vy = self.vy + (r() - 0.5) * 2 * self.noise
    if r() < self.kick then
      self.vx = self.vx + (r() - 0.5) * 12 * self.noise
      self.vy = self.vy + (r() - 0.5) * 12 * self.noise
    end
    if pressed and mx and my then
      self.vx = self.vx + (mx - self.x) * self.pull
      self.vy = self.vy + (my - self.y) * self.pull
    end
    self.vx, self.vy = self.vx * self.drag, self.vy * self.drag
    self.x, self.y = self.x + self.vx, self.y + self.vy
    local lo_x, hi_x, lo_y, hi_y = self.cx - self.area, self.cx + self.area, self.cy - self.area, self.cy + self.area
    if self.x < lo_x then self.x, self.vx = lo_x, -self.vx * 0.5 elseif self.x > hi_x then self.x, self.vx = hi_x, -self.vx * 0.5 end
    if self.y < lo_y then self.y, self.vy = lo_y, -self.vy * 0.5 elseif self.y > hi_y then self.y, self.vy = hi_y, -self.vy * 0.5 end
    self.progress = math.max(0, math.min(self.max, self.progress + (self:inside() and self.gain or -self.loss)))
    if self.progress >= self.max then self.state = "won" elseif self.progress <= 0 then self.state = "lost" end
    return self.state
  end
  return g
end

-- Page "hold" (dialogs/hold.xml: buttons "target" and "item" used as pictures). Options of hold.new,
-- plus page, file, on_win, on_lose, interval (ms, 33), size (item picture size, 48).
function hold.start(o)
  o = o or {}
  local page, file = o.page or "hold", o.file or "dialogs/hold.xml"
  local g = hold.new(o)
  local size = o.size or 48
  if not menu.open(page, file) then return nil end
  menu.add_text(page, "progress", { x = g.cx - 60, y = g.cy - g.area - 30, w = 120, h = 24, text = "", align = "center" })
  local timer
  local function show()
    menu.move(page, "item", math.floor(g.x - size / 2), math.floor(g.y - size / 2))
    menu.text(page, "progress", math.floor(g.progress * 100 / g.max) .. "%")
  end
  menu.move(page, "target", math.floor(g.cx - g.radius), math.floor(g.cy - g.radius))
  show()
  timer = ui.every(o.interval or 33, function()
    local mx, my = input.mouse()
    local state = g:step(mx, my, input.held("mouse_left"))
    show()
    if state ~= "play" then
      ui.cancel(timer)
      menu.close(page)
      local done = state == "won" and o.on_win or o.on_lose
      if done then done() end
    end
  end)
  return g
end

return hold

-- Crowbar dexterity mini-game (require("crowbar")).
--
-- A 160x160 target appears above the player's character. A white crowbar lies in its centre
-- (the goal); the player steers his own crowbar with the mouse and keeps it on the white one.
-- The crowbar trembles all the time, that is the difficulty. There is ONE level: while the crowbar
-- covers the goal the level rises and the circle fills with green from the bottom up, like a liquid level; while it slips off the level
-- falls and the same circle shows red. Each colour is one picture revealed by menu.crop (no frame animation). A full circle is a win, an empty one a loss.
--
-- The mouse pointer is moved to the centre of the target when the game starts and the game does not
-- get the mouse buttons meanwhile. The neighbor runs to the room the player is in at that moment.
--
--   local crowbar = require("crowbar")
--   crowbar.start{ player = "woody", on_win = function() ... end, on_lose = function() ... end }
--
-- crowbar.new{...} is the pure game logic (no menus); crowbar.start{...} puts it on dialogs/crowbar.xml.
local crowbar = {}

-- Options: size (field, 160), radius (the circle, default half the field), shake (tremble in px, 22),
-- smooth (0..1, how fast the tremble follows its random target, 0.10: smaller = slower and smoother), kick
-- (chance that a new target is a stronger jolt, 0.2), reach (how far outside the circle the pointer may go, in radii, 1.3),
-- gain / loss (level per step on / off the goal), progress (start level, 0..1), random (function returning 0..1).
function crowbar.new(o)
  o = o or {}
  local g = {
    size = o.size or 160, shake = o.shake or 22, smooth = o.smooth or 0.10, kick = o.kick or 0.2, reach = o.reach or 1.3,
    gain = o.gain or 0.010, loss = o.loss or 0.016, progress = o.progress or 0.3,
    random = o.random or math.random, jx = 0, jy = 0, tx = 0, ty = 0, hold = 0, state = "play", on = true, clamped = false,
  }
  g.radius = o.radius or g.size / 2
  g.cx, g.cy = g.size / 2, g.size / 2              -- the goal crowbar's centre, in field coordinates
  g.px, g.py = g.cx, g.cy                           -- the player's crowbar centre (with the tremble)
  g.mx, g.my = g.cx, g.cy                           -- the mouse as the game uses it (kept near the circle)
  -- On the goal = the crowbar's centre is inside the circle (radius = half the field). Only leaving the
  -- circle drains the level; the white crowbar picture is just a mark.
  function g:on_goal() return (self.px - self.cx) ^ 2 + (self.py - self.cy) ^ 2 <= self.radius ^ 2 end
  -- One step. mx, my: the mouse in field coordinates. Returns "play", "won" or "lost".
  function g:step(mx, my)
    if self.state ~= "play" then return self.state end
    local r = self.random
    -- The tremble is smooth: now and then a new random target (sometimes a bigger jolt), the offset glides to it.
    if self.hold <= 0 then
      local a = self.shake * (r() < self.kick and 1.7 or 1)
      self.tx, self.ty = (r() - 0.5) * 2 * a, (r() - 0.5) * 2 * a
      self.hold = 8 + math.floor(r() * 8)
    end
    self.hold = self.hold - 1
    self.jx = self.jx + (self.tx - self.jx) * self.smooth
    self.jy = self.jy + (self.ty - self.jy) * self.smooth
    -- The pointer cannot wander far from the circle: it is pulled back to `reach` radii from the centre.
    mx, my = mx or self.cx, my or self.cy
    local dx, dy = mx - self.cx, my - self.cy
    local d, limit = math.sqrt(dx * dx + dy * dy), self.radius * self.reach
    self.clamped = d > limit
    if self.clamped then mx, my = self.cx + dx / d * limit, self.cy + dy / d * limit end
    self.mx, self.my = mx, my
    self.px, self.py = mx + self.jx, my + self.jy
    self.on = self:on_goal()
    self.progress = math.max(0, math.min(1, self.progress + (self.on and self.gain or -self.loss)))
    if self.progress >= 1 then self.state = "won" elseif self.progress <= 0 then self.state = "lost" end
    return self.state
  end
  return g
end

-- Where the field goes: above the player's character. camera.screen gives the character's place on
-- the screen (room offset + position in the room, against the camera); the field's bottom edge is
-- `lift` pixels above that point and it stays on the screen. anchor = function() return x, y end
-- (the field's centre) overrides.
local function default_anchor(player, size, lift)
  local x, y = camera.screen(player)
  if not x then return 400, 130 end
  x = math.max(size / 2, math.min(800 - size / 2, x))
  y = math.max(size / 2, math.min(512 - size / 2, y - lift - size / 2))
  return x, y
end

-- Options of crowbar.new, plus player (actor, default the controlled one or "woody"), neighbor
-- ("neighbor"; false = nobody comes), anchor, lift (110), page, file, interval (ms, 33),
-- on_win, on_lose. Returns the game, or nil when the page could not be opened.
function crowbar.start(o)
  o = o or {}
  local page, file = o.page or "crowbar", o.file or "dialogs/crowbar.xml"
  local player = o.player or actor.controlled() or "woody"
  local g = crowbar.new(o)
  if not menu.open(page, file) then return nil end
  -- menu.open only queues the page: everything below waits until it really is open.
  local buttons = { "mouse_left", "mouse_right", "mouse_middle" }
  local px, py = 0, 0
  local ready, waited, timer, hider = false, 0, nil, nil
  local function finish(state)
    ui.cancel(timer)
    if hider then off(hider) end
    if ready then input.capture(buttons, false) end
    menu.close(page)
    local done = state == "won" and o.on_win or o.on_lose
    if done then done() end
  end
  local shown_level, shown_on
  local function show()
    menu.move(page, "cursor", math.floor(g.px - 40), math.floor(g.py - 40))
    -- One level for both colours: the picture of the colour in use is revealed from the bottom by a crop.
    local level = math.floor(g.progress * 160 + 0.5) / 160
    local on = g.on
    if level ~= shown_level or on ~= shown_on then
      shown_level, shown_on = level, on
      local full, other = on and "green" or "red", on and "red" or "green"
      menu.hide(page, other)
      if level > 0 then
        menu.crop(page, full, { reveal = "bottom", amount = level })
        menu.show(page, full, true)
      else
        menu.hide(page, full)
      end
    end
  end
  local function begin()
    local ax, ay
    if o.anchor then ax, ay = o.anchor() else ax, ay = default_anchor(player, g.size, o.lift or 110) end
    px, py = math.floor(ax - g.size / 2), math.floor(ay - g.size / 2)
    menu.place(page, px, py)
    menu.move(page, "target", math.floor(g.cx - 40), math.floor(g.cy - 40))
    input.capture(buttons)
    hider = on("hover", function() return "hide" end)      -- the game's own pointer is invisible meanwhile; the crowbar is the pointer
    input.warp(px + g.cx, py + g.cy)                 -- the pointer starts in the very centre
    show()
    ready = true
    -- The neighbor comes to the room the player is in at this moment.
    local who = o.neighbor
    if who == nil then who = "neighbor" end
    if who and who ~= player then
      local room = actor.room(player)
      if room and room ~= "" then actor.go(who, room) end
    end
  end
  timer = ui.every(o.interval or 33, function()
    if not ready then
      waited = waited + 1
      if menu.is_open(page) then begin()
      elseif waited > 90 then finish("lost") end
      return
    end
    local mx, my = input.mouse()
    local state = g:step(mx and mx - px, my and my - py)
    if g.clamped then input.warp(math.floor(px + g.mx), math.floor(py + g.my)) end   -- the real pointer stays near the circle too
    show()
    if state ~= "play" then finish(state) end
  end)
  return g
end

return crowbar

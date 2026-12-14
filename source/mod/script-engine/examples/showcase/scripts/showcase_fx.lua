-- Showcase helpers shared by the level scripts.
local fx = {}

local function when_open(page, fn)
  local timer, n = nil, 0
  timer = ui.every(30, function()
    n = n + 1
    if menu.is_open(page) then ui.cancel(timer) fn() elseif n > 100 then ui.cancel(timer) end
  end)
end

-- "Mash the space bar": fx.mash{ title, gain = 0.07, loss = 0.012, start = 0.3, timeout = 12000, done = function(won) end }
-- The bar fills with every press and drains all the time; full = won, empty (or out of time) = lost.
local mash
function fx.busy() return mash ~= nil end

local function bar_text(v)
  local n = math.floor(v * 20 + 0.5)
  return "[" .. string.rep("#", n) .. string.rep("-", 20 - n) .. "]"
end

function fx.mash(o)
  if mash then return false end
  o = o or {}
  mash = { v = o.start or 0.3, gain = o.gain or 0.07, loss = o.loss or 0.012, left = o.timeout or 12000, done = o.done, ready = false }
  menu.open("sc_mash", "dialogs/sc_mash.xml")
  input.capture({ "space" })
  when_open("sc_mash", function()
    menu.text("sc_mash", "title", o.title or "MASH SPACE!")
    menu.text("sc_mash", "bar", bar_text(mash and mash.v or 0))
    if mash then mash.ready = true end
  end)
  mash.timer = ui.every(33, function()
    if not mash or not mash.ready then return end
    mash.v = math.max(0, mash.v - mash.loss)
    mash.left = mash.left - 33
    menu.text("sc_mash", "bar", bar_text(mash.v))
    if mash.v >= 1 then fx.stop_mash(true) elseif mash.v <= 0 or mash.left <= 0 then fx.stop_mash(false) end
  end)
  return true
end

function fx.stop_mash(won)
  local m = mash
  if not m then return end
  log("SHOWCASE mash stop won=" .. tostring(won) .. " v=" .. tostring(m.v) .. " left=" .. tostring(m.left))
  mash = nil
  ui.cancel(m.timer)
  input.capture({ "space" }, false)
  menu.close("sc_mash")
  if m.done then m.done(won) end
end

on("key_down", function(key)
  if mash and mash.ready and (key == "space" or key == " ") then mash.v = math.min(1, mash.v + mash.gain) if mash.v >= 1 then fx.stop_mash(true) end end
end)

return fx

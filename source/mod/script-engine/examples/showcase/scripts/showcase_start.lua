-- Showcase, stage 2: the start scene and the animated main menu.
--   Start scene: a turning logo, a blinking "PRESS ANY KEY". After a key or a click the neighbor runs in
--   from the right, grabs the scene and drags it away to the left; the main menu is revealed under it.
--   Main menu (the game's own buttons): hovering slides a button right and grows it, pressing shrinks it,
--   releasing grows it back.
local start = { stage = nil }
local PAGE, FILE = "sc_start", "dialogs/sc_start.xml"

-- run fn once the page is really open (menu.open only queues it)
local function when_open(page, fn)
  local timer, n = nil, 0
  timer = ui.every(30, function()
    n = n + 1
    if menu.is_open(page) then ui.cancel(timer) fn() elseif n > 100 then ui.cancel(timer) end
  end)
end

local function spin_logo()
  if not menu.is_open(PAGE) or start.stage ~= "press" then return end
  menu.animate(PAGE, "logo", { rotate = 360, from = { rotate = 0 }, time = 2400, ease = "in_out_quad",
                               done = function() spin_logo() end })
end

local blink
local function blinking(on)
  if blink then ui.cancel(blink) blink = nil end
  if not on then menu.hide(PAGE, "press") return end
  local shown = true
  blink = ui.every(450, function() shown = not shown if shown then menu.show(PAGE, "press", true) else menu.hide(PAGE, "press") end end)
end

local function run_away()
  start.stage = "leaving"
  log("SHOWCASE stage leaving")
  input.capture({ "enter", "space" }, false)
  blinking(false)
  -- the neighbor runs in from the right and stops in the middle (running frames play all the time)
  menu.tween(PAGE, "nb", { from = { x = 900 }, x = 560, time = 700, ease = "out_quad" })
  ui.after(760, function()
    -- the logo jumps (he is startled it is spinning), then he grabs the scene and runs left with it
    menu.animate(PAGE, "logo", { scale = 1.25, time = 140, ease = "out_quad" })
    ui.after(240, function()
      menu.animate(PAGE, "logo", { scale = 1, rotate = 0, time = 120 })
      menu.tween(PAGE, nil, { x = -1000, time = 1900, ease = "in_cubic",
                              done = function()
                                menu.close(PAGE)
                                menu.alpha("mainmenu", 0)
                                log("showcase: main menu: " .. tostring(menu.splash_continue()))
                              end })
      menu.tween(PAGE, "nb", { x = 250, time = 1400, ease = "in_quad" })
    end)
  end)
end

on("menu_state", function(state)
  if state == 0 then
    start.stage = "press"
    input.capture({ "enter", "space" })
    menu.open("sc_back", "dialogs/sc_back.xml")     -- under the scene
    menu.open(PAGE, FILE)
    when_open(PAGE, function() spin_logo() blinking(true) log("SHOWCASE stage press") end)
  elseif state == 1 and start.stage == "leaving" then
    start.stage = "done"
    -- sc_back stays: it repaints the screen under pages that fly around (no trails)
    menu.fade("mainmenu", 1, 450, "out_quad")
    log("SHOWCASE stage menu")
    -- buttons fly in; after that they react to the mouse
    local names = { "start", "credits", "options", "quit" }
    menu.tween("mainmenu", "start",   { from = { x = -420 }, time = 650, ease = "out_back" })
    menu.tween("mainmenu", "credits", { from = { x = 900 },  time = 650, delay = 90,  ease = "out_back" })
    menu.tween("mainmenu", "options", { from = { x = -420 }, time = 650, delay = 180, ease = "out_back" })
    menu.tween("mainmenu", "quit",    { from = { x = 900 },  time = 650, delay = 270, ease = "out_back",
                                        done = function() start.ready = true end })
    local over = {}
    for _, name in ipairs(names) do
      menu.on("mainmenu", name, function()
        if not start.ready then return end
        over[name] = true
        menu.tween("mainmenu", name, { x = 262, time = 140, ease = "out_quad" })
        menu.animate("mainmenu", name, { scale = 1.06, time = 140, ease = "out_quad" })
      end, "enter")
      menu.on("mainmenu", name, function()
        over[name] = false
        menu.tween("mainmenu", name, { x = 248, time = 160, ease = "out_quad" })
        menu.animate("mainmenu", name, { scale = 1, time = 160, ease = "out_quad" })
      end, "leave")
      menu.on("mainmenu", name, function()
        if name == "start" then require("showcase_levels").before_open() end
        menu.animate("mainmenu", name, { scale = 0.9, time = 90, ease = "out_quad" })
      end, "down")
      menu.on("mainmenu", name, function()
        menu.animate("mainmenu", name, { scale = over[name] and 1.06 or 1, time = 200, ease = "out_back" })
      end, "up")
    end
  end
end)

-- the game's own splash would close on a key or a click: only our scene may end it
on("splash_leave", function() if start.stage and start.stage ~= "done" then return false end end)
on("key_down", function() if start.stage == "press" then run_away() end end)
on("mouse_down", function() if start.stage == "press" then run_away() end end)

return start

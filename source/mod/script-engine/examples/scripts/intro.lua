-- Своё вступление перед главным меню (подключается из init.lua: require("intro")).
--   1. Чёрный экран проявляется: «pls press ENTER» и рисованное колечко в углу.
--   2. Enter: экран гаснет, проявляется логотип команды на клетчатом фоне с версией.
--   3. Через 2,5 секунды логотип гаснет, открывается главное меню: оно проявляется,
--      кнопки въезжают по очереди слева и справа.
-- Картинки — заглушки из examples/gui/intro (кладутся в gfxdata.bnd, gui/intro/...),
-- страницы — dialogs/intro_press.xml и dialogs/intro_logo.xml (в gamedata.bnd).
-- Замени картинки своими — сценарий менять не нужно.

local intro = { stage = nil }

local function finish()
    intro.stage = "done"
    input.capture({ "enter" }, false)
    log("вступление: открываю меню: " .. tostring(menu.splash_continue()))
end

local function show_logo()
    intro.stage = "logo"
    menu.alpha("intro_logo", 0)
    menu.open("intro_logo", "dialogs/intro_logo.xml")
    menu.fade("intro_logo", 1, 500, "out_quad")
    ui.after(2500, function()
        if not menu.is_open("intro_logo") then finish() return end   -- страницы логотипа нет
        menu.fade("intro_logo", 0, 500, "in_quad", function()
            menu.close("intro_logo")
            finish()
        end)
    end)
end

on("menu_state", function(state)
    if state == 0 then
        -- Заставка игры (страница "splash") остаётся под нашими страницами: её закрывает
        -- только finish(). Enter забираем у игры, пока идёт вступление.
        intro.stage = "press"
        input.capture({ "enter" })
        menu.alpha("intro_press", 0)
        menu.open("intro_press", "dialogs/intro_press.xml")
        menu.fade("intro_press", 1, 700, "linear")
        -- Нет страницы (XML или картинки не положены) — не держим игрока на заставке.
        ui.after(1500, function()
            if intro.stage == "press" and not menu.is_open("intro_press") then
                log("вступление: нет dialogs/intro_press.xml — сразу в меню")
                finish()
            end
        end)
    elseif state == 1 and intro.stage == "done" then
        intro.stage = nil
        menu.alpha("mainmenu", 0)          -- до первого кадра меню, потом проявляется
        menu.fade("mainmenu", 1, 600, "out_quad")
        -- кнопки штатного меню: start, credits, options, quit (offset 248 в mainmenu.xml)
        menu.tween("mainmenu", "start",   { from = { x = -420 }, time = 650, ease = "out_back" })
        menu.tween("mainmenu", "credits", { from = { x = 900 },  time = 650, delay = 90,  ease = "out_back" })
        menu.tween("mainmenu", "options", { from = { x = -420 }, time = 650, delay = 180, ease = "out_back" })
        menu.tween("mainmenu", "quit",    { from = { x = 900 },  time = 650, delay = 270, ease = "out_back",
            done = function()
                -- кнопки на местах: при наведении светлеют и съезжают на 5 пикселей вправо
                menu.hover("mainmenu", { "start", "credits", "options", "quit" }, { dx = 5, glow = 0.25, time = 120 })
            end })
    end
end)

-- Клавиша или клик по заставке игры сами её закрыли бы — пока идёт вступление, нельзя.
on("splash_leave", function(how)
    if intro.stage and intro.stage ~= "done" then return false end
end)

on("key_down", function(key)
    if key == "enter" and intro.stage == "press" then
        intro.stage = "leaving"
        menu.fade("intro_press", 0, 450, "in_quad", function()
            menu.close("intro_press")
            show_logo()
        end)
    end
end)

return intro

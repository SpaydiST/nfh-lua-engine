-- Пример общего скрипта: выполняется один раз при запуске игры.
-- Положи в data\scripts\init.lua. Ctrl+F5 в игре перечитывает все скрипты.
local runs = store.get("runs", 0) + 1
store.set("runs", runs)
log("init.lua: запуск игры №" .. runs)

on("level_start", function(level)
    log("начался уровень " .. level)
end)

on("object_setup", function(name, room)
    if name == "woody" or name == "neighbor" then log(name .. " появился в комнате " .. room) end
end)

on("level_end", function(level)
    log("уровень " .. level .. " закончен, тиков всего: " .. game.ticks())
end)

-- Свои атрибуты XML: игра их не знает, загрузчик убирает их из level.xml / objects.xml и отдаёт скриптам при старте уровня.
-- mods/demo/gamedata/level_peep/level.xml: <actor name="neighbor" ... sight="cone" sight_range="400" sight_angle="50"/>
xml.attribute{ tag = "actor", name = "sight" }
xml.attribute{ tag = "actor", name = "sight_*" }
require("tracer").xml()          -- <actor sight="cone" .../> attaches a vision tracer at level start

-- Свои действия -----------------------------------------------------------
-- Объявляются только здесь: objects.xml уровня читается раньше скрипта уровня.
-- На level_peep клик Вуди по дивану теперь «использовать» (было «осмотреть»).
-- Анимации взяты из штатных действий Вуди. Что действие делает, решает levels\level_peep.lua.
-- Новый актёр (копия соседа) со своим маршрутом из neighbor_path.json; для проверки в игре (RunSmoke -End clone).
if store.get("smoke_end", "") == "clone" then
  actor.define{ level = "level_peep", name = "guard", room = "ancy", x = 300, y = 420 }
end

action.define{ level = "level_peep", object = "lir/sofa", name = "use", actor = "woody",
               anim = "use_mid", next_anim = "smile", time = 11, click = true }
-- Действие соседа «покурить у окна» на кухне. В objects.xml оно выглядело бы так:
--   <action name="smoke" actor="neighbor" actoranim="look1" actornextanim="ms1" time="48" noise="0"
--           behavior="smoke_scare" behavioractor="woody" scare_anim="fear1"/>
-- behavior и behavioractor — родные атрибуты игры: после действия она посылает Вуди поведение smoke_scare.
-- scare_anim игра не знает; его прочитает скрипт уровня.
action.define{ level = "level_peep", object = "kit/window", name = "smoke", actor = "neighbor",
               anim = "look1", next_anim = "ms1", time = 48,
               attrs = { behavior = "smoke_scare", behavioractor = "woody", scare_anim = "fear1" } }

-- Свой объект с графикой на уровне --------------------------------------------
-- Призрак в гостиной level_peep. Игра сама рисует его в слое 3 — между диваном (слой 2)
-- и актёрами (слой 4), анимирует и учитывает при наведении мыши.
-- Кадры лежат там же, где у игры: в gfxdata.bnd, папка lir/ghost (ghost1.tga, ghost2.tga,
-- TGA 16 бит, как кадры игры). Пока их там нет, объект просто не появится (строка в журнале).
gfx.define{ level = "level_peep", name = "lir/ghost", room = "lir", x = 420, y = 250, layer = 3,
            frames = { "ghost1.tga", "ghost2.tga" }, type = "loop" }
-- Второй телевизор на кухне из готовой графики игры (без кадров — берётся lir/tv целиком):
-- gfx.define{ level = "level_peep", name = "kit/tv2", gfx = "lir/tv", room = "kit", layer = 3 }

-- Начальная сцена (заставка, состояние меню 0) --------------------------------
-- INTRO = true: своё вступление из scripts/intro.lua (чёрный экран «press ENTER», логотип,
-- меню проявляется и кнопки въезжают). false: пример ниже — заставка игры въезжает сверху.
local INTRO = true
-- RunSmoke.ps1 sets store "smoke" for one run: the scripted in-game test replaces the intro.
if store.get("smoke") then INTRO = false require("smoke") end
if INTRO then require("intro") end
-- Страница заставки называется "splash"; её вид — dialogs/splasher.xml (можно заменить своим,
-- кнопки в нём теперь работают: menu.on("splash", "имя", ...)).
-- Здесь: заставка въезжает сверху; первые 1,5 секунды клавиша и клик её не закрывают;
-- через 8 секунд меню открывается само.
local splash_ready = false
on("menu_state", function(state)
    if INTRO or state ~= 0 then return end
    splash_ready = false
    menu.tween("splash", nil, { from = { y = -600 }, time = 900, ease = "out_bounce" })
    ui.after(1500, function() splash_ready = true end)
    ui.after(8000, function()
        if menu.is_open("splash") then log("заставка: время вышло, открываю меню: " .. tostring(menu.splash_continue())) end
    end)
end)
on("splash_leave", function(how)
    if INTRO then return end
    if not splash_ready then
        log("заставка: рано (" .. how .. ")")
        return false
    end
    log("заставка: ухожу (" .. how .. ")")
end)

-- Меню ------------------------------------------------------------------
-- Своя страница из data\dialogs\mods.xml поверх главного меню.
on("menu_state", function(state)
    log("меню: состояние " .. state)
    if state == 1 then
        menu.open("mods", "dialogs/mods.xml")
        -- Страница въезжает сверху и подпрыгивает (offset страницы в mods.xml — 20/20).
        menu.tween("mods", nil, { from = { y = -300 }, y = 20, time = 700, ease = "out_bounce" })
    end
end)

local presses = 0
menu.on("mods", "yes", function()
    presses = presses + 1
    log("страница mods: зелёная кнопка нажата " .. presses .. " раз")
    if presses % 2 == 1 then
        -- Нечётное нажатие: лампа замирает, а картинка красной кнопки рисуется левее.
        -- Нажимается красная кнопка по-прежнему на старом месте (справа).
        menu.stop("mods", "lamp")
        menu.draw("mods", "no", 320, 18)
    else
        menu.play("mods", "lamp")
        menu.draw("mods", "no")
    end
end)
-- Правый клик по зелёной: лампа проигрывается один раз с первого кадра.
menu.on("mods", "yes", function()
    menu.anim("mods", "lamp", { type = "oneshot", frame = 1, play = true })
end, "rclick")
-- Когда анимация oneshot дошла до конца, приходит событие "end".
menu.on("mods", "lamp", function()
    local frame, total = menu.frame("mods", "lamp")
    log("страница mods: лампа доиграла, кадр " .. frame .. " из " .. total)
    menu.anim("mods", "lamp", { type = "pingpong", play = true })
end, "end")
-- Красная кнопка улетает вверх, потом страница уезжает вправо и закрывается.
menu.on("mods", "no", function()
    if menu.tweening("mods", nil) then return end
    log("страница mods: кнопка улетает, закрываю")
    menu.tween("mods", "no", { dy = -500, time = 450, ease = "in_back" })
    menu.tween("mods", nil, { dx = 900, time = 500, delay = 300, ease = "in_cubic",
        done = function() menu.close("mods") end })
end)
menu.on("mods", nil, function(button) log("страница mods: курсор на кнопке " .. button) end, "enter")

-- Клики по штатному главному меню. Верни false, чтобы отменить действие игры.
menu.on("mainmenu", nil, function(button)
    log("главное меню: клик по " .. button)
end)

-- Запросы к игре ----------------------------------------------------------
-- Вторая слева кнопка панели запускает уровень по имени, вторая справа открывает настройки.
menu.on("mods", "level", function()
    log("страница mods: запускаю level_peep: " .. tostring(game.start_level("level_peep")))
end)
menu.on("mods", "opts", function()
    log("страница mods: открываю настройки: " .. tostring(game.options()))
end)

-- Флаг кадра: <image ... event="flash"/> в анимации lamp присылает "frame:flash".
local flashes = 0
menu.on("mods", "lamp", function()
    flashes = flashes + 1
    if flashes <= 5 then log("страница mods: лампа на кадре flash, раз " .. flashes) end
end, "frame:flash")

-- Inventory captions are shown over Woody instead of in the inventory (text_shown / bubble.show, see README).
on("text_shown", function(owner, object, key)
    if owner == "inventory" and object ~= "item" and bubble.show("woody", object, "description") then return false end
end)
on("text_hidden", function(owner)
    if owner == "inventory" then bubble.hide("woody") end
end)

require("duel")   -- F9 in a level: Woody and the neighbor talk, then Woody is caught
require("help")   -- F8: a help page written in Markdown (menu.markdown)

-- Пример скрипта уровня: действует только на level_peep и выгружается после него.
log("скрипт уровня " .. game.level .. " загружен")

-- Наблюдение за актёрами -------------------------------------------------
on("actor_room", function(name, room) log(name .. " перешёл в комнату " .. room) end)
on("actor_use", function(name, target) log(name .. " занял объект " .. target) end)
on("actor_leave", function(name, target) log(name .. " освободил объект " .. target) end)
on("actor_done", function(name, what, ok)
    log(name .. ": команда скрипта '" .. what .. "' " .. (ok == 1 and "выполнена" or "не удалась"))
end)

-- Каждое задание, которое игра ставит Вуди (код — адрес обработчика задания).
-- Если вернуть false, задание не будет поставлено.
on("actor_job", function(name, code)
    if name == "woody" then log("задание для woody: " .. code) end
end)
-- Задания и прерывания, которые отбросила блокировка (например, клики игрока).
on("actor_blocked", function(name, code)
    log("БЛОКИРОВКА: для " .. name .. " отброшено " .. code)
end)

local function report(name)
    local x, y = actor.pos(name)
    log(name .. ": комната " .. tostring(actor.room(name)) .. ", точка " .. tostring(x) .. "/" .. tostring(y)
        .. ", анимация " .. tostring(actor.anim(name)) .. ", занят " .. tostring(actor.busy(name)))
end

-- Действия и триггеры -----------------------------------------------------
-- actor_action: актёр начинает действие над объектом. Верни false, чтобы действия не было.
-- Так делаются свои пакости: смотришь, кто, над чем и что делает, и запускаешь свою логику.
on("actor_action", function(who, target, action)
    log("ДЕЙСТВИЕ: " .. who .. " -> " .. target .. " : " .. action)
end)
-- actor_trigger: до актёра дошёл триггер поведения (сосед что-то заметил, сработала пакость).
-- Верни false, чтобы актёр его не получил.
on("actor_trigger", function(who, behavior, source)
    log("ТРИГГЕР: " .. who .. " получил " .. behavior .. " от " .. source)
end)

-- Своя пакость: «шум в прихожей» ------------------------------------------
-- Вуди открывает шкаф в прихожей (штатное действие open над anc/ark). Дальше всё делает скрипт:
--   1) через 2 секунды сосед бежит на кухню, в точку 495/420;
--   2) минуту ему запрещено садиться на диван;
--   3) добежав, он кричит.
local prank = { started = false, no_sofa_until = 0, calling = false }
on("actor_action", function(who, target, action)
    if who == "woody" and target == "anc/ark" and action == "open" and not prank.started then
        prank.started = true
        prank.no_sofa_until = game.ticks() + 720
        log("ПАКОСТЬ: Вуди открыл шкаф, зову соседа на кухню")
        after(24, function()
            report("neighbor")
            prank.calling = actor.walk("neighbor", "kit", 495, 420, true)
            log("ПАКОСТЬ: сосед побежал на кухню: " .. tostring(prank.calling))
        end)
    end
    if who == "neighbor" and target == "lir/sofa" and (action == "sit" or action == "sit_remo")
            and game.ticks() < prank.no_sofa_until then
        log("ПАКОСТЬ: соседу не дали сесть (" .. action .. ")")
        return false
    end
end)
on("actor_done", function(who, what, ok)
    if who == "neighbor" and what == "walk" and prank.calling then
        prank.calling = false
        report("neighbor")
        if ok == 1 then
            log("ПАКОСТЬ: сосед на кухне, кричит: " .. tostring(actor.act("neighbor", "shout0")))
        else
            log("ПАКОСТЬ: сосед до кухни не дошёл")
        end
    end
end)

-- Своё действие: «кнопка на диване» ---------------------------------------
-- Действие «использовать» у дивана объявлено в init.lua (action.define). Здесь — что оно делает.
local pin = false
-- Начало: если кнопка уже лежит, второй раз действие не нужно — отменяем.
action.on("lir/sofa", "use", function(who)
    if pin then
        log("КНОПКА: уже лежит, действие отменено")
        return false
    end
    log("КНОПКА: " .. who .. " подкладывает кнопку")
end)
-- Конец: анимация доиграла — кнопка на месте.
action.on("lir/sofa", "use", function(who)
    pin = true
    log("КНОПКА: кнопка на диване, ждём соседа")
end, "done")
-- Сосед садится: вместо «сесть» он подпрыгивает (штатное действие surprise у дивана).
-- Новое задание ставим через after(0, ...): прямо внутри события игра ещё выполняет отменённое задание.
action.on("lir/sofa", nil, function(who, target, act)
    if pin and who == "neighbor" and (act == "sit" or act == "sit_remo") then
        pin = false
        log("КНОПКА: сосед сел на кнопку!")
        after(0, function()
            log("КНОПКА: surprise: " .. tostring(actor.use("neighbor", "lir/sofa", "surprise")))
        end)
        return false
    end
end)
action.on(nil, nil, function(who, target, act)
    log("ДЕЙСТВИЕ ЗАКОНЧЕНО: " .. who .. " -> " .. target .. " : " .. act)
end, "done")

-- Своё действие соседа и своё поведение -------------------------------------
-- Действие smoke у kit/window объявлено в init.lua (в своих уровнях его можно просто вписать в objects.xml).
-- Здесь его запускает скрипт через 40 секунд. Как реакция на триггер: сосед бросает маршрут,
-- идёт курить, а потом продолжает маршрут с того шага, на котором его прервали.
local scared = false
after(480, function()
    log("КУРЕНИЕ: сосед идёт к окну: " .. tostring(actor.use("neighbor", "kit/window", "smoke")))
end)
local function scare(who, attr)
    scared = true
    local anim = attr.scare_anim or "fear1"
    log("ИСПУГ: " .. who .. " пугается, анимация " .. anim .. " (из XML)")
    actor.stop(who)
    log("ИСПУГ: play " .. tostring(actor.play(who, anim)))
end
action.on("kit/window", "smoke", function(who, obj, act, attr)
    scared = false
    log("КУРЕНИЕ: " .. who .. " закурил, scare_anim = " .. tostring(attr.scare_anim))
end)
action.on("kit/window", "smoke", function(who, obj, act, attr)
    log("КУРЕНИЕ: докурил; игра должна послать " .. tostring(attr.behavior) .. " актёру " .. tostring(attr.behavioractor))
    -- Если игра поведение не передала, пугаем сами (видно в журнале, какой путь сработал).
    after(24, function()
        if not scared then
            log("КУРЕНИЕ: поведение не пришло, пугаю из скрипта")
            scare(attr.behavioractor or "woody", attr)
        end
    end)
end, "done")
-- Своё поведение: игра про smoke_scare ничего не знает, что делать — решает скрипт.
-- Таблица attr собрана из XML: действие, пославшее поведение, <behavior> и <trigger> из trigger.xml.
behavior.on("smoke_scare", function(who, source, attr)
    log("ПОВЕДЕНИЕ smoke_scare пришло: " .. who .. " от " .. source)
    after(0, function() scare(who, attr) end)
    return false
end)

-- Переносимый объект ------------------------------------------------------
-- Из консоли: carry("lir/tv") — телевизор прицепляется к Вуди: сдвигается ровно на столько,
-- на сколько прошёл Вуди, и переходит с ним в другие комнаты (dx = 40 — чуть правее).
-- drop() — оставить его там, где он сейчас стоит.
local carried
function carry(name)
    if carried then object.unfollow(carried) end
    carried = name
    log("НЕСУ: " .. name .. " " .. tostring(object.follow(name, "woody", 40, 0)))
end
function drop()
    if not carried then return false end
    object.unfollow(carried)
    local room, x = object.room(carried), object.pos(carried)
    log("ПОСТАВИЛ: " .. carried .. " в " .. tostring(room) .. ", x = " .. tostring(x))
    carried = nil
    return true
end

-- Свои флаги и курсор ------------------------------------------------------
-- Флаг "spooky" придуман здесь. Его можно дать объекту из скрипта (как ниже)
-- или в objects.xml строкой <scriptflag name="spooky"/> внутри <object>.
-- Свой курсор: картинка data\cursor\ghost.tga (32x32, как у курсоров игры), остриё в центре.
cursor.define("ghost", "cursor/ghost.tga", 16, 16)
object.set_flag("lir/tv", "spooky")
-- У дивана свой клик (см. «кнопка на диване»), поэтому призрачного курсора на нём нет: виден курсор игры.
-- hover приходит, когда под мышью оказался другой объект ("" — никакого).
-- Если вернуть имя курсора игры, он заменит тот, что выбрала игра.
local last_hover
on("hover", function(name, second)
    local key = name .. "|" .. second
    if key ~= last_hover then
        last_hover = key
        log("ПОД МЫШЬЮ: '" .. name .. "' / '" .. second .. "' [" .. (name ~= "" and table.concat(object.flags(name), ", ") or "") .. "]")
    end
    if name ~= "" and object.has_flag(name, "spooky") then return "ghost" end
end)

-- Панель поверх уровня ---------------------------------------------------
-- level_screen приходит, когда экран уровня готов (и снова, если игра его перестроила).
on("level_screen", function()
    log("экран уровня готов, открываю панель")
    menu.open("hud", "dialogs/hud.xml")
end)
-- Обработчик кнопки работает вне кода уровня, поэтому команды актёрам идут через after(0, ...).
menu.on("hud", "go", function()
    after(0, function()
        report("woody")
        log("кнопка панели: веду Вуди к дивану: " .. tostring(actor.go("woody", "lir/sofa")))
    end)
end)
menu.on("hud", "hide", function()
    log("кнопка панели: закрываю панель")
    menu.close("hud")
end)

-- Поимка ------------------------------------------------------------------
-- Первые три раза сосед Вуди «не замечает», на четвёртый ловит как обычно.
local escapes = 0                  -- how many catches are cancelled (0: none; a cancelled catch leaves the neighbor walking on)
on("woody_caught", function(who, room)
    if escapes > 0 then
        escapes = escapes - 1
        log("catch cancelled in " .. room .. ", cancels left: " .. escapes)
        return false
    end
    if require("duel").busy() then return end        -- the duel scene (scripts/duel.lua) speaks for itself
    log("catch in " .. room .. " allowed")
    -- Bubbles (scripts/speech.lua): our cloud over the neighbor, the game's own bubble over Woody.
    local speech = require("speech")
    speech.say("neighbor", "Stop right there!", { time = 1500 })
    bubble.say("woody", "Uh-oh...", { time = 1500 })
end)

-- crowbar mini-game on lir/tv ------------------------------------------------
-- The game comes FIRST: a left click on the TV is taken from the game (input.capture while the pointer is over it),
-- so Woody does not even start walking. The crowbar game opens above Woody (the neighbor runs to his room).
-- Win: only now Woody goes and uses the TV. Loss: nothing happens to the TV and Woody is frightened (fear1).
local crowbar_state = "idle"          -- idle | playing | allow
local tv_over = false
local TV_BUTTON = { "mouse_left" }
on("hover", function(name)
    if crowbar_state ~= "idle" then return end
    local over = name == "lir/tv" and actor.controlled() == "woody"
    if over ~= tv_over then tv_over = over input.capture(TV_BUTTON, over) end
end)
local function play_crowbar()
    crowbar_state = "playing"
    tv_over = false
    input.capture(TV_BUTTON, false)
    log("crowbar: started before the action")
    after(0, function()
        local started = require("crowbar").start{
            player = "woody",
            on_win = function()
                log("crowbar: won, Woody goes to use the TV")
                crowbar_state = "allow"
                actor.use("woody", "lir/tv", "use")
            end,
            on_lose = function()
                log("crowbar: lost, the TV is left alone, Woody fears")
                crowbar_state = "idle"
                actor.play("woody", "fear1")
            end,
        }
        if not started then crowbar_state = "idle" log("crowbar: the page did not open") end
    end)
end
on("mouse_down", function(button)
    if button == "left" and tv_over and crowbar_state == "idle" then play_crowbar() end
end)
-- A use that still gets through (Woody sent there by a script) is held back the same way.
action.on("lir/tv", "use", function(who)
    if who ~= "woody" then return end
    if crowbar_state == "allow" then crowbar_state = "idle" return end     -- the use after a win goes through
    if crowbar_state == "playing" then return false end
    play_crowbar()
    return false
end)

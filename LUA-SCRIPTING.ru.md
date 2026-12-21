# Как писать Lua-скрипты для «Как достать соседа» (Build 84): полное руководство с примерами

Это практическое руководство: от первой строчки до сложных сценок. Каждый раздел — коротко «что это» и готовый пример, который можно вставить и запустить. Точный справочник по каждому аргументу: `source/mod/script-engine/REFERENCE.ru.md`, краткая таблица API: `README.ru.md`, пошаговые рецепты: `GUIDE.md`. Рабочие примеры целиком — `source/mod/script-engine/examples/showcase/scripts/`.

## Оглавление

1. Куда класть скрипты и как их запускать
2. Главные правила (прочитай обязательно)
3. Основы: события, таймеры, сценки
4. Время: тики и миллисекунды
5. Узнаём имена: объекты, комнаты, актёры, анимации
6. Консоль: пробуем на лету
7. Актёры: ходьба, действия, маршруты, двери
8. Объекты: двигать, прятать, заменять, анимировать
9. Свои действия, поведения, реакции соседа
10. Очки, победа, поражение
11. Камера
12. Звук и музыка
13. Ввод: клавиши и мышь
14. Меню и страницы: открыть, двигать, текст, Markdown, векторы
15. Облачка и диалоги, сценки (`speech`, `scene`)
16. Эффекты: прозрачность, цвет, масштаб, поворот, crop
17. Свои объекты, двери, актёры (`init.lua`)
18. Расширения XML и трассер зрения
19. Катсцены
20. Мини-игры (удержание, лом)
21. Сохранение данных
22. Целые примеры: готовые мини-моды
23. Отладка и частые ошибки
24. Шпаргалка

---

## 1. Куда класть скрипты и как их запускать

Скрипты лежат в архиве `data\modloader.bnd` (это обычный zip). Структура внутри:

```
scripts/init.lua                    -- один раз при запуске игры
scripts/levels/level_peep.lua       -- при старте уровня level_peep (или level_peep/script.lua)
scripts/мойМодуль.lua               -- модуль: require("мойМодуль")
```

Два способа редактировать:

**А. Через исходники showcase (удобно, рекомендуется).** Правишь файлы в `source/mod/script-engine/examples/showcase/scripts/`, потом, закрыв игру:

```powershell
cd source\mod\script-engine\examples
python build_showcase.py <папка игры, где лежат bin84 и data>
```

Скрипт сам собирает `modloader.bnd` (и картинки в `gfxdata.bnd`).

**Б. Напрямую в архиве.** Открой `modloader.bnd` в 7-Zip, правь `scripts/init.lua` или `scripts/levels/<уровень>.lua`, сохрани. Пути внутри архива — с прямыми слэшами `/`.

В игре **Ctrl+F5** перечитывает все скрипты без перезапуска. Лог — `Документы\JoWooD\NFH1\modloader\lastet.log`, строки скриптов помечены `[ScriptEngine]`. Ошибка в скрипте не роняет игру: пишется файл и строка, остальное работает.

Уровни: `level_peep` (подглядывание), `level_sofa` (диван), `level_mail` (почта) и остальные из игры. Скрипт уровня исполняется при старте этого уровня и выбрасывается, когда уровень кончается.

## 2. Главные правила

1. **Управлять актёрами, объектами, камерой можно только из кода уровня:** файл уровня, таймеры, события уровня, `run`-сценки, консоль на уровне. Из `init.lua` в момент запуска игры (уровня ещё нет) и из обработчиков меню эти функции вернут `nil`. Обходной путь: `after(0, function() ... end)`.
2. **Объявления только в `init.lua`:** `gfx.define`, `door.define`, `object.borrow`, `actor.define`, `action.define`, `xml.attribute`. Уровень читает свой XML раньше, чем запускается его скрипт. После изменения: Ctrl+F5 и новая загрузка уровня.
3. **Глобальные переменные, обработчики, таймеры и сценки уровня исчезают вместе с уровнем.** Долгие данные — в `store` (на диске), на время уровня — в `state`.
4. **Безопасность:** нет `io`, `os`, `package`, `dofile`; бесконечный цикл прерывается; память до 64 МБ.
5. **Только Build 84.** На другой сборке движок пишет `REFUSED` и ничего не делает.
6. **`actor_done` отдаёт 1/0, а не true/false.** В Lua `0` — это «истина», поэтому проверяй `ok == 1` (или `ok ~= 0`).
7. **Нельзя отдавать соседу `enter` на дверь «вручную»:** анимация двери проиграется дважды. Для двери есть `actor.through` (раздел 7).

## 3. Основы: события, таймеры, сценки

### Подписка на события

```lua
-- scripts/levels/level_peep.lua
log("мой скрипт загружен")                       -- строка в lastet.log

on("level_start", function(level) log("начался " .. level) end)
on("level_end",   function(level) log("кончился " .. level) end)

local id = on("tick", function(n) end)           -- каждый тик уровня
off(id)                                          -- отписка

on("actor_room", function(name, room)            -- актёр перешёл в комнату
  log(name .. " теперь в " .. room)
end)

on("actor_room", function(name, room)            -- третий аргумент: фильтр по первому аргументу события
  log("Вуди зашёл в " .. room)
end, "woody")
```

Основные события: `game_start`, `level_start(уровень)`, `level_end(уровень)`, `level_screen`, `tick(n)`, `menu_state(n)` (0 заставка, 1 главное меню, 3 меню паузы), `object_setup`, `actor_room`, `actor_use`, `actor_leave`, `actor_done(имя, вид, ok)`, `actor_action(актёр, объект, действие)`, `actor_trigger`, `actor_job`, `woody_caught(сосед, комната)`, `hover(имя, действие)`, `key_down/key_up(клавиша)`, `mouse_down/up(кнопка, x, y)`, `mouse_move`, `wheel`, `text_shown/text_hidden`, `tracer_spot/tracer_lost`, `anim_end`.

**Отмена:** обработчики `actor_action`, `actor_trigger`, `actor_job`, `woody_caught`, `splash_leave`, `text_shown` могут вернуть `false`, и игра не выполнит задуманное.

```lua
-- Сосед не может смотреть телевизор
on("actor_action", function(actor_name, object, action)
  if actor_name == "neighbor" and object == "lir/tv" then return false end
end)

-- Свои события
on("моё_событие", function(a, b) log("получил " .. a .. " " .. b) end)
emit("моё_событие", 1, 2)
```

### Таймеры

```lua
local t = after(48, function() log("прошло ~4 секунды") end)   -- один раз, в тиках
local e = every(12, function() log("каждую секунду") end)      -- повторять
cancel(e)                                                     -- остановить
```

### Сценки-корутины: `run`, `wait`, `wait_event`

Самый удобный способ писать «сначала это, потом то»:

```lua
run(function()
  wait(24)                                    -- пауза 24 тика (~2 с)
  actor.walk("woody", "lir", 400, 420)
  local who, kind, ok = wait_event("actor_done", "woody")   -- ждать окончания
  if kind == "walk" and ok == 1 then
    score.add(10)
    camera.shake(6, 300)
  end
end)
```

Внутри `run` можно писать циклы, условия, вызывать другие сценки:

```lua
run(function()
  for i = 1, 3 do
    actor.play("neighbor", "fear1")
    wait(20)
  end
end)
```

Помощники: `math.clamp/lerp/round/sign/dist/chance/pick`, `string.split/trim/starts/ends`, `table.copy/keys/count/contains/find/dump`, `dump(...)`.

```lua
local who = math.pick({ "woody", "neighbor" })
if math.chance(0.25) then log("повезло") end
log(table.dump({ a = 1, b = { 2, 3 } }))
```

## 4. Время

- **На уровне время в тиках** игры (как `time` в XML). Тик ≈ 83 мс, около 12 тиков в секунду: `wait(24)` ≈ 2 с. Пауза игры останавливает тики.
- **В меню и для страниц время в миллисекундах:** `ui.after(500, fn)`, `ui.every(100, fn)`, `ui.time()`, `ui.cancel(id)`.

## 5. Узнаём имена

- **Объекты и актёры** — как в `objects.xml` уровня: `lir/tv`, `kit/fridge`, `woody`, `neighbor`, `neighbor2`. Проще всего узнать в игре: наведи мышь, имя уйдёт в лог.
  ```lua
  on("hover", function(name, action) log("под мышью: " .. name .. " / " .. action) end)
  ```
- **Комнаты** — как в `level.xml`: `lir`, `kit`, `bal`.
- **Анимации** — как в `anims.xml`: `ms`, `mg0`, `fear1`, `use_mid`.
- **Кнопки страницы** — атрибут `name` в XML страницы (главное меню: `start`, `credits`, `options`, `quit`).
- Списки: `actor.list()`, `object.list([уровень])`, `action.list(объект)`, `object.flags(имя)`, `font.list()`.

## 6. Консоль — главный инструмент

Клавиша **`ё`** или `` ` `` открывает консоль в меню, на паузе и на уровне. Пишешь строку Lua — выполняется и печатает результат.

```
= actor.room("neighbor")
kit
= actor.pos("woody")
400  420
= object.list()
```

Tab дополняет имена (внутри кавычек — объекты, комнаты, актёры уровня), ↑/↓ — история, PageUp/PageDown — прокрутка, Ctrl+L — очистить. Имя функции без скобок (`camera.set`) покажет пример вызова. `console.echo(true)` дублирует лог в консоль. Глобальные переменные видны из консоли, `local` — нет.

Сначала пробуй команду в консоли, потом переноси в файл.

## 7. Актёры

Имена: `woody`, `neighbor`, `neighbor2` и всё, что объявишь через `actor.define`.

### Чтение состояния

```lua
actor.room("neighbor")      -- "kit" или nil (нил в момент прохода через дверь)
actor.pos("woody")          -- x, y
actor.anim("woody")         -- текущая анимация
actor.using("neighbor")     -- объект, который занимает, или nil
actor.busy("neighbor")      -- есть ли задания
actor.exists("neighbor2")
actor.list()
actor.info("neighbor")      -- { name, room, x, y, using, anim, busy, locked, routine }
```

### Команды движения

Все возвращают `true`, если задание поставлено; по окончании приходит событие `actor_done(имя, "walk"|"go"|"use", 1|0)`.

```lua
actor.walk("woody", "lir", 400, 420)             -- идти в точку комнаты
actor.walk("neighbor", "kit", 300, 420, true)    -- бегом
actor.go("woody", "lir/sofa")                    -- подойти к объекту
actor.use("neighbor", "kit/fridge", "open")      -- подойти и выполнить действие
actor.act("neighbor", "shout0")                  -- действие самого актёра (крик, испуг)
actor.play("woody", "fear1", { next = "ms0" })   -- анимация, потом другая
actor.stop("neighbor")                           -- сбросить задания
actor.leave("woody")                             -- освободить занятый объект
```

Типичный паттерн «пойти и дождаться»:

```lua
run(function()
  if not actor.go("woody", "lir/sofa") then return end
  local who, kind, ok = wait_event("actor_done", "woody")
  if kind ~= "go" or ok ~= 1 then log("не дошёл") return end
  score.add(10)
end)
```

`actor.go` работает, если у объекта есть точка подхода для этого актёра (Вуди к «своим» объектам, сосед — к «своим»). Для произвольного места используй `actor.walk`.

### Через дверь: `actor.through`

Правильный способ провести актёра в соседнюю комнату с настоящей анимацией двери (одна анимация входа, одна выхода):

```lua
actor.through("neighbor", "lir/kit")                       -- из lir в kit
actor.through("neighbor", "lir/kit", { run = true, timeout = 300,
  on_done = function(ok) log("прошёл: " .. tostring(ok)) end })
```

Движок отправляет ровно один `leave` на парную дверь `kit/lir` назначения, остальное делает сама игра. Не отправляй `enter` вручную.

### Маршруты из нескольких шагов: `actor.path`

```lua
actor.path("neighbor", {
  { go = "kit/fridge" },
  { use = "kit/fridge", action = "open" },
  { play = "fear1", wait = 24 },
  { walk = { "lir", 400, 420 } },
  { door = "lir/kit" },                 -- через дверь
  { act = "shout0" },
  { wait = 48 },
}, { loop = false, run = false, timeout = 1800, on_done = function(ok) end })
actor.path_stop("neighbor")
```

Зависший или отказанный шаг пропускается и пишется в лог. Новый маршрут актёра заменяет старый; маршрут кончается вместе с уровнем.

### Кукла: полное управление скриптом

```lua
actor.puppet("neighbor")           -- ходит только по скрипту, обычный маршрут ждёт
-- ... команды actor.walk / go / use ...
actor.puppet("neighbor", false)    -- отпустить, маршрут продолжится с того же шага
actor.is_puppet("neighbor")
```

Перед `game.win()` / `game.lose()` / `actor.catch_woody()` отпусти кукол, иначе уровень может «зависнуть» в ожидании заданий.

### Управлять другим актёром (игрок играет за соседа)

```lua
actor.puppet("neighbor", false)
actor.control("neighbor")          -- клики и WASD теперь у соседа
actor.click_use(true)              -- ЛКМ по объекту — случайное его действие
actor.controlled()                 -- кто управляется сейчас
actor.control("woody")             -- вернуть Вуди
```

### Поимка, блокировки, предметы, скорость

```lua
actor.catch_woody()                      -- штатная сцена поимки, уровень проигран
on("woody_caught", function(neighbor, room) return false end)   -- запретить поимку

actor.lock("woody") actor.unlock("woody")
actor.item("woody", "egg")  actor.give("woody", "egg", 2)
actor.speed("woody", "mg0")  actor.set_speed("woody", "mg0", 6)
actor.style("neighbor", "sneak")          -- walk, sneak, run, toilet, bowling, skate, pie
```

### Команды соседу

Команды соседу (`neighbor`, `neighbor2`) работают как реакция: он бросает шаг своего расписания, выполняет команду, затем возвращается на тот же шаг. Если сидит — сначала встаёт. Поимка Вуди и `actor.stop` отменяют команду.

## 8. Объекты

Работают из кода уровня.

```lua
object.exists("lir/tv")   object.room("lir/tv")   object.pos("lir/tv")
object.move("lir/tv", 100, 0)           -- сдвиг от исходного места (0,0 — на место)
object.hotspot("lir/tv", "woody")       -- где стоит актёр, чтобы использовать
object.place("lir/tv", "kit")           -- поставить в комнату (с false — скрытым)
object.remove("lir/tv")
object.replace("lir/sofa", "lir/sofa_fartbag")   -- как пакости
object.state("lir/tv", "state_name")
object.spawn("kit/tv2", "kit", 300, 420)         -- показать заранее объявленный объект
```

### Привязка и плавное движение

```lua
object.follow("lir/tv", "woody", 40, 0)    -- едет за Вуди, переходит с ним по комнатам
object.unfollow("lir/tv")
object.tween("lir/tv", { dx = 100, time = 24, ease = "out_back",
  done = function(name) log("доехал") end })
object.tween("lir/ghost", { alpha = 0, time = 48, done = function(n) object.remove(n) end })
```

Кривые `ease`: `linear`, `in_quad`, `out_quad`, `in_out_quad`, `in_cubic`, `out_cubic`, `in_out_cubic`, `in_back`, `out_back`, `in_bounce`, `out_bounce`, `out_elastic` или своя функция `t -> доля`.

### Анимация, флаги, свойства

```lua
object.anim("lir/tv", "on")
object.anim("lir/ghost", "scare", { next = "ms", done = function(name, anim) log("испугал") end })
local anim, frame, frames, loop = object.animation("lir/tv")
on("anim_end", function(name, anim) end)

object.flags("lir/tv")
object.has_flag("lir/tv", "spooky")
object.set_flag("lir/tv", "spooky", true)            -- свой флаг скриптов
object.game_flag("lir/closet", "hideout", true)      -- флаг игры: container, hideout, singleuse, doorup...
object.set_hotspot("lir/tv", "woody", 300, 420)      -- где встаёт актёр
```

Неизвестная анимация вернёт `false` (иначе объект стал бы невидимым и некликабельным).

### Свой курсор

```lua
cursor.define("ghost", "gui/cursor/ghost.tga", 4, 4)       -- init.lua
on("hover", function(name)
  if name ~= "" and object.has_flag(name, "spooky") then return "ghost" end
end)
```

Курсоры игры: `arrow`, `wait`, `hide`, `camera`, `doorup/right/down/left`, `use`, `usewith`, `move`, `look`, `nocombine`. Нужны включённые цветные курсоры в настройках игры.

## 9. Свои действия, поведения, реакции

### Объявить новое действие (`init.lua`)

```lua
action.define{ level = "level_peep", object = "kit/window", name = "smoke", actor = "neighbor",
               anim = "look1", next_anim = "ms1", time = 48,
               attrs = { behavior = "smoke_scare", behavioractor = "woody", scare_anim = "fear1" } }
```

`name = "use"` с `click = true` — действие по обычному клику Вуди. Имя предмета из инвентаря — применение предмета к объекту. Любое другое имя — действие только из скрипта через `actor.use`.

### Реакция на действие

```lua
action.on("kit/window", "smoke", function(who, object, name) log(who .. " закурил") end)           -- начало; false отменяет
action.on("kit/window", "smoke", function(who) log(who .. " докурил") end, "done")                 -- конец
action.on(nil, "use", function(who, obj) log(who .. " использует " .. obj) end)                    -- nil = любой
```

### Поведения и триггеры

```lua
on("actor_trigger", function(who, behavior, source)
  if behavior == "freeze" then return false end    -- актёр не получит триггер
end)
actor.trigger("woody", "smoke_scare", "kit/window")     -- послать триггер как игра

behavior.on("smoke_scare", function(who, source, attr)
  after(0, function() actor.play(who, attr.scare_anim or "fear1") end)
  return false                                          -- родной реакции игры не будет
end)
```

Новые задания актёрам ставь через `after(0, ...)`, иначе игра ещё разбирает текущее.

### Менять данные действий на лету

```lua
action.get("kit/window", "peep_no_binoculars", "neighbor")
action.set("kit/window", "peep_no_binoculars", { time = 46, noise = 2 }, "neighbor")
action.set("lir/tv", "use", { actoranim = "use_low" }, "woody")
action.info("kit/window", "smoke")        -- атрибуты как в XML (в том числе свои)
```

Изменение действует со следующего начала действия, до перезагрузки уровня.

## 10. Очки и конец уровня

```lua
score.get()         -- процент пакостей, 0..100
score.add(10)       score.set(0)
goal.set(60)        -- победа, как только очки >= 60 (goal.set(0) — сразу; goal.set() — снова 100)
game.win()   game.lose()
```

Очки — штатный процент игры, интерфейс идёт за ними. Конец уровня: сначала отпусти кукол, потом `game.win()` (лучше в `run` после небольшой паузы):

```lua
actor.control("woody")
actor.puppet("neighbor", false)
run(function() wait(12) game.win() end)
```

Другое: `game.level`, `game.build`, `game.ticks()`, `game.start_level("level_sofa")`, `game.options()`, `game.quit()`, `game.read_data("путь в gamedata.bnd")`, `game.logicfps()` (сколько тиков логики в секунду, стандарт 12) и `game.logicfps(24)` (задать от 1 до 96, как клавиши `speed_inc`/`speed_dec`; `wait`, `after` и `every` считают тики и идут быстрее или медленнее вместе с ней).

## 11. Камера

Экран уровня 800×512, камера двигается по всему уровню. Для удержания нужны Layers99 + WindowAlphaFix (32-бит окно).

```lua
local x, y = camera.pos()
camera.set(400, 0)                         -- встать и держать
camera.move_to(800, 0, 48, "in_out_quad")  -- плавный въезд за 48 тиков
camera.center("lir/tv")                    -- объект в середину (true — сразу)
camera.follow("neighbor")                  -- следить за актёром или объектом
camera.shake(8, 600)                       -- тряска: пиксели, миллисекунды
camera.release()                           -- отдать камеру игре
camera.screen("woody")                     -- позиция на экране
```

С концом уровня камера возвращается игре.

## 12. Звук и музыка

Файлы берутся из `sfxdata.bnd` по путям из `sfxdata.xml`.

```lua
sound.play("sfx/applause.wav", 0.8, 0.5)     -- громкость 0..1, панорама 0..1
sound.stop("sfx/applause.wav")
sound.jingle("music/jingle_joke.mp3")        -- один раз поверх музыки
music.play("music/ingame1_fast.mp3", 500)    -- вместо музыки игры (до music.reset)
music.reset()                                -- вернуть музыку игры
music.stop()
```

Музыка уровня без скриптов: положи `ingame.wav` в папку уровня в `modloader.bnd` (`level_peep/ingame.wav`).

## 13. Ввод

```lua
input.capture({ "f" })                       -- игра клавишу не видит, скрипт видит
on("key_down", function(key) if key == "f" then camera.shake(6, 300) end end)
on("mouse_down", function(button, x, y) log(button .. " " .. x .. "," .. y) end)
local x, y = input.mouse()
if input.held("shift") then log("shift зажат") end
input.warp(400, 300)                         -- поставить курсор
```

Захват `"mouse_left"` прячет от игры и нажатие, и отпускание. Клавишу консоли захватить нельзя. Пока открыта консоль, события клавиш не приходят.

## 14. Меню и страницы

Страница — XML `dialogs/<имя>.xml` внутри `gamedata.bnd`. Имя страницы придумываешь сам.

`dialogs/hello.xml`:
```xml
<?xml version="1.0"?>
<dialog gfx="gui/ingame/messagebox_low2.tga" offset="20/20">
  <button name="ok" offset="13/18">
    <image name="std"   gfx="gui/ingame/messagebox_ok_std.tga"/>
    <image name="hover" gfx="gui/ingame/messagebox_ok_hover.tga"/>
    <image name="down"  gfx="gui/ingame/messagebox_ok_pressed.tga"/>
  </button>
</dialog>
```

```lua
on("menu_state", function(state)
  if state == 1 then                                   -- главное меню
    menu.open("hello", "dialogs/hello.xml")
    menu.tween("hello", nil, { from = { y = -300 }, time = 600, ease = "out_bounce" })   -- въезд сверху
  end
end)
menu.on("hello", "ok", function() menu.close("hello") end)
```

На уровне открывай страницы в обработчике `level_screen`. `menu.open` ставит открытие в очередь; прямой `menu.add_text` сразу после него может вернуть false, вызывай после `menu.is_open` через `ui.after(50, ...)`.

### Обработчики и управление элементами

```lua
menu.on(page, "btn", fn)                 -- click
menu.on(page, "btn", fn, "enter")        -- вид: click, double, rclick, enter, leave, down, up, hold, hover, change, end
menu.on(page, nil, fn)                   -- любая кнопка страницы
menu.show(page, "el", true)  menu.hide(page, "el")
menu.move(page, "el", x, y)  menu.place(page, x, y)  menu.pos(page, "el")
menu.tween(page, "el", { x = 100, time = 400, ease = "out_back", delay = 200, done = function() end })
menu.alpha(page, 0.5)  menu.fade(page, 0, 500, "out_quad", function() end)
screen.fade_out(400, function() end)  screen.fade_in(400)
menu.hover("mainmenu", { "start", "quit" }, { dx = 5, glow = 0.25, time = 120 })
```

Если обработчик штатной кнопки (`mainmenu`, `options`) вернёт `false`, действие игры отменится.

### Текст и шрифты

```lua
menu.text("hud", "score", "Очки: 42")
menu.color("hud", "score", 255, 200, 0)
menu.font("hud", "score", "menu_big")
menu.align("hud", "score", "center")
menu.add_text("hud", "noise", { x = 20, y = 10, w = 200, h = 20, font = "menu_normal", text = "Шум: 0" })
font.define("huge", "Arial", 40, true)       -- системный шрифт; кириллица зависит от шрифта
font.list()  font.exists("menu_big")
```

Текст не становится прозрачным вместе со страницей, прячь его `menu.hide`.

### Ползунки, поля ввода, кнопки уровней

```lua
menu.value("options", "volume")            -- прочитать
menu.value("options", "volume", 0.5)       -- задать
menu.range("options", "volume", 0, 100, 10)
menu.on("options", "volume", function(v) end, "change")
menu.edit("console", "input", "текст")     -- <editcontrol>
menu.level("levels", "level3", "finished") -- disabled, playable, finished, perfect
```

### Markdown и векторы

```lua
menu.markdown("my_help", "body", "# Заголовок\n\n- пункт 1\n- пункт 2\n\n**важно**", { x = 20, y = 20, w = 400, size = 14 })
menu.markdown("my_help", "body", game.read_data("docs/help.md"), { x = 20, y = 20, w = 400 })
menu.vector("page", "star", "star", { x = 100, y = 100, w = 40, h = 40, color = { 255, 200, 0 } })
-- фигуры: star heart arrow cross check triangle circle square; свои: vector.define; или SVG-текст/файл
local draw = require("draw")   -- draw.rect/circle/polygon/line/bars/plot/pie/svg
```

Рендер рисует чётко только вертикальные края: горизонтальные контуры делай пунктиром коротких штрихов.

### Своя заставка

```lua
local ready = false
on("menu_state", function(state)
  if state ~= 0 then return end
  menu.tween("splash", nil, { from = { y = -600 }, time = 900, ease = "out_bounce" })
  ui.after(1500, function() ready = true end)
  ui.after(8000, function() menu.splash_continue() end)
end)
on("splash_leave", function(how) if not ready then return false end end)
```

### Экран загрузки

`dialogs/loading.xml` (в `gamedata.bnd` или `modloader.bnd`):
```xml
<loading>
  <background image="loading.tga"/>
  <progressbar offset="214/473"><image back="gui/progress_back.tga" front="gui/progress_front.tga"/></progressbar>
</loading>
```
Файлы уровня в `modloader.bnd`: `level_x/loading.tga` (фон), `loading.wav`, `ingame.wav`, `intro.mp4`, `outro.mp4`.

## 15. Облачка, диалоги и сценки

### Свои облачки: `speech`

```lua
local speech = require("speech")
speech.say("neighbor", "А ну стой!", { time = 900 })      -- time в мс
speech.say("woody", "Хм...")
speech.hide("neighbor")   -- speech.hide() убирает все
speech.dialog({
  { "woody", "Добрый вечер." },
  { "neighbor", "Опять ты?!" },
  { fn = function() actor.go("neighbor", "lir/sofa") end },   -- шаг без текста
  { wait = 800 },                                              -- пауза, мс
}, function() log("диалог закончен") end)
speech.config{ time_min = 1500, time_per_char = 60 }
```

### Штатные облачки игры

```lua
on("text_shown", function(owner, object, key)
  if owner == "woody" and object == "lir/sofa" then return false end   -- отменить
  -- вернуть "neighbor" — показать над соседом
end)
bubble.show("neighbor", "lir/sofa", "description")   -- текст из strings.xml (объект + ключ)
bubble.hide("neighbor")
```

`bubble.show` работает, когда на уровне уже показывалось хотя бы одно облачко.

### Сценки: `scene`

Копия `examples/showcase/scripts/scene.lua` — положи в `scripts/`:

```lua
local scene = require("scene")
scene.play(function()
  scene.meet("woody", "neighbor", { room = "lir", object = "lir/sofa" })   -- оба в комнате
  scene.camera("woody")
  scene.dialog({
    { "woody", "Прекрасный вечер, не так ли?" },
    { "neighbor", "Для тебя последний." },
  })
  scene.say("neighbor", "Попался!", 1500)
  scene.catch()                                  -- штатная поимка, уровень проигран
end, { name = "duel" })
```

Пока идёт сценка, её актёры — куклы, `woody_caught` блокируется, `scene.busy()` равно true; в конце, при ошибке или `level_end` куклы отпускаются. `scene.wait_until(cond, ticks)` — ждать условия внутри сценки.

## 16. Эффекты

Нужны Layers99 + WindowAlphaFix и 32-битный оконный режим.

```lua
object.effect("neighbor", { alpha = 0.4 })                -- полупрозрачный
object.effect("lir/tv", { tint = { 1, 0.4, 0.4 } })       -- красноватый
object.effect("lir/tv", { add = { 1, 1, 1 } })            -- вспышка белым
object.effect("lir/ghost", { blend = "screen", alpha = 0.8 })
object.effect("lir/tv", nil)                              -- снять

object.transform("lir/sofa", { rotate = 20, scale = { 1.3, 0.8 }, flip = "x" })
object.animate("neighbor", { flip = "x", scale = 1.5, time = 500 })
menu.transform("main", "play", { scale = 1.2, rotate = 10 })
menu.animate("main", "play", { rotate = 360, time = 800, from = { rotate = 0 } })

object.crop("lir/tv", { circle = true, r = 40 })
menu.crop(page, el, { reveal = "bottom", amount = 0.4 })   -- уровень «жидкости»
menu.crop(page, el, { sweep = 0.25, from = 0 })            -- стрелка часов
menu.crop(page, el, nil)                                   -- снять
```

Объект с `alpha = 0` не нажимается мышью.

## 17. Свои объекты, двери, актёры (`init.lua`)

```lua
-- объект с картинками (кадры лежат в gfxdata.bnd: lir/ghost/ghost1.tga ...)
gfx.define{ level = "level_peep", name = "lir/ghost", room = "lir", x = 420, y = 250, layer = 3,
            frames = { "ghost1.tga", "ghost2.tga" }, type = "loop",
            animations = { scare = { frames = { "scare1.tga" }, type = "oneshot" } },
            region = { x = 420, y = 250, w = 48, h = 64 } }

-- копия готовой графики
gfx.define{ level = "level_peep", name = "kit/tv2", gfx = "lir/tv", room = "kit", layer = 3 }

-- дверь между комнатами
door.define{ level = "level_sofa", from = "kit", to = "bal", gfx = "doorleft", x = 300, y = 0, back_x = -250, back_y = 0 }

-- объект из другого уровня
object.borrow{ level = "level_sofa", from = "level_peep:lir/tv", name = "kit/tv2", room = "kit", layer = 6 }

-- ещё один сосед (до 6 копий)
actor.define{ level = "level_peep", name = "guard", room = "lir", x = 300, y = 420 }
```

На уровне: `object.place("lir/ghost", "lir")`, `object.move`, `object.spawn`. Если кадра нет в архиве, объект целиком не добавляется, а в лог пишется причина. Новому актёру маршрут пишется в `neighbor_path.json` уровня (`{"actor":"guard","paths":[...]}`).

## 18. Расширения XML и трассер зрения

### Свои атрибуты XML (`init.lua`)

```lua
xml.attribute{ tag = "actor", name = "sight" }       -- <actor name="neighbor" sight="cone"/>
xml.attribute{ tag = "actor", name = "sight_*" }     -- префикс
xml.on("actor", function(el) log(el.name, el.attrs.sight) end)
```

`<scriptflag name="spooky"/>` в `objects.xml` даёт флаг, видимый только скриптам.

### Трассер зрения

```lua
local tracer = require("tracer")
local capture = false
on("woody_caught", function() return capture end)       -- ловить только по конусу

tracer.attach("neighbor", { shape = "cone", range = 400, angle = 40, hold = 6,
  eye = { x = 20, y = -150 }, blockers = { "hidden" },
  on_spot = function() capture = true actor.catch_woody() end,
  on_lost = function() capture = false end })
tracer.sees("neighbor")   tracer.detach("neighbor")   tracer.list()
tracer.hidden_in("lir/wardrobe")                       -- зарегистрировать укрытие
```

Формы: `cone`, `ray`, `box`, `room`. События `tracer_spot` / `tracer_lost` приходят при переходе «невидим → виден» и обратно.

## 19. Катсцены

`dialogs/cutscenes.xml` в `gamedata.bnd`:
```xml
<cutscenes>
  <cutscene name="peep_intro" type="video" file="level_peep/intro2.mp4" on="level.intro" level="level_peep" once="true"/>
  <cutscene name="dream"      type="scene" file="dream" on="menu.start"/>
  <cutscene name="titles"     type="frames" file="cutscenes/titles" fps="12" on="menu.credits"/>
</cutscenes>
```

```lua
cutscene.play("peep_intro")
cutscene.play("dream", { on_done = function(skipped) end })
cutscene.fire("menu.start")
cutscene.seen("peep_intro")  cutscene.reset("peep_intro")  cutscene.list()
```

Сцена-скрипт `scripts/cutscenes/dream.lua`:
```lua
return function(c)
  c.fade_out(0.5)
  c.camera_to(900, 0, 2)
  c.say("woody", "Прекрасный вечер, правда?")
  c.move("neighbor", "lir", 450, 420)
  c.anim("neighbor", "fear1", 1)
  c.sound("sfx/applause.wav")
  c.title("Глава первая", 3)
  c.fade_in(0.5)
  c.wait_until(function() return score.get() >= 10 end, 20)
end
```
Esc пропускает ролик; сцена тогда доходит до конца мгновенно.

## 20. Мини-игры

```lua
-- удержание предмета в мишени
local hold = require("hold")
hold.start{ cx = 400, cy = 300, radius = 60,
            on_win = function() log("win") end,
            on_lose = function() actor.go("neighbor", "lir") end }

-- лом (ловкость): мини-игра идёт ДО действия
local crowbar = require("crowbar")
crowbar.start{ on_win = function() actor.use("woody", "lir/tv", "use") end,
               on_lose = function() log("lose") end }
```

Исходники: `examples/showcase/scripts/crowbar.lua` (см. `level_peep.lua`: клик по телевизору забирается через `input.capture`).

## 21. Сохранение данных

```lua
local wins = store.get("wins", 0)
store.set("wins", wins + 1)        -- число, текст, да/нет или таблица из них
store.save()                       -- на диск сразу (иначе в конце уровня)
state.counter = (state.counter or 0) + 1   -- только на время уровня
```

## 22. Целые примеры

### Пример 1. Сосед курит у окна, Вуди пугается

`init.lua`:
```lua
action.define{ level = "level_peep", object = "kit/window", name = "smoke", actor = "neighbor",
               anim = "look1", next_anim = "ms1", time = 48,
               attrs = { behavior = "smoke_scare", behavioractor = "woody", scare_anim = "fear1" } }
```
`scripts/levels/level_peep.lua`:
```lua
after(480, function() actor.use("neighbor", "kit/window", "smoke") end)    -- через ~40 с

action.on("kit/window", "smoke", function(who) log(who .. " закурил") end)
action.on("kit/window", "smoke", function(who)
  actor.play("woody", "fear1", { next = "ms0" })
  score.add(5)
end, "done")
```

### Пример 2. Погоня: сосед ловит Вуди из комнаты в комнату

```lua
local chasing = true
run(function()
  while chasing do
    local room = actor.room("woody")
    local cur  = actor.room("neighbor")
    if room and cur and cur ~= room then
      local door = cur .. "/" .. room
      if object.exists(door) then
        local finished = false
        actor.through("neighbor", door, { run = true, timeout = 300, on_done = function() finished = true end })
        for _ = 1, 150 do wait(3) if finished or not chasing then break end end
      else
        actor.walk("neighbor", room, 450, 420, true)
      end
    end
    wait(24)
  end
end)
on("level_end", function() chasing = false end)
```

### Пример 3. Первая поимка отменена, второй игрок за соседа

```lua
local state_ = "idle"
on("woody_caught", function()
  if state_ == "idle" then
    state_ = "control"
    run(function()
      camera.shake(12, 1500)
      score.set(0)
      actor.puppet("neighbor") actor.stop("neighbor")
      wait(24)
      actor.puppet("neighbor", false)
      actor.control("neighbor")           -- теперь игрок ловит Вуди сам
    end)
    return false
  elseif state_ == "control" then
    actor.control("woody")
    run(function() wait(12) score.set(100) game.win() end)
    return false
  end
end)
```

### Пример 4. Призрак после дивана

`init.lua`: `gfx.define{ level="level_peep", name="lir/my_ghost", x=420, y=250, layer=3, frames={"ghost1.tga","ghost2.tga"}, type="loop", region={x=420,y=250,w=48,h=64} }`

```lua
run(function()
  if not actor.go("woody", "lir/sofa") then return end
  local who, kind, ok = wait_event("actor_done", "woody")
  if kind ~= "go" or ok ~= 1 then return end
  score.add(10)
  object.place("lir/my_ghost", "lir")
  object.tween("lir/my_ghost", { alpha = 0, time = 96, done = function(n) object.remove(n) end })
end)
```

### Пример 5. Кнопка в меню во время уровня

```lua
on("level_screen", function()
  menu.open("tools", "dialogs/tools.xml")
end)
menu.on("tools", "boom", function()
  after(0, function()
    camera.shake(10, 500)
    actor.stop("neighbor")
    actor.play("neighbor", "fear1")
    score.add(5)
  end)
end)
```

### Пример 6. Окно с Markdown-инструкцией по F8

```lua
local open = false
on("key_down", function(k)
  if k ~= "f8" then return end
  if open then menu.close("help") open = false return end
  menu.open("help", "dialogs/help.xml")
  menu.markdown("help", "body", game.read_data("docs/help.md"), { x = 20, y = 20, w = 400, size = 14 })
  open = true
end)
```

## 23. Отладка и частые ошибки

- **Режим отладки:** в консоли `debug.mode()` включает оверлей (актёры, объекты, трассеры, хитбоксы), `debug.mode("hitboxes")` — один слой.
- **Смотри лог** `lastet.log`: ошибки скриптов с файлом и строкой, причины пропущенных объявлений (нет кадра, нет комнаты).
- Функция вернула `false`/`nil`: опечатка в имени или вызов не из кода уровня. Оберни в `after(0, ...)`.
- Объявление не работает: оно не в `init.lua` либо не было новой загрузки уровня (Ctrl+F5 перечитывает только скрипты).
- Страница не открывается: в логе `menu.open(...): ... not found` — проверь `dialogs/имя.xml` в `gamedata.bnd` и нет ли старой одноимённой копии в `modloader.bnd`.
- Эффекты не видны: нужны Layers99 + WindowAlphaFix и 32-битный оконный режим (в логе `EFFECT FALLBACK` / `BLEND WAITING`).
- Актёр «застрял» в двери: отправил `enter` вручную. Используй `actor.through`.
- Уровень завис после `game.win()`: не отпущены куклы или управляемый сосед (`actor.puppet(.., false)`, `actor.control("woody")`).
- Проверка успеха `actor_done`: `ok == 1`, не `if ok then`.
- Сосед с расписанием: не отменяй `actor_job` без нужды, расписание может остановиться.
- Свой DLL (`ScriptPrelude.h` и др.) вшит в `ScriptEnginemod.dll`: после правок пересобери (`build.cmd`) и скопируй DLL в `bin84` при закрытой игре.

## 24. Шпаргалка

```
События:   on(ev, fn[, filter]) off(id) emit(ev, ...)
Время:     after(t, fn) every(t, fn) cancel(id) | ui.after(ms, fn) ui.every(ms, fn)
Сценки:    run(fn) wait(t) wait_event(ev[, filter])
Актёры:    actor.room/pos/anim/using/busy/list/exists/info
           actor.walk/go/use/act/play/stop/leave/through/path/path_stop
           actor.puppet/control/lock/unlock/catch_woody/trigger/item/give/speed/style
Объекты:   object.exists/room/pos/move/place/remove/replace/state/spawn/hotspot
           object.follow/unfollow/tween/anim/animation/effect/transform/animate/crop
           object.flags/has_flag/set_flag/game_flag/set_hotspot
Действия:  action.define/on/get/set/info/list  behavior.on/info
Очки:      score.get/add/set  goal.set  game.win/lose/start_level
Камера:    camera.pos/size/set/move_to/center/follow/shake/release/screen
Звук:      sound.play/stop/jingle  music.play/reset/stop
Ввод:      input.capture/mouse/held/warp  события key_*/mouse_*/wheel
Меню:      menu.open/close/is_open/on/show/hide/move/place/tween/alpha/fade/hover
           menu.text/color/font/align/add_text/markdown/vector/value/range/edit/level
Текст:     speech.say/dialog/hide  scene.play/meet/dialog/say/catch  bubble.show/hide
Данные:    store.get/set/save  state  require("модуль")
Объявления (init.lua): gfx.define door.define object.borrow actor.define action.define xml.attribute cursor.define font.define vector.define
```

Полный справочник: `source/mod/script-engine/REFERENCE.ru.md`. Устройство игры и форматы файлов: `source/mod/script-engine/FORMATS.ru.md` и папка `decompile/`.

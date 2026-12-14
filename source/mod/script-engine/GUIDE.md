# Руководство: как делать моды на Lua для «Как достать соседа» (Build 84)

Это пошаговое руководство. Полный справочник по каждой функции — `README.md` (`README.ru.md`, `REFERENCE.ru.md`). Здесь — как начать, как устроено и готовые рецепты.

Главная мысль: **игра всё делает сама, скрипт ею управляет.** Объекты, анимации, звуки, страницы меню — это обычные ресурсы игры (XML в `gamedata.bnd`, картинки в `gfxdata.bnd`, звук в `sfxdata.bnd`). Скрипт говорит игре, что и когда с ними делать.

---

## 1. Установка

В папку `bin84` игры кладётся один файл:

| Файл | Зачем |
|---|---|
| `ScriptEnginemod.dll` | Lua, меню, звук, камера, ввод, консоль, актёры, объекты, действия, события уровня (всё в одной DLL) |

- Только Build 84. На другой сборке мод пишет в журнал `REFUSED` и ничего не делает.
- Эффекты, прозрачность и удержание камеры работают в 32-битном оконном выводе (Layers99 + WindowAlphaFix).
- Перед заменой DLL закрой игру и сохрани старый файл отдельно.

## 2. Где что лежит

Моддинг — это правка архивов игры в `<игра>\data\`. `.bnd` — обычный zip, открывай 7-Zip. **Сначала сделай копии архивов.** XML открывай из архива любым текстовым редактором и сохраняй обратно, сохраняя кодировку.

| Что меняешь | Архив | Внутри |
|---|---|---|
| уровни, объекты, анимации, тексты, пакости, триггеры | `gamedata.bnd` | `level_<имя>/*.xml` |
| список уровней, доступность | `gamedata.bnd` | `leveldata.xml` (UTF-16 с BOM) |
| страницы меню | `gamedata.bnd` | `dialogs/<имя>.xml` |
| картинки и спрайты | `gfxdata.bnd` | `<группа>/<имя>/*.tga` |
| звуки и музыка | `sfxdata.bnd` | путь как в `sfxdata.xml` |
| Lua: общий скрипт | `modloader.bnd` | `scripts/init.lua` |
| Lua: скрипт уровня | `modloader.bnd` | `scripts/levels/<уровень>.lua` |
| Lua: свои модули | `modloader.bnd` | `scripts/<имя>.lua`, `require("имя")` |
| Журнал | — | `Документы\JoWooD\NFH1\modloader\lastet.log` |

В путях внутри архива — прямые слэши (7-Zip так и делает). После правки скриптов в игре — **Ctrl+F5**. Python не нужен.

## 3. Первый скрипт за минуту

Если архива ещё нет, создай в рабочей папке `scripts/levels/level_peep.lua`. Расширения файлов включи в Проводнике: имя не должно оканчиваться на `.lua.txt`. В 7-Zip выдели папку `scripts`, «Добавить к архиву», формат ZIP, имя `modloader.bnd`. Открой полученный архив: на первом уровне должна быть `scripts`, внутри `levels/level_peep.lua`; внешняя рабочая папка внутрь не входит. Установочная копия лежит в `<игра>\data\modloader.bnd`. Если архив уже есть, редактируй его копию, сохраняя остальные записи.

Для видимого результата в `scripts/levels/level_peep.lua`:
```lua
run(function()
  wait(24) -- 2 секунды при обычной скорости
  if not actor.walk("woody", "lir", 400, 420) then return end
  local who, kind, ok = wait_event("actor_done", "woody")
  if kind == "walk" and ok == 1 then score.add(10) end
end)
```
Начни именно `level_peep` (не любой эпизод). `score.add(10)` меняет процент на 10 пунктов, а не создаёт новую штатную пакость. Для другого уровня нужны его имена комнат и объектов. XML и объявления `init.lua` требуют новой загрузки уровня; Ctrl+F5 перечитывает скрипты.

1. Открой `scripts/init.lua` внутри `data\modloader.bnd` и допиши:
   ```lua
   log("привет из моего мода")
   on("level_start", function(level) log("начался уровень " .. level) end)
   ```
2. Запусти игру, начни уровень.
3. Открой журнал `lastet.log`: там строки `[ScriptEngine] привет из моего мода` и `начался уровень level_peep`.

Правишь скрипт при запущенной игре — нажми **Ctrl+F5**, скрипты перечитаются.

## 4. Консоль — твой главный инструмент

- **`ё`** (или `` ` ``) открывает и закрывает консоль: в меню, на паузе, на уровне.
- Пишешь строку Lua — она выполняется, результат печатается: `= true`, `= 400`.
- **Tab** дописывает имя функции или переменной; внутри кавычек — имя объекта, комнаты или актёра текущего уровня (`object.pos("li` + Tab → `"lir/tv"`). **↑/↓** — история команд, она сохраняется между запусками.
- **PageUp/PageDown** — листать вывод, **Ctrl+L** — очистить, **Ctrl+Backspace** — стереть слово, **Ctrl+←/→** — по словам.
- Таблицы печатаются целиком: `= object.list()`, `dump(camera.pos())`.
- Ошиблись в аргументах — консоль показывает пример правильного вызова. Набери имя функции без скобок (`camera.set`) — увидишь пример.
- `console.echo(true)` — показывать в консоли и журнал скриптов.

Удобно пробовать всё в консоли на уровне, а потом переносить в файл.

## 5. Два правила, которые надо знать

**Правило 1. Где можно управлять актёрами и объектами.** Функции `actor.*`, `object.*`, `camera.*`, эффекты работают **из кода уровня**: файл уровня, таймеры (`after`, `every`), события уровня, консоль на уровне. Из `init.lua` в момент запуска игры — нельзя (уровня ещё нет). Если нужно из общего кода — оберни: `after(0, function() ... end)` внутри события уровня.

**Правило 2. Что объявлять в `init.lua`.** То, что попадает в XML уровня при его загрузке, объявляется заранее, в `init.lua`: свои действия (`action.define`) и свои объекты с графикой (`gfx.define`). После изменения — Ctrl+F5 и новая загрузка уровня.

**Время.** На уровне время считается в **тиках** игры (как `time` в XML): `after(48, ...)`, `wait(24)`, `object.tween(..., { time = 24 })`. В меню и для страниц — в **миллисекундах**: `ui.after(500, ...)`, `menu.fade(..., 500)`.

## 6. Как узнать имена

- **Объекты и актёры** — как в `objects.xml` уровня: `lir/tv`, `kit/fridge`, `woody`, `neighbor`, `neighbor2`. Проще всего в игре:
  ```lua
  on("hover", function(name, action) log("под мышью: " .. name .. " / " .. action) end)
  ```
  наведи мышь на предмет — имя в журнале.
- **Комнаты** — как в `level.xml`: `lir`, `kit`, `room1`.
- **Анимации** — как в `anims.xml`: `ms`, `mg0`, `fear1`.
- **Кнопки страницы** — атрибут `name` в XML страницы. У главного меню: `start`, `credits`, `options`, `quit`.

## 7. Рецепты

### Своя страница меню с кнопкой
`dialogs/hello.xml` (в копии `gamedata.bnd`):
```xml
<?xml version="1.0"?>
<dialog gfx="gui/ingame/messagebox_low2.tga" offset="20/20">
	<button name="ok" offset="13/18">
		<image name="std" gfx="gui/ingame/messagebox_ok_std.tga"/>
		<image name="hover" gfx="gui/ingame/messagebox_ok_hover.tga"/>
		<image name="down" gfx="gui/ingame/messagebox_ok_pressed.tga"/>
	</button>
</dialog>
```
Скрипт:
```lua
on("menu_state", function(state)
    if state == 1 then                                   -- 1 = главное меню
        menu.open("hello", "dialogs/hello.xml")
        menu.tween("hello", nil, { from = { y = -300 }, time = 600, ease = "out_bounce" })   -- въезд сверху
    end
end)
menu.on("hello", "ok", function() menu.close("hello") end)
```

### Кнопки меню въезжают и реагируют на мышь
```lua
on("menu_state", function(state)
    if state ~= 1 then return end
    menu.alpha("mainmenu", 0) menu.fade("mainmenu", 1, 600)          -- меню проявляется
    menu.tween("mainmenu", "start", { from = { x = -420 }, time = 650, ease = "out_back",
        done = function() menu.hover("mainmenu", { "start" }, { dx = 5, glow = 0.25, time = 120 }) end })
end)
```

### Своё вступление перед меню
Готовый пример: `examples/scripts/intro.lua` («press ENTER» → логотип → меню). Включается строкой `local INTRO = true` в `init.lua`. Картинки-заглушки — `examples/gui/intro`, замени своими с теми же именами.

### Сосед делает то, что скажешь
```lua
actor.walk("neighbor", "kit", 400, 420)                  -- дойти до точки
actor.use("neighbor", "kit/fridge", "open")              -- подойти и использовать
actor.play("woody", "fear1", { next = "ms0" })           -- анимация
```
Сосед выполняет команду как реакцию: свой маршрут откладывает, потом возвращается на тот же шаг.

### Своё действие для объекта
В `init.lua`:
```lua
action.define{ level = "level_peep", object = "kit/window", name = "smoke", actor = "neighbor",
               anim = "look1", next_anim = "ms1", time = 48 }
action.on("kit/window", "smoke", function(who, object, name) log(who .. " курит у " .. object) end)          -- начал
action.on("kit/window", "smoke", function(who) log(who .. " докурил") end, "done")                       -- закончил
-- вернуть false в первом обработчике — действия не будет; nil вместо объекта или имени — «любой»
```

### Перенести объект за Вуди
```lua
object.follow("lir/tv", "woody", 40, 0)    -- едет за Вуди, переходит с ним по комнатам
object.unfollow("lir/tv")                  -- оставить, где стоит
object.tween("lir/tv", { dx = 100, time = 24, ease = "out_back" })   -- плавно сдвинуть
```

### Эффекты
```lua
object.effect("neighbor", { alpha = 0.4 })                -- полупрозрачный
object.effect("lir/tv", { tint = { 1, 0.4, 0.4 } })       -- красноватый
object.effect("lir/tv", { add = { 1, 1, 1 } })            -- вспышка белым
object.tween("lir/ghost", { alpha = 0, time = 48 })       -- плавно растаять
object.effect("lir/tv", nil)                              -- снять
```

### Камера
```lua
camera.center("lir/tv")              -- плавно к объекту
camera.follow("neighbor")            -- следить за соседом
camera.shake(8, 600)                 -- тряска
camera.release()                     -- отдать игре
```

### Звук и музыка
```lua
sound.play("sfx/applause.wav")
music.play("music/ingame1_fast.mp3")   -- на уровне вместо музыки игры
music.reset()                          -- вернуть музыку игры
```

### Клавиши
```lua
input.capture({ "f" })                                    -- игра клавишу F не видит
on("key_down", function(key) if key == "f" then camera.shake(6, 300) end end)
```

### Свой объект с картинками
В `init.lua` (картинки — в `gfxdata.bnd`, папка `lir/ghost/`):
```lua
gfx.define{ level = "level_peep", name = "lir/ghost", room = "lir", x = 420, y = 250, layer = 3,
            frames = { "ghost1.tga", "ghost2.tga" }, type = "loop" }
```

### Сценка по шагам
```lua
run(function()
    actor.walk("neighbor", "kit", 300, 420)
    wait_event("actor_done", "neighbor")      -- дождаться, пока дойдёт
    camera.shake(5, 300)
    wait(24)
    actor.play("neighbor", "fear1")
end)
```

### Текст и шрифты
Шрифты — имена из `fonts.xml` в `gamedata.bnd` (`menu_normal`, `menu_big`, `ingame_small`, `fps`…). Посмотреть все: `font.list()`.
```lua
menu.text("hud", "score", "Очки: 42")                     -- <text name="score"> страницы или подпись кнопки
menu.color("hud", "score", 255, 200, 0)
menu.font("hud", "score", "menu_big")
menu.align("hud", "score", "center")
menu.add_text("hud", "noise", { x = 20, y = 10, w = 200, h = 20, font = "menu_normal", text = "Шум: 0" })   -- новая надпись
font.define("huge", "Arial", 40, true)                     -- свой шрифт из установленного в системе
```
Текст не становится прозрачным вместе со страницей (`menu.alpha`/`menu.fade`) — прячь его через `menu.hide`.

### Объект из другого уровня
В `init.lua`:
```lua
object.borrow{ level = "level_sofa", from = "level_peep:lir/tv", name = "kit/tv2", room = "kit" }   -- сразу стоит в комнате
object.borrow{ level = "level_sofa", from = "level_peep:lir/sofa", name = "kit/sofa2" }             -- без комнаты: спрятан
```
На уровне: `object.spawn("kit/sofa2", "kit", 300, 420)` — показать в комнате и поставить. Берётся блок объекта с действиями, его графика и анимации из файлов того уровня в `gamedata.bnd`. Если на уровне уже есть графика с тем же ключом — используется своя (в журнале строка `uses this level's own ...`). Подписи из `strings.xml` и реакции из `trigger.xml` не переносятся. Двери и актёров так брать нельзя: им нужны маршруты, триггеры и пути своего уровня.

### Свои функции в других файлах
```lua
-- scripts/mymod/helper.lua:  return { hello = function(n) log("привет " .. n) end }
script.run("mymod/helper", "мир")        -- выполнить файл
local h = require("mymod/helper")        -- или подключить как модуль
math.clamp(x, 0, 10)  math.lerp(a, b, 0.5)  math.chance(0.25)  math.pick({ "a", "b" })  string.split("a,b", ",")
```

### Запомнить между запусками
```lua
local wins = store.get("wins", 0)
store.set("wins", wins + 1)
```

## 8. Картинки: какие подходят

- Игра читает обычный TGA (например, 32 бита с прозрачностью из любого редактора) и «защищённый» штатный (ARGB4444 с закодированной альфой). Свой рисунок можно класть обычным TGA; при белых краях в оконном режиме перекодируй его NFH Sprites Converter. Подробности — в `FORMATS.ru.md`, «Новые изображения».
- Картинки страниц и кадров кладутся в `gfxdata.bnd`; в XML и скриптах путь пишется с `/`. Картинка для `cursor.define` тоже берётся из `gfxdata.bnd` (запасной вариант — `modloader.bnd`).

## 9. Если что-то не работает

1. **Журнал** `lastet.log`: ищи строки `[ScriptEngine]` (ошибки скриптов с файлом и строкой), `[SecondNeighbor]`, `[Layers99]` (строки `EFFECT ...`).
2. **Функция вернула `false`** — обычно неверное имя (опечатка) или вызов не из кода уровня. В журнале будет подсказка.
3. **Эффект/прозрачность не видны** — проверь, что стоят Layers99 и WindowAlphaFix и игра в 32-битном режиме; в журнале `EFFECT FALLBACK` или `BLEND WAITING` скажет, что не так.
4. **Страница не открывается** — в журнале `menu.open(...): ... not found`: проверь `dialogs/имя.xml` в `gamedata.bnd` и отсутствие старой одноимённой копии в `modloader.bnd`.
5. **Ошибка в скрипте** не роняет игру: обработчик пропускается, остальное работает. Исправь и нажми Ctrl+F5.

## 10. Что пока нельзя

- Масштаб и поворот объектов, зум камеры — в работе.
- Эффекты в 16-битном режиме.
- Прозрачность текста вместе со страницей.
- Появление новых объектов посреди уровня без объявления в `init.lua` и чужие актёры (`object.borrow` — только предметы, объявляются заранее).
- Отдельного `woody.walk_to` нет; используй документированные `actor.walk("woody", ...)` и `actor.go("woody", объект)`.

Подробности по каждой функции, событиям и ограничениям — `README.md`.

## 11. Помощь из главного меню и перевод

Работай с копиями архивов. В `gamedata.bnd` скопируй кнопку из `dialogs/mainmenu.xml`, дай ей `name="my_help"`, новый свободный `offset`, а в её трёх `<image>` замени `text` на `my_help`. В `mainmenu/strings.xml` скопируй соседнюю строку подписи, сохрани её `category`, поменяй `name="my_help"` и `text="Помощь"`. Так сохраняются реальные шрифт и состояния кнопки.

В `gamedata.bnd` добавь `dialogs/my_help.xml`, взяв XML страницы `hello` из § 7. В `scripts/init.lua` архива `modloader.bnd`:
```lua
menu.on("mainmenu", "my_help", function()
  menu.open("my_help", "dialogs/my_help.xml")
  menu.markdown("my_help", "body", "Моя инструкция", {x=20,y=20,w=400,size=14})
  return false
end)
menu.on("my_help", "ok", function() menu.close("my_help") end)
```
Размер страницы и положение текста подстрой под фон, чтобы текст не закрыл кнопку. Для локализации нужны также `<уровень>/strings.xml` и `dialogs/briefing/<уровень>.xml`; карта ключей — в `FORMATS.ru.md`.

Поддержка символов зависит от выбранного шрифта. Полной таблицы символов игровых шрифтов здесь нет; не считай умляуты/кириллицу гарантированными по имени шрифта. Для собственного текста меню можно объявить установленный системный шрифт: `font.define("my_locale", "Arial", 22, false)` и передать `font="my_locale"` в `menu.add_text`. Это не заменяет автоматически шрифты всех штатных страниц или текста уровня.

## 12. Пример кнопки сна

Уровень `level_pig` содержит `bed/bed_sleep` и действие соседа `enter`; в других уровнях этого объекта может не быть. В обработчике своей кнопки уровня отправляй команду через таймер:
```lua
after(0, function()
  actor.puppet("neighbor")
  actor.use("neighbor", "bed/bed_sleep", "enter")
end)
```
Режим куклы удерживает его штатный маршрут; `actor.puppet("neighbor", false)` возобновляет маршрут. Это команда воспользоваться кроватью, не универсальная функция сна для любого уровня. XML страницы и её кнопка создаются по § 7; скрипт помести в `scripts/levels/level_pig.lua`, чтобы команда не вызывалась в чужом уровне.


`menu.open` ставит открытие в очередь. `menu.markdown` и `menu.vector` сами ждут появления страницы; прямой `menu.add_text` сразу после `menu.open` может вернуть false — вызывай его после `menu.is_open` через повтор `ui.after(50, ...)`. У `actor_done` успешность — число 1/0: проверяй `ok == 1`, потому что Lua считает 0 истинным.
## 13. Цельный пример: диван, 10 пунктов и призрак

Кадры `ghost1.tga` и `ghost2.tga` нарисуй сам (обычный TGA) или возьми готовые из `examples/gfx/ghost/`. Положи их в `gfxdata.bnd` по пути `lir/my_ghost/ghost1.tga` и `lir/my_ghost/ghost2.tga`, сохраняя остальные записи архива.

В `scripts/init.lua` (`modloader.bnd`):
```lua
gfx.define{level="level_peep",name="lir/my_ghost",x=420,y=250,layer=3,
  frames={"ghost1.tga","ghost2.tga"},type="loop",
  region={x=420,y=250,w=48,h=64}} -- без room: пока не размещён
```
В `scripts/levels/level_peep.lua`:
```lua
run(function()
  if not actor.go("woody", "lir/sofa") then return end
  local who, kind, ok = wait_event("actor_done", "woody")
  if kind ~= "go" or ok ~= 1 then return end
  score.add(10)
  object.place("lir/my_ghost", "lir")
end)
```
Новый объект не требует строк для создания и рисования. Чтобы показывать имя и описание, добавь в `level_peep/strings.xml` (`gamedata.bnd`) строки с `name="lir/my_ghost"` и категориями `name`/`description`, как у соседних предметов. Строки не добавляют действия объекту. Сохрани UTF-16 LE BOM.

## Что значат сообщения в lastet.log

Журнал: `Документы\JoWooD\NFH1\modloader\lastet.log` (пишется при следующем запуске игры). Ошибки скрипта показывают файл и строку и игру не останавливают.

| Сообщение | Что случилось и что делать |
|---|---|
| `... is not a picture folder in gfxdata.bnd` | папки `<gfx>` нет в `gfxdata.bnd`. Создай её в архиве и положи кадры или поправь имя в `gfx.define` |
| `frame <gfx>/<кадр> not found in gfxdata.bnd` | кадра нет в архиве. Проверь имя файла, регистр и расширение `.tga`; путь пишется с `/` |
| `frame ... is not a readable TGA/BMP` | файл не TGA/BMP или повреждён. Пересохрани его из редактора как TGA (обычный, 32 бита, без сжатия RLE) |
| `cursor.define('имя'): the picture '...' is in neither gfxdata.bnd nor modloader.bnd` | картинки курсора нет по этому пути. Положи её в `gfxdata.bnd` или `modloader.bnd` с точно таким путём |
| `<markdown file="..."> was not found in modloader.bnd or gamedata.bnd` | файла текста нет ни в `modloader.bnd`, ни в `gamedata.bnd`; проверь путь и слэши |
| `vector: '...' is not a shape name of the library, not svg text, and not a file ...` | `menu.vector` не понял аргумент: это не имя фигуры, не SVG-текст и не файл `.svg` в архивах |
| `own cursor pictures need the 'coloured cursors' option` | в настройках игры выключены цветные курсоры, включи их |

Если сообщения нет совсем, а мод не виден: проверь, что в архиве пути с `/` (а не `\`), что файл лежит в нужном архиве по таблице «Где что лежит» и что игра перезапущена (**Ctrl+F5** перечитывает только скрипты).

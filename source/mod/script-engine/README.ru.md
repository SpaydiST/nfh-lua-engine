# ScriptEngine — движок модов на Lua для «Как достать соседа» (Build 84)

English version: [README.md](README.md). Полный справочник по каждому аргументу: [REFERENCE.ru.md](REFERENCE.ru.md). Пошаговое руководство: [GUIDE.md](GUIDE.md). Форматы файлов игры: [FORMATS.ru.md](FORMATS.ru.md).

`ScriptEnginemod.dll` встраивает Lua 5.4 в игру (мод SecondNeighbor собран в тот же DLL, ставить нужно один файл). Скрипты управляют меню, актёрами, объектами, камерой, звуком, вводом, сценками, очками и концом уровня и расширяют XML игры. 

- **Только Build 84.** На другой сборке мод пишет в журнал `REFUSED` и ничего не делает.
- Мод правит архивы самой игры в `<игра>\data\`: **`gamedata.bnd`** (XML, уровни, диалоги), **`gfxdata.bnd`** (картинки), **`sfxdata.bnd`** / **`sfxdatahigh.bnd`** (звук), а Lua-скрипты кладёт в **`modloader.bnd`**. Каждый `.bnd` — обычный zip. Обычные файлы в `data` игнорируются.

## Содержание

1. [Установка](#установка) · 2. [Быстрый старт](#быстрый-старт) · 3. [Устройство архива мода](#устройство-архива-мода) · 4. [Базовое API](#базовое-api) · 5. [События игры](#события-игры)
6. [Актёры](#актёры) · 7. [Объекты, двери, новые актёры](#объекты-двери-новые-актёры) · 8. [Действия и поведения](#действия-и-поведения) · 9. [Очки и конец уровня](#очки-и-конец-уровня)
10. [Сценки и диалоги](#сценки-и-диалоги) · 11. [Меню, текст, Markdown, векторные фигуры](#меню-текст-markdown-векторные-фигуры) · 12. [Камера, звук, ввод](#камера-звук-ввод)
13. [Расширения XML](#расширения-xml) · 14. [Трассер зрения](#трассер-зрения) · 15. [Режим отладки](#режим-отладки) · 16. [Уровни](#уровни) · 17. [Ограничения](#ограничения)

## Установка

1. Закрой игру. Скопируй `ScriptEnginemod.dll` в `<игра>\bin84\` (старые DLL сохрани отдельно).
2. Сначала сделай копии `<игра>\data\gamedata.bnd`, `gfxdata.bnd`, звуковых архивов и существующего `modloader.bnd`. `.bnd` — обычный zip: открой любым архиватором (7-Zip, WinRAR) и работай внутри:
   - `gamedata.bnd` — весь XML (`level_*/level.xml`, `objects.xml`, `anims.xml`, `strings.xml`, `trigger.xml`, `tricks.xml`, `leveldata.xml`, `dialogs/`, `fonts.xml`). Открой файл из архива в любом текстовом редакторе, измени, сохрани обратно в архив. Сохраняй кодировку файла (`leveldata.xml` и `strings.xml` — UTF-16 с BOM; `level.xml` может быть ANSI).
   - `gfxdata.bnd` — картинки (`.tga`: и обычный, и штатный ARGB4444 с закодированной альфой). Замени картинку или добавь новые в ту же структуру папок.
   - `modloader.bnd` — твой Lua: `scripts/init.lua`, `scripts/levels/<уровень>.lua` (или `<уровень>/script.lua`); страницы `dialogs/*.xml` правь в `gamedata.bnd`.
   В путях внутри архива нужны прямые слэши (7-Zip так и делает; `Compress-Archive` из PowerShell — нет). Python не нужен.
3. Запусти игру. **Ctrl+F5** в игре перечитывает все скрипты. Ошибки пишутся в `lastet.log` с файлом и строкой и игру не останавливают.

Если `modloader.bnd` ещё нет: создай рабочую папку, в ней `scripts`, в ней `levels`; положи `level_peep.lua` в `scripts/levels`. В 7-Zip выдели **саму папку `scripts`**, выбери «Добавить к архиву», формат ZIP, имя `modloader.bnd` (без дополнительного `.zip`). В корне архива должна быть `scripts/`, а не имя рабочей папки. Если архив уже есть, добавляй файлы в его копию, сохраняя остальные записи. Папка `mods/` не нужна. После редактирования XML/объявлений начни уровень заново. Подробный пример: `GUIDE.md`, § 3.

## Быстрый старт

`scripts/init.lua` выполняется один раз при запуске игры; `scripts/levels/<уровень>.lua` (или `<уровень>/script.lua`) — при старте этого уровня и выбрасывается, когда уровень заканчивается.

```lua
-- scripts/levels/level_peep.lua
on("level_start", function(level) log("начался " .. level) end)
run(function()                                   -- «сценка»: внутри работают wait() и wait_event()
  wait(240)
  actor.walk("woody", "lir", 400, 420)
  wait_event("actor_done", "woody")
  score.add(10)
end)
```

Скрипт уровня живёт в своём окружении: глобальные переменные, обработчики, таймеры и сценки исчезают вместе с уровнем. Данные хранят `store` (на диске) и `state` (на время уровня). Защита: нет `io`, `os`, `package`, `dofile`; бесконечный цикл прерывается; память ограничена 64 МБ.

## Что где лежит

| Что меняешь | Какой файл правишь | Внутри архива |
|---|---|---|
| уровень, объекты, анимации, тексты, пакости, триггеры | `data\gamedata.bnd` | `level_<имя>/*.xml` |
| список уровней, доступность, квоты | `data\gamedata.bnd` | `leveldata.xml` |
| картинки и спрайты | `data\gfxdata.bnd` | `<группа>/<имя>/*.tga` |
| страницы меню и диалогов | `data\gamedata.bnd` | `dialogs/*.xml` |
| звуки и музыка | `data\sfxdata.bnd`, `data\sfxdatahigh.bnd` | `sfx/*.wav`, `music/*.mp3` |
| Lua-скрипты | `data\modloader.bnd` | `scripts/init.lua`, `scripts/levels/<уровень>.lua`, `scripts/<модуль>.lua` |


## Базовое API

| Функция | Что делает |
|---|---|
| `log(...)`, `print(...)` | Строка в `lastet.log` с меткой `[ScriptEngine]` |
| `on(событие, fn [, фильтр])` / `off(id)` / `emit(событие, ...)` | Подписка (фильтр = первый аргумент), отписка, своё событие |
| `after(тики, fn)`, `every(тики, fn)`, `cancel(id)` | Таймеры уровня (тики игры) |
| `ui.after(мс, fn)`, `ui.every(мс, fn)`, `ui.time()` | Таймеры интерфейса, работают и в меню |
| `run(fn)` с `wait(тики)`, `wait_event(имя [, фильтр])` | Сценки-корутины |
| `store.get/set/save` | Данные в профиле игрока |
| `state` | Таблица, очищаемая вместе с уровнем |
| `require(имя)` | `scripts/<имя>.lua`, иначе встроенный модуль (`draw`, `tracer`, `debugmode`) |
| `game.level`, `game.build`, `game.ticks()` | Сведения |
| `game.start_level(имя)`, `game.options()`, `game.quit()`, `game.read_data(путь)` | Просьбы игре; чтение файла из `gamedata.bnd` |
| `game.logicfps()` / `game.logicfps(n)` | Прочитать или задать число тиков логики в секунду (стандарт 12; `n` от 1 до 96, как клавиши `speed_inc`/`speed_dec`). `wait`, `after` и `every` считают тики, поэтому ускоряются и замедляются вместе с ней. Проверено в игре: 12 -> 24 удвоило темп. |
| `math.clamp/lerp/round/sign/dist/chance/pick`, `string.split/trim/starts/ends`, `table.copy/keys/count/contains/find/dump` | Помощники |

## События игры

`game_start`, `level_start(уровень)`, `level_end(уровень)`, `level_screen`, `object_setup(имя, комната, 1/0)`, `tick(n)`, `menu_state(n)`, `hover(имя, действие)` (верни имя курсора, чтобы подменить курсор), `level_mode(режим)`, `key_down/key_up(клавиша)`, `mouse_down/up(кнопка, x, y)`, `mouse_move`, `wheel`, `text_shown/text_hidden`, `xml_element`, `tracer_spot/tracer_lost`. События актёров и действий — в следующих разделах. `false` из отменяемого события (`actor_action`, `actor_trigger`, `actor_job`, `woody_caught`, `splash_leave`, `text_shown`) отменяет то, что игра собиралась сделать.

## Актёры

Имена — как в XML уровня: `woody`, `neighbor`, `neighbor2` и все, что ты определишь. Только код уровня (тики, таймеры, `run`, события уровня); из `init.lua` и обработчиков меню оборачивай в `after(0, fn)`.

| Функция | Что делает |
|---|---|
| `actor.room/pos/anim/using/busy/list/exists/info(имя)` | Чтение состояния |
| `actor.walk(имя, комната, x, y [, бегом])`, `actor.go(имя, объект)`, `actor.use(имя, объект, действие)`, `actor.act(имя, действие)` | Команды; потом приходит `actor_done` |
| `actor.path(имя, шаги [, опции])` | Короткие маршруты: `{go=}`, `{use=, action=}`, `{walk={комната,x,y}}`, `{act=}`, `{play=}`, `{wait=}` |
| `actor.through(имя, дверь [, опции])` | Через одну дверь в соседнюю комнату с анимацией двери (`leave` на парной двери `kit/lir`: игра сама проводит через `lir/kit`); то же шаг `{door="lir/kit"}` в `actor.path`. Одиночный `actor.use(.., дверь, "enter")` оставляет актёра спрятанным в проёме |
| `actor.puppet(имя [, false])` | Актёр двигается только по скрипту; потом его маршрут продолжается |
| `actor.lock/unlock`, `actor.stop`, `actor.leave`, `actor.play(имя, анимация [, {next=}])` | Управление |
| `actor.control(имя)`, `actor.controlled()`, `actor.click_use(true)` | Отдать игроку управление другим актёром |
| `actor.catch_woody()` | Штатная сцена поимки игры; уровень проигран |
| `actor.speed/set_speed/style`, `actor.item/give` | Шаги ходьбы, стиль, инвентарь |

События: `actor_room`, `actor_use`, `actor_leave`, `actor_done(имя, вид, ok)`, `woody_caught(сосед, комната)`, `actor_blocked`, `actor_job`.

## Объекты, двери, новые актёры

Во время игры (код уровня): `object.exists/room/pos/move/hotspot/place/remove/replace/state/spawn`, `object.follow(имя, актёр)` / `unfollow`, `object.tween(имя, {x=,y=,dx=,dy=,time=,ease=,alpha=,...})`, `object.anim(имя, анимация, {next=, done=})`, `object.effect(имя, {alpha=, tint=, add=, blend=})`, `object.crop(имя, {...})`, `object.transform/animate(имя, {scale=, rotate=, flip=})`, флаги `object.flags/has_flag/set_flag/game_flag`, `object.set_hotspot`, `object.vector(имя, фигура)`.

Объявления (**только `init.lua`**, потому что уровень читает свой XML раньше, чем запускается его скрипт):

```lua
gfx.define{ level = "level_peep", name = "lir/ghost", room = "lir", x = 420, y = 250, layer = 3,
            frames = { "ghost1.tga", "ghost2.tga" }, type = "loop", region = { x = 420, y = 250, w = 48, h = 64 } }
door.define{ level = "level_sofa", from = "kit", to = "bal", gfx = "doorleft", x = 300, y = 0, back_x = -250, back_y = 0 }
object.borrow{ level = "level_sofa", from = "level_peep:lir/tv", name = "kit/tv2", room = "kit", layer = 6 }
actor.define{ level = "level_peep", name = "guard", room = "lir", x = 300, y = 420 }   -- копия соседа, до 6 штук
```

Новый актёр получает маршрут в `neighbor_path.json` уровня (`{"actor":"guard","paths":[...]}`), как `neighbor2`. Проблемы (нет кадра, нет комнаты) пишутся в журнал с причиной; объявление пропускается, игра не ломается.

## Действия и поведения

```lua
action.define{ level = "level_peep", object = "lir/sofa", name = "use", actor = "woody", anim = "use_mid",
               time = 11, click = true, attrs = { behavior = "smoke_scare", behavioractor = "woody" } }
action.on("lir/sofa", "use", function(who, obj, name) end, "start")   -- false отменяет; "done" — закончилось
behavior.on("freeze", function(who, source, attr) return false end)
action.get / action.set(объект, действие, {time = 46, noise = 2}, актёр)   -- менять то, что игра держит в памяти
```

События `actor_action(актёр, объект, действие)` и `actor_trigger(актёр, поведение, источник)` можно отменять. `actor.trigger` посылает триггер так же, как игра. Команды соседу ждут его защищённых действий, а потом его маршрут продолжается.

## Очки и конец уровня

```lua
score.get() / score.add(n) / score.set(n)   -- процент пакостей уровня, 0..100
goal.set(n)                                 -- победа, как только очки >= n; goal.set(0) — победа сразу; goal.set() — снова 100
game.win()   game.lose()                    -- закончить уровень сейчас
```

Очки — штатный процент игры, поэтому интерфейс следует за ними. Только код уровня.

## Сценки и диалоги

```lua
local scene = require("scene")
scene.play(function()
  scene.meet("woody", "neighbor", { room = "lir", object = "lir/sofa" })   -- оба оказываются в комнате
  scene.camera("woody")
  scene.dialog({ { "woody", "Прекрасный вечер, не так ли?" }, { "neighbor", "Для тебя последний." } })
  scene.catch()                                                           -- штатная сцена поимки
end, { name = "duel" })
```

Пока идёт сценка, её актёры — куклы, `woody_caught` получает ответ «нет», `scene.busy()` равно true; в конце, при ошибке или `level_end` куклы освобождаются. `scene.say(кто, текст [, мс])` — одна реплика. `require("speech")` даёт `speech.say(актёр, текст, {time=, mode=})`, `speech.hide`, `speech.dialog`, `speech.config`. `examples/scripts/duel.lua` — готовая сценка: **F9** на уровне запускает её (`duel.play{room=, object=, neighbor=}` из кода). Штатные облачка игры: `bubble.show(актёр, объект, ключ)`, `bubble.hide(актёр)`, событие `text_shown(владелец, объект, ключ)`.

## Меню, текст, Markdown, векторные фигуры

Страницы — это `dialogs/<имя>.xml` игры. `menu.open(страница, "dialogs/файл.xml")`, `menu.close`, `menu.is_open`, `menu.on(страница, элемент, fn [, вид])` (`click`, `enter`, `leave`, `down`, `up`, `double`, `rclick`, `hold`, `hover`, `end`, `frame:имя`), `menu.show/hide/move/place/pos`, `menu.tween(страница, элемент, {x=,y=,dx=,dy=,time=,ease=,delay=,done=})`, `menu.alpha/fade`, `screen.fade_out/fade_in`, `menu.hover/glow`, `menu.crop`, `menu.transform/animate` (отражение, масштаб, поворот; ниже).

Ползунки `<progressbar>`: `menu.value(страница, ползунок [, v])`, `menu.range(страница, ползунок [, min, max, steps])`, событие `menu.on(страница, ползунок, fn, "change")`.

Свои атрибуты XML страниц: `<animation time= type=loop|oneshot|pingpong play=false button= state=>`, `<image sfx= offset= event= time=>`, `<button draw="x/y">`.

Текст: `menu.text/color/font/align`, `menu.add_text(страница, имя, {x,y,w,h,font,text,color,align,multiline})`, `font.list/exists/define`.

**Страницы на Markdown.** `menu.markdown(страница, имя, текст [, {x,y,w,gap,size,colors}])` раскладывает заголовки, абзацы, списки, цитаты, код и линии текстовыми элементами; `examples/scripts/help.lua` + `examples/docs/help.md` — страница помощи, **F8** открывает и закрывает её.

**Векторные фигуры.** `menu.vector(страница, имя, фигура [, {x,y,w,h,color}])` возвращает ручку `{move, show, remove}`. Фигура — имя из библиотеки (`star heart arrow cross check triangle circle square`), своя `vector.define(имя, описание)`, файл `.svg` или текст SVG, либо таблица `{ viewBox=, fill=, stroke=, {"rect",...}, {"circle",...}, {"polygon",...}, {"path", d=...}, {"line",...} }`. `object.vector` следует за объектом. `require("draw")` добавляет `draw.rect/circle/polygon/line/bars/plot/pie/svg`. Рендер собирает фигуры из рядов цветных символов, поэтому **чётко рисуются только вертикальные края: горизонтальные контуры рисуй пунктиром из коротких штрихов** (см. `lua/debugmode.lua`).

Консоль игры (`` ` `` или `ё`) выполняет строки Lua с дополнением по Tab; `console.echo(true)` дублирует журнал.

## Камера, звук, ввод

```lua
camera.pos() camera.size() camera.set(x, y) camera.move_to(x, y [, тики, ease]) camera.center(объект [, сразу])
camera.follow(имя) camera.shake(px, мс) camera.release() camera.screen(имя)   -- позиция актёра/объекта на экране
sound.play(путь [, громкость, панорама]) sound.stop(путь) sound.jingle(путь) music.play(путь [, мс]) music.reset() music.stop()
input.capture({"w","a","s","d"}) input.mouse() input.held(клавиша) input.warp(x, y)
```

Звуки и музыка берутся из `sfxdata` (добавляй файлы в `sfxdata.bnd` / `sfxdatahigh.bnd`). Удержание камеры и эффекты объектов требуют Layers99 + WindowAlphaFix в 32-битном (оконном) режиме.

## Расширения XML

Пиши в `level.xml` / `objects.xml` атрибуты, которых игра не знает: загрузчик убирает их до того, как файл прочтёт игра, и передаёт в Lua.

```lua
-- init.lua
xml.attribute{ tag = "actor", name = "sight" }          -- <actor name="neighbor" sight="cone"/>
xml.attribute{ tag = "actor", name = "sight_*" }        -- префикс: sight_range, sight_angle, ...
xml.on("actor", function(el) log(el.name, el.attrs.sight) end)     -- el = { file, tag, name, parent, attrs }
```

`xml.elements([уровень])` перечисляет все такие элементы. `<scriptflag name=".."/>` в `objects.xml` даёт флаг, который видят только скрипты. Объявлять можно только в `init.lua`.

## Трассер зрения

```lua
local tracer = require("tracer")
tracer.attach("neighbor", { shape = "cone", range = 400, angle = 50, eye = { x = 20, y = -150 },
  blockers = { "hidden" }, on_spot = "catch", on_lost = function(actor, target) end })
tracer.sees("neighbor")   tracer.detach("neighbor")   tracer.list()   tracer.hidden_in("lir/wardrobe")
```

Формы: `ray` (луч), `cone` (конус), `box` (прямоугольник), `room` (видит всё в своей комнате). `on_spot` — функция, `"catch"` или `{path = шаги}`; события `tracer_spot` / `tracer_lost` тоже приходят. `shape="room"` определяет присутствие в одной комнате; `mode="present"` модулем не обрабатывается. Трассер сам не отключает штатную поимку: для своих правил отменяй `woody_caught` вне разрешённого состояния (см. полный контракт в `REFERENCE.ru.md`). Запись в XML (подключается при старте уровня): `<actor name="neighbor" sight="cone" sight_range="400" sight_angle="50" sight_on="catch"/>` (есть также `sight_height`, `sight_eye_x/y`, `sight_hold`, `sight_blockers`, `sight_facing`, `sight_target`). Направление взгляда берётся из последнего направления ходьбы.

## Режим отладки

`debug.mode()` в консоли включает и выключает оверлей; `debug.mode(true|false)` задаёт явно; `debug.mode("actors"|"objects"|"tracers"|"hitboxes")` переключает один слой. Поверх уровня, вслед за камерой, рисуется: крест и `имя комната x,y` у каждого актёра; `имя x,y` для объектов комнаты Вуди; контур каждого трассера (красный, пока цель видна); и **хитбоксы** — `<region>` каждого объекта комнаты Вуди. Позиция хитбокса = `position` региона из anims + `offset` комнаты из `level.xml` + собственная `position` объекта, если комната его ставит. Заканчивается вместе с уровнем.

## Уровни

Новый уровень — папка `level_<имя>/` внутри `gamedata.bnd` с `level.xml`, `objects.xml`, `anims.xml`, `gfxdata.xml`, `strings.xml`, `trigger.xml`, `neighbor_path.json` ; Lua клади отдельно в `modloader.bnd` как `scripts/levels/level_<имя>.lua`. Картинки — в `gfxdata.bnd`. Зарегистрируй уровень строкой `<level .../>` в `<set>` файла `leveldata.xml` (UTF-16 с BOM, кодировку сохраняй) или выставь `state="playable"` у существующего. Проще всего скопировать папку существующего уровня и править её; форматы описаны на вики-странице «Моддинг».

## Ограничения

- Объявления (`gfx.define`, `door.define`, `object.borrow`, `actor.define`, `action.define`, `xml.attribute`) работают только в `init.lua`; Ctrl+F5 их перечитывает, новые объекты появятся при следующей загрузке уровня.
- Команды актёрам из `init.lua` и обработчиков меню возвращают `nil`; используй `after(0, fn)`.
- Рендер vector/draw рисует только вертикальные штрихи (см. выше); текст движка `menu.alpha` не затемняет.
- Эффекты, прозрачность, удержание камеры: 32-битный оконный вывод с Layers99 + WindowAlphaFix.
- `leveldata.xml` из Lua менять нельзя (правь его в `gamedata.bnd`).


Полный контракт трассера, аргументы событий, `hidden_in` (регистрация укрытия, не проверка) и взаимодействие со штатной поимкой — в `REFERENCE.ru.md`, раздел «Трассер: параметры, события и укрытия». Карта локализации, кнопка нового уровня и совместимость TGA — в `FORMATS.ru.md`.
## Экран загрузки: `dialogs/loading.xml`

Это не официальная страница игры: движок читает файл сам. Положи `dialogs/loading.xml` в `data\gamedata.bnd` (или в `modloader.bnd`) и измени:

```xml
<loading>
  <background image="loading.tga"/>
  <progressbar offset="214/473">
    <image back="gui/progress_back.tga" front="gui/progress_front.tga"/>
  </progressbar>
</loading>
```

- `background image` — картинка фона (путь внутри `gfxdata.bnd`); по умолчанию `loading.tga`.
- `progressbar offset="x/y"` — положение полосы (по умолчанию `214/473`).
- `image back / front` — картинки пустой и заполненной полосы.
- Любой элемент можно не писать: останется родной. Ошибки в значениях попадают в лог, остальное работает.
- Файл читается при каждом новом экране загрузки. Картинка уровня `<level>/loading.tga` из `modloader.bnd` (мод custom-loading) имеет приоритет, если фон не заменён здесь.
- Текст на экране загрузки пока рисует сама игра, из XML его менять нельзя.


## Кнопки уровней (`levelbutton`): `menu.level`

`menu.level(page, button)` возвращает состояние кнопки: `"disabled"`, `"playable"`, `"finished"` или `"perfect"`; `menu.level(page, button, state)` задаёт его (картинка и реакция на мышь меняются сразу). Для не-`levelbutton` возвращает `nil`/`false`; неизвестное состояние — ошибка.

```lua
menu.level("levels", "level3", "finished")
print(menu.level("levels", "level3"))
```


## Поля ввода, окна подсказок, титры

- `menu.edit(page, field [, text])` читает или заменяет текст `<editcontrol>` (проверено в игре на `dialogs/console.xml`).
- Страница с корнем `<resizedialog>` (как `dialogs/tutorial.xml`) теперь открывается через `menu.open`; `menu.text(page, "text", "...")` работает для текста в её `<mid>`.
- Титры настраиваются только XML: `dialogs/creditstext.xml` (`<string text=.. format=..>`, `<credits speed=..>`, `<pause>`, `<image file=..>`).

## Загрузка, музыка и катсцены для каждого уровня (встроено в движок)

Отдельные `CustomLoadingmod.dll` и `Cutscenesmod.dll` больше не нужны: уберите их из `bin` (движок сам пишет об этом в лог, если они найдены). Всё лежит в `data\modloader.bnd`, в папке уровня (`level_peep/…`):

| Файл | Что делает |
|---|---|
| `loading.tga` (или `lodaing.tga`) | фон экрана загрузки этого уровня (TGA 24/32 бит) |
| `loading.wav` | звук на время загрузки (WAV PCM) |
| `ingame.wav`, `ingame1_fast.wav` и т.д. | фоновая музыка уровня вместо стандартной |
| `intro.mp4` | ролик перед загрузкой уровня |
| `outro.mp4` | ролик после победы, перед результатами |

Ролики играет сам движок: MP4 H.264 декодируется в отдельном потоке (Media Foundation, DXVA), кадры показываются внутри самого окна игры (дочернее окно); внешней программы нет. Esc пропускает ролик, музыка на время паузится. Для MP4 в архиве выберите «Store» (без сжатия). Видео вписывается в окно игры с чёрными полями.

## Катсцены: `dialogs/cutscenes.xml`, Lua-сцены, видео и кадры

Катсцена объявляется в `dialogs/cutscenes.xml` (кладите в `data\gamedata.bnd`; копия в `modloader.bnd` главнее) и показывается внутри самого окна игры. Старый способ работает: `intro.mp4` / `outro.mp4` в папке уровня играют, если в XML для этого события ничего нет.

```xml
<cutscenes>
  <cutscene name="peep_intro" type="video"  file="level_peep/intro2.mp4" on="level.intro" level="level_peep" once="true"/>
  <cutscene name="dream"      type="scene"  file="dream"                  on="menu.start"/>
  <cutscene name="titles"     type="frames" file="cutscenes/titles" fps="12" sound="sfx/titles.wav" on="menu.credits"/>
</cutscenes>
```

| Атрибут | Значение |
|---|---|
| `name` | буквы, цифры, `_` (до 32); по нему зовётся `cutscene.play("name")` |
| `type` | `video` (MP4 H.264 из `modloader.bnd`), `scene` (Lua-скрипт), `frames` (картинки TGA) |
| `file` | video: путь в `modloader.bnd` (`level_peep/intro2.mp4`; голое имя ищется в папке `level`). Scene: `scripts/cutscenes/<file>.lua` (по умолчанию имя катсцены). Frames: папка с `0001.tga`, `0002.tga`, … в `gfxdata.bnd` (или `modloader.bnd`); TGA 24/32 бит, без сжатия |
| `on` | когда играет сама: `level.intro` (до загрузки уровня), `level.start`, `level.win`, `level.outro` (после победы), `level.lose`, `menu.start`, `menu.credits`, `menu.<имя кнопки>` (на любой странице). Без `on` — только из Lua |
| `level` | только для этого уровня (пусто = для всех) |
| `mode` | `freeze` (по умолчанию: пока идёт сцена, мышь игрока заблокирована) или `live` (ввод остаётся) |
| `skippable` | `true` (по умолчанию): Esc пропускает; `false`: пропустить нельзя |
| `once` | `true`: один раз на профиль; игра сама запоминает (папка профиля, `cutscenes_seen.txt`) |
| `fps`, `sound` | только frames: скорость (1..120) и звук из `sfxdata.bnd`, который играет вместе с кадрами |

Lua:

```lua
cutscene.play("peep_intro")                 -- играет и возвращается, когда кончилась (true = сыграла)
cutscene.play("dream", { on_done = function(skipped) end })
cutscene.fire("menu.start")                 -- всё, что объявлено на это событие
cutscene.seen("peep_intro")   cutscene.reset("peep_intro")   cutscene.reset()   cutscene.list()
```

**Сцены-скрипты** (`type="scene"`) лежат в `scripts/cutscenes/<file>.lua` в `modloader.bnd` и возвращают функцию, которой передаются шаги `c`. Ожидания считаются в реальном времени, поэтому сцена работает и в уровне, и в меню. Esc пропускает: все паузы и реплики пропускаются, скрипт доходит до конца сразу.

```lua
return function(c)
  c.fade_out(0.5)
  c.camera_to(900, 0, 2)
  c.say("woody", "Прекрасный вечер, правда?")         -- c.dialog({ {"woody","..."}, {"neighbor","..."} })
  c.move("neighbor", "lir", 450, 420)                 -- ждёт, пока дойдёт; c.go(who, "lir/sofa")
  c.anim("neighbor", "fear1", 1)
  c.sound("sfx/applause.wav")   c.music("music/ingame1_fast.mp3", 500)
  c.title("Глава первая", 3)   c.fade_in(0.5)
  c.wait_until(function() return score.get() >= 10 end, 20)
  c.play("other_cutscene")
end
```

Остальные шаги: `c.wait(сек)`, `c.camera_follow(who)`, `c.camera_release()`, `c.hide(object)`, `c.show(object)`, `c.skipped()`. Сцена с ошибкой пишется в лог и заканчивается чисто. Сцена по `level.intro` начинается, пока уровень ещё грузится; для сцен с актёрами берите `level.start`.

## Отражение, масштаб, поворот: `menu.transform`, `object.transform`, `*.animate`

Нужен Layers99 вместе с WindowAlphaFix. Картинка поворачивается и масштабируется вокруг своего центра (или точки экрана `pivot`), `flip` — зеркало. Работает для кнопок и анимаций страниц, страницы целиком, объектов уровня и актёров (сосед, Вуди). Простые картинки и текст страницы по одной не поддерживаются: преобразуйте всю страницу.

```lua
menu.transform("main", "play", { scale = 1.2, rotate = 10, flip = "x" })   -- сразу; flip: "x", "y", "xy" или false
menu.transform("main", nil, { flip = "x", pivot = { 400, 300 } })          -- вся страница зеркалом вокруг центра экрана
menu.transform("main", "play")                                              -- вернуть как было (nil = вся страница)
menu.animate("main", "play", { scale = 0.9, time = 120, ease = "out_quad" })  -- плавно к новым значениям
object.transform("lir/sofa", { rotate = 20, scale = { 1.3, 0.8 } })       -- scale = число или { по X, по Y }
object.animate("neighbor", { flip = "x", scale = 1.5, time = 500 })
```

`rotate` в градусах по часовой стрелке, `scale` от 0 до 64. `time` (мс, по умолчанию 300), `delay`, `ease` (имя из `ui.ease` или функция), `from`, `done` — как у `menu.tween`. Зеркало не интерполируется: во время анимации остаётся прежним, на последнем кадре переключается. Новый `transform`/`animate` для того же элемента заменяет прежнюю анимацию; нажатия по преобразованной кнопке попадают туда, где её видно.

### Страницы выбора уровня и кнопки уровней
Две страницы выбора уровня — это страницы `newgameleft` (кнопки уровней, `<levelbutton>`) и `newgameright` (описание). Пока экран открыт, они есть (`menu.is_open`); на них и на каждой `<levelbutton>`, а также на кнопках `cancel`/`start` работают `menu.tween`, `menu.place`, `menu.transform`/`menu.animate` (зеркало, масштаб, поворот), `menu.move`, `menu.pos`. Страница 400 x 600; правая стоит не в 0/0 — читайте `menu.pos(page)` и летите в это место. Движущаяся страница оставляет шлейф (игра не очищает экран): откройте под ней полноэкранную подложку (см. `examples/showcase`, `showcase_levels.lua`). Зеркалится только фон страницы; кнопки переместите на зеркальное место сами, чтобы область нажатия совпала с картинкой.

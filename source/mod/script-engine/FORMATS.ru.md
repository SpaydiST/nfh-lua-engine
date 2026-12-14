# Форматы файлов игры (Build 84)

Всё правится прямо в архивах `data\gamedata.bnd`, `data\gfxdata.bnd`, `data\sfxdata.bnd` (обычные zip, 7-Zip). XML — обычный текст. Сохраняй кодировку файла: `leveldata.xml` и `strings.xml` — UTF-16 LE с BOM, `level.xml` у части уровней — ANSI. Порядок строк в XML не важен. Время в игре идёт тиками: **12 тиков = 1 секунда**.

## Что где лежит в gamedata.bnd

| Путь | Что |
|---|---|
| `generic/` | базовое, грузится первым на любом уровне: `gfxdata.xml` (спрайты), `anims.xml` (анимации), `objects.xml` (актёры), `sfxdata.xml` (звуки), `strings.xml` (тексты), `trigger.xml` (триггеры) |
| `level_<имя>/` | то же самое, что в `generic/`, плюс `level.xml`, `tricks.xml`, `combine.xml`; у `generic` и уровня свои `anims.xml`/`gfxdata.xml` — уровневые перекрывают общие |
| `dialogs/` | страницы меню и интерфейса (`mainmenu.xml`, `options.xml`, `newgameleft.xml`, `victorydlg.xml`, `menu.xml`, `gameover.xml` …) и `dialogs/briefing/level_*.xml` |
| `fonts.xml`, `shortcuts.xml`, `leveldata.xml` | шрифты, горячие клавиши, список уровней |

## leveldata.xml

```xml
<set name="set01" nextset="set02" state="locked|playable">
  <level name="level_peep" state="locked|playable" reachable="0" minquota="0" time="0"/>
</set>
```
- Наборы только `tutorial`, `set01`, `set02`, `set03`; новый набор создать нельзя.
- `reachable` — число пакостей; `minquota` — минимальный % очков для прохождения; `time` — секунды уровня (0 — без ограничения; в тиках 12 = 1 с).
- `state="playable"` открывает уровень/набор.
- **Новый уровень** (папка `level_<имя>/` + строка в `<set>`) стартует, но без файла `neighbor_path.json` у соседа нет ИИ (см. ниже). Движок читает `neighbor_path.json` из архивов.

## level.xml

```xml
<level name="level05" size="1428/995" angrytime="180">
  <room name="anc" offset="327/446" path1="100/420" path2="840/420">
    <floor offset="19/200" size="905/160" wall="true"/>
    <floor offset="37/360" size="887/100" hotspot="600/410"/>
    <object name="anc/wardrobe" layer="1"/>
    <door name="anc/kit" layer="1" position="298/0"/>
    <neighbor name="kit" costs="1000" doorin="anc/kit" doorout="kit/anc"/>
  </room>
</level>
```
- `size` — размер дома (ширина/высота, px); `angrytime` — время злости соседа по умолчанию (тики); `name` менять не стоит.
- `room.offset` — положение комнаты в доме; `path1` / `path2` — левая / правая граница хода (x/y).
- `floor`: `offset` и `size` — прямоугольник пола; `wall="true"` — стена; `hotspot` — точка, где сосед ловит Вуди.
- `object`/`door`: `layer` 0–4; `position` у двери — смещение от комнаты.
- `neighbor`: проход в соседнюю комнату; `costs` — цена, сосед идёт туда, где дешевле; `doorin` — дверь, куда входят; `doorout` — куда выходят.
- Положение хитбокса = `region position` из anims.xml + `room offset` + `position` объекта.

## objects.xml

Мысли соседа: `<icon name="camera" gfx="gui/bubbles/bubble_camera.tga"/>` (имя менять нельзя).
Предмет инвентаря: `<inventar name="tongs"><image name="std|hover|down" gfx="..."/></inventar>`.

**actor**
```xml
<actor name="neighbor" gfx="neighbor" hotspot="460/425">
  <speed name="mrwc0" speed="9" start="0" noise="0"/>
  <action name="spit" actor="neighbor" actoranim="spit" actornextanim="ms3" time="auto" noise="0"/>
</actor>
```
`hotspot` — смещение от начала gfx до основания ног; `speed` — скорость; `start` — скорость без анимации ходьбы; `noise`: 0 — тихо, 1 — просыпаются животные, 2 — сосед бежит к источнику шума.

**object**
```xml
<object name="toi/firstaid" gfx="toi/firstaid">
  <hotspot name="woody" offset="405/420"/><hotspot name="neighbor" offset="415/420"/>
  <stdaction name="open"/>
  <content name="laxative" count="1"/>
  <flag name="container"/>
  <action name="open" actor="woody" actoranim="open" objanim="open" actornextanim="ms3" time="auto" noise="0"/>
</object>
```
- `stdaction`: `use with goto examine look hide take open end` (новые можно, но работают только при наведении на объект).
- `flag`: `container`, `singleuse`, `hideout` (Вуди может спрятаться), `neighbor_hideout` (при использовании соседом объекта Вуди ему не попадается). Новых флагов нет.
- `action`: `name` из anims.xml; `time="auto"` — длина анимации; `noise` как у актёра.

**door**: как object, с `hotspot` `woody`, `woody_out`, `neighbor`, `neighbor_out`; действия `enter` и `leave` для каждого актёра; флаг направления `doorup|doordown|doorright|doorleft` (новые можно).

## strings.xml

`<string name="anc/wardrobe" category="hide" text="в шкафу"/>`. `category`: `name` (название), `description` (описание), `with` («на»), `hide` («в»), `string` (названия действий), `wrong` (неверное действие). Текст — любой.

## tricks.xml, combine.xml, trigger.xml

- `tricks.xml`: `<trick name="lir/stoolkit_pain" quota1="10" quota2="0" quota3="0" quota4="0"/>`. `quota1` — % за первое попадание соседа на пакость, `quota2` — за второе, `quota3` — за третье, `quota4` — за четвёртое и далее по кругу. **Очки даются, когда сосед попал на пакость**, а не при её установке.
- `combine.xml`: `<combination name="kit/groundbanana" trick="true"><ingredient name="kit" remove="false"/><ingredient name="banana" remove="true"/></combination>`. Первый ingredient — объект, на который используют; второй — предмет. `trick="true"` — пакость, `trick="wrong"` — неверная комбинация.
- `trigger.xml`:
```xml
<actor name="neighbor"><behavior name="banana_on_floor">
  <trigger object="kit/groundbanana" position="nearobj" type="once"/>
</behavior></actor>
```
`position`: `nearobj` (рядом с объектом), `room` (в комнате), `house` (во всём доме); `type`: `once` | `always`. Шум: `<trigger noise="1" position="room" type="always"/>` — только в «Маленькой хрюшке» и `generic`; 0/1 — сосед просыпается когда Вуди ходит, 2 — не просыпается.

## anims.xml и gfxdata.xml

- Спрайты — `.tga`. Штатные спрайты игры — ARGB4444 с **закодированным альфа-каналом**, который игра декодирует; игра читает и такие, и обычные TGA (например, 32 бита с прозрачностью). У обычного TGA по вики в оконном режиме на краях с прозрачностью бывают белые артефакты; чтобы их не было, перекодируй картинку «NFH Sprites Converter» (ссылка на вики-странице «Моддинг»).
- Путь нового спрайта объекта: `<комната>/<спрайт>/<спрайт>_<приписка><направление>_<кадр>.tga`, например `lir/plant/plant_ms.tga`; дома — `house/*`; персонажи — своя папка.
- Замена спрайта: положи файл с тем же именем в `gfxdata.bnd`; либо добавь новые файлы и пропиши их в `generic/anims.xml` и `generic/gfxdata.xml` (или в тех же файлах уровня).
- Анимация: `type="oneshot"` (один раз) или `type="loop"` (по кругу). `offset="x/y"` — смещение в пикселях (больше x — правее, больше y — ниже, дробная часть отбрасывается); `size="w/h"` — размер. Длительность кадра — один логический тик игры (12 тиков = 1 с); отдельного `time` в anims.xml нет.

## neighbor_path.json (маршруты и ИИ соседа)

Лежит в `level_<имя>/` (его читает мод; в оригинальной игре ИИ зашит в exe). Образцы: `level_peep`, `level_sofa`, `level_mail` из `modloader.bnd`.

```json
{ "version": 1, "level": "level_peep",
  "actors": [ { "actor": "neighbor", "start": "имя_пути", "loop": true,
    "paths": [ { "name": "имя_пути", "state": 0, "steps": [ ... ],
                 "next": { "go": "другой_путь", "checkpoint": "$state" } } ] } ] }
```
Шаги (`do`):
| do | поля |
|---|---|
| `walk` | `room` — идти в комнату |
| `approach` | `object`, `enter` (true — войти), `steps` — что делать у объекта |
| `use` | `object`, `actions` — список действий |
| `enter` / `leave` | `object`, `alternative` |
| `align`, `remove` | `object` |
| `select` | `object`, `alternative`, `variable` |
| `activity` | `name` |
| `set` / `add` | `variable`, `value` |
| `speed` | `value`, `deferred` |
| `event` | `type` |
| `react` | `action`, `object`, `target`, `mode`, `anger`, `steps` |
| `replace` | `from`, `to`, `flags` |
| `wait` | `time` — пауза в тиках (обязательно) |
| `move` | `room`, `position`, `object`, `speed` (`walk` или `run`) |
| `place`, `object_state`, `complete`, `visit`, `test`, `select_pet`, `sequence`, `inventory`, `transfer` | тоже допустимы; поля смотри в образцах `level_peep`, `level_sofa`, `level_mail` |

Неизвестное `do` отвергается с сообщением `unknown operation '...'`, лишнее поле — с `invalid attribute`. Корень JSON принимает только `version` (строго 1), `level`, `actors`, `note`; любой шаг принимает `note` для комментария.
Условие: `{"if": {"variable":"x","equals":1,"compare":"eq"}, "then": [...], "else": [...]}`; `test`: `variant`, `inventory`, `at-object`, `action`, `active`, `motion-class` (поля `object`, `alternative`, `action`, `actor`, `equals`, `compare`).

## Звук

`sfxdata.bnd` / `sfxdatahigh.bnd` — те же файлы разного битрейта (игра переключает по настройке качества). `music/` — mp3, `sfx/` — wav; поддерживаются mp3 и wav. Громкость 0–100 (дробная часть отбрасывается), пути и громкость задаются в `sfxdata.xml`.

## Числа игры, зашитые в game.exe

Идеальное прохождение — 90 %, максимум — 100 %, `win` даёт 90 %. Скорость логики — 12 тиков/с (`speed_inc`/`speed_dec` меняют её).

## Карта локализации и выбор эпизода

| Видимый текст | Файл в `gamedata.bnd` | Что сохранять |
|---|---|---|
| подписи предметов, описания, обучение | `<уровень>/strings.xml`, общие `generic/strings.xml` | `name` и `category`; меняй `text` |
| подписи главного меню | `mainmenu/strings.xml` | ключ `name`, на который ссылается `text` картинки кнопки |
| заголовок и описание эпизода | `dialogs/briefing/<уровень>.xml` | строки категории `briefing`: `title`, `hinttext`, `pictext`, `briefing` |
| расположение кнопок и ссылка на текст | `dialogs/mainmenu.xml`, `dialogs/newgameleft.xml` | `name` кнопки, её offset/size и ссылки на gfx/строки |

Не выводи кодировку из расширения XML: сохраняй BOM и кодировку конкретной исходной записи. В предоставленном архиве строки имеют UTF-16 LE BOM; briefing/страницы могут иметь другую кодировку. Для нового файла явно задай кодировку XML и запиши в ней байты. В атрибутах экранируй `&` как `&amp;`, `<` как `&lt;`, кавычку как `&quot;`.

Для нового уровня нужна playable-запись в существующем наборе `leveldata.xml`, чтобы игра создала запись профиля. Чтобы дать явный вход в него, добавь обычную `<button>` в собственную страницу или главное меню и привяжи `menu.on(страница, кнопка, function() game.start_level("level_имя"); return false end)`. Добавь `dialogs/briefing/<новый_уровень>.xml` по образцу существующего. Штатные `<levelbutton>` используют имена вроде `level_1_1`; связь такого индекса с папкой уровня здесь не установлена. Простое переименование levelbutton в имя папки не является инструкцией регистрации.

## Согласованный минимальный маршрут

Для нового уровня положи `level_<имя>/neighbor_path.json` в `gamedata.bnd`. Корень JSON — `version`, `level`, `actors`; запись `{actor=...}` относится к элементу списка `actors`, а не заменяет весь документ. Значение `level` должно совпадать с папкой нового уровня. Минимальный маршрут (указанные объекты/действия должны существовать в этом уровне):
```json
{"version":1,"level":"level_demo","actors":[
  {"actor":"neighbor2","start":"patrol","loop":true,"paths":[
    {"name":"patrol","steps":[{"do":"wait","time":12}],"next":{"go":"patrol"}}
  ]}
]}
```
`wait` задаёт тики. Такой пример только ждёт: движение/использование добавляй из таблицы операций и реальных маршрутов. JSON не создаёт актёра: `neighbor2` должен быть объявлен в XML или через `actor.define` в `scripts/init.lua`. Для второго соседа нужны его точки подхода и действия на дверях/предметах. Копируя уровень, сначала сохраняй согласованную пару `level.xml`/`objects.xml` и графику, затем меняй одну комнату/дверь за раз. Файлы XML игры могут быть фрагментами с несколькими корневыми элементами: не добавляй общий контейнер по требованию обычного XML-редактора.

## Новые изображения

Игра читает оба вида TGA: обычный (экспорт из любого редактора, например 32 бита с прозрачностью) и «защищённый» штатный (ARGB4444 с закодированной альфой). Свой рисунок можно положить в `gfxdata.bnd` обычным TGA. Единственная разница — края прозрачности: у обычного TGA в оконном режиме на них бывают белые артефакты (так описано на вики; в этом комплекте не проверено на каждом спрайте). Если они появились, перекодируй файл программой **NFH Sprites Converter** (на вики-странице «Моддинг»; её инструкции в комплекте нет). Для GUI и курсора годятся TGA и BMP, которые читает меню; курсор лучше делать 32×32.

При сокращении уровня до нескольких комнат проверь достижимость ингредиентов: `<content>` в объекте из удалённой комнаты не делает предмет доступным. Перенеси его в размещённый контейнер или оставь соответствующую комнату. Для маршрута соседа нужна не только связь `<neighbor>` в `level.xml`, но и его `hotspot`/действия `enter`/`leave` у обеих дверей; проход с одними действиями Вуди для соседа не подходит. Второй сосед получает копии только существующих действий, поэтому неполная исходная дверь не исправляется одним `actor.define`.

## Составной пример трёх комнат и двух пакостей

Пример: уровень из трёх комнат `fro`, `anc`, `kit` и две пакости из двух комбинаций; очки начисляются из Lua после действия соседа. Собственные Lua-пакости используют `action.on(объект, действие, callback, "done")`; callback проверяет актёра, ставит флаг однократности, запускает реакцию через `actor.play`, затем `score.add(50)`. Само создание комбинации очков не даёт. Это альтернатива штатной связке behavior/trick, а не её универсальный шаблон.

Координаты `door.define.x/y` — смещения стороны `from`, `back_x/back_y` — стороны `to` относительно шаблона двери в соответствующей комнате. Они не задают комнату на общем плане дома. У выбранного `doorleft` точка подхода `(400,420)`; в `fro` пол имеет y около218, поэтому нужен `y=-202`. В `kit` допустим x=400, поэтому `back_x=0`, а не −250. Для других комнат сравнивай полученную точку с их полом и path1/path2. Образец:
```lua
-- scripts/init.lua, до чтения level_demo
actor.define{level="level_demo",name="neighbor2",room="anc",x=620,y=420}
door.define{level="level_demo",from="fro",to="kit",gfx="doorleft",
  x=300,y=-202,back_x=0,back_y=0}
```
В JSON `actors` для такого `neighbor2` можно задать цикл `walk kit → walk fro → wait 12 → walk kit → walk anc`. Для каждой стороны прохода должны существовать нужные актёру действия; проверяй это вместе с приведённым выше минимальным JSON, а не только список комнат.

Вики описывает исходную игру и может запрещать новые имена уровней. Здесь новые имена используются вместе с ScriptEngine Build84 и явным запуском зарегистрированного уровня. Точное сопоставление штатных levelbutton остаётся отдельным пробелом; наличие папки, брифинга или картинки предпросмотра само по себе не создаёт кнопку.

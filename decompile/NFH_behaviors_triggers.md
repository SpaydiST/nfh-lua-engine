# Neighbours from Hell (Build 84) — поведения и триггеры

Источник: `gamedata.bnd` (XML) + полный разбор `game.exe` Build 84 (JoWooD, 2004-11-05): 7276 функций, декомпиляция REA/Ghidra. Адреса — из неё.

## 0. Полный список поведений (сводка)

Поведение — это строка, которую получает скрипт уровня. Она приходит из трёх мест: триггер (`trigger.xml`), действие (`objects.xml`) и код (отправка `FUN_004728d0`). Колонка «Обработчики» — функции, которые сравнивают пришедшее слово.

| # | Поведение | Триггер XML (уровни) | Действие XML (уровни) | Шлёт код | Обработчики | Пример / смысл |
|---|---|---|---|---|---|---|
| 1 | `alarm` | `generic` | — | — | `0x4516a0`, `0x451880`, `0x454600`, `0x454a90`, `0x4570b0`, `0x457290`, `0x459a90`, `0x459eb0`, `0x45c6f0`, `0x45c8d0`, `0x45f760`, `0x45f940`, `0x462e20`, `0x462ea0`, `0x465420`, `0x465600`, `0x468650`, `0x4688e0` | `noise=2`. Тревога по шуму 2 во всём доме; обрабатывается почти в каждом скрипте уровня |
| 2 | `anc` | `tutorial_2`, `tutorial_3` | — | — | `0x459370`, `0x4594a0`, `0x45a3d0`, `0x45a4d0` | `anc/ark`. Метка/объект в туториалах (шаги урока) |
| 3 | `banana_on_floor` | `level_art`, `level_barbecue`, `level_pig`, `level_suntan` | — | — | `0x47d370` | `kit/groundbanana`. Банан на полу, сосед поскальзывается |
| 4 | `change_outlet` | — | `level_DIY` | — | `0x451900` | `bas/tatter / use`. DIY: заменить розетку (`bas/outlet_no_water`) |
| 5 | `dirty_microwave` | `level_bath`, `level_mail`, `level_peep`, `level_piano`, `level_sofa` | — | — | `0x47e120` | `kit/microwavedirty`. Грязная микроволновка |
| 6 | `dirtycarpet` | `level_laundry` | — | — | `0x454600`, `0x454a90` | `lir/dirtycarpet`. Laundry: грязный ковёр |
| 7 | `electrotrap` | `level_DIY`, `level_fitness`, `level_hunter`, `level_laundry` | — | — | `0x47b930` | `bas/electrotrap`. Электроловушка в DIY, fitness, hunter, laundry |
| 8 | `heater_off` | — | `level_DIY` | — | `0x451900` | `bas/heatvalve_off / switch_off`. DIY: выключить нагреватель |
| 9 | `heater_on` | — | `level_DIY` | — | `0x451900` | `bas/heatvalve_off / use`. DIY: включить нагреватель |
| 10 | `hide` | — | `tutorial_3` | — | `0x459370` | `anc/wardrobe / enter`. Спрятаться (шаг урока tutorial_3) |
| 11 | `ironing` | `level_laundry` | — | — | `0x454600` | `bed/ironingboard_burn`. Laundry: гладильная доска |
| 12 | `lookat` | — | `tutorial_2`, `tutorial_3` | — | — | `woody / lookat`. Действие «осмотреть» у HAL; обработчика среди сравнений нет, слово просто приходит |
| 13 | `made_electrotrap` | — | `level_DIY` | — | `0x451900` | `bas/outlet / cable`. DIY: соединили кабель с розеткой — ловушка |
| 14 | `marbles` | `level_DIY`, `level_fitness`, `level_hunter`, `level_laundry`, `tutorial_2`, `tutorial_3` | — | — | `0x459370`, `0x459eb0`, `0x45a3d0`, `0x45ae00`, `0x47b930` | `anc/marbles`. Шарики: в туториалах для HAL и соседа, в 4 уровнях для соседа |
| 15 | `marker` | — | `tutorial_2` | — | `0x45a3d0` | `lir/mum / marker`. Маркер урока tutorial_2 |
| 16 | `mum_smeared` | `level_bath`, `level_mail`, `level_piano`, `level_pie`, `tutorial_2` | — | — | `0x45ae00`, `0x47e120` | `anc/mum_smeared`. Мама испачкана |
| 17 | `pause` | — | — | `0x468c40` | `0x45be80` | Только из кода (`0x468c40`): временно отключает реакции скрипта |
| 18 | `phone` | `level_piano` | — | — | `0x46d420`, `0x46d5e0` | `anc/phoneringing`. Piano: звонит телефон (`anc/phoneringing`), реакция соседа |
| 19 | `resume` | — | — | `0x468c40` | `0x45be80` | Только из кода (`0x468c40`): снимает `pause` |
| 20 | `skate` | `level_fitness` | — | — | `0x462ea0` | `kit/skate`. Fitness: роликовые коньки |
| 21 | `soap_on_floor` | `level_bath`, `level_mail`, `level_piano`, `level_pie` | — | — | `0x47d410`, `0x47e120` | `toi/groundsoap`. Мыло на полу |
| 22 | `start` | — | — | `0x459520`, `0x45a550` | `0x459eb0`, `0x45ae00` | Только из кода: запуск сценария урока в туториале |
| 23 | `stuffed_toilet` | `level_bath`, `level_mail`, `level_pie` | — | — | `0x47d410`, `0x47e120` | `toi/toiletstuffed`. Забитый унитаз |
| 24 | `take` | — | `tutorial_2`, `tutorial_3` | — | `0x459370`, `0x45a3d0` | `anc/ark / take`. Взять предмет (шаг урока) |
| 25 | `target` | `tutorial_1` | — | `0x459b10` | `0x459370`, `0x45b4a0` | `kit/sign`. Туториал 1: Вуди дошёл до цели урока |
| 26 | `wakeup` | `generic`, `level_pig` | — | `0x462d90`, `0x468c40`, `0x47a690` | `0x45bdd0`, `0x45be80`, `0x468650`, `0x4688e0` | `noise=1`. Будит пса, chili или соседа по шуму 1 в комнате; шлётся и из кода |
| 27 | `water_off` | — | `level_DIY` | — | `0x451900` | `bas/valve_off / switch_off`. DIY: выключить воду |
| 28 | `water_on` | — | `level_DIY` | — | `0x451900` | `bas/valve_off / use`. DIY: включить воду |
| 29 | `whistle` | — | `level_hunter` | `0x459520` | `0x45bdd0`, `0x45be80` | `dog / dogwhistle`. Свисток (`dogwhistle`, роль `dog`), ещё шлётся из кода `0x459520` |
| 30 | `startle_woody` | — | — | `0x45bfa0` | `0x447b70` | Только из кода: пёс (скрипт `0x45bfa0`) пугает Вуди; принимает общий код объекта, который проверяет имя через `FUN_00413780("startle_woody", ...)`. Рядом пёс использует анимации `fallasleep`, `sleep`, `wakeup`, `bark1/bark3` (это не поведения) |

Итого 30 слов (первый список содержал только 11). Проверено по бинарнику: все 7276 функций, сравнения строк в обоих порядках аргументов; обработчиков-функций — 34, отправителей из кода — 7 слов (`whistle`, `start`, `target`, `startle_woody`, `wakeup`, `pause`, `resume`).

`toi/groundsoap` — имя объекта, а не поведение: обработчики сверяют его вместе с `soap_on_floor`; в сводку не включено. В туториалах слова `anc`, `take`, `marbles`, `hide` совпадают с шагами урока (номер шага в `this+0x10`).

Три поведения только в `level_peep` (`anger`, `investigate`, `stuck`) в exe не встречаются и в сводку не включены (см. раздел 6).

Источник: `gamedata.bnd` (XML) + разбор `game.exe` Build 84 (JoWooD, 2004-11-05). Адреса — из декомпиляции REA/Ghidra.

## 1. Как это работает

| Понятие | Где задаётся | Что происходит |
|---|---|---|
| **Поведение действия** | `objects.xml`: `<action ... behavior="X" behavioractor="роль"/>` | Когда Вуди выполняет действие, роли `behavioractor` (`aux`, `HAL`, `dog`) отправляется строка `X`. Её разбирает метод скрипта уровня: сравнивает имя со своими строками и меняет состояние или запускает действие. |
| **Триггер** | `trigger.xml`: `<actor name="роль"><behavior name="X"><trigger .../></behavior></actor>` | Когда выполняется условие (Вуди рядом с объектом, шум в комнате или в доме), актёру-роли отправляется то же поведение `X`. |
| **Сообщение из кода** | В exe: `FUN_004728d0(цель, "pause", "chili", "neighbor")` | Один скрипт уровня шлёт другому поведение напрямую, без XML (`wakeup`, `pause`, `resume`). |

Все три вида приходят в один и тот же обработчик скрипта роли.

## 2. Атрибуты `<trigger>`

| Атрибут | Значения в игре | Смысл | Пример |
|---|---|---|---|
| `type` | `once` (80), `always` (13) | `once` — срабатывает один раз, `always` — каждый раз при условии | `type="once"` |
| `position` | `nearobj` (80), `room` (9), `house` (4) | Где должен быть Вуди: рядом с объектом, в той же комнате, где угодно в доме | `position="nearobj"` |
| `object` | имя объекта уровня | Объект, на который реагирует триггер | `object="toi/groundsoap"` |
| `noise` | `1`, `2` | Уровень шума вместо объекта (шумовой триггер) | `noise="2" position="house"` |
| `actor` | `woody`, `neighbor` | Чьё присутствие проверяется | `actor="woody"` |
| `trick`, `reaction`, `destroy`, `anims` | только `level_peep` | Расширения, которых нет в exe (см. раздел 6) | — |

В exe триггеры превращаются в сообщения `AddObjectTriggerMsg` (поля `object`, `actor`, `behavior`, `flag`, `actionactor`) и `AddNoiseTriggerMsg` (поля `actor`, `behavior`, `flag`, `noise`).

## 3. Все триггеры (по поведениям)

| Поведение | Роль | Сколько | Уровни | type | position | Пример (object) |
|---|---|---|---|---|---|---|
| `alarm` | neighbor | 1 | generic | always | house | `noise=2` |
| `anc` | HAL | 2 | tutorial_2, tutorial_3 | always | room | `anc/ark` |
| `banana_on_floor` | neighbor | 18 | level_art, level_barbecue, level_pig, level_suntan | once | nearobj | `kit/groundbanana` |
| `dirty_microwave` | neighbor | 5 | level_bath, level_mail, level_peep, level_piano, level_sofa | once | nearobj | `kit/microwavedirty` |
| `dirtycarpet` | neighbor | 1 | level_laundry | always | room | `lir/dirtycarpet` |
| `electrotrap` | neighbor | 4 | level_DIY, level_fitness, level_hunter, level_laundry | once | nearobj | `bas/electrotrap` |
| `ironing` | neighbor | 1 | level_laundry | always | nearobj | `bed/ironingboard_burn` |
| `marbles` | HAL | 2 | tutorial_2, tutorial_3 | once | nearobj | `kit/marbles` |
| `marbles` | neighbor | 29 | level_DIY, level_fitness, level_hunter, level_laundry, tutorial_2, tutorial_3 | once | nearobj | `anc/marbles` |
| `mum_smeared` | neighbor | 5 | level_bath, level_mail, level_piano, level_pie, tutorial_2 | always/once | nearobj | `anc/mum_smeared` |
| `phone` | neighbor | 1 | level_piano | always | house | `anc/phoneringing` |
| `skate` | neighbor | 1 | level_fitness | once | nearobj | `kit/skate` |
| `soap_on_floor` | neighbor | 8 | level_bath, level_mail, level_piano, level_pie | once | nearobj | `toi/groundsoap` |
| `stuffed_toilet` | neighbor | 3 | level_bath, level_mail, level_pie | once | nearobj | `toi/toiletstuffed` |
| `target` | HAL | 6 | tutorial_1 | once | nearobj/room | `kit/sign` |
| `wakeup` | chili | 1 | generic | always | room | `noise=1` |
| `wakeup` | dog | 1 | generic | always | room | `noise=1` |
| `wakeup` | neighbor | 1 | level_pig | always | room | `noise=1` |

**Примеры в XML**

| Файл | Фрагмент |
|---|---|
| `level_bath/trigger.xml` | `<behavior name="soap_on_floor"><trigger object="toi/groundsoap" position="nearobj" type="once"/></behavior>` |
| `generic/trigger.xml` | `<actor name="neighbor"><behavior name="alarm"><trigger noise="2" position="house" type="always"/></behavior></actor>` |
| `generic/trigger.xml` | `<actor name="dog"><behavior name="wakeup"><trigger noise="1" position="room" type="always"/></behavior></actor>` |
| `tutorial_1/trigger.xml` | `<trigger object="kit/sign" position="nearobj" type="once" actor="woody"/>` (поведение `target`, роль HAL) |

## 4. Поведения действий (`objects.xml`)

| Уровень | Объект / актёр | Действие | Поведение | Роль (`behavioractor`) | `always` | Пример |
|---|---|---|---|---|---|---|
| level_DIY | `bas/tatter` | `use` | `change_outlet` | aux | false | actoranim=use_mid, time=23 |
| level_DIY | `bas/heatvalve_off` | `switch_off` | `heater_off` | aux | false | actoranim=take_short, time=auto |
| level_DIY | `bas/heatvalve_on` | `use` | `heater_off` | aux | false | actoranim=use_mid, time=23 |
| level_DIY | `bas/heatvalve_on` | `switch_off` | `heater_off` | aux | false | actoranim=take_short, time=auto |
| level_DIY | `bas/heatvalve_off` | `use` | `heater_on` | aux | false | actoranim=use_mid, time=23 |
| level_DIY | `bas/heatvalve_off` | `switch_on` | `heater_on` | aux | false | actoranim=take_short, time=auto |
| level_DIY | `bas/outlet` | `cable` | `made_electrotrap` | aux | false | actoranim=use_low, time=23 |
| level_DIY | `bas/valve_off` | `switch_off` | `water_off` | aux | false | actoranim=take_short, time=auto |
| level_DIY | `bas/valve_on` | `use` | `water_off` | aux | false | actoranim=use_mid, time=23 |
| level_DIY | `bas/valve_on` | `switch_off` | `water_off` | aux | false | actoranim=take_short, time=auto |
| level_DIY | `bas/valve_off` | `use` | `water_on` | aux | false | actoranim=use_mid, time=23 |
| level_DIY | `bas/valve_off` | `switch_on` | `water_on` | aux | false | actoranim=take_short, time=auto |
| level_hunter | `dog` | `dogwhistle` | `whistle` | dog | — | actoranim=whistle, time=auto |
| level_hunter | `dog` | `inv_dogwhistle` | `whistle` | dog | — | actoranim=inv, time=auto |
| tutorial_2 | `woody` | `lookat` | `lookat` | HAL | true | actoranim=ms2, time=60 |
| tutorial_2 | `lir/mum` | `marker` | `marker` | HAL | false | actoranim=use_mid, time=23 |
| tutorial_2 | `anc/ark` | `take` | `take` | HAL | true | actoranim=take0, time=auto |
| tutorial_3 | `anc/wardrobe` | `enter` | `hide` | HAL | false | actoranim=inv, time=auto |
| tutorial_3 | `woody` | `lookat` | `lookat` | HAL | true | actoranim=ms2, time=60 |
| tutorial_3 | `anc/ark` | `take` | `take` | HAL | true | actoranim=take0, time=auto |

Только в трёх ролях: `aux` (DIY, 6 поведений), `HAL` (туториалы, 4), `dog` (охотник, 1). Если `behavioractor` не указан, получатель по умолчанию — не проверял.

## 5. Обработчики в exe (что делает каждое слово)

| Адрес | Скрипт | Слова, которые разбирает | Что делает (кратко) |
|---|---|---|---|
| `0x451900` | DIY aux | heater_on, heater_off, water_on, water_off, change_outlet, made_electrotrap | Флаги `this+0xc` (нагреватель) и `this+0xd` (вода); `change_outlet` создаёт `bas/outlet_no_water`; `made_electrotrap` создаёт `bas/water` |
| `0x454600` | laundry | ironing, alarm, dirtycarpet | реакции на `ironing`, `alarm`, `dirtycarpet` |
| `0x454a90` | laundry aux | alarm, dirtycarpet | `alarm`, `dirtycarpet` |
| `0x459370` | tutorial HAL | target, take, marbles, anc, hide | сверяет слово с номером шага `this+0x10`; при совпадении — следующий шаг `0x45a380` |
| `0x459eb0` | tutorial | alarm, start, marbles | `alarm`, `start`, `marbles` |
| `0x45a3d0` | tutorial HAL | take, marker, anc, marbles | как `0x459370`, шаги 4–10 |
| `0x45ae00` | tutorial neighbor | start, mum_smeared, marbles | `start`, `mum_smeared`, `marbles` |
| `0x45bdd0` | tutorial_1 | wakeup, whistle | `wakeup`, `whistle` |
| `0x45be80` | tutorial_1 | pause, wakeup, whistle, resume | `pause`/`resume` ставят флаг `this+0xc`; пока он 1, `wakeup`/`whistle` игнорируются |
| `0x462ea0` | fitness | skate, alarm | `skate`, `alarm` |
| `0x468650` | hunter | alarm, wakeup | `alarm`, `wakeup` |
| `0x4688e0` | hunter | alarm, wakeup | `alarm`, `wakeup` |
| `0x47b930` | neighbor | electrotrap, marbles | `electrotrap`, `marbles` |
| `0x47d410` | neighbor | soap_on_floor, toi/groundsoap, stuffed_toilet | `soap_on_floor`, `toi/groundsoap`, `stuffed_toilet` |
| `0x47e120` | neighbor | mum_smeared, dirty_microwave, soap_on_floor, toi/groundsoap, stuffed_toilet | `mum_smeared`, `dirty_microwave`, `soap_on_floor`, `toi/groundsoap`, `stuffed_toilet` |

Колонка «Скрипт» — по соседним функциям и словам; для части строк это предположение.

## 6. Только в коде и только в данных

| Слово | Откуда приходит | Комментарий |
|---|---|---|
| `pause`, `resume` | код `0x468c40` (скрипт с ролью `chili`, объекты `parrot`, `kit/cookiebox_hot`) | В XML нет ни разу; единственный отправитель |
| `wakeup` | код `0x45bfa0`, `0x462d90`, `0x468c40`, `0x47a690` и триггер в `generic/trigger.xml` | Будит соседа, пса или chili |
| `alarm` | триггер `generic` (шум 2, весь дом) и код уровней | Сигнал тревоги |
| `banana_on_floor`, `phone` | только `trigger.xml` (имена есть и в exe) | Отдельного обработчика в списке 16 нет |
| `anger`, `investigate`, `stuck`, `dirty_react`, `trick`, `destroy`, `eshock` | только `level_peep` | **Нет в exe** — вероятно, твоя правка `level_peep`. В таблицы выше не включено |
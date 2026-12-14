# Распорядок из Re:Neighbour (routine.nsc)

Мод читает файлы `routine.nsc`, которые создаёт Re:Neighbour. Язык похож на Python: шаги `step N:`,
`think(...)`, `do(...)`, `next_step(...)`. Файл не нужно переводить в JSON: он компилируется в те же
движковые задания, что и JSON/XML, поэтому очерёдность, возвраты после прерываний, поведения PetAlarm
и neighbor2 работают так же.

## Где лежит файл и что выбирается

Файл ищется внутри `data\modloader.bnd` (или в обычных папках, если вы так настроили мод), по порядку:

1. `<уровень>/neighbor_path.json`, если вы его **правили** (изменённый файл всегда главный; XML больше не читается);
2. `<уровень>/routine.nsc`;
3. `ReNeighbour/<уровень>/routine.nsc` (файл Re:Neighbour);
   оба варианта (2 и 3) ищутся сначала как обычные папки рядом с `modloader.bnd` (например
   `data\ReNeighbour\level_peep\routine.nsc` и `data\level_peep\routine.nsc`), потом внутри самого архива;
4. иначе мод создаёт свой `neighbor_path.json` по умолчанию.

Пока `routine.nsc` используется, `neighbor_path.json` не создаётся. Чтобы вернуть собственный распорядок
мода, удалите `routine.nsc` (или `ReNeighbour/<уровень>`) либо положите свой изменённый
`neighbor_path.json`. Неизменённый сгенерированный JSON `routine.nsc` не перекрывает.

Правки подхватываются при каждом запуске уровня. Если в файле ошибка, в `lastet.log` будет строка вида
`REFUSED: routine.nsc line 12: ...`, а уровень идёт по родному коду игры. Файл при этом не трогается.

Оба соседа идут по одному и тому же распорядку (так же устроен код уровня в игре).

## Что поддерживается

| Конструкция | Как работает |
|---|---|
| `step 0, 1:` | по одному блоку-метке на каждый номер, тело копируется |
| `every_step:` | выполняется перед каждым шагом |
| `think("x")` | пузырь мысли (шаг `activity`) |
| `do(задание)` | задание ставится в очередь и стартует **после** блока, как в оригинале |
| `next_step(n, back=, resume=)` | переход на шаг n; `back` и `resume` как `checkpoint`/`resume` у `go` |
| `step = n`, `back_step = ...` | то же напрямую; `step = переменная` идёт через числовую метку |
| `if / elif / else`, `match / case` | условия, `and`, `or`, `not`, `== != < <= > >=` |
| `var x = field(0x14)` | переменная уровня |
| `x = число`, `x = y`, `x = x + 1`, `x = first_existing(a, b)`, `x = item_count(me, "key")` | присваивание |
| `exists(o)`, `object_is(норма, вариант)`, `is_near(o)`, `item_count(...)`, `at_step_start(x)` | проверки |
| `act`, `walk_to`, `step_to`, `walk_to_room`, `walk_to_object`, `sit_in`, `get_up`, `trick`, `trick_scene`, `prank_begins`, `sequence`, `repair`, `replace_object`, `remove_object`, `add_object`, `set_object_anim`, `put_item`, `take_item`, `think_now`, `walk_style` | задания |
| `send_signal`, `give_item`, `switch_object`, `set_anim`, `end_episode`, `walk_style` | немедленные действия |

Порядок внутри блока сохранён: правки переменных и проверки выполняются сразу, задания из `do(...)`
идут после них, затем переход. Для этого компилятор проходит каждый путь условий отдельно (повторяя хвост
блока). Слишком ветвистый блок мод отклонит с понятной ошибкой: разбейте его на шаги.

Соответствие имён: `trick(shout_dir=, flags=)` это `react anger/mode`; `act(interruptible=True)` включает
`option`; `sequence(interruptible=True)` из простых заданий превращается в одну прерываемую native-последовательность;
`repair(x)` пробует действия `repair` и `clean`, затем возвращает обычный объект (пары берутся из встроенных
таблиц игры, при необходимости укажите `to="..."`); `walk_style`: walk, sneak=1, run, run_to_toilet=sick,
bowling=4, skate=5, pie=6.

## Что не переносится

* **Реакция на шум животных** (`animal_noise`, шаги `animal_noise_step`..+2 с `noise_room`,
  `shout_at_animal`): эти шаги пропускаются. Тревоги животных обрабатывают SecondNeighbor и PetAlarm.
  Если в файле нет шагов 20/21, сосед не реагирует на тревогу, как при `animal_noise = False`.
* `music(...)`, `look_at(...)`: игнорируются, в логе об этом есть строка.
* `other_steps:`: игнорируется (мод компилирует только перечисленные шаги).
* `check_episode_end()`, `do(actor=...)`, `playing`, `trick_done`, `room_of`, `sitting_in`, `animation_of`,
  `is_busy`, `object_flags`, `choose`, `same_text`, `in_mood_animation`, арифметика сложнее `x ± число`:
  ошибка с номером строки.
* «Для знатоков» (`call_engine`, `read`, `poke`, `engine_job`, ...): мод не вызывает код игры по адресам.
  Адреса к тому же разные в сборках 78 и 84.
* Смещения у `var ... = field(0x..)` не используются: переменные живут внутри мода, обнуляются в начале
  уровня и не пишутся в сохранение. Номер шага (`step`) сохраняется игрой как раньше.

## Короткие имена в нашем JSON

Идеи оттуда перенесены и в JSON (старые файлы работают как раньше).

* Шаги `do` с именами Re:Neighbour: `act` (поля `object`, `anim`, `interruptible`), `walk_to`, `step_to`,
  `walk_to_room`, `sit_in` (`trick_variant`), `get_up`, `trick` (`shout_dir`, `flags`), `prank_begins`, `think`,
  `walk_style` (`style`: walk, sneak, run, run_to_toilet, bowling, skate, pie), `replace_object`,
  `remove_object`, `add_object`, `set_object_anim` (`anim`). Короткое имя и длинное нельзя задавать вместе.
* Условия: `{"exists": "obj"}`, `{"object_is": "норма", "alternative": "вариант"}`, `{"near": "obj"}`,
  `{"not": условие}`, `{"all": [условия]}`, `{"any": [условия]}`.
* `{"match": "переменная", "cases": [{"when": [1, 2], "steps": [...]}], "else": [...]}`.
* У актёра поле `"before": [шаги]` выполняется в начале каждого пути (как `every_step`).

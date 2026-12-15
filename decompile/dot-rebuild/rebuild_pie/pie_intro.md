# Pie: вход Вуди из FRO в ANC

`ClassicWoodyIntro::bind(archive, "level_pie")` читает пять XML из
`gamedata.bnd`: `level_pie/{level,objects,anims}.xml` и
`generic/{objects,anims}.xml`. Наличие интро не даёт прав на открытие
эпизода в кампании. Монтирование графики, звука, управление и итог
уровня проверяются отдельно.

- В Build 84 `0x43a0f3–0x43a207` сравнивает имя с `tutorial_1`: только
  там цель — `kit`, иначе — `anc`. У Pie имя каталога `level_pie`, имя
  разметки `level01`: ни одно не совпадает. Исключение `tutorial_3` для
  сигнала актёра здесь тоже неприменимо.
- `level_pie/level.xml:8–15,38`: Вуди находится в FRO (380,218), слой 4,
  начальная поза `ms2`. Единственное ребро в ANC имеет стоимость 1000.
  В `level_pie/objects.xml:332–352` точка входа для `woody` равна
  (−344,−202) + (400,420) = (56,218), выхода `woody_out` —
  (288,0) + (552,420) = (840,420). Это движение по ребру, а не клик
  по двери с действием `end`.
- `generic/objects.xml:44,59`: шаг `mg3` равен 17; поправка 12 из
  `ms3` не применяется из `ms2`. За 20 шагов Вуди проходит 324 единицы.
  Действия `fro/anc:enter` и `anc/fro:leave` явно задают 18 и 23;
  `0x4772f0` ждёт максимум, а `0x47e500` проверяет счётчик *до*
  уменьшения. Только `start` использует авторасчёт: 9 кадров
  `generic/anims.xml:2380–2390` минус один (Loader.dll `0x1000a9ea`).
- Непрерывные обновления Вуди: 3–22 ходьба; 22–45 без комнаты,
  обе двери заняты; 46 ANC/`ms3`; 47 `start`; 56 контекст `normal`,
  поза ещё `start`. Тест проверяет каждое обновление, порядок всех
  девяти смен анимаций, задержку на два такта при конкуренции за дверь,
  отказ при неизвестном выходе и условную отправку события SFX 5.
  Событие не доказывает воспроизведение звука.

Из корня исходников (оригинальные EXE/DLL читаются только статически):

```sh
python3 -B rebuild_pie/pie_intro_verify.py "$BUILD/game.exe"
python3 -B rebuild_start/verify_classic_woody_intro.py "$BUILD/game.exe" "$BUILD/Loader.dll"
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
  rebuild_start/classic_woody_intro.cpp rebuild_pie/pie_intro_test.cpp \
  rebuild_motion/interaction_reach.cpp rebuild_motion/actor_motion.cpp \
  rebuild_loader/level_config.cpp rebuild_assetmap/asset_map.cpp \
  rebuild_core/room_routing.cpp rebuild_bnd/bnd.cpp -lz -o pie_intro_test
./pie_intro_test "$BUILD/data/gamedata.bnd"
```

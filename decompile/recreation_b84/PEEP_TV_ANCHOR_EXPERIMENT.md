# Peep: проверка координат антенны, без смены контрольного времени

**Статический вывод.** Прямой клик без предмета создаёт CombineMsg с
Point (0,0), который доходит до устанавливаемого объекта
[через CombineJob](SINGLEUSE_B84.md). 0x4b0e90 связывает 0x51a960 с
`lir/twistedantenna` (0x4e5078); 0x47115a → 0x471171 заказывает Approach к
этому **результату**. 0x44a859 → 0x445b4b..61 суммирует его текущую позицию
(+0x28/+0x2c) со смещением из hotspot. По поставленному Peep это (0,0) +
(186,482) = **(186,482)**. Не смешивать с подходом Вуди к исходному ТВ
(522,−65) + (186,484) = **(708,419)**. При ремонте 0x479387 → 0x4793bc
возвращает исходную запись со старым положением.

**Два прогона реконструкции**, одинаковые действия и исходные ресурсы.
Это не запись работы оригинала и не основание молча заменить 1697 в CI.

| Событие | Контроль | Проба | Разница |
|---|---:|---:|---:|
| Начало подхода, позиция (763,420) | 794 | 794 | 0 |
| У антенны: (708,417) → (186,482) | 803 | 838 | +35 |
| 20 очков | 806 | 841 | +35 |
| После реакции и ремонта | 862 | 897 | +35 |
| Следующий контакт с диваном (685,395) | 887 | 1002 | +115 |
| 48 / 67 / 97 очков | 910 / 1230 / 1667 | 1025 / 1345 / 1782 | +115 |
| Победа: 4 разные шутки, 97 | 1697 | 1812 | +115 |

Дополнительные 35 тактов приходятся на путь до антенны и 80 на обратный
путь. Сама реакция с ремонтом до следующего этапа заняла 59 тактов в обоих
прогонах. Точное время оригинала остаётся неподтверждённым.

## Воспроизведение

1. Из каталога декомпиляции запустить `python3 -B tools/verify_singleuse_b84.py GAME_EXE LOADER_DLL`.
   Из каталога реконструкции запустить `python3 -B rebuild_peep_antenna/verify_antenna_static.py GAME_EXE`.
   Проверки читают PE как данные. Для эксперимента скопировать каталог
   реконструкции во временную папку. Все следующие действия только в копии.
2. В `rebuild_host/test_real_peep_win.cpp` в лямбде `tick` заменить один
   вызов `s.advanceScene();` блоком ниже, не меняя ни ввод, ни assert:

```cpp
auto before=s.stockNeighbor();
s.advanceScene();
auto after=s.stockNeighbor();
if(before && after && (before->actor.room!=after->actor.room ||
   before->points!=after->points || before->scriptState!=after->scriptState))
    std::cerr<<s.sceneFrame()<<" step "<<after->scriptState<<" pos "
             <<after->actor.position.x<<","<<after->actor.position.y
             <<" points "<<after->points<<'\n';
```

   После `const auto* report=s.terminalReport();` вывести до проверок:
   `if(report)std::cerr<<report->notice.frame<<" "<<report->notice.quota<<" "<<report->notice.distinctTricks<<'\n';`.
   Запустить `python3 verify_three_stage_runtime.py DATA --episodes peep` (DATA — абсолютный путь к build/data).
3. В той же копии изменить только четыре выражения:
   - `rebuild_host/run_session.cpp`, installNamed: вместо тернарного
     выбора между `current.contact.anchor` и нулём передать `b84::routing::Point{0,0}`.
   - `rebuild_host/peep_scene_records.hpp`, placeVariant: присвоить
     `product->second.point=directClickPoint;` без исключения для антенны.
   - `rebuild_peep_antenna/peep_antenna.cpp`, canonical: проверять
     `target->point == Point{0,0}`. Не менять проверку исходного ТВ при загрузке.
   - `rebuild_peep_antenna/peep_antenna.hpp`: только `neighbor_contact{186,482}`,
     не менять `object_anchor` или `woody_contact`.
4. Повторить запуск. Проверка победы проходит, печатается `1812 97 4`,
   **затем ожидаемо срабатывает прежний assert на 1697**. Это эксперимент,
   не зелёная сборка. Перед переносом отдельно сверить положение при
   установке, подход и обратный маршрут с трассой оригинала.

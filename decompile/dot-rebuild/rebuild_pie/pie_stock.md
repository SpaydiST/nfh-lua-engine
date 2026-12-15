# Pie: контейнеры и условия комбинаций

`PieStock::bind` читает пять XML из `level_pie/` и два из `generic/`.
Это проверка структуры записей и связей между ними, а не имени, размера
или хеша архива. Каталог кампании, графика и звук не участвуют.

| Контейнер | Запас по 1 ед. | Задержка take | level_pie/objects.xml |
|---|---|---:|---|
| anc/ark | marker, superglue | 18 | 76–77 |
| kit/fridge | egg | 18 | 133 |
| toi/firstaid | hairrestorer, shavingfoam | 14 | 282–283 |
| toi/paperbracket | toiletpaper | 18 | 298 |
| toi/soapbracket | soap | 18 | 312 |

Реальное открытие и перенос запаса выполняют общие [Binding, Ledger и
UseJob](../rebuild_loader/CLASSIC_CONTAINER_B84.md). После опустошения
повторное открытие ведёт к surprise, а не к ещё одной выдаче. Первый
`open` нулевой длительности всё равно выполняется как отдельное задание.

В `level_pie/combine.xml` строки 3–41 содержат восемь удачных сочетаний.
Проверяются оба операнда, их порядок и флаги удаления. Шесть комбинаций
с объектами привязаны к реальным точкам Woody, действиям, результатам и
`tricks.xml`. Для `kit/microwave` + `egg` время 24, **не 23 как в Mail**:
`anims.xml:134` содержит 25 кадров cook; для oneshot Loader вычитает
единицу. Строки 23 и 33 описывают два применения одного куска мыла:
комната остаётся, предмет расходуется. Строки 43–51, `anc` и `lir`,
это `wrong_soap`: оба операнда сохраняются. Установка мыла на полу
не получает синтетическое время действия Woody.

Таблица не выполняет подмену объектов, не начисляет очки и не вводит
новые условия прохождения. `quota` хранит только `quota1` из записи трюка.

## Проверка с оригинальным gamedata.bnd

Из корня исходников (оригинальные EXE/DLL не запускаются):

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -fsanitize=undefined \
  rebuild_loader/classic_container.cpp rebuild_loader/level_config.cpp \
  rebuild_assetmap/asset_map.cpp rebuild_motion/interaction_reach.cpp \
  rebuild_bnd/bnd.cpp rebuild_pie/pie_stock.cpp rebuild_pie/test_pie_stock.cpp \
  -lz -o /tmp/test_pie_stock
/tmp/test_pie_stock "$BUILD/data/gamedata.bnd"
python3 -B rebuild_pie/test_pie_stock_variants.py /tmp/test_pie_stock "$BUILD/data/gamedata.bnd"
```

Первая проверка проводит десять открытий с контролем очереди и остатков.
Вторая проверяет перепаковку XML без остальных файлов, а затем 13 ошибок
в записях. Тестовые архивы временные и не меняют исходный файл.

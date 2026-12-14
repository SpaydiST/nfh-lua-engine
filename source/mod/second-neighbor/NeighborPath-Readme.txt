Ресурсы уровней находятся внутри ZIP-архива data/modloader.bnd. Путь с modloader.bnd/ обозначает запись внутри архива. Перед редактированием закрой игру. Настройки INI, журнал, кэш и бэкапы находятся в Документы/<appdata path>/<appdata folder>/modloader; оба имени читаются из data/game.xml. Подробная схема: ModStorage-Readme.md.

Редактируемый JSON-распорядок соседа — 11 октября 2026

Файл внутри архива: Папка игры\data\modloader.bnd/имя_уровня/neighbor_path.json.
Инструкция с примерами: NeighborPath-Tutorial.md.
Собственные kill-действия поимки neighbor2 описаны в разделе
«Свои действия поимки Вуди: kill1, kill4 и другие» того же руководства.
Именованные занятия, actions, вложенные if/then/else и next.
Все 16 штатных уровней, отдельные neighbor / neighbor2, без native.
Генерируемый neighbor2 проходит самостоятельные занятия в обратном порядке.
Связанные действия с переносом вещей сохраняют рабочую последовательность.
В tutorial_2/tutorial_3 у него обратный порядок sign2 → sign1.
Существующий JSON не перезаписывается при загрузке. Для новой генерации
сохраните его под именем neighbor_path.saved.json и заново откройте уровень.
Готовые файлы: level-templates/имя_уровня/neighbor_path.json.
Правки применяются после нового запуска уровня.
Распорядок читается только из JSON (и routine.nsc). Старый neighbor_path.xml
больше не читается и не изменяется; в lastet.log будет подсказка перенести его в JSON.
Проверка: NeighborPath-Verification.txt.
Распорядок из Re:Neighbour: файл routine.nsc читается как есть: папки рядом с data\modloader.bnd (data\ReNeighbour\имя_уровня\routine.nsc, data\имя_уровня\routine.nsc), затем те же пути внутри modloader.bnd, если вы не правили свой JSON.
Что поддерживается и что нет: NeighborPath-Nsc.md. Тесты: test_nsc.cpp, test_native.cpp.

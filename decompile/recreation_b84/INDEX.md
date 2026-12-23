# Neighbours from Hell, Build 84: исходники по модулям

| Папка | Файл | Что внутри | Функций | Адреса |
|---|---|---|---|---|
| app | `App_menu_userdata.cpp` | Приложение: главное меню, файл userdata.ngh, строки интерфейса | 87 | 0x401010–0x403fa0 |
| app | `App_input_commands.cpp` | Ввод, курсоры, камера, обработка команд игры (shortcuts) | 71 | 0x404000–0x408c50 |
| app | `App_options_loading.cpp` | Загрузка strings.xml/briefing, GameOptions, экран загрузки | 68 | 0x409110–0x40bf60 |
| app | `App_progress.cpp` | Прогресс игрока: состояния уровней (locked/playable/finished), награды | 27 | 0x40c080–0x40dff3 |
| app | `App_main_loop_window.cpp` | Главный цикл, скорости, титры, окно, shortcuts (unlockall, screenshot) | 149 | 0x40e0a3–0x412f00 |
| base | `Base_errors_strings.cpp` | Сообщения об ошибках, wstring, контейнеры | 124 | 0x413070–0x416f40 |
| base | `Base_xml_writer.cpp` | XML Writer (лог игры) | 49 | 0x4170b0–0x418f60 |
| video | `Video_ddraw_crash.cpp` | DirectDraw, форматы поверхностей, отчёт о падении, информация о системе | 101 | 0x419490–0x41cfe0 |
| base | `Base_zlib_inflate.cpp` | zlib: распаковка | 68 | 0x41d0e0–0x41ffa0 |
| base | `Base_xml_parser_log.cpp` | XML-разбор, Call.log | 59 | 0x420030–0x422fb0 |
| video | `Video_DirectDraw1Context.cpp` | DirectDraw1Context: present*, paint server | 116 | 0x423080–0x429c10 |
| base | `Base_zlib_xml_containers.cpp` | zlib, кодировки XML, контейнеры, изображения | 236 | 0x42a770–0x435fd0 |
| level | `Level_data_loading.cpp` | Загрузка tricks.xml, level.xml, объектов и общие сообщения World | 78 | 0x436020–0x439fe0 |
| level | `Level_factory_start.cpp` | LevelFactory::createLevel, начало и конец уровня, джинглы | 23 | 0x43ab40–0x43bfd0 |
| level | `Level_messages_GameLogicLog.cpp` | Сообщения GameLogicLog (*Msg -> XML) | 52 | 0x43c040–0x43e4c0 |
| level | `Level_core_neighbor_ai.cpp` | Ядро Level: действия, трюки, ИИ соседа, задачи | 394 | 0x43e520–0x4509e0 |
| levels | `Level_DIY.cpp` | Скрипты уровня; создатели: DIY, DIY aux | 15 | 0x450b40–0x454460 |
| levels | `Level_Laundry.cpp` | Скрипты уровня; создатели: laundry, laundry aux | 12 | 0x454520–0x456f30 |
| levels | `Level_Art.cpp` | Скрипты уровня; создатели: art, art aux | 12 | 0x456fd0–0x459060 |
| levels | `Level_Tutorial3.cpp` | Скрипты уровня; создатели: tut3 HAL, tut3 neighbor | 17 | 0x459120–0x45a2e0 |
| levels | `Level_Tutorial2.cpp` | Скрипты уровня; создатели: tut2 HAL, tut2 neighbor | 10 | 0x45a380–0x45b3c0 |
| levels | `Level_Tutorial1.cpp` | Скрипты уровня; создатели: tut1 HAL | 6 | 0x45b460–0x45bbb0 |
| levels | `Level_Suntan.cpp` | Скрипты уровня; создатели: suntan (+ соседние скрипты tutorial_1) | 17 | 0x45bc50–0x45e5a0 |
| levels | `Level_Mail.cpp` | Скрипты уровня; создатели: mail | 5 | 0x45e640–0x45f5d0 |
| levels | `Level_Barbecue.cpp` | Скрипты уровня; создатели: barbecue | 8 | 0x45f670–0x461700 |
| levels | `Level_Pie.cpp` | Скрипты уровня; создатели: pie | 5 | 0x4617a0–0x462bb0 |
| levels | `Level_Fitness.cpp` | Скрипты уровня; создатели: fitness | 8 | 0x462c50–0x4651f0 |
| levels | `Level_Hunter.cpp` | Скрипты уровня; создатели: hunter | 8 | 0x465290–0x4684c0 |
| levels | `Level_Pig.cpp` | Скрипты уровня; создатели: pig | 13 | 0x468580–0x46b6e0 |
| levels | `Level_Bath.cpp` | Скрипты уровня; создатели: bath | 10 | 0x46b7a0–0x46c490 |
| levels | `Level_Piano.cpp` | Скрипты уровня; создатели: piano | 8 | 0x46c530–0x46f100 |
| levels | `Level_Sofa.cpp` | Скрипты уровня; создатели: sofa | 8 | 0x46f1a0–0x470600 |
| levels | `Level_Peep.cpp` | Скрипты уровня; создатели: peep | 24 | 0x4706a0–0x471fee |
| level | `Level_api_jobs.cpp` | API уровней: задания, перемещение, объекты, звук | 222 | 0x472010–0x47ee40 |
| level | `Level_helpers.cpp` | Вспомогательные: умные указатели, строки | 80 | 0x47f1f0–0x480f40 |
| crt | `CRT_msvc_runtime.cpp` | Runtime MSVC (start-up, malloc, printf, float) | 209 | 0x481280–0x48888e |
| crt | `SEH_unwind_funclets.cpp` | Заглушки очистки при исключениях (сгенерированы компилятором MSVC; вызывают деструкторы локальных объектов) | 4723 | 0x488888–0x4973f6 |

Первоначальный машинный экспорт: 7118 функций. Пропущенные точки
входа EXE дополнены вручную (см. [manual_entrypoints.csv](manual_entrypoints.csv)).
Адреса DLL и разобранная цепочка World → GFX → SFX описаны отдельно:
[WORLD_MUSIC_B84.md](WORLD_MUSIC_B84.md).
Отдельные проверки подсистем: [такт мира и отрисовка](RENDER_CADENCE_B84.md),
[фокус и ручная прокрутка камеры](CAMERA_RELEASE_B84.md),
[заставка эпизода](EPISODE_INTRO_B84.md), [поимка](CAUGHT_B84.md),
[случайные числа, сообщения и слоты задач](DISPATCH_B84.md) и
[текстовый блок, окно подтверждения, рекорд](TEXT_BLOCK_B84.md).
Сводные границы для последующего переноса: [ENGINE_SEQUENCE_ACCEPTANCE_B84.md](ENGINE_SEQUENCE_ACCEPTANCE_B84.md).

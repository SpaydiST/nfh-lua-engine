# NFHLUATEST — Lua-движок для «Как достать соседа» (Build 84)

Готовая сборка игры с Lua-движком (`ScriptEnginemod.dll`), показательный мод `nfh_luashowcase`, исходники всех DLL-модов и декомпиляция игры. English: `README.md`.

## Что где лежит

| Папка | Что внутри |
|---|---|
| `build/` | **Готовая игра:** `bin84/` (game.exe Build 84 + все моды-DLL) и `data/` (архивы игры + `modloader.bnd` со скриптами показа). Обычной папки `bin` нет. `Start84.cmd` запускает игру и сохраняет прошлый журнал. |
| `source/mod/` | **Исходники DLL.** `script-engine/` — Lua-движок (меню, актёры, объекты, звук, камера...). `second-neighbor/` — C++ часть про актёров/соседей/пути (`ScriptActors.h`, `NeighborPath*.h`, `SecondNeighbor.cpp`). Остальное: `layers99`, `window-alpha`, `offset-fix`, `pet-alarm`, `custom-loading`, `cutscenes`, `vendor/lua` (Lua 5.4.7). |
| `source/mod/script-engine/examples/showcase/` | **Исходник показа** (Lua-скрипты уровней, меню, картинки). Собирается скриптом `build_showcase.py`. |
| `decompile/` | **Декомпиляция игры** (см. ниже). |

## Запуск

1. Скопируй `build/` куда угодно (путь без спецсимволов), например `C:\Games\NFHLUA\`.
2. Запусти `build\bin84\game.exe` (или `Start84.cmd`). Журнал: `Документы\JoWooD\NFH1\modloader\lastet.log`.
3. Нужна только Build 84. Файлы движка — в `bin84`: `ModLoader.dll` грузит `*mod.dll`.

## Как менять Lua (без сборки DLL)

Подробное руководство с примерами всего API: `LUA-SCRIPTING.ru.md` (русский), `LUA-SCRIPTING.md` (English).


Скрипты живут в `source/mod/script-engine/examples/showcase/scripts/` (общие — `init.lua`, уровни — `levels/level_<имя>.lua`). После правки:

```
cd source\mod\script-engine\examples
python build_showcase.py <папка игры, где лежат bin84 и data>
```

Закрой игру перед запуском. Скрипт кладёт Lua/диалоги в `data\modloader.bnd`, картинки — в `data\gfxdata.bnd`. В игре **Ctrl+F5** перечитывает скрипты. Подробно: `source/mod/script-engine/GUIDE.md` (рецепты), `README.md`/`README.ru.md` (справочник API), `REFERENCE.ru.md`.

Главное в API: `run(function() ... wait(ticks) ... end)` (тик ≈ 83 мс), `on("событие", fn)`, `actor.*` (`walk`, `go`, `use`, `through` — через дверь, `puppet`, `play`...), `object.*`, `camera.*`, `score.*`, `game.win/lose`. Движение через дверь: `actor.through("neighbor", "lir/kit")` (один `leave` на парной двери; не шли `enter` сам — анимация удвоится).

## Как пересобрать DLL

Нужны Visual Studio (MSVC, x86) и Python 3. В `build.cmd` прописан путь `C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat` — поправь под свою установку.

```
cd source\mod\script-engine
build.cmd            :: Lua-движок -> ScriptEnginemod.dll (Lua-часть вшита в DLL: ScriptPrelude.h)
build.cmd test       :: тесты (test_core, test_host, test_menu)

```

`second-neighbor/` собирается в ту же DLL (`ScriptEngine.cpp` подключает `SecondNeighbor.cpp`), отдельной сборки нет.
Готовую DLL положи в `bin84` игры (при запущенной игре файл занят — закрой её).
Где что в движке: `ScriptEngine.cpp` (вход, команды), `ScriptCore.h` (Lua-хост), `ScriptPrelude.h` (Lua-обёртки API, вшиты в DLL), `MenuHost.h`/`MenuXml.h` (меню), `ScriptActionDefs.h`, `ScriptBuiltin.h` (генерируется `gen_builtin.py`), `Console.h`, `Cutscene*.h`. Актёры и пути: `source/mod/second-neighbor/ScriptActors.h` (команды `actor_*`), `NeighborPath*.h` (расписание соседа).

## Декомпиляция (`decompile/`)

- `recreation_b84/` — читаемый C++-вывод декомпилятора по модулям (не собирается). Начни с `README.md` и `INDEX.md`; имена функций — `names.csv`.
- `ghidra-project/StopWoody.rep` + `StopWoody.gpr` — проект Ghidra 12.x с game.exe Build 84 (открыть: Ghidra → File → Open Project). Сам Ghidra сюда не входит.
- `ghidra-scripts/` — Java-скрипты Ghidra (экспорт функций, vtables, расписаний).
- `behavior-catalog/`, `NFH_behaviors_triggers.md`, `Game-guide.html` — каталог поведений/триггеров и памятка по игре.
- `script-engine-notes/` — заметки по реверсу: `render-re.md` (отрисовка), `gui-re.md`, `ingame-gui-re.md` (меню и HUD), `bubble-re.md`, `capture-re.md`, `save-re.md`, `score-endconditions.md`, и `ghidra-gfx84/` (декомпиляция GFXEngine.dll).
- `port84-tools/` — Python-скрипты сопоставления функций между сборками.

Адреса в коде (`0x46c9c0`, `0x434cc0`...) — адреса `game.exe` Build 84; смотри их в проекте Ghidra.

## Известное

- Показ `nfh_luashowcase`: уровни L1 (подглядывание), L2 (почта), L3 (диван) ещё полируются; этапы 4–5 плана не закончены.
- Игровые данные (`data/`) — оригинальные ресурсы игры, права на них у правообладателей.

## Антивирус / 0xc0000043

DLL модов не подписаны и вмешиваются в игру, поэтому антивирус может проверять или блокировать их (ошибка `0xc0000043` = файл занят). Распакуй архив целиком в обычную папку (не OneDrive), запусти `build\Fix-Antivirus.cmd` от администратора (снимает блокировку и добавляет папку в исключения Defender) или добавь исключение вручную. Закрой запущенный `game.exe`. Для других антивирусов добавь папку в исключения сам.

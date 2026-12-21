# Реконструкция движка NFH Build 84

Это контрольный снимок, не полный декомпил и не официальный релиз. Здесь
собираемый C++-движок и тесты. Обновлённая статическая разметка и псевдокод
находятся отдельно, в [recreation_b84](../recreation_b84/REVIEW_B84.md).

Подтверждены 32 переносимых автоматических прогона, включая Peep, Mail и Sofa,
меню, камеру, сохранения и переупакованные ресурсы. Pie остаётся диагностикой.
Движок скомпилирован под Windows x86; запуск GUI и физическое воспроизведение
звука на Windows ещё не проверены. Остальные уровни и полное совпадение
с оригинальным движком не заявлены.

## Как устроен движок

[Руководство по переносу на Rust или JavaScript](PORTING.ru.md): поток данных,
игровые тики, границы платформенного слоя и сценарии проверки совместимости.

[План достижения совпадения с Build 84](PARITY_PLAN.ru.md) фиксирует объём,
критерии проверки и порог выпуска. Он не означает, что весь движок уже готов.

## Сборка и проверка

Из этого каталога:

```sh
python3 rebuild_host/build_dev_host.py --cxx /path/to/i686-w64-mingw32-clang++ --zlib /path/to/zlib --out /path/to/NFH84-Rebuilt.exe
python3 verify_three_stage_runtime.py /path/to/build/data --episodes engine_ui engine_time_limit engine_camera engine_focus engine_audio engine_music engine_event_bridge engine_lifecycle peep mail sofa
```

Первая команда требует LLVM-MinGW i686 и zlib, собранную для Win32 x86,
с заголовками и `libz.a` в указанном каталоге. Вторая требует Linux,
Python 3, g++ и заголовки zlib. Ресурсы и оригинальные бинарники сюда не входят.
Используйте свою папку `build/data` от совместимой сборки. Для Windows см.
[контрольный запуск](Windows_Check.ru.md).

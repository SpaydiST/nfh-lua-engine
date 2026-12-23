# Реконструкция движка NFH Build 84

Это контрольный снимок, не полный декомпил и не официальный релиз. Здесь
собираемый C++-движок и тесты. Обновлённая статическая разметка и псевдокод
находятся отдельно, в [recreation_b84](../recreation_b84/REVIEW_B84.md).

Подтверждены 57 автоматических прогонов сборкой MSVC x86, включая полные
победы Peep, Mail и Sofa, меню, камеру, сохранения и переупакованные ресурсы.
Остальные одиннадцать классических уровней играются на маршрутах из мода: см.
[маршруты](rebuild_modpath/README.ru.md). На настоящей Windows проверены окно и меню,
шрифты, перезапуск, потеря фокуса, рекорд, громкость и пауза звука.
Полное совпадение с оригинальным движком не заявлено, а время на этих
одиннадцати уровнях с оригиналом не сверялось.

## Как устроен движок

[Руководство по переносу на Rust или JavaScript](PORTING.ru.md): поток данных,
игровые тики, границы платформенного слоя и сценарии проверки совместимости.

[План достижения совпадения с Build 84](PARITY_PLAN.ru.md) фиксирует объём,
критерии проверки и порог выпуска. Он не означает, что весь движок уже готов.

[Маршруты из вашего modloader.bnd](rebuild_modpath/README.ru.md): второй сосед в
Job Effect и сосед в остальных одиннадцати уровнях ходят по `neighbor_path.json`.
Там же описано, как получить данные с четырнадцатью уровнями. Сценарии Lua пока не выполняются.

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

На самой Windows хватает Visual Studio Build Tools (x86) и Python 3:

```powershell
python build_msvc.py --out C:/tmp/nfh --data C:/Games/build/data --tests all
python verify_windows_gui.py C:/tmp/nfh/NFH84-Rebuilt.exe C:/Games/build/data C:/tmp/nfh/gui --won C:/tmp/nfh/run_mail/mail-win-profile
python verify_profile_import.py C:/tmp/nfh/NFH84-ImportProfile.exe C:/Games/build/data C:/copy/userdata.ngh
```

Вторая команда открывает окна на отдельном рабочем столе, поэтому не мешает
работать, но звук игры будет слышен.

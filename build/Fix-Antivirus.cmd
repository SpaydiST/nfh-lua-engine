@echo off
rem Run as Administrator (right click -> Run as administrator).
rem Unblocks the files and adds THIS folder to Windows Defender exclusions.
rem Запуск от имени администратора. Снимает блокировку файлов и добавляет эту папку в исключения Defender.
set "D=%~dp0"
powershell -NoProfile -ExecutionPolicy Bypass -Command "Get-ChildItem -LiteralPath '%D%' -Recurse -File | Unblock-File; try { Add-MpPreference -ExclusionPath '%D%' -ErrorAction Stop; Write-Host 'Defender exclusion added / Исключение добавлено:' '%D%' } catch { Write-Host 'Could not add exclusion (run as Administrator, or add it by hand) / Не удалось: запусти от администратора или добавь вручную' }"
pause

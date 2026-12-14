@echo off
rem Starts Build 84 and keeps a copy of the previous session's mod log (it is overwritten at every start).
setlocal
set "LOGDIR=C:\Users\belig\Documents\JoWooD\NFH1\modloader"
set "SAVE=%~dp0saved_logs"
if not exist "%SAVE%" mkdir "%SAVE%"
if exist "%LOGDIR%\lastet.log" (
  for /f %%t in ('powershell -NoProfile -Command "Get-Date -Format yyyyMMdd_HHmmss"') do copy /y "%LOGDIR%\lastet.log" "%SAVE%\lastet_%%t.log" >nul
)
cd /d "%~dp0bin84"
start "" game.exe

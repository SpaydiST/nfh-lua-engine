@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
if not exist "%~dp0..\analysis\runtime-test" mkdir "%~dp0..\analysis\runtime-test"
cd /d "%~dp0..\analysis\runtime-test"
cl /nologo /std:c++17 /W4 /WX /O2 /MT /LD /DWASD_RUNTIME_TEST "%~dp0wasd.cpp" /link /OUT:WoodyWASDmod.dll user32.lib
if errorlevel 1 exit /b 1
exit /b %errorlevel%

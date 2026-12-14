@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cd /d "%~dp0"
cl /nologo /std:c++17 /EHsc /W4 /WX /wd4505 /O2 /MT test_native.cpp /link /BASE:0x10000000 /FIXED /DYNAMICBASE:NO /SAFESEH:NO /OUT:test_native.exe
if errorlevel 1 exit /b 1
test_native.exe "C:\Program Files (x86)\StopWoody\bin\game.exe" %*
exit /b %errorlevel%

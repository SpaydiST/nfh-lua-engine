@echo off
setlocal
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /wd4505 /O2 /MT test_native.cpp /link /OUT:test_native.exe /BASE:0x20000000 /DYNAMICBASE dbghelp.lib
exit /b %errorlevel%

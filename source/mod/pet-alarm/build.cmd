@echo off
setlocal
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /LD PetAlarmFix.cpp /link /DEF:PetAlarmFix.def /OUT:PetAlarmFixmod.dll
exit /b %errorlevel%

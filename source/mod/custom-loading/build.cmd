@echo off
setlocal
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /LD CustomLoading.cpp /link /DEF:CustomLoading.def /OUT:CustomLoadingmod.dll dbghelp.lib
exit /b %errorlevel%

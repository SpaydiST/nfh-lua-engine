@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cd /d "%~dp0"
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /LD WindowAlphaFix.cpp /link /DEF:WindowAlphaFix.def /OUT:WindowAlphaFixmod.dll
exit /b %errorlevel%

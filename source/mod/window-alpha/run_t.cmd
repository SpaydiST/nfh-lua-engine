@echo off
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
cl /nologo /std:c++17 /EHsc /W4 /WX /wd4505 /O2 /MT test_native.cpp /link /BASE:0x10000000 /FIXED /DYNAMICBASE:NO /SAFESEH:NO /OUT:test_native.exe
exit /b %errorlevel%

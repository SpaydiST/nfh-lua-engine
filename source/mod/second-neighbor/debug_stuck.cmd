@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
cd /d "%~dp0"
cl /nologo /std:c++17 /EHsc /W4 /WX /Od /MT test_native.cpp /link /BASE:0x20000000 /DYNAMICBASE /OUT:test_debug.exe

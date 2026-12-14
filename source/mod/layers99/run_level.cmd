@echo off
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_level_layers.cpp LayerConfig.cpp /link /OUT:test_level_layers.exe
exit /b %errorlevel%

@echo off
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_blend_renderer.cpp LayerConfig.cpp /link bcrypt.lib /MAP /OUT:test_blend_renderer.exe
exit /b %errorlevel%

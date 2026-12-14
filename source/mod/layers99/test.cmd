@echo off
setlocal
cd /d "%~dp0"
set "LAYERS_GFX=%~1"
if not defined LAYERS_GFX set "LAYERS_GFX=%~dp0..\..\analysis\game-lab\bin\GFXEngine.dll"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_native.cpp LayerConfig.cpp /link /OUT:test_native.exe
if errorlevel 1 exit /b 1
test_native.exe "%LAYERS_GFX%"
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_blend_math.cpp /link /OUT:test_blend_math.exe
if errorlevel 1 exit /b 1
test_blend_math.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_blend_config.cpp LayerConfig.cpp /link /OUT:test_blend_config.exe
if errorlevel 1 exit /b 1
test_blend_config.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_level_layers.cpp LayerConfig.cpp /link /OUT:test_level_layers.exe
if errorlevel 1 exit /b 1
test_level_layers.exe "%~dp0..\..\analysis\game-lab\bin\Loader.dll"
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_blend_renderer.cpp LayerConfig.cpp /link bcrypt.lib /OUT:test_blend_renderer.exe
if errorlevel 1 exit /b 1
test_blend_renderer.exe "%~dp0..\..\analysis\game-lab\bin\game.exe" "%LAYERS_GFX%"
exit /b %errorlevel%

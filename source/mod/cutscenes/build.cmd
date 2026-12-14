@echo off
setlocal
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT CutscenePlayer.cpp /link /SUBSYSTEM:WINDOWS /MANIFEST:EMBED /MANIFESTINPUT:CutscenePlayer.manifest /OUT:CutscenePlayer.exe d3d11.lib dxgi.lib dxguid.lib mfplat.lib mf.lib mfreadwrite.lib mfuuid.lib ole32.lib oleaut32.lib user32.lib gdi32.lib shell32.lib shlwapi.lib
if errorlevel 1 exit /b 1
python make_resource.py
if errorlevel 1 exit /b 1
rc /nologo /fo PlayerResource.res PlayerResource.rc
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /LD Cutscenes.cpp PlayerResource.res /link /DEF:Cutscenes.def /OUT:Cutscenesmod.dll user32.lib d3d11.lib dxgi.lib dxguid.lib mfplat.lib mf.lib mfuuid.lib ole32.lib oleaut32.lib delayimp.lib /DELAYLOAD:mfplat.dll /DELAYLOAD:d3d11.dll
exit /b %errorlevel%

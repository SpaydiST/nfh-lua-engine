@echo off
setlocal
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_policy.cpp /link /OUT:test_policy.exe shell32.lib
if errorlevel 1 exit /b 1
test_policy.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_range.cpp /link /OUT:test_range.exe ole32.lib
if errorlevel 1 exit /b 1
test_range.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT make_fixture.cpp /link /OUT:make_fixture.exe mfplat.lib mfreadwrite.lib mfuuid.lib ole32.lib
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /wd4505 /O2 /MT test_controller.cpp PlayerResource.res /link /OUT:test_controller.exe user32.lib d3d11.lib dxgi.lib dxguid.lib mfplat.lib mfuuid.lib ole32.lib oleaut32.lib
exit /b %errorlevel%

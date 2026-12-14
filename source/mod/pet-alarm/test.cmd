@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cd /d "%~dp0"
cl /nologo /std:c++17 /utf-8 /EHsc /W4 /WX /wd4505 /O2 /MT test_xml.cpp /Fe:test_xml.exe
if errorlevel 1 exit /b 1
test_xml.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /wd4505 /O2 /MT test_native.cpp /link /BASE:0x65000000 /DYNAMICBASE:NO /SAFESEH:NO /OUT:test_native.exe
if errorlevel 1 exit /b 1
if "%~1"=="" (
  test_native.exe "C:\Program Files (x86)\StopWoody\bin\game.exe" "C:\Users\belig\Documents\JoWooD\bin\game.exe"
) else (
  test_native.exe %*
)
exit /b %errorlevel%

@echo off
setlocal
cd /d "%~dp0"
python generate_json_paths.py --check
if errorlevel 1 exit /b 1
python test_json_generation.py
if errorlevel 1 exit /b 1
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_xml.cpp /Fe:test_xml.exe
if errorlevel 1 exit /b 1
test_xml.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_json_reader.cpp /Fe:test_json_reader.exe
if errorlevel 1 exit /b 1
test_json_reader.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_json_schedule.cpp /Fe:test_json_schedule.exe
if errorlevel 1 exit /b 1
test_json_schedule.exe
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_native.cpp /link /BASE:0x20000000 /DYNAMICBASE /OUT:test_native.exe
exit /b %errorlevel%

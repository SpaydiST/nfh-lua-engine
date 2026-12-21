@echo off
setlocal
cd /d "%~dp0"
if /i "%VSCMD_ARG_TGT_ARCH%"=="x86" goto compiler
set "NFH_VS_INSTALL="
for /f "usebackq delims=" %%I in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "NFH_VS_INSTALL=%%I"
if not defined NFH_VS_INSTALL (
    echo Visual Studio with MSVC x86 tools is required. 1>&2
    exit /b 1
)
call "%NFH_VS_INSTALL%\Common7\Tools\VsDevCmd.bat" -arch=x86 -host_arch=x64 >nul
if errorlevel 1 exit /b 1
:compiler
python gen_builtin.py
if errorlevel 1 exit /b 1
set LUA=..\vendor\lua\lua-5.4.7\src
if exist lua54.lib goto built
if not exist luaobj mkdir luaobj
cl /nologo /c /O2 /MT /W3 /Foluaobj\ %LUA%\lapi.c %LUA%\lcode.c %LUA%\lctype.c %LUA%\ldebug.c %LUA%\ldo.c %LUA%\ldump.c %LUA%\lfunc.c %LUA%\lgc.c %LUA%\llex.c %LUA%\lmem.c %LUA%\lobject.c %LUA%\lopcodes.c %LUA%\lparser.c %LUA%\lstate.c %LUA%\lstring.c %LUA%\ltable.c %LUA%\ltm.c %LUA%\lundump.c %LUA%\lvm.c %LUA%\lzio.c %LUA%\lauxlib.c %LUA%\lbaselib.c %LUA%\lcorolib.c %LUA%\lmathlib.c %LUA%\lstrlib.c %LUA%\ltablib.c %LUA%\lutf8lib.c
if errorlevel 1 exit /b 1
lib /nologo /OUT:lua54.lib luaobj\*.obj
if errorlevel 1 exit /b 1
:built
if not "%1"=="test" goto dll
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /I%LUA% test_core.cpp lua54.lib /Fe:test_core.exe /link /STACK:8388608
set "NFH_RESULT=%errorlevel%"
echo test_core compile exit: %NFH_RESULT%
if not "%NFH_RESULT%"=="0" exit /b %NFH_RESULT%
if not exist ".\test_core.exe" exit /b 2
echo Running test_core.exe
.\test_core.exe
set "NFH_RESULT=%errorlevel%"
echo test_core run exit: %NFH_RESULT%
if not "%NFH_RESULT%"=="0" exit /b %NFH_RESULT%
if not exist testroot\bin mkdir testroot\bin
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /I%LUA% /DSCRIPT_ENGINE_TEST /DMOD_STORAGE_TEST test_host.cpp lua54.lib user32.lib /Fotestroot\ /Fe:testroot\bin\test_host.exe
if %errorlevel% neq 0 exit /b 1
testroot\bin\test_host.exe
if %errorlevel% neq 0 exit /b 1
rem The menu test needs the real Build 84 engine file; set NFH_GFX84 to its path.
if not defined NFH_GFX84 set NFH_GFX84=C:\Users\belig\Documents\NFHTEST\bin84\GFXEngine.dll
if not exist "%NFH_GFX84%" exit /b 0
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /I%LUA% test_menu.cpp lua54.lib user32.lib gdi32.lib dbghelp.lib d3d11.lib dxgi.lib dxguid.lib mfplat.lib mf.lib mfuuid.lib ole32.lib oleaut32.lib delayimp.lib /Fotestroot\ /Fe:testroot\bin\test_menu.exe
if errorlevel 1 exit /b 1
testroot\bin\test_menu.exe "%NFH_GFX84%"
if %errorlevel% neq 0 exit /b 1
exit /b 0
:dll
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /LD /I%LUA% ScriptEngine.cpp lua54.lib user32.lib gdi32.lib dbghelp.lib d3d11.lib dxgi.lib dxguid.lib mfplat.lib mf.lib mfuuid.lib ole32.lib oleaut32.lib delayimp.lib /link /DEF:ScriptEngine.def /OUT:ScriptEnginemod.dll /DELAYLOAD:mfplat.dll /DELAYLOAD:d3d11.dll
exit /b %errorlevel%

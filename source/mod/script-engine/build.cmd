@echo off
setlocal
cd /d "%~dp0"
if not defined VSCMD_VER (
    call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
    if errorlevel 1 exit /b 1
)
if /I not "%VSCMD_ARG_TGT_ARCH%"=="x86" (
    echo Run this build from an x86 Visual Studio developer prompt.
    exit /b 1
)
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
cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT /I%LUA% test_core.cpp lua54.lib /Fe:test_core.exe
if errorlevel 1 exit /b 1
.\test_core.exe
if %errorlevel% neq 0 exit /b 1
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

param([switch]$NoBuild)
Set-Location $PSScriptRoot
python gen84.py | Out-Null
cmd /c "call ""C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat"" >nul 2>&1 && cl /nologo /std:c++17 /EHsc /W4 /WX /O2 /MT test_native84.cpp /link /BASE:0x20000000 /DYNAMICBASE /OUT:test_native84.exe" 2>&1 | Select-String 'error|warning' | Select-Object -First 25
$o=''
foreach($i in 1..12){ $o=& .\test_native84.exe 'C:\Users\belig\Documents\NFHTEST\bin84\game.exe' 'C:\Users\belig\Documents\NFHTEST\bin84\Loader.dll' 2>&1|Out-String; $c=$LASTEXITCODE; if($c -ne 8){break} }
"exit $c"
$o.Substring([Math]::Max(0,$o.Length-1400))

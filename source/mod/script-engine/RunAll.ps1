# One command: build, offline tests, pack the example scripts, in-game smoke on several levels with a video of each run, report.
#   powershell -ExecutionPolicy Bypass -File RunAll.ps1 [-Game C:\Users\belig\Documents\NFHTEST] [-Levels level_peep,level_sofa] [-NoVideo] [-SkipBuild]
# Result: <Game>\reports\<time>\report.txt and one .mp4 per run. Exit code 0 = everything passed.
param(
  [string]$Game = 'C:\Users\belig\Documents\NFHTEST',
  [string[]]$Levels = @('level_peep', 'level_sofa', 'level_mail'),
  [switch]$NoVideo,
  [switch]$SkipBuild
)
$ErrorActionPreference = 'Stop'
$Levels = @($Levels | ForEach-Object { $_ -split ',' })
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$stamp = Get-Date -Format yyyyMMdd_HHmmss
$out = Join-Path $Game "reports\$stamp"
New-Item -ItemType Directory -Force $out | Out-Null
$report = Join-Path $out 'report.txt'
$failed = 0
function Say($t) { Write-Host $t; Add-Content -Path $report -Value $t }
function KillGame { Get-CimInstance Win32_Process -Filter "Name='game.exe'" | ForEach-Object { Invoke-CimMethod -InputObject $_ -MethodName Terminate | Out-Null }; Start-Sleep 2 }
function Run($cmd) { cmd.exe /c "$cmd 2>&1" | Out-String }

# ffmpeg with gdigrab: PATH first, then the copies known on this machine.
$ffmpeg = $null
if (-not $NoVideo) {
  $cand = @((Get-Command ffmpeg -ErrorAction SilentlyContinue | ForEach-Object Source), "$env:LOCALAPPDATA\Medal\ffmpeg7.exe") + @(Get-ChildItem "$env:LOCALAPPDATA\Packages" -Recurse -Filter 'ffmpeg-win*.exe' -ErrorAction SilentlyContinue | ForEach-Object FullName)
  $ffmpeg = $cand | Where-Object { $_ -and (Test-Path $_) } | Select-Object -First 1
  if (-not $ffmpeg) { Say 'video: ffmpeg not found, runs are not recorded' }
}

Push-Location $here
if (-not $SkipBuild) {
  Say '== build'
  $b = Run '.\build.cmd'
  if (-not (Select-String -InputObject $b -Pattern 'error' -Quiet)) { Say 'build: ok' } else { Say 'build: ERRORS'; Say $b; $failed++ }
  Say '== offline tests'
  $t = Run '.\build.cmd test'
  $pass = [regex]::Matches($t, 'PASS (\d+)/(\d+)') | ForEach-Object { $_.Value }
  Say ($pass -join '; ')
  if ($t -match 'FAIL' -or $pass.Count -lt 3) { Say 'tests: FAILED'; $failed++ }
}

KillGame
Say '== pack scripts'
$stage = Join-Path $env:TEMP "nfh_stage_$stamp"
foreach ($d in 'scripts', 'dialogs', 'docs', 'mods') { Copy-Item (Join-Path $here "examples\$d") (Join-Path $stage $d) -Recurse -Force }
$bnd = Join-Path $Game 'data\modloader.bnd'
Say (& python (Join-Path $here 'pack_mod.py') $stage $bnd | Select-Object -Last 1)
Copy-Item (Join-Path $here 'ScriptEnginemod.dll') (Join-Path $Game 'bin84\ScriptEnginemod.dll') -Force
Remove-Item $stage -Recurse -Force

# Scenarios: level, ending. The first level runs every ending, the others the short ones.
$runs = @()
foreach ($lv in $Levels) {
  $ends = if ($lv -eq 'level_peep') { @('duel', 'clone', 'ext', 'sight', 'debug', 'goal', 'lose', 'win') } else { @('win', 'lose') }
  foreach ($e in $ends) { $runs += , @($lv, $e) }
}
foreach ($r in $runs) {
  $lv = $r[0]; $e = $r[1]; $name = "${lv}_$e"
  Say "== smoke $name"
  $vid = Join-Path $out "$name.mp4"
  $txt = Join-Path $out "$name.smoke.txt"
  $sm = Start-Process -FilePath powershell.exe -ArgumentList @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', (Join-Path $Game 'RunSmoke.ps1'), '-Game', $Game, '-Level', $lv, '-End', $e, '-TimeoutSec', '240') -PassThru -WindowStyle Hidden -RedirectStandardOutput $txt
  $rec = $null
  if ($ffmpeg) {
    # the window must exist before gdigrab can attach to it
    for ($k = 0; $k -lt 120 -and -not $sm.HasExited; $k++) {
      if (Get-Process -Name game -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowTitle -like 'Neighbours*' }) { break }
      Start-Sleep -Milliseconds 500
    }
    if (-not $sm.HasExited) {
      $rec = Start-Process -FilePath $ffmpeg -ArgumentList @('-y', '-f', 'gdigrab', '-framerate', '15', '-i', '"title=Neighbours From Hell"', '-c:v', 'libx264', '-preset', 'ultrafast', '-pix_fmt', 'yuv420p', '-movflags', 'frag_keyframe+empty_moov', $vid) -PassThru -WindowStyle Hidden -RedirectStandardError (Join-Path $out "$name.ffmpeg.txt")
    }
  }
  if (-not $sm.WaitForExit(300000)) { Stop-Process -Id $sm.Id -Force }
  KillGame
  if ($rec -and -not $rec.HasExited) { Stop-Process -Id $rec.Id -Force }
  $res = Get-Content $txt -Raw
  Say ($res.TrimEnd())
  if ($res -match 'SMOKE RESULT pass=\d+ fail=0') { Say "RESULT $name : pass" }
  elseif ($res -match 'is it open in the profile') { Say "RESULT $name : SKIPPED (level is not open in the profile)" }
  else { Say "RESULT $name : FAIL"; $failed++ }
  Copy-Item 'C:\Users\belig\Documents\JoWooD\NFH1\modloader\lastet.log' (Join-Path $out "$name.log") -ErrorAction SilentlyContinue
}
Pop-Location
Say "== done: $failed failed. Report: $report"
exit ([int]($failed -gt 0))

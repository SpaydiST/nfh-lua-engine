# Runs the in-game smoke test (scripts/smoke.lua inside data\modloader.bnd) and prints the verdict.
#   powershell -ExecutionPolicy Bypass -File RunSmoke.ps1 [-Game C:\Users\belig\Documents\NFHTEST] [-Level level_peep] [-TimeoutSec 300]
# It refuses to start while game.exe is running. For this one run it adds ["smoke"]=true to the
# profile's store.lua and puts the file back afterwards. Exit code: 0 = every check passed,
# 1 = a check failed, 2 = no verdict (game did not start, crashed or hung).
param(
  [string]$Game = 'C:\Users\belig\Documents\NFHTEST',
  [string]$Level = 'level_peep',
  [int]$TimeoutSec = 300
)
$ErrorActionPreference = 'Stop'
$bin = Join-Path $Game 'bin84'
$exe = Join-Path $bin 'game.exe'
$logDir = 'C:\Users\belig\Documents\JoWooD\NFH1\modloader'
$log = Join-Path $logDir 'lastet.log'
if (-not (Test-Path $exe)) { Write-Host "game.exe not found: $exe"; exit 2 }
if (Get-Process -Name game -ErrorAction SilentlyContinue) { Write-Host 'game.exe is running: close it first.'; exit 2 }

$stores = @(Get-ChildItem (Join-Path $logDir 'scripts') -Directory -ErrorAction SilentlyContinue | ForEach-Object { Join-Path $_.FullName 'store.lua' })
if ($stores.Count -eq 0) { Write-Host 'No profile folder yet: start the game once normally, then run this again.'; exit 2 }
$saved = @{}
foreach ($s in $stores) { $saved[$s] = if (Test-Path $s) { [IO.File]::ReadAllText($s) } else { $null } }
if (Test-Path $log) {
  $keep = Join-Path $Game 'saved_logs'
  New-Item -ItemType Directory -Force $keep | Out-Null
  Copy-Item $log (Join-Path $keep ("lastet_{0}.log" -f (Get-Date -Format yyyyMMdd_HHmmss)))
  Remove-Item $log -Force
}
$verdict = 2
try {
  foreach ($s in $stores) {
    $old = $saved[$s]
    $body = if ($old -and $old.Trim().StartsWith('{')) { $old.Trim().Substring(1) } else { '}' }
    $glue = if ($body.Trim() -eq '}') { '' } else { ',' }
    [IO.File]::WriteAllText($s, '{["smoke"]=true,["smoke_level"]="' + $Level + '"' + $glue + $body)
  }
  $p = Start-Process -FilePath $exe -WorkingDirectory $bin -PassThru
  if (-not $p.WaitForExit($TimeoutSec * 1000)) { Write-Host "No verdict after $TimeoutSec s: stopping the game."; Stop-Process -Id $p.Id -Force }
} finally {
  foreach ($s in $stores) {
    if ($null -eq $saved[$s]) { Remove-Item $s -Force -ErrorAction SilentlyContinue } else { [IO.File]::WriteAllText($s, $saved[$s]) }
  }
}
if (Test-Path $log) {
  $lines = @(Select-String -Path $log -Pattern 'SMOKE ' | ForEach-Object { $_.Line })
  $lines | ForEach-Object { Write-Host $_ }
  $result = $lines | Where-Object { $_ -match 'SMOKE RESULT pass=(\d+) fail=(\d+)' } | Select-Object -Last 1
  if ($result -match 'pass=(\d+) fail=(\d+)') { $verdict = if ([int]$Matches[2] -eq 0) { 0 } else { 1 } }
}
if ($verdict -eq 2) { Write-Host 'SMOKE: no verdict (the game did not reach the end of the scenario). See lastet.log and Crash.log.' }
exit $verdict

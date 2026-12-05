<#
.SYNOPSIS
  ESP32-CAM Smart Obstacle Detection & Capturing Robot - one-stop helper for Windows.

.EXAMPLE
  scripts\robot.bat setup          # install PlatformIO into .pio-venv
  scripts\robot.bat config         # create config\config.h
  scripts\robot.bat build
  scripts\robot.bat flash-cam COM5
  scripts\robot.bat flash-nano COM6
  scripts\robot.bat monitor-cam COM5
  scripts\robot.bat find | telegram-test | telegram-chat | test | doctor | clean
  Add -Yes to skip the safety questions.
#>
param(
  [Parameter(Position = 0)] [string]$Command = 'help',
  [Parameter(Position = 1, ValueFromRemainingArguments = $true)] [string[]]$Rest,
  [switch]$Yes
)
$ErrorActionPreference = 'Stop'
$Root = Split-Path -Parent $PSScriptRoot
Set-Location $Root
$Venv = Join-Path $Root '.pio-venv'
if ($Rest -contains '--yes' -or $Rest -contains '-y') { $Yes = [switch]$true; $Rest = @($Rest | Where-Object { $_ -ne '--yes' -and $_ -ne '-y' }) }

function Say($m)  { Write-Host "==> $m" -ForegroundColor Cyan }
function Ok($m)   { Write-Host " OK  $m" -ForegroundColor Green }
function Warn($m) { Write-Host "WARN $m" -ForegroundColor Yellow }
function Die($m)  { Write-Host "ERROR $m" -ForegroundColor Red; exit 1 }

function Find-Python {
  foreach ($c in @('py -3', 'python', 'python3')) {
    $parts = @($c.Split(' '))
    $exe = $parts[0]
    if (Get-Command $exe -ErrorAction SilentlyContinue) {
      $extra = @(); if ($parts.Count -gt 1) { $extra = @($parts[1..($parts.Count - 1)]) }
      & $exe @extra -c "import sys; sys.exit(0 if sys.version_info >= (3,8) else 1)" 2>$null | Out-Null
      if ($LASTEXITCODE -eq 0) { $found = @($exe) + $extra; return ,$found }
    }
  }
  return $null
}
# Runs a Python script attached to the console (so prompts work) and returns its exit code.
function Run-Py([string[]]$ScriptArgs) {
  $py = Find-Python
  if (-not $py) { Die 'Python 3.8+ is required: https://www.python.org/downloads/ (tick "Add python.exe to PATH")' }
  $exe = $py[0]; $extra = @(); if ($py.Count -gt 1) { $extra = @($py[1..($py.Count - 1)]) }
  $all = @($extra) + @($ScriptArgs)
  $p = Start-Process -FilePath $exe -ArgumentList $all -NoNewWindow -Wait -PassThru
  return [int]$p.ExitCode
}
function Find-Pio {
  $p = Join-Path $Venv 'Scripts\pio.exe'
  if (Test-Path $p) { return $p }
  $g = Get-Command pio -ErrorAction SilentlyContinue
  if ($g) { return $g.Source }
  return $null
}
function Need-Pio { $p = Find-Pio; if (-not $p) { Die 'PlatformIO not installed. Run: scripts\robot.bat setup' }; return $p }
function Confirm($q) {
  if ($Yes) { return $true }
  $a = Read-Host "$q [y/N]"
  return ($a -match '^(y|yes)$')
}
function Sync-Dashboard { [void](Run-Py @('scripts\sync_dashboard.py')) }

switch ($Command) {
  'setup' {
    if (Find-Pio) { Ok "PlatformIO already available: $(Find-Pio)"; break }
    $py = Find-Python
    if (-not $py) { Die 'Python 3.8+ is required: https://www.python.org/downloads/ (tick "Add python.exe to PATH")' }
    Say 'Creating virtualenv in .pio-venv ...'
    $exe = $py[0]; $extra = @(); if ($py.Count -gt 1) { $extra = @($py[1..($py.Count - 1)]) }
    & $exe @extra -m venv $Venv
    if ($LASTEXITCODE -ne 0) { Die 'Could not create virtualenv.' }
    $vpy = Join-Path $Venv 'Scripts\python.exe'
    Say 'Installing PlatformIO (needs internet, ~1-2 minutes) ...'
    & $vpy -m pip install --upgrade pip | Out-Null
    & $vpy -m pip install "platformio>=6.1,<7"
    if ($LASTEXITCODE -ne 0) { Die 'pip install platformio failed.' }
    Ok 'PlatformIO installed. The first build downloads the ESP32 and AVR toolchains (~1 GB, once).'
    Say 'Next step: scripts\robot.bat config'
  }
  'config' {
    $a = @('scripts\make_config.py'); if ($Yes) { $a += '--yes' }; $a += $Rest
    exit (Run-Py $a)
  }
  'build' {
    $pio = Need-Pio
    if (-not (Test-Path 'config\config.h')) { Warn 'config\config.h missing - building with placeholders. Run: scripts\robot.bat config' }
    Sync-Dashboard
    $t = if ($Rest -and $Rest[0]) { $Rest[0] } else { 'all' }
    switch ($t) {
      'cam'  { & $pio run -e esp32cam }
      'nano' { & $pio run -e nanoatmega328 }
      'all'  { & $pio run }
      default { Die 'build target must be cam, nano or all' }
    }
    exit $LASTEXITCODE
  }
  'flash-cam' {
    $pio = Need-Pio
    Write-Host 'Flashing the ESP32-CAM. Dock it on the ESP32-CAM-MB board, connect USB,'
    Write-Host 'and disconnect the robot 12V supply and the 5V buck rail from the ESP32-CAM.'
    if (-not (Confirm 'Power from the robot is disconnected?')) { Die 'Aborted.' }
    Sync-Dashboard
    $a = @('run', '-e', 'esp32cam', '-t', 'upload'); if ($Rest -and $Rest[0]) { $a += @('--upload-port', $Rest[0]) }
    & $pio @a
    if ($LASTEXITCODE -ne 0) { Warn 'If upload hangs at "Connecting...": hold IO0 (BOOT), tap RST, release IO0. Install the CH340 driver if no COM port shows.'; exit 1 }
    Ok 'Done. See the IP with: scripts\robot.bat monitor-cam'
  }
  'flash-nano' {
    $pio = Need-Pio
    Write-Host 'Flashing the Arduino Nano. Unplug the 5V buck wire from the Nano 5V pin'
    Write-Host '(never USB + buck together!) and disconnect the 12V supply.'
    if (-not (Confirm 'Nano is powered ONLY from USB now?')) { Die 'Aborted.' }
    $env = 'nanoatmega328'; $port = $null
    foreach ($r in $Rest) { if ($r -eq '--new-bootloader') { $env = 'nanoatmega328new' } elseif ($r -ne '--old-bootloader') { $port = $r } }
    $a = @('run', '-e', $env, '-t', 'upload'); if ($port) { $a += @('--upload-port', $port) }
    & $pio @a
    if ($LASTEXITCODE -ne 0) { Warn 'Upload failed. Try the other bootloader: add --new-bootloader (or remove it).'; exit 1 }
    Ok 'Nano flashed. Reconnect the buck rail ONLY after unplugging USB.'
  }
  { $_ -in 'monitor-cam', 'monitor-nano', 'monitor' } {
    $pio = Need-Pio
    $a = @('device', 'monitor', '-b', '115200'); if ($Rest -and $Rest[0]) { $a += @('-p', $Rest[0]) }
    & $pio @a
  }
  'find'          { exit (Run-Py (@('scripts\find_robot.py') + $Rest)) }
  'telegram-test' { exit (Run-Py (@('scripts\telegram_check.py') + $Rest)) }
  'telegram-chat' { exit (Run-Py (@('scripts\telegram_check.py', '--find-chat-id') + $Rest)) }
  'test'          { exit (Run-Py @('-B', '-m', 'unittest', 'discover', '-s', 'tests', '-p', 'test_*.py', '-v')) }
  'doctor' {
    Say 'Checking your setup'
    $bad = $false
    if (Find-Python) { Ok 'Python found' } else { Warn 'Python 3.8+ missing'; $bad = $true }
    $p = Find-Pio
    if ($p) { Ok "PlatformIO: $p" } else { Warn 'PlatformIO missing -> scripts\robot.bat setup'; $bad = $true }
    if (Test-Path 'config\config.h') {
      Ok 'config\config.h exists'
      if (Select-String -Path 'config\config.h' -Pattern 'YOUR_WIFI_SSID' -Quiet) { Warn 'config.h still has the placeholder Wi-Fi name (robot will use its own hotspot)' }
    } else { Warn 'config\config.h missing -> scripts\robot.bat config'; $bad = $true }
    if ($p) {
      $ports = & $p device list 2>$null | Select-String '^COM'
      if ($ports) { Ok 'Serial ports:'; $ports | ForEach-Object { Write-Host "       $_" } }
      else { Warn 'No COM ports found. Use a DATA USB cable (not charge-only) and install the CH340 driver.' }
    }
    if ($bad) { Warn 'Fix the items above and run doctor again.'; exit 1 } else { Ok 'Looks good.' }
  }
  'clean' { if (Test-Path '.pio') { Remove-Item -Recurse -Force '.pio' }; Ok 'Removed .pio build output' }
  default { Get-Help $PSCommandPath -Full | Out-String | Write-Host }
}

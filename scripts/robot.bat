@echo off
REM Double-click friendly wrapper: runs robot.ps1 without needing to change the PowerShell execution policy.
REM Usage:  scripts\robot.bat setup | config | build | flash-cam COM5 | flash-nano COM6 | monitor-cam COM5 | find | doctor
REM Pass -Yes anywhere to skip safety questions.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0robot.ps1" %*
if "%1"=="" pause

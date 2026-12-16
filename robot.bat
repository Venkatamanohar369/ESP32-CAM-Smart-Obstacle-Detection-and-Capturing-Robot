@echo off
setlocal
cd /d "%~dp0"
py -3 -V >nul 2>nul && (py -3 "%~dp0robot.py" %* & goto :done)
python -c "import sys; sys.exit(0 if sys.version_info>=(3,8) else 1)" >nul 2>nul && (python "%~dp0robot.py" %* & goto :done)
python3 -c "import sys; sys.exit(0 if sys.version_info>=(3,8) else 1)" >nul 2>nul && (python3 "%~dp0robot.py" %* & goto :done)
echo ERROR: Python 3.8+ is required: https://www.python.org/downloads/ (tick "Add python.exe to PATH")
if "%~1"=="" pause
exit /b 1

:done
set "RC=%ERRORLEVEL%"
if "%~1"=="" if not "%RC%"=="0" pause
exit /b %RC%

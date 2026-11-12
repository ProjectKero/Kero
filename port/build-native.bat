@echo off
rem Builds Kero as a Windows program; see tools\native_build.py.
rem   build-native.bat [your Ribbit King disc image]
setlocal
cd /d "%~dp0"
set PYTHON=
py -3 -c "import sys; sys.exit(sys.version_info < (3, 9))" >nul 2>&1 && set PYTHON=py -3
if not defined PYTHON python -c "import sys; sys.exit(sys.version_info < (3, 9))" >nul 2>&1 && set PYTHON=python
if not defined PYTHON (
    echo Python 3.9 or newer is needed to build Kero.
    echo Install it with:  winget install Python.Python.3.12
    echo or from https://www.python.org/downloads/ ^(tick "Add python.exe to PATH"^),
    echo then open a new window and run this again.
    goto done
)
%PYTHON% tools\native_build.py %*
:done
rem Keep the window open when started by double-clicking.
echo %cmdcmdline% | find /i "%~0" >nul && pause

@echo off
rem Build a bootable disc folder of the game for local testing. See tools\build_test.py --help.
rem   build_test.bat                 DOL + bootable disc folder under build\test\
rem   build_test.bat --dol-only      just the DOL
python "%~dp0tools\build_test.py" %*

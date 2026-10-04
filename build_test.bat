@echo off
rem Build a DOL of our own code for local testing. See tools\build_test.py --help.
rem   build_test.bat                 all-source DOL + bootable disc folder under build_nm\
rem   build_test.bat --dol-only      just the DOL
python "%~dp0tools\build_test.py" %*

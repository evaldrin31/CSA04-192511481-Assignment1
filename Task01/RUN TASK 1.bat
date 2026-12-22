@echo off
rem Runs Task 1 inside Ubuntu (WSL). Root is needed for real-time priority (SCHED_FIFO).
if not "%~1"=="max" (start "" /max cmd /c ""%~f0" max" & exit /b)
title CSA04 Assignment 1 - Task 1 - 192511481
cd /d "%~dp0"
wsl -d Ubuntu -u root -- bash run_all.sh
echo Finished. Please leave this window open and in front.
pause >nul

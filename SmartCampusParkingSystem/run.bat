@echo off
REM ================================================================
REM  Smart Campus Parking System - start the program on Windows
REM  Double-click this file. It switches to the project folder so the
REM  program finds the "data" folder, then keeps the window open at
REM  the end so the last messages can be read.
REM ================================================================
cd /d "%~dp0"
if not exist build\SmartParking.exe (
    echo The program is not built yet. Run build.bat first.
    pause
    exit /b 1
)
build\SmartParking.exe
echo.
pause

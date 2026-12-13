@echo off
REM ================================================================
REM  Smart Campus Parking System - Windows build script
REM  Requires MinGW g++ (comes with Code::Blocks "mingw-setup",
REM  Dev-C++, or MSYS2). Run this file from the project folder.
REM ================================================================
REM Switch to the folder of this file, so double-clicking it also works.
cd /d "%~dp0"
if not exist build mkdir build
g++ -std=c++17 -Wall -Wextra -Iinclude src\main.cpp src\Utilities.cpp src\StudentAccess.cpp src\VehicleManagement.cpp src\ParkingManagement.cpp src\ParkingAssignment.cpp src\Reports.cpp src\FileManagement.cpp -o build\SmartParking.exe
if errorlevel 1 (
    echo.
    echo BUILD FAILED. Check that g++ is installed and on the PATH.
    pause
    exit /b 1
)
echo.
echo Build succeeded.
echo Start the program by double-clicking run.bat
echo (or type build\SmartParking.exe in this folder).
pause

@echo off
echo ========================================
echo SFML Setup for Rubik's Cube GUI
echo ========================================
echo.

REM Check if SFML is already installed
if exist "C:\SFML\include\SFML" (
    echo SFML is already installed in C:\SFML
    echo You can now run: build_gui_direct.bat
    pause
    exit /b 0
)

if exist "C:\Program Files\SFML\include\SFML" (
    echo SFML is already installed in C:\Program Files\SFML
    echo You can now run: build_gui_direct.bat
    pause
    exit /b 0
)

echo SFML is required for the GUI version.
echo.
echo ========================================
echo SFML INSTALLATION OPTIONS:
echo ========================================
echo 1. Download SFML manually (Recommended)
echo 2. Use console version only (No GUI)
echo 3. Skip SFML setup
echo.
set /p choice="Choose option (1/2/3): "

if "%choice%"=="1" (
    echo.
    echo ========================================
    echo MANUAL SFML INSTALLATION:
    echo ========================================
    echo.
    echo 1. Go to: https://www.sfml-dev.org/download.php
    echo 2. Download SFML for Windows (MinGW version)
    echo 3. Extract to C:\SFML
    echo 4. Run build_gui_direct.bat
    echo.
    echo OR use vcpkg (if you have it):
    echo    vcpkg install sfml
    echo.
    echo After installation, run: build_gui_direct.bat
    echo.
    pause
    exit /b 0
) else if "%choice%"=="2" (
    echo.
    echo Building console version only...
    echo Run: build_direct.bat
    echo.
    pause
    exit /b 0
) else if "%choice%"=="3" (
    echo.
    echo Skipping SFML setup.
    echo You can still use the console version.
    echo.
    pause
    exit /b 0
) else (
    echo Invalid choice.
    pause
    exit /b 1
) 
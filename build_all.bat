@echo off
echo ========================================================
echo   Building Rubik's Cube Simulator, Solver ^& GUI
echo ========================================================

REM Find compiler
where g++ >nul 2>&1
if %errorlevel% neq 0 (
    if exist "C:\MinGW\bin\g++.exe" (
        set CXX="C:\MinGW\bin\g++.exe"
    ) else (
        echo [ERROR] g++ compiler not found! Please install MinGW.
        pause
        exit /b 1
    )
) else (
    set CXX=g++
)

echo [1/2] Compiling Console Simulator ^& Benchmark Suite...
%CXX% -std=c++14 -O2 -I. -I./Model -I./Solver -I./PatternDatabases ^
    main.cpp ^
    Model/RubiksCube.cpp ^
    PatternDatabases/NibbleArray.cpp ^
    PatternDatabases/PatternDatabase.cpp ^
    PatternDatabases/CornerPatternDatabase.cpp ^
    PatternDatabases/CornerDBMaker.cpp ^
    PatternDatabases/math.cpp ^
    -o rubiks_cube_demo.exe

if %errorlevel% neq 0 (
    echo [ERROR] Failed to compile console demo!
    pause
    exit /b 1
)
echo [SUCCESS] rubiks_cube_demo.exe built successfully.

echo [2/2] Compiling SFML 2D Interactive GUI...
set SFML_DIR=C:\SFML-2.5.1
if not exist "%SFML_DIR%" (
    echo [WARNING] C:\SFML-2.5.1 not found. Attempting local SFML build...
    set SFML_INC=GUI
    set SFML_LIB=GUI
) else (
    set SFML_INC=%SFML_DIR%\include
    set SFML_LIB=%SFML_DIR%\lib
)

%CXX% -std=c++14 -O2 -I. -I"%SFML_INC%" -I./Model -I./Solver -I./PatternDatabases ^
    GUI/rubiks_cube_gui.cpp ^
    Model/RubiksCube.cpp ^
    PatternDatabases/NibbleArray.cpp ^
    PatternDatabases/PatternDatabase.cpp ^
    PatternDatabases/CornerPatternDatabase.cpp ^
    PatternDatabases/CornerDBMaker.cpp ^
    PatternDatabases/math.cpp ^
    -L"%SFML_LIB%" ^
    -lsfml-graphics -lsfml-window -lsfml-system ^
    -o RubiksCubeGUI.exe

if %errorlevel% neq 0 (
    echo [ERROR] Failed to compile RubiksCubeGUI.exe!
    pause
    exit /b 1
)
echo [SUCCESS] RubiksCubeGUI.exe built successfully.

echo ========================================================
echo   Build Complete!
echo   Run .\rubiks_cube_demo.exe for console test suite
echo   Run .\RubiksCubeGUI.exe for interactive 2D GUI
echo   Run python Vision/cube_scanner.py for OpenCV Webcam Scanner
echo ========================================================
pause

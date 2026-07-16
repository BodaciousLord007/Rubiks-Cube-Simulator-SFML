@echo off
echo Building Rubik's Cube GUI - Direct Compilation...

REM Create build directory
if not exist build mkdir build
if not exist build\bin mkdir build\bin

REM Check if g++ is available
g++ --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: g++ compiler not found!
    echo Please install MinGW or another C++ compiler.
    pause
    exit /b 1
)

echo Checking for SFML libraries...

REM Try to find SFML libraries
set SFML_FOUND=0
set SFML_INCLUDE=
set SFML_LIB=

REM Check if SFML DLLs exist in GUI folder
if exist "GUI\sfml-graphics-2.dll" (
    echo Found SFML DLLs in GUI folder
    set SFML_DLLS_FOUND=1
) else (
    set SFML_DLLS_FOUND=0
)

REM Check common SFML installation paths for includes
if exist "C:\SFML\include" (
    set SFML_INCLUDE=C:\SFML\include
    set SFML_LIB=C:\SFML\lib
    set SFML_FOUND=1
    echo Found SFML includes in C:\SFML
) else if exist "C:\Program Files\SFML\include" (
    set SFML_INCLUDE=C:\Program Files\SFML\include
    set SFML_LIB=C:\Program Files\SFML\lib
    set SFML_FOUND=1
    echo Found SFML includes in C:\Program Files\SFML
) else if exist "C:\MinGW\include\SFML" (
    set SFML_INCLUDE=C:\MinGW\include
    set SFML_LIB=C:\MinGW\lib
    set SFML_FOUND=1
    echo Found SFML includes in C:\MinGW
) else if exist "C:\msys64\mingw64\include\SFML" (
    set SFML_INCLUDE=C:\msys64\mingw64\include
    set SFML_LIB=C:\msys64\mingw64\lib
    set SFML_FOUND=1
    echo Found SFML includes in C:\msys64\mingw64
) else if exist "GUI\include" (
    set SFML_INCLUDE=GUI\include
    set SFML_LIB=GUI\lib
    set SFML_FOUND=1
    echo Found SFML includes in GUI\include
) else (
    echo SFML includes not found in common locations
    echo.
    echo ========================================
    echo SFML SETUP REQUIRED:
    echo ========================================
    echo You have SFML DLLs in GUI folder but need include files.
    echo.
    echo OPTIONS:
    echo 1. Download SFML includes manually
    echo 2. Use existing GUI executables (if they work)
    echo 3. Use console version only
    echo 4. Try to compile anyway (will likely fail)
    echo.
    set /p choice="Choose option (1/2/3/4): "
    
    if "%choice%"=="1" (
        echo.
        echo ========================================
        echo DOWNLOADING SFML INCLUDES:
        echo ========================================
        echo 1. Go to: https://www.sfml-dev.org/download.php
        echo 2. Download SFML for Windows (MinGW version)
        echo 3. Extract the 'include' folder to GUI\include
        echo 4. Extract the 'lib' folder to GUI\lib
        echo 5. Run this script again
        echo.
        pause
        exit /b 1
    ) else if "%choice%"=="2" (
        echo.
        echo Trying to use existing GUI executables...
        if exist "GUI\rubiks_cube_unified.exe" (
            echo Found rubiks_cube_unified.exe
            copy "GUI\rubiks_cube_unified.exe" build\bin\
            copy "GUI\*.dll" build\bin\
            copy "GUI\arial.ttf" build\bin\
            echo GUI executable copied to build\bin\
            goto :console_only
        ) else if exist "GUI\rubiks_cube_gui.exe" (
            echo Found rubiks_cube_gui.exe
            copy "GUI\rubiks_cube_gui.exe" build\bin\
            copy "GUI\*.dll" build\bin\
            copy "GUI\arial.ttf" build\bin\
            echo GUI executable copied to build\bin\
            goto :console_only
        ) else (
            echo No existing GUI executables found.
            goto :console_only
        )
    ) else if "%choice%"=="3" (
        echo Building console version only...
        goto :console_only
    ) else if "%choice%"=="4" (
        echo Attempting to compile GUI without SFML includes...
        set SFML_FOUND=0
    ) else (
        echo Invalid choice. Building console version only.
        goto :console_only
    )
)

:compile_gui
if %SFML_FOUND%==1 (
    echo Compiling GUI with SFML...
    
    g++ -std=c++14 -O2 -I. -I./Model -I./Solver -I./PatternDatabases -I"%SFML_INCLUDE%" ^
        GUI/rubiks_cube_unified.cpp ^
        Model/RubiksCube.cpp ^
        Model/RubiksCubeBitboard.cpp ^
        PatternDatabases/NibbleArray.cpp ^
        PatternDatabases/PatternDatabase.cpp ^
        PatternDatabases/CornerPatternDatabase.cpp ^
        PatternDatabases/CornerDBMaker.cpp ^
        PatternDatabases/math.cpp ^
        -L"%SFML_LIB%" -lsfml-graphics -lsfml-window -lsfml-system ^
        -o build/bin/rubiks_cube_gui.exe
    
    if errorlevel 1 (
        echo GUI compilation failed! This might be due to missing SFML libraries.
        echo.
        echo Copying SFML DLLs to output directory...
        if exist "GUI\sfml-graphics-2.dll" (
            copy "GUI\sfml-graphics-2.dll" build\bin\
            copy "GUI\sfml-window-2.dll" build\bin\
            copy "GUI\sfml-system-2.dll" build\bin\
            echo SFML DLLs copied to build\bin\
        )
        echo.
        echo Trying alternative compilation...
        goto :console_only
    ) else (
        echo GUI compiled successfully!
        
        REM Copy SFML DLLs
        if exist "GUI\sfml-graphics-2.dll" (
            copy "GUI\sfml-graphics-2.dll" build\bin\
            copy "GUI\sfml-window-2.dll" build\bin\
            copy "GUI\sfml-system-2.dll" build\bin\
            echo SFML DLLs copied to build\bin\
        )
    )
) else (
    echo Attempting GUI compilation without SFML (will likely fail)...
    g++ -std=c++14 -O2 -I. -I./Model -I./Solver -I./PatternDatabases ^
        GUI/rubiks_cube_unified.cpp ^
        Model/RubiksCube.cpp ^
        Model/RubiksCubeBitboard.cpp ^
        PatternDatabases/NibbleArray.cpp ^
        PatternDatabases/PatternDatabase.cpp ^
        PatternDatabases/CornerPatternDatabase.cpp ^
        PatternDatabases/CornerDBMaker.cpp ^
        PatternDatabases/math.cpp ^
        -o build/bin/rubiks_cube_gui.exe
    
    if errorlevel 1 (
        echo GUI compilation failed due to missing SFML.
        echo Building console version instead...
        goto :console_only
    )
)

:console_only
echo Compiling console-based solver...

REM Compile the console solver
g++ -std=c++14 -O2 -I. -I./Model -I./Solver -I./PatternDatabases ^
    console_solver.cpp ^
    Model/RubiksCube.cpp ^
    Model/RubiksCubeBitboard.cpp ^
    PatternDatabases/NibbleArray.cpp ^
    PatternDatabases/PatternDatabase.cpp ^
    PatternDatabases/CornerPatternDatabase.cpp ^
    PatternDatabases/CornerDBMaker.cpp ^
    PatternDatabases/math.cpp ^
    -o build/bin/console_solver.exe

if errorlevel 1 (
    echo Console solver compilation failed!
    pause
    exit /b 1
)

echo Compiling performance test...

REM Compile the performance test
g++ -std=c++14 -O2 -I. -I./Model -I./Solver ^
    performance_test.cpp ^
    Model/RubiksCube.cpp ^
    Model/RubiksCubeBitboard.cpp ^
    -o build/bin/performance_test.exe

if errorlevel 1 (
    echo Performance test compilation failed!
    pause
    exit /b 1
)

REM Copy font file for GUI
if exist "GUI\arial.ttf" (
    copy "GUI\arial.ttf" build\bin\
    echo Font file copied to bin directory
)

echo.
echo ========================================
echo Build completed successfully!
echo ========================================
echo.
echo Executables created in build/bin/:
if exist "build\bin\rubiks_cube_gui.exe" (
    echo - rubiks_cube_gui.exe (GUI application)
)
echo - console_solver.exe (Console solver)
echo - performance_test.exe (Performance test)
echo.
echo ========================================
echo HOW TO RUN:
echo ========================================
echo.
if exist "build\bin\rubiks_cube_gui.exe" (
    echo 1. GUI APPLICATION (Recommended):
    echo    cd build\bin
    echo    rubiks_cube_gui.exe
    echo.
    echo    GUI Features:
    echo    - Visual 2D cube display
    echo    - Click buttons for moves
    echo    - Real-time solving with optimized algorithms
    echo    - Auto-play solutions
    echo.
)
echo 2. CONSOLE SOLVER:
echo    cd build\bin
echo    console_solver.exe
echo.
echo 3. PERFORMANCE TEST:
echo    cd build\bin
echo    performance_test.exe
echo.
if exist "build\bin\rubiks_cube_gui.exe" (
    echo ========================================
    echo GUI CONTROLS:
    echo ========================================
    echo - Move buttons: Click to apply moves
    echo - Scramble: Randomly shuffle cube
    echo - Reset: Return to solved state
    echo - Solve: Choose solver algorithm
    echo - Auto Play: Watch solution being applied
    echo.
)
echo ========================================
echo CONSOLE COMMANDS:
echo ========================================
echo - scramble [moves] - Scramble the cube
echo - reset - Reset to solved state
echo - solve [algorithm] - Solve (dfs/bfs/iddfs/idastar)
echo - move [move] - Apply single move
echo - test - Run performance test
echo - quit - Exit
echo.
pause 
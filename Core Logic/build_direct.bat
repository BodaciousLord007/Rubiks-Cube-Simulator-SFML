@echo off
echo Building Rubik's Cube Solver - Direct Compilation...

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

echo Compiling console-based solver (no SFML required)...

REM Compile the console solver (no SFML required)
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

echo Compiling integration test...

REM Compile the integration test
g++ -std=c++14 -O2 -I. -I./Model -I./Solver ^
    test_integration.cpp ^
    Model/RubiksCube.cpp ^
    Model/RubiksCubeBitboard.cpp ^
    -o build/bin/test_integration.exe

if errorlevel 1 (
    echo Integration test compilation failed!
    pause
    exit /b 1
)

REM Copy font file
if exist "GUI\arial.ttf" (
    copy "GUI\arial.ttf" build\bin\
    echo Font file copied to bin directory
)

REM Copy GUI executable
if exist "GUI\rubiks_cube_gui.exe" (
    copy "GUI\rubiks_cube_gui.exe" build\bin\
    echo GUI executable copied to bin directory
)

echo.
echo ========================================
echo Build completed successfully!
echo ========================================
echo.
echo Executables created in build/bin/:
echo - console_solver.exe (Interactive console solver)
echo - performance_test.exe (Performance test)
echo - test_integration.exe (Integration test)
echo.
echo ========================================
echo HOW TO RUN:
echo ========================================
echo.
echo 1. INTERACTIVE SOLVER (Recommended):
echo    cd build\bin
echo    console_solver.exe
echo.
echo 2. PERFORMANCE TEST:
echo    cd build\bin
echo    performance_test.exe
echo.
echo 3. INTEGRATION TEST:
echo    cd build\bin
echo    test_integration.exe
echo.
echo ========================================
echo CONSOLE SOLVER COMMANDS:
echo ========================================
echo - scramble [moves] - Scramble the cube
echo - reset - Reset to solved state
echo - solve [algorithm] - Solve (dfs/bfs/iddfs/idastar)
echo - move [move] - Apply single move (L, R, U, D, F, B)
echo - test - Run performance test
echo - quit - Exit
echo.
pause 
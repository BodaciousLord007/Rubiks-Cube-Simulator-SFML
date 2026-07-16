@echo off
echo Building Rubik's Cube GUI...

REM Create build directory
if not exist build mkdir build
cd build

REM Configure with CMake
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ../GUI

REM Build the project
cmake --build . --config Release

echo Build completed!
echo Executable should be in build/bin/rubiks_cube_unified.exe

REM Copy SFML DLLs if they exist
if exist "C:\SFML\bin\sfml-graphics-2.dll" (
    copy "C:\SFML\bin\sfml-graphics-2.dll" bin\
    copy "C:\SFML\bin\sfml-window-2.dll" bin\
    copy "C:\SFML\bin\sfml-system-2.dll" bin\
    echo SFML DLLs copied to bin directory
)

REM Copy font file
if exist "..\GUI\arial.ttf" (
    copy "..\GUI\arial.ttf" bin\
    echo Font file copied to bin directory
)

cd ..
pause 
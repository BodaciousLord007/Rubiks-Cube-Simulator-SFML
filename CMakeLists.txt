cmake_minimum_required(VERSION 3.20)
project(RubiksCubeProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
    .
    Model
    Solver
    PatternDatabases
    "C:/SFML-2.5.1/include"
)

link_directories(
    "C:/SFML-2.5.1/lib"
)

# Common core sources
set(CORE_SOURCES
    Model/RubiksCube.cpp
    Model/RubiksCube.h
    Model/RubiksCube1dArray.cpp
    Model/RubiksCube2dArray.cpp
    Model/RubiksCube3dArray.cpp
    Model/RubiksCubeBitboard.cpp
    PatternDatabases/NibbleArray.cpp
    PatternDatabases/NibbleArray.h
    PatternDatabases/PatternDatabase.cpp
    PatternDatabases/PatternDatabase.h
    PatternDatabases/CornerPatternDatabase.cpp
    PatternDatabases/CornerPatternDatabase.h
    PatternDatabases/CornerDBMaker.cpp
    PatternDatabases/CornerDBMaker.h
    PatternDatabases/math.cpp
    PatternDatabases/math.h
)

# 1. Console demo / benchmark executable
add_executable(rubiks_cube_demo
    main.cpp
    ${CORE_SOURCES}
)

# 2. Interactive SFML GUI executable
add_executable(RubiksCubeGUI
    GUI/rubiks_cube_gui.cpp
    ${CORE_SOURCES}
)

target_link_libraries(RubiksCubeGUI
    sfml-graphics
    sfml-window
    sfml-system
)

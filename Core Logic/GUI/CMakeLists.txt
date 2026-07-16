cmake_minimum_required(VERSION 3.20)
project(rubiks_cube_gui)

set(CMAKE_CXX_STANDARD 14)

# Find SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Include directories
include_directories(../Model)
include_directories(../Solver)
include_directories(../PatternDatabases)

# Source files for the unified GUI
set(GUI_SOURCES
    rubiks_cube_unified.cpp
    ../Model/RubiksCube.cpp
    ../Model/RubiksCubeBitboard.cpp
    ../PatternDatabases/NibbleArray.cpp
    ../PatternDatabases/PatternDatabase.cpp
    ../PatternDatabases/CornerPatternDatabase.cpp
    ../PatternDatabases/CornerDBMaker.cpp
    ../PatternDatabases/math.cpp
)

# Create the unified GUI executable
add_executable(rubiks_cube_unified ${GUI_SOURCES})

# Link SFML libraries
target_link_libraries(rubiks_cube_unified 
    sfml-graphics 
    sfml-window 
    sfml-system
)

# Copy SFML DLLs to output directory (Windows)
if(WIN32)
    add_custom_command(TARGET rubiks_cube_unified POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:sfml-graphics>
        $<TARGET_FILE:sfml-window>
        $<TARGET_FILE:sfml-system>
        $<TARGET_FILE_DIR:rubiks_cube_unified>
    )
endif()

# Set output directory
set_target_properties(rubiks_cube_unified PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Copy font file to output directory
configure_file(arial.ttf ${CMAKE_BINARY_DIR}/bin/arial.ttf COPYONLY)

# Alternative: Build with existing GUI files
add_executable(rubiks_cube_gui_simple rubiks_cube_gui.cpp)
target_link_libraries(rubiks_cube_gui_simple 
    sfml-graphics 
    sfml-window 
    sfml-system
)

add_executable(rubiks_cube_integrated_simple rubiks_cube_integrated.cpp)
target_link_libraries(rubiks_cube_integrated_simple 
    sfml-graphics 
    sfml-window 
    sfml-system
) 
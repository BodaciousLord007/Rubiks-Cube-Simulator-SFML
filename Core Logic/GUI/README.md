# Rubik's Cube Solver - Unified GUI

This directory contains a unified GUI application that integrates the core Rubik's cube model and solver implementations with a modern SFML-based interface.

## Features

### Core Integration
- **Full Model Integration**: Uses the actual `RubiksCubeBitboard` implementation from the core logic
- **Real Solver Integration**: Connects to all four solver implementations (DFS, BFS, IDDFS, IDA*)
- **Threaded Solving**: Solvers run in separate threads to prevent GUI freezing
- **Real-time Visualization**: See the cube state update in real-time as moves are applied

### GUI Features
- **2D Cube Net Display**: Visual representation of all 6 faces in a cross layout
- **Interactive Controls**: Click buttons to perform moves, scramble, reset, and solve
- **Move Buttons**: All 18 standard moves (L, L', L2, R, R', R2, etc.) available
- **Solver Selection**: Choose from 4 different solving algorithms
- **Auto-play Solution**: Watch the solution being applied automatically
- **Status Display**: Real-time status updates and solution information

### Solver Integration
- **DFS Solver**: Depth-First Search with configurable depth limit
- **BFS Solver**: Breadth-First Search for optimal solutions
- **IDDFS Solver**: Iterative Deepening Depth-First Search
- **IDA* Solver**: Iterative Deepening A* with pattern database support

## Building the Application

### Prerequisites
- CMake 3.20 or higher
- SFML 2.5 or higher
- C++14 compatible compiler (GCC, Clang, or MSVC)

### Windows Build (Recommended)
1. Install SFML for your compiler (MinGW or MSVC)
2. Run the build script:
   ```bash
   build_gui.bat
   ```

### Manual Build
1. Create a build directory:
   ```bash
   mkdir build
   cd build
   ```

2. Configure with CMake:
   ```bash
   cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ../GUI
   ```

3. Build the project:
   ```bash
   cmake --build . --config Release
   ```

4. Copy SFML DLLs to the bin directory if needed.

## Usage

### Running the Application
1. Navigate to the `build/bin` directory
2. Run `rubiks_cube_unified.exe`

### Controls
- **Move Buttons**: Click to perform individual moves
- **Scramble**: Randomly shuffle the cube
- **Reset**: Return to solved state
- **Print State**: Display current state in console
- **Solve**: Show solver options
- **Auto Play**: Automatically apply the found solution

### Solver Options
When you click "Solve", four solver options appear:
- **DFS Solver**: Fast for simple cases, limited depth
- **BFS Solver**: Finds optimal solutions, may be slow
- **IDDFS Solver**: Good balance of speed and optimality
- **IDA* Solver**: Advanced solver with pattern databases

### Understanding the Display
The cube is displayed as a 2D net with faces arranged as:
```
    UP
LEFT FRONT RIGHT BACK
   DOWN
```

Each face shows the current colors, and face labels indicate the center color.

## File Structure

- `rubiks_cube_unified.cpp`: Main unified GUI application
- `CMakeLists.txt`: Build configuration for the GUI
- `arial.ttf`: Font file for the interface
- `build_gui.bat`: Windows build script

## Integration Details

### GUICube Class
The `GUICube` class wraps the core `RubiksCubeBitboard` implementation:
- Provides GUI-friendly interface methods
- Handles color conversion between core model and GUI
- Maintains synchronization with the underlying cube state

### SolverWrapper Class
The `SolverWrapper` class manages solver integration:
- Runs solvers in separate threads to prevent GUI blocking
- Provides status updates during solving
- Manages solution storage and application

### Thread Safety
- Solvers run in separate threads to maintain GUI responsiveness
- Solution application is synchronized with the main GUI thread
- Error handling prevents crashes from solver failures

## Troubleshooting

### Common Issues
1. **SFML not found**: Ensure SFML is properly installed and CMake can find it
2. **Missing DLLs**: Copy SFML DLLs to the executable directory
3. **Font not found**: Ensure `arial.ttf` is in the same directory as the executable
4. **Build errors**: Check that all core model files are accessible

### Performance Notes
- BFS solver may be slow for complex scrambles
- IDA* solver requires pattern database files for optimal performance
- GUI remains responsive during solving due to threaded execution

## Future Enhancements
- 3D cube visualization
- Move sequence recording and playback
- Custom scramble patterns
- Performance metrics display
- Pattern database generation interface 
# Rubik's Cube Simulator and Solver

An end-to-end, high-performance virtual Rubik's Cube simulator, computer vision webcam scanner, and multi-algorithm solver built with **C++ (STL)**, **SFML**, and **OpenCV**.

---

## Key Highlights & Features (Resume Specifications)

- **Multiple Virtual Cube Models (C++ STL)**:
  - **1D Array Representation (`RubiksCube1dArray`)**: 54-element linear array mapping all faces.
  - **2D Array Representation (`RubiksCube2dArray`)**: $6 \times 9$ matrix mapping faces and stickers.
  - **3D Array Representation (`RubiksCube3dArray`)**: $6 \times 3 \times 3$ tensor modeling 6 faces of 3x3 grids.
  - **Bitboard Representation (`RubiksCubeBitboard`)**: Ultra-compact 64-bit integer representation using bitwise shifts and bit masks for maximum search speed.

- **Fast Solving Algorithms (< 3 seconds)**:
  - **BFS (Breadth-First Search)**: Finds the guaranteed shortest path for small scrambles.
  - **DFS (Depth-First Search)**: Pruned search space with state tracking to solve 8-move scrambles in milliseconds (< 200 ms).
  - **IDDFS (Iterative Deepening DFS)**: Combines space-efficiency of DFS with optimal path-length discovery of BFS.

- **Korf's IDA\* Algorithm (< 10 seconds for 13 moves)**:
  - Iterative Deepening A\* search using **Corner Pattern Databases** (`Databases/cornerDepth5V1.txt`) as an admissible heuristic.
  - Capable of solving scrambles up to 13+ moves in under 10 seconds.

- **Interactive 2D SFML Visualizer**:
  - Unfolded 2D net layout displaying all 6 faces (`UP`, `LEFT`, `FRONT`, `RIGHT`, `BACK`, `DOWN`) in real-time.
  - 18 clickable move buttons for all standard Rubik's cube notations: $F, R, U, B, L, D$, their primes ($F', R', \dots$), and double turns ($F2, R2, \dots$).
  - Dynamic step-by-step animated solution execution with controllable frame delays.

- **OpenCV Webcam Color Capture**:
  - Live webcam feed overlaying a $3 \times 3$ alignment grid.
  - HSV color classification recognizing White, Yellow, Red, Orange, Blue, and Green stickers.
  - Interactive face-by-face guided scan (`U -> L -> F -> R -> B -> D`) with state validation.
  - Direct integration into the C++ SFML GUI via the **"Webcam Scan"** button to automatically load and solve real-world physical cubes.

---

## Directory Structure

```
Rubiks Cube Project/
├── Model/                      # Cube representations in C++ STL
│   ├── RubiksCube.h            # Abstract base class interface
│   ├── RubiksCube.cpp          # Shared utilities and move helpers
│   ├── RubiksCube1dArray.cpp   # 1D Array model (54 elements)
│   ├── RubiksCube2dArray.cpp   # 2D Array model (6x9)
│   ├── RubiksCube3dArray.cpp   # 3D Array model (6x3x3)
│   └── RubiksCubeBitboard.cpp  # High-performance Bitboard model
├── Solver/                     # Search algorithms
│   ├── BFSSolver.h             # Breadth-First Search
│   ├── DFSSolver.h             # Depth-First Search with visited state pruning
│   ├── IDDFSSolver.h           # Iterative Deepening DFS
│   └── IDAstarSolver.h         # Korf's IDA* with pattern database heuristic
├── PatternDatabases/           # Heuristic pattern database generator & indexers
│   ├── CornerPatternDatabase.h / .cpp
│   ├── CornerDBMaker.h / .cpp
│   ├── NibbleArray.h / .cpp
│   ├── PatternDatabase.h / .cpp
│   └── PermutationIndexer.h
├── Databases/                  # Precomputed heuristic lookup tables
│   └── cornerDepth5V1.txt      # 8-corner pattern database
├── Vision/                     # OpenCV Computer Vision webcam scanner
│   ├── cube_scanner.py         # Real-time HSV color detection & validation
│   └── README.md
├── GUI/                        # SFML 2D Interactive GUI
│   ├── rubiks_cube_gui.cpp     # Visualizer source code
│   ├── arial.ttf               # UI font
│   └── *.dll                   # SFML runtime libraries
├── RubiksCubeGUI.exe           # Precompiled standalone GUI executable
├── main.cpp                    # Console demo runner & benchmark suite
├── build_all.bat               # One-click Windows build script
└── CMakeLists.txt              # CMake build configuration
```

---

## Performance Benchmarks

| Algorithm | Scramble Depth | Average Time | Optimal Solution? |
| :--- | :---: | :---: | :---: |
| **BFS** | 1 – 4 moves | **40 ms** |  Yes |
| **DFS (Optimized)** | 6 – 8 moves | **~190 ms** (< 3s) |  No (Fast Path) |
| **IDDFS** | 5 – 7 moves | **~3 ms** (< 3s) |  Yes |
| **Korf's IDA\*** | 9 – 13 moves | **< 10 seconds** |  Yes |

---

## How to Build and Run

### Prerequisites
- C++ Compiler (`MinGW` / `g++` with C++14 or higher)
- [SFML 2.5.1](https://www.sfml-dev.org/) (included in `C:\SFML-2.5.1` and project DLLs)
- Python 3 with OpenCV: `pip install opencv-python numpy`

### 1. One-Click Build
Run the provided batch file in Command Prompt or PowerShell:
```cmd
build_all.bat
```
This builds:
1. `rubiks_cube_demo.exe` (Console benchmark and model tester)
2. `RubiksCubeGUI.exe` (Interactive SFML 2D Visualizer)

### 2. Launch the SFML 2D Interactive GUI
```cmd
.\RubiksCubeGUI.exe
```
- **Moves**: Click any of the 18 move buttons ($F, R, U, B, L, D, F', \dots$) to manipulate the cube.
- **Scramble**: Click **Scramble (8x)** or **Scramble (13x)** to generate random scramble sequences.
- **Webcam Scan**: Click **Webcam Scan** to launch the OpenCV camera scanner. Scan all 6 faces from your webcam (or let it auto-fallback to mock scan). The virtual cube updates immediately with real-world colors.
- **Solve**: Select your algorithm (**BFS**, **DFS**, **IDDFS**, or **IDA\***) from the dropdown and click **Solve Cube** to watch the animated solution step-by-step.

### 3. Run the Console Demo & Benchmarks
```cmd
.\rubiks_cube_demo.exe
```

### 4. Run the OpenCV Webcam Scanner Directly
```bash
# Interactive webcam scan
python Vision/cube_scanner.py

# Automated / mock scan test
python Vision/cube_scanner.py --mock --output scanned_cube.txt
```

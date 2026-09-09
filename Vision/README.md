# Rubik's Cube OpenCV Webcam Scanner

This module provides real-time computer vision capabilities to capture cube face colors directly from webcam input and automatically prepare the state for the solver.

## Features

1. **Real-Time Webcam Video Stream**: Overlays an interactive 3x3 alignment grid on live video.
2. **HSV Color Thresholding**: Robust color classification into White (W), Yellow (Y), Red (R), Orange (O), Blue (B), and Green (G).
3. **Interactive Step-by-Step Scan**:
   - Guides the user through scanning all 6 faces in order: `UP`, `LEFT`, `FRONT`, `RIGHT`, `BACK`, `DOWN`.
   - Visual feedback showing the detected color on each sticker in real-time.
   - Mini preview panel displaying captured faces.
4. **Validation**: Verifies that exactly 9 stickers of each color exist and that center stickers match expected face orientations.
5. **GUI / Solver Integration**:
   - Automatically invoked when clicking the **"Webcam Scan"** button in the SFML GUI (`RubiksCubeGUI.exe`).
   - Exports the verified facelet data to `scanned_cube.txt`, which is directly loaded by the C++ cube models using `setColor()`.

## Usage

### Interactive Mode (with Webcam)
```bash
python Vision/cube_scanner.py
```
- Align the requested face within the target box.
- Press **SPACE** or **C** to capture the face.
- Press **U** to undo the last face.
- Press **R** to reset all faces.
- Press **ENTER** when all 6 faces are captured to save and exit.

### Automated / Mock Mode (no webcam required)
```bash
python Vision/cube_scanner.py --mock --output scanned_cube.txt
```
Generates a realistic scrambled cube state for headless or automated testing.

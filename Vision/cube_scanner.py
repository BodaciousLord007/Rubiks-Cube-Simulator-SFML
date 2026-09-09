"""
Rubik's Cube OpenCV Webcam Scanner
===================================
Captures cube face colors from webcam input in real-time,
classifies sticker colors using HSV thresholding, validates the cube state,
and outputs the scanned cube configuration for the solver.
"""

import sys
import os
import json
import argparse
import numpy as np

try:
    import cv2
except ImportError:
    print("Error: OpenCV (cv2) is not installed. Run: pip install opencv-python")
    sys.exit(1)

# Face order corresponding to the C++ Model:
# 0: UP    (White)
# 1: LEFT  (Green)
# 2: FRONT (Red)
# 3: RIGHT (Blue)
# 4: BACK  (Orange)
# 5: DOWN  (Yellow)
FACE_NAMES = ["UP", "LEFT", "FRONT", "RIGHT", "BACK", "DOWN"]
FACE_EXPECTED_CENTERS = ['W', 'G', 'R', 'B', 'O', 'Y']

COLOR_BGR = {
    'W': (240, 240, 240),
    'Y': (30, 220, 240),
    'R': (40, 40, 220),
    'O': (20, 140, 245),
    'B': (220, 120, 30),
    'G': (40, 200, 40),
    'U': (128, 128, 128) # Unknown
}

COLOR_NAME = {
    'W': 'White',
    'Y': 'Yellow',
    'R': 'Red',
    'O': 'Orange',
    'B': 'Blue',
    'G': 'Green',
    'U': 'Unknown'
}

def classify_hsv(h, s, v):
    """
    Classify a pixel or average region (H: 0-179, S: 0-255, V: 0-255)
    into one of the 6 Rubik's cube colors: W, Y, R, O, B, G
    """
    # White: very low saturation, relatively high brightness
    if s < 60 and v > 100:
        return 'W'
    if v < 40:
        # Too dark, fallback to white or unknown
        return 'W' if s < 50 else 'B'

    # Hue ranges (standard OpenCV H is 0-179)
    # Red wraps around 0 and 180
    if (h >= 0 and h <= 8) or (h >= 165 and h <= 179):
        if s > 70:
            return 'R'
        return 'W'
    elif 9 <= h <= 22:
        return 'O'
    elif 23 <= h <= 38:
        return 'Y'
    elif 39 <= h <= 85:
        return 'G'
    elif 86 <= h <= 135:
        return 'B'
    elif 136 <= h <= 164:
        # Purple/Magenta range, usually red in suboptimal lighting
        return 'R'
    return 'W'

def get_sticker_colors(frame, grid_coords):
    """
    Sample central region of each 3x3 cell and classify color.
    """
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
    face_colors = []
    face_hsv_vals = []

    for (x, y, w, h) in grid_coords:
        # Sample center 40% of cell to avoid black borders
        pad_x = int(w * 0.3)
        pad_y = int(h * 0.3)
        roi = hsv[y + pad_y : y + h - pad_y, x + pad_x : x + w - pad_x]
        
        if roi.size == 0:
            face_colors.append('W')
            face_hsv_vals.append((0, 0, 255))
            continue

        mean_hsv = cv2.mean(roi)[:3]
        color_char = classify_hsv(mean_hsv[0], mean_hsv[1], mean_hsv[2])
        face_colors.append(color_char)
        face_hsv_vals.append(mean_hsv)

    return face_colors, face_hsv_vals

def save_scanned_cube(faces_data, output_file="scanned_cube.txt"):
    """
    Save the scanned 6 faces to text file for C++ GUI / solver.
    Format:
    Line 0: UP (9 chars)
    Line 1: LEFT (9 chars)
    Line 2: FRONT (9 chars)
    Line 3: RIGHT (9 chars)
    Line 4: BACK (9 chars)
    Line 5: DOWN (9 chars)
    """
    with open(output_file, "w") as f:
        for face_idx in range(6):
            stickers = "".join(faces_data[face_idx])
            f.write(f"{stickers}\n")
    print(f"[Scanner] Successfully saved scanned cube to {output_file}")

def validate_cube(faces_data):
    """
    Validate that scanned cube has 9 of each color.
    """
    counts = {'W': 0, 'G': 0, 'R': 0, 'B': 0, 'O': 0, 'Y': 0}
    for f in range(6):
        for c in faces_data[f]:
            if c in counts:
                counts[c] += 1
            else:
                counts[c] = counts.get(c, 0) + 1
    
    valid = all(counts.get(c, 0) == 9 for c in ['W', 'G', 'R', 'B', 'O', 'Y'])
    return valid, counts

def run_mock_scan(output_file="scanned_cube.txt"):
    """
    Generates a realistic scrambled cube state for automated testing.
    """
    print("[Scanner] Running in MOCK mode (no webcam required)...")
    # A valid scrambled state (scramble moves: R U R' U')
    mock_faces = [
        ['W', 'W', 'B', 'W', 'W', 'B', 'W', 'W', 'B'], # UP
        ['G', 'G', 'W', 'G', 'G', 'W', 'G', 'G', 'W'], # LEFT
        ['R', 'R', 'R', 'R', 'R', 'R', 'Y', 'Y', 'Y'], # FRONT
        ['G', 'B', 'B', 'G', 'B', 'B', 'G', 'B', 'B'], # RIGHT
        ['O', 'O', 'O', 'O', 'O', 'O', 'O', 'O', 'O'], # BACK
        ['Y', 'Y', 'R', 'Y', 'Y', 'R', 'Y', 'Y', 'R'], # DOWN
    ]
    save_scanned_cube(mock_faces, output_file)
    print("[Scanner] Mock cube state created successfully!")
    return mock_faces

def run_webcam_scanner(output_file="scanned_cube.txt", camera_index=0):
    """
    Live OpenCV webcam interactive scanning loop.
    """
    cap = cv2.VideoCapture(camera_index)
    if not cap.isOpened():
        print(f"[Scanner] Warning: Could not open camera {camera_index}. Using mock fallback.")
        run_mock_scan(output_file)
        return

    cv2.namedWindow("Rubik's Cube OpenCV Scanner", cv2.WINDOW_AUTOSIZE)

    # 6 faces to capture
    faces_data = [None] * 6
    current_face_idx = 0

    print("[Scanner] OpenCV Scanner Started.")
    print("Instructions:")
    print(" - Align the requested cube face inside the 3x3 grid.")
    print(" - Press SPACE or 'C' to capture current face.")
    print(" - Press 'U' to undo last captured face.")
    print(" - Press 'R' to reset scan.")
    print(" - Press 'Q' or ESC to exit.")

    while True:
        ret, frame = cap.read()
        if not ret:
            print("[Scanner] Failed to grab frame from camera.")
            break

        # Flip horizontally for natural mirror feel
        frame = cv2.flip(frame, 1)
        h_frame, w_frame = frame.shape[:2]

        # Define 3x3 grid in center
        grid_size = min(h_frame, w_frame) * 0.55
        cell_size = int(grid_size / 3)
        start_x = int((w_frame - grid_size) / 2)
        start_y = int((h_frame - grid_size) / 2)

        grid_coords = []
        for r in range(3):
            for c in range(3):
                grid_coords.append((start_x + c * cell_size, start_y + r * cell_size, cell_size, cell_size))

        # Detect colors currently in grid
        detected_colors, hsv_vals = get_sticker_colors(frame, grid_coords)

        # Draw UI overlay
        target_name = FACE_NAMES[current_face_idx] if current_face_idx < 6 else "COMPLETED"
        expected_center = FACE_EXPECTED_CENTERS[current_face_idx] if current_face_idx < 6 else ""

        # Banner at top
        cv2.rectangle(frame, (0, 0), (w_frame, 70), (30, 30, 30), -1)
        if current_face_idx < 6:
            banner_text = f"Scan Face: {target_name} (Center: {COLOR_NAME[expected_center]}) [{current_face_idx+1}/6]"
            cv2.putText(frame, banner_text, (20, 35), cv2.FONT_HERSHEY_SIMPLEX, 0.8, (255, 255, 255), 2)
            cv2.putText(frame, "Align face in grid & press [SPACE] to capture | [U]ndo | [R]eset",
                        (20, 60), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (200, 200, 200), 1)
        else:
            valid, counts = validate_cube(faces_data)
            status_str = "VALID CUBE! Press [ENTER] to Save & Solve" if valid else "Warning: Color count mismatch! Press [R]eset"
            col = (0, 255, 0) if valid else (0, 0, 255)
            cv2.putText(frame, status_str, (20, 45), cv2.FONT_HERSHEY_SIMPLEX, 0.8, col, 2)

        # Draw 3x3 grid and color previews
        for idx, (gx, gy, gw, gh) in enumerate(grid_coords):
            # Outer box
            cv2.rectangle(frame, (gx, gy), (gx + gw, gy + gh), (255, 255, 255), 2)

            # Draw central detected color circle
            c_char = detected_colors[idx]
            bgr = COLOR_BGR.get(c_char, (128, 128, 128))
            center_pt = (gx + gw // 2, gy + gh // 2)
            cv2.circle(frame, center_pt, int(cell_size * 0.25), bgr, -1)
            cv2.circle(frame, center_pt, int(cell_size * 0.25), (0, 0, 0), 1)
            cv2.putText(frame, c_char, (center_pt[0] - 8, center_pt[1] + 6),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 0, 0), 2)

        # Draw mini preview of scanned faces on right side
        preview_x = w_frame - 150
        preview_y = 90
        cv2.putText(frame, "Scanned Faces:", (preview_x, preview_y), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)
        for f_idx in range(6):
            fy = preview_y + 15 + f_idx * 25
            f_label = f"{FACE_NAMES[f_idx]}:"
            cv2.putText(frame, f_label, (preview_x, fy + 12), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (200, 200, 200), 1)
            if faces_data[f_idx] is not None:
                # draw 9 tiny dots
                for s_i in range(9):
                    c_stk = faces_data[f_idx][s_i]
                    c_bgr = COLOR_BGR.get(c_stk, (100, 100, 100))
                    cv2.circle(frame, (preview_x + 60 + s_i * 9, fy + 8), 3, c_bgr, -1)
            else:
                cv2.putText(frame, "Pending", (preview_x + 60, fy + 12), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (100, 100, 100), 1)

        cv2.imshow("Rubik's Cube OpenCV Scanner", frame)
        key = cv2.waitKey(15) & 0xFF

        if key in [27, ord('q')]: # ESC or Q
            print("[Scanner] User cancelled scanning.")
            break
        elif key in [32, ord('c')]: # Space or C
            if current_face_idx < 6:
                faces_data[current_face_idx] = list(detected_colors)
                print(f"[Scanner] Captured {target_name}: {''.join(detected_colors)}")
                current_face_idx += 1
        elif key == ord('u'): # Undo
            if current_face_idx > 0:
                current_face_idx -= 1
                faces_data[current_face_idx] = None
                print(f"[Scanner] Undid face {current_face_idx}")
        elif key == ord('r'): # Reset
            faces_data = [None] * 6
            current_face_idx = 0
            print("[Scanner] Reset all captured faces.")
        elif key in [13, 10]: # Enter
            if current_face_idx == 6:
                save_scanned_cube(faces_data, output_file)
                print("[Scanner] Cube scan completed and saved!")
                break

    cap.release()
    cv2.destroyAllWindows()

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Rubik's Cube OpenCV Webcam Scanner")
    parser.add_argument("--output", default="scanned_cube.txt", help="Output text file path")
    parser.add_argument("--mock", action="store_true", help="Generate mock scanned cube without webcam")
    parser.add_argument("--camera", type=int, default=0, help="Camera index (default 0)")
    args = parser.parse_args()

    if args.mock:
        run_mock_scan(args.output)
    else:
        run_webcam_scanner(args.output, args.camera)

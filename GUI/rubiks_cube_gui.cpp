//
// 2D Rubik's Cube Simulator and Solver
// Author: Anurag Singha
//

#include <bits/stdc++.h>
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <fstream>

#include "../Model/RubiksCube.h"
#include "../Model/RubiksCubeBitboard.cpp"
#include "../Solver/DFSSolver.h"
#include "../Solver/BFSSolver.h"
#include "../Solver/IDDFSSolver.h"
#include "../Solver/IDAstarSolver.h"
#include "../PatternDatabases/CornerDBMaker.h"

using namespace std;

// --- UI Constants ---
const int BUTTON_WIDTH = 60, BUTTON_HEIGHT = 40, BUTTON_MARGIN = 10;
const int BUTTON_START_X = 170, BUTTON_START_Y = 530;
const int DROPDOWN_X = 700, DROPDOWN_Y = 120, DROPDOWN_W = 140, DROPDOWN_H = 34;

// --- Move Labels ---
vector<string> moveLabels = {
    "F", "R", "U", "B", "L", "D",
    "F'", "R'", "U'", "B'", "L'", "D'",
    "F2", "R2", "U2", "B2", "L2", "D2"
};

vector<RubiksCube::MOVE> moveEnums = {
    RubiksCube::MOVE::F, RubiksCube::MOVE::R, RubiksCube::MOVE::U, RubiksCube::MOVE::B, RubiksCube::MOVE::L, RubiksCube::MOVE::D,
    RubiksCube::MOVE::FPRIME, RubiksCube::MOVE::RPRIME, RubiksCube::MOVE::UPRIME, RubiksCube::MOVE::BPRIME, RubiksCube::MOVE::LPRIME, RubiksCube::MOVE::DPRIME,
    RubiksCube::MOVE::F2, RubiksCube::MOVE::R2, RubiksCube::MOVE::U2, RubiksCube::MOVE::B2, RubiksCube::MOVE::L2, RubiksCube::MOVE::D2
};

// --- Solver Dropdown ---
vector<string> solverNames = {"BFS", "DFS", "IDDFS", "IDA*"};
int selectedSolver = 3; // Default IDA*
bool dropdownOpen = false;

// --- Cube Drawing Colors ---
// 0: White (U), 1: Green (L), 2: Red (F), 3: Blue (R), 4: Orange (B), 5: Yellow (D)
vector<sf::Color> faceColors = {
    sf::Color::White,
    sf::Color::Green,
    sf::Color::Red,
    sf::Color::Blue,
    sf::Color(255, 140, 0),
    sf::Color::Yellow
};

string statusText = "Ready";

// --- Draw the cube in cross layout without overlap ---
void drawCube(sf::RenderWindow& window, sf::Font& font, RubiksCubeBitboard& cube) {
    int size = 34, gap = 2;
    int faceSpan = 3 * size; // 102 px per face
    int startX = 140, startY = 120;

    // Correct non-overlapping face positions:
    //       U(0)
    // L(1)  F(2)  R(3)  B(4)
    //       D(5)
    int faceX[6] = {
        startX + faceSpan,      // U
        startX,                 // L
        startX + faceSpan,      // F
        startX + 2 * faceSpan,  // R
        startX + 3 * faceSpan,  // B
        startX + faceSpan       // D
    };

    int faceY[6] = {
        startY,                 // U
        startY + faceSpan,      // L
        startY + faceSpan,      // F
        startY + faceSpan,      // R
        startY + faceSpan,      // B
        startY + 2 * faceSpan   // D
    };

    for (int f = 0; f < 6; ++f) {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                sf::RectangleShape sq(sf::Vector2f(size - gap, size - gap));
                sq.setPosition(faceX[f] + j * size, faceY[f] + i * size);
                RubiksCube::COLOR c = cube.getColor((RubiksCube::FACE)f, i, j);
                int cIdx = (int)c;
                if (cIdx >= 0 && cIdx < 6) sq.setFillColor(faceColors[cIdx]);
                else sq.setFillColor(sf::Color::White);
                sq.setOutlineThickness(1);
                sq.setOutlineColor(sf::Color::Black);
                window.draw(sq);
            }
        }
    }

    // Clean face labels positioned cleanly outside the faces
    vector<string> faceLabels = {"W", "G", "R", "B", "O", "Y"};
    for (int f = 0; f < 6; ++f) {
        sf::Text t(faceLabels[f], font, 18);
        t.setFillColor(sf::Color::Black);
        t.setStyle(sf::Text::Bold);

        float lx = faceX[f] + (faceSpan - t.getLocalBounds().width) / 2.0f;
        float ly;
        if (f == 0) ly = faceY[f] - 25;                  // Above U
        else if (f == 5) ly = faceY[f] + faceSpan + 5;   // Below D
        else ly = faceY[f] - 22;                         // Above horizontal faces

        t.setPosition(lx, ly);
        window.draw(t);
    }
}

// --- Draw move buttons ---
void drawMoveButtons(sf::RenderWindow& window, sf::Font& font, vector<sf::RectangleShape>& btns, vector<sf::Text>& btnLabels) {
    btns.clear();
    btnLabels.clear();
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 6; ++col) {
            int idx = row * 6 + col;
            sf::RectangleShape btn(sf::Vector2f(BUTTON_WIDTH, BUTTON_HEIGHT));
            btn.setPosition(BUTTON_START_X + col * (BUTTON_WIDTH + BUTTON_MARGIN),
                             BUTTON_START_Y + row * (BUTTON_HEIGHT + BUTTON_MARGIN));
            btn.setFillColor(sf::Color(70, 120, 200));
            btn.setOutlineThickness(2);
            btn.setOutlineColor(sf::Color::Black);
            btns.push_back(btn);

            sf::Text label(moveLabels[idx], font, 20);
            label.setFillColor(sf::Color::White);
            label.setStyle(sf::Text::Bold);
            sf::FloatRect bounds = label.getLocalBounds();
            label.setPosition(btn.getPosition().x + (BUTTON_WIDTH - bounds.width) / 2.0f - bounds.left,
                              btn.getPosition().y + (BUTTON_HEIGHT - bounds.height) / 2.0f - bounds.top);
            btnLabels.push_back(label);
        }
    }
}

// --- Draw dropdown ---
void drawDropdown(sf::RenderWindow& window, sf::Font& font) {
    sf::RectangleShape dropdown(sf::Vector2f(DROPDOWN_W, DROPDOWN_H));
    dropdown.setPosition(DROPDOWN_X, DROPDOWN_Y);
    dropdown.setFillColor(sf::Color(180, 200, 255));
    dropdown.setOutlineThickness(2);
    dropdown.setOutlineColor(sf::Color::Black);
    window.draw(dropdown);

    sf::Text solverText(solverNames[selectedSolver], font, 18);
    solverText.setPosition(DROPDOWN_X + 15, DROPDOWN_Y + 5);
    solverText.setFillColor(sf::Color::Black);
    window.draw(solverText);

    if (dropdownOpen) {
        for (size_t i = 0; i < solverNames.size(); ++i) {
            sf::RectangleShape opt(sf::Vector2f(DROPDOWN_W, DROPDOWN_H));
            opt.setPosition(DROPDOWN_X, DROPDOWN_Y + (i + 1) * DROPDOWN_H);
            opt.setFillColor(i == (size_t)selectedSolver ? sf::Color(160, 185, 245) : sf::Color(220, 230, 255));
            opt.setOutlineThickness(1);
            opt.setOutlineColor(sf::Color::Black);
            window.draw(opt);

            sf::Text optText(solverNames[i], font, 18);
            optText.setPosition(DROPDOWN_X + 15, DROPDOWN_Y + (i + 1) * DROPDOWN_H + 5);
            optText.setFillColor(sf::Color::Black);
            window.draw(optText);
        }
    }
}

// --- Draw main action buttons ---
void drawActionButtons(sf::RenderWindow& window, sf::Font& font, vector<sf::RectangleShape>& abtns, vector<sf::Text>& abtnLabels) {
    vector<string> actions = {"Scramble", "Reset", "Scan", "Solve"};
    abtns.clear();
    abtnLabels.clear();
    for (size_t i = 0; i < actions.size(); ++i) {
        sf::RectangleShape btn(sf::Vector2f(140, 42));
        btn.setPosition(DROPDOWN_X, 190 + i * 65);
        btn.setFillColor(sf::Color(70, 120, 200));
        btn.setOutlineThickness(2);
        btn.setOutlineColor(sf::Color::Black);
        abtns.push_back(btn);

        sf::Text label(actions[i], font, 20);
        label.setFillColor(sf::Color::White);
        label.setStyle(sf::Text::Bold);
        sf::FloatRect bounds = label.getLocalBounds();
        label.setPosition(btn.getPosition().x + (140 - bounds.width) / 2.0f - bounds.left,
                          btn.getPosition().y + (42 - bounds.height) / 2.0f - bounds.top);
        abtnLabels.push_back(label);
    }
}

// --- Load scanned cube file generated by OpenCV ---
bool loadScannedCube(RubiksCubeBitboard& cube, const string& filepath = "scanned_cube.txt") {
    ifstream infile(filepath);
    if (!infile.is_open()) return false;

    string line;
    for (int f = 0; f < 6; ++f) {
        if (!getline(infile, line) || line.length() < 9) return false;
        for (int i = 0; i < 9; ++i) {
            int row = i / 3;
            int col = i % 3;
            char c = line[i];
            RubiksCube::COLOR colEnum;
            switch(c) {
                case 'W': colEnum = RubiksCube::COLOR::WHITE; break;
                case 'G': colEnum = RubiksCube::COLOR::GREEN; break;
                case 'R': colEnum = RubiksCube::COLOR::RED; break;
                case 'B': colEnum = RubiksCube::COLOR::BLUE; break;
                case 'O': colEnum = RubiksCube::COLOR::ORANGE; break;
                case 'Y': colEnum = RubiksCube::COLOR::YELLOW; break;
                default:  colEnum = RubiksCube::COLOR::WHITE; break;
            }
            cube.setColor((RubiksCube::FACE)f, row, col, colEnum);
        }
    }
    return true;
}

// --- Animate solution ---
void animateSolution(RubiksCubeBitboard& cube, const vector<RubiksCube::MOVE>& moves,
                     sf::RenderWindow& window, sf::Font& font,
                     vector<sf::RectangleShape>& moveBtns, vector<sf::Text>& moveBtnLabels,
                     vector<sf::RectangleShape>& actionBtns, vector<sf::Text>& actionBtnLabels) {
    for (size_t step = 0; step < moves.size(); ++step) {
        cube.move(moves[step]);
        statusText = "Step " + to_string(step + 1) + "/" + to_string(moves.size()) + ": " + cube.getMove(moves[step]);

        window.clear(sf::Color(220, 220, 255));

        sf::Text title("2D Rubik's Cube Simulator", font, 32);
        title.setFillColor(sf::Color(40, 40, 100));
        title.setPosition(250, 30);
        window.draw(title);

        drawCube(window, font, cube);

        for (size_t i = 0; i < moveBtns.size(); ++i) {
            window.draw(moveBtns[i]);
            window.draw(moveBtnLabels[i]);
        }
        for (size_t i = 0; i < actionBtns.size(); ++i) {
            window.draw(actionBtns[i]);
            window.draw(actionBtnLabels[i]);
        }
        drawDropdown(window, font);

        sf::Text st(statusText, font, 18);
        st.setFillColor(sf::Color(40, 40, 100));
        st.setPosition(170, 485);
        window.draw(st);

        window.display();
        sf::sleep(sf::milliseconds(220));
    }
    statusText = "Solved in " + to_string(moves.size()) + " moves!";
}

int main() {
    sf::RenderWindow window(sf::VideoMode(920, 700), "2D Rubik's Cube Simulator");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.loadFromFile("arial.ttf") && !font.loadFromFile("GUI/arial.ttf") && !font.loadFromFile("../GUI/arial.ttf")) {
        cout << "Font not found!\n";
        return 1;
    }

    RubiksCubeBitboard cube;
    vector<sf::RectangleShape> moveBtns, actionBtns;
    vector<sf::Text> moveBtnLabels, actionBtnLabels;
    drawMoveButtons(window, font, moveBtns, moveBtnLabels);
    drawActionButtons(window, font, actionBtns, actionBtnLabels);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // --- Mouse Clicks ---
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mouse((float)event.mouseButton.x, (float)event.mouseButton.y);

                // Move buttons
                for (size_t i = 0; i < moveBtns.size(); ++i) {
                    if (moveBtns[i].getGlobalBounds().contains(mouse)) {
                        cube.move(moveEnums[i]);
                        statusText = "Move: " + moveLabels[i];
                    }
                }

                // Dropdown
                sf::FloatRect ddRect(DROPDOWN_X, DROPDOWN_Y, DROPDOWN_W, DROPDOWN_H);
                if (ddRect.contains(mouse)) {
                    dropdownOpen = !dropdownOpen;
                } else if (dropdownOpen) {
                    for (size_t i = 0; i < solverNames.size(); ++i) {
                        sf::FloatRect optRect(DROPDOWN_X, DROPDOWN_Y + (i + 1) * DROPDOWN_H, DROPDOWN_W, DROPDOWN_H);
                        if (optRect.contains(mouse)) {
                            selectedSolver = (int)i;
                            statusText = "Solver: " + solverNames[selectedSolver];
                            dropdownOpen = false;
                            break;
                        }
                    }
                    dropdownOpen = false;
                } else {
                    dropdownOpen = false;
                }

                // Action buttons
                for (size_t i = 0; i < actionBtns.size(); ++i) {
                    if (actionBtns[i].getGlobalBounds().contains(mouse)) {
                        if (i == 0) {
                            // Scramble
                            auto performed = cube.randomShuffleCube(8);
                            statusText = "Scrambled 8 moves";
                        }
                        else if (i == 1) {
                            // Reset
                            cube = RubiksCubeBitboard();
                            statusText = "Cube Reset";
                        }
                        else if (i == 2) {
                            // Scan from webcam (OpenCV)
                            statusText = "Scanning with OpenCV webcam...";
                            window.clear(sf::Color(220, 220, 255));
                            window.display();

                            cout << "Launching OpenCV webcam scanner..." << endl;
                            int ret = system("python Vision/cube_scanner.py --output scanned_cube.txt");
                            if (ret != 0) {
                                cout << "Webcam unavailable, running mock scan..." << endl;
                                system("python Vision/cube_scanner.py --mock --output scanned_cube.txt");
                            }

                            if (loadScannedCube(cube, "scanned_cube.txt")) {
                                statusText = "Scanned cube loaded successfully!";
                            } else {
                                statusText = "Scan cancelled or failed.";
                            }
                        }
                        else if (i == 3) {
                            // Solve
                            if (cube.isSolved()) {
                                statusText = "Cube is already solved!";
                                continue;
                            }

                            statusText = "Solving with " + solverNames[selectedSolver] + "...";
                            window.clear(sf::Color(220, 220, 255));
                            window.display();

                            vector<RubiksCube::MOVE> solution;
                            if (selectedSolver == 0) {
                                BFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube);
                                solution = solver.solve();
                            } else if (selectedSolver == 1) {
                                DFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 8);
                                solution = solver.solve();
                            } else if (selectedSolver == 2) {
                                IDDFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 7);
                                solution = solver.solve();
                            } else if (selectedSolver == 3) {
                                string fileName = "Databases/cornerDepth5V1.txt";
                                IDAstarSolver<RubiksCubeBitboard, HashBitboard> solver(cube, fileName);
                                solution = solver.solve();
                            }

                            if (!solution.empty()) {
                                animateSolution(cube, solution, window, font, moveBtns, moveBtnLabels, actionBtns, actionBtnLabels);
                            } else {
                                statusText = "No solution within search depth.";
                            }
                        }
                    }
                }
            }
        }

        window.clear(sf::Color(220, 220, 255));

        sf::Text title("2D Rubik's Cube Simulator", font, 32);
        title.setFillColor(sf::Color(40, 40, 100));
        title.setPosition(250, 30);
        window.draw(title);

        drawCube(window, font, cube);

        drawMoveButtons(window, font, moveBtns, moveBtnLabels);
        for (size_t i = 0; i < moveBtns.size(); ++i) {
            window.draw(moveBtns[i]);
            window.draw(moveBtnLabels[i]);
        }

        drawActionButtons(window, font, actionBtns, actionBtnLabels);
        for (size_t i = 0; i < actionBtns.size(); ++i) {
            window.draw(actionBtns[i]);
            window.draw(actionBtnLabels[i]);
        }

        drawDropdown(window, font);

        sf::Text st(statusText, font, 18);
        st.setFillColor(sf::Color(40, 40, 100));
        st.setPosition(170, 485);
        window.draw(st);

        window.display();
    }
    return 0;
}
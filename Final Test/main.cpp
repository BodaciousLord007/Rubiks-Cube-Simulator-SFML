//
// Created by Lakshya Mittal on 17-12-2021.
//

#include <bits/stdc++.h>
#include "Model/RubiksCube3dArray.cpp"
#include "Model/RubiksCube1dArray.cpp"
#include <thread>
//#include "RubiksCubeBitboard.h"
#include "Solver/DFSSolver.h"
#include "Solver/BFSSolver.h"
#include "Solver/IDDFSSolver.h"
#include "Solver/IDAstarSolver.h"
//#include "PatternDatabases/CornerPatternDatabase.h"
#include "PatternDatabases/CornerDBMaker.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

// --- UI Constants ---
const int BUTTON_WIDTH = 60, BUTTON_HEIGHT = 40, BUTTON_MARGIN = 10;
const int BUTTON_START_X = 180, BUTTON_START_Y = 550;
const int DROPDOWN_X = 700, DROPDOWN_Y = 100, DROPDOWN_W = 120, DROPDOWN_H = 30;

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
int selectedSolver = 0;
bool dropdownOpen = false;

// --- Cube Drawing Colors ---
vector<sf::Color> faceColors = {
    sf::Color::White, sf::Color::Green, sf::Color::Red,
    sf::Color::Blue, sf::Color(255,140,0), sf::Color::Yellow
};

// --- Draw the cube in cross layout ---
void drawCube(sf::RenderWindow& window, RubiksCubeBitboard& cube) {
    int size = 40, gap = 2, startX = 350, startY = 120;
    // Face positions: U, L, F, R, B, D
    int faceX[6] = {startX + size, startX, startX + size, startX + 2*size, startX + 3*size, startX + size};
    int faceY[6] = {startY, startY + size, startY + size, startY + size, startY + size, startY + 2*size};
    for (int f = 0; f < 6; ++f) {
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                sf::RectangleShape sq(sf::Vector2f(size-gap, size-gap));
                sq.setPosition(faceX[f] + j*size, faceY[f] + i*size);
                RubiksCube::COLOR c = cube.getColor((RubiksCube::FACE)f, i, j);
                sq.setFillColor(faceColors[(int)c]);
                sq.setOutlineThickness(1);
                sq.setOutlineColor(sf::Color::Black);
                window.draw(sq);
            }
    }
    // Face labels
    sf::Font font;
    font.loadFromFile("arial.ttf");
    vector<string> faceLabels = {"W", "O", "G", "R", "B", "Y"};
    for (int f = 0; f < 6; ++f) {
        sf::Text t(faceLabels[f], font, 18);
        t.setFillColor(sf::Color::Black);
        t.setPosition(faceX[f] + 40, faceY[f] - 25);
        if (f == 2) t.setPosition(faceX[f] + 40, faceY[f] + 120); // F
        if (f == 5) t.setPosition(faceX[f] + 40, faceY[f] + 120); // D
        window.draw(t);
    }
}

// --- Draw move buttons ---
void drawMoveButtons(sf::RenderWindow& window, sf::Font& font, vector<sf::RectangleShape>& btns, vector<sf::Text>& btnLabels) {
    btns.clear(); btnLabels.clear();
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 6; ++col) {
            int idx = row*6 + col;
            sf::RectangleShape btn(sf::Vector2f(BUTTON_WIDTH, BUTTON_HEIGHT));
            btn.setPosition(BUTTON_START_X + col*(BUTTON_WIDTH+BUTTON_MARGIN), BUTTON_START_Y + row*(BUTTON_HEIGHT+BUTTON_MARGIN));
            btn.setFillColor(sf::Color(70,120,200));
            btn.setOutlineThickness(2);
            btn.setOutlineColor(sf::Color::Black);
            btns.push_back(btn);

            sf::Text label(moveLabels[idx], font, 20);
            label.setFillColor(sf::Color::White);
            label.setPosition(btn.getPosition().x + 15, btn.getPosition().y + 5);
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
    solverText.setPosition(DROPDOWN_X + 10, DROPDOWN_Y + 5);
    solverText.setFillColor(sf::Color::Black);
    window.draw(solverText);

    if (dropdownOpen) {
        for (int i = 0; i < solverNames.size(); ++i) {
            sf::RectangleShape opt(sf::Vector2f(DROPDOWN_W, DROPDOWN_H));
            opt.setPosition(DROPDOWN_X, DROPDOWN_Y + (i+1)*DROPDOWN_H);
            opt.setFillColor(sf::Color(220, 230, 255));
            opt.setOutlineThickness(1);
            opt.setOutlineColor(sf::Color::Black);
            window.draw(opt);

            sf::Text optText(solverNames[i], font, 18);
            optText.setPosition(DROPDOWN_X + 10, DROPDOWN_Y + (i+1)*DROPDOWN_H + 5);
            optText.setFillColor(sf::Color::Black);
            window.draw(optText);
        }
    }
}

// --- Draw main action buttons ---
void drawActionButtons(sf::RenderWindow& window, sf::Font& font, vector<sf::RectangleShape>& abtns, vector<sf::Text>& abtnLabels) {
    vector<string> actions = {"Scramble", "Reset", "Scan", "Solve"};
    abtns.clear(); abtnLabels.clear();
    for (int i = 0; i < actions.size(); ++i) {
        sf::RectangleShape btn(sf::Vector2f(120, 40));
        btn.setPosition(700, 200 + i*70);
        btn.setFillColor(sf::Color(70,120,200));
        btn.setOutlineThickness(2);
        btn.setOutlineColor(sf::Color::Black);
        abtns.push_back(btn);

        sf::Text label(actions[i], font, 20);
        label.setFillColor(sf::Color::White);
        label.setPosition(btn.getPosition().x + 10, btn.getPosition().y + 5);
        abtnLabels.push_back(label);
    }
}

// --- Scramble cube ---
void scrambleCube(RubiksCubeBitboard& cube, int moves = 20) {
    auto performed = cube.randomShuffleCube(moves);
}

// --- Reset cube ---
void resetCube(RubiksCubeBitboard& cube) {
    cube = RubiksCubeBitboard();
}

// --- Animate solution ---
void animateSolution(RubiksCubeBitboard& cube, const vector<RubiksCube::MOVE>& moves, sf::RenderWindow& window, sf::Font& font) {
    for (auto move : moves) {
        cube.move(move);
        window.clear(sf::Color(220, 220, 255));
        sf::Text title("2D Rubik's Cube Simulator", font, 32);
        title.setFillColor(sf::Color(40, 40, 100));
        title.setPosition(250, 30);
        window.draw(title);
        drawCube(window, cube);
        window.display();
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(900, 700), "2D Rubik's Cube Simulator");
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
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

            // --- Move Button Clicks ---
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mouse(event.mouseButton.x, event.mouseButton.y);

                // Move buttons
                for (int i = 0; i < moveBtns.size(); ++i) {
                    if (moveBtns[i].getGlobalBounds().contains(mouse)) {
                        cube.move(moveEnums[i]);
                    }
                }

                // Dropdown
                sf::FloatRect ddRect(DROPDOWN_X, DROPDOWN_Y, DROPDOWN_W, DROPDOWN_H);
                if (ddRect.contains(mouse)) {
                    dropdownOpen = !dropdownOpen;
                } else if (dropdownOpen) {
                    for (int i = 0; i < solverNames.size(); ++i) {
                        sf::FloatRect optRect(DROPDOWN_X, DROPDOWN_Y + (i+1)*DROPDOWN_H, DROPDOWN_W, DROPDOWN_H);
                        if (optRect.contains(mouse)) {
                            selectedSolver = i;
                            dropdownOpen = false;
                        }
                    }
                } else {
                    dropdownOpen = false;
                }

                // Action buttons
                for (int i = 0; i < actionBtns.size(); ++i) {
                    if (actionBtns[i].getGlobalBounds().contains(mouse)) {
                        if (i == 0) scrambleCube(cube, 20);
                        if (i == 1) resetCube(cube);
                        if (i == 2) {/* Scan: implement if you want */}
                        if (i == 3) {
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
                            animateSolution(cube, solution, window, font);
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

        drawCube(window, cube);

        drawMoveButtons(window, font, moveBtns, moveBtnLabels);
        for (int i = 0; i < moveBtns.size(); ++i) {
            window.draw(moveBtns[i]);
            window.draw(moveBtnLabels[i]);
        }

        drawActionButtons(window, font, actionBtns, actionBtnLabels);
        for (int i = 0; i < actionBtns.size(); ++i) {
            window.draw(actionBtns[i]);
            window.draw(actionBtnLabels[i]);
        }

        drawDropdown(window, font);

        window.display();
    }
    return 0;
}
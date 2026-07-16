#include <SFML/Graphics.hpp>
#include <vector>
#include <array>
#include <string>
#include <ctime>
#include <cstdlib>
#include <tuple>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>

// Include the core model and solver implementations
#include "../Model/RubiksCube.h"
#include "../Model/RubiksCubeBitboard.cpp"
#include "../Solver/DFSSolver_Optimized.h"
#include "../Solver/BFSSolver_Optimized.h"
#include "../Solver/IDDFSSolver_Optimized.h"
#include "../Solver/IDAstarSolver.h"

using namespace std;

// Color arrays for GUI
const sf::Color COLORS[6] = {
    sf::Color::White,    // White
    sf::Color::Yellow,   // Yellow
    sf::Color::Red,      // Red
    sf::Color(255,140,0),// Orange
    sf::Color::Blue,     // Blue
    sf::Color::Green     // Green
};

const char* COLOR_NAMES[6] = {"W", "Y", "R", "O", "B", "G"};

// Button struct
struct Button {
    sf::RectangleShape rect;
    sf::Text label;
    std::string action;
    bool enabled;
    
    Button() : enabled(true) {}
};

// GUI Cube class that wraps the core RubiksCubeBitboard
class GUICube {
private:
    RubiksCubeBitboard cube;
    
    // Convert core model colors to GUI colors
    int colorToIndex(RubiksCube::COLOR color) const {
        switch (color) {
            case RubiksCube::COLOR::WHITE: return 0;
            case RubiksCube::COLOR::YELLOW: return 1;
            case RubiksCube::COLOR::RED: return 2;
            case RubiksCube::COLOR::ORANGE: return 3;
            case RubiksCube::COLOR::BLUE: return 4;
            case RubiksCube::COLOR::GREEN: return 5;
        }
        return 0;
    }
    
public:
    GUICube() : cube() {}
    
    void reset() {
        cube = RubiksCubeBitboard();
    }
    
    void scramble(int moves = 20) {
        cube.randomShuffleCube(moves);
    }
    
    bool isSolved() const {
        return cube.isSolved();
    }
    
    // Get color for GUI display
    int getFaceColor(RubiksCube::FACE face, int row, int col) const {
        return colorToIndex(cube.getColor(face, row, col));
    }
    
    // Apply a move
    void doMove(RubiksCube::MOVE move) {
        cube.move(move);
    }
    
    // Apply a sequence of moves
    void applyMoves(const vector<RubiksCube::MOVE>& moves) {
        for (auto move : moves) {
            cube.move(move);
        }
    }
    
    // Get the underlying cube for solvers
    const RubiksCubeBitboard& getCube() const {
        return cube;
    }
    
    // Set cube state from another cube
    void setCube(const RubiksCubeBitboard& newCube) {
        cube = newCube;
    }
    
    // Print current state to console
    void printState() const {
        cube.print();
    }
};

// Optimized Solver wrapper class
class SolverWrapper {
private:
    GUICube& guiCube;
    vector<RubiksCube::MOVE> solution;
    bool solving;
    string solverType;
    
public:
    SolverWrapper(GUICube& cube) : guiCube(cube), solving(false) {}
    
    bool isSolving() const { return solving; }
    const vector<RubiksCube::MOVE>& getSolution() const { return solution; }
    string getSolverType() const { return solverType; }
    
    void solveDFS(int maxDepth = 8) {
        solving = true;
        solverType = "DFS (Optimized)";
        
        // Run solver in a separate thread to avoid blocking GUI
        thread([this, maxDepth]() {
            try {
                cout << "Starting optimized DFS solver with depth " << maxDepth << "..." << endl;
                auto start = chrono::high_resolution_clock::now();
                
                DFSSolverOptimized<RubiksCubeBitboard, HashBitboard> solver(guiCube.getCube(), maxDepth);
                solution = solver.solve();
                
                auto end = chrono::high_resolution_clock::now();
                auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
                
                cout << "DFS Solver completed in " << duration.count() << "ms" << endl;
                cout << "Solution length: " << solution.size() << " moves" << endl;
                
                solving = false;
            } catch (const exception& e) {
                cout << "DFS Solver error: " << e.what() << endl;
                solving = false;
            }
        }).detach();
    }
    
    void solveBFS() {
        solving = true;
        solverType = "BFS (Optimized)";
        
        thread([this]() {
            try {
                cout << "Starting optimized BFS solver..." << endl;
                auto start = chrono::high_resolution_clock::now();
                
                BFSSolverOptimized<RubiksCubeBitboard, HashBitboard> solver(guiCube.getCube(), 500000);
                solution = solver.solve();
                
                auto end = chrono::high_resolution_clock::now();
                auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
                
                cout << "BFS Solver completed in " << duration.count() << "ms" << endl;
                cout << "Solution length: " << solution.size() << " moves" << endl;
                
                solving = false;
            } catch (const exception& e) {
                cout << "BFS Solver error: " << e.what() << endl;
                solving = false;
            }
        }).detach();
    }
    
    void solveIDDFS(int maxDepth = 7) {
        solving = true;
        solverType = "IDDFS (Optimized)";
        
        thread([this, maxDepth]() {
            try {
                cout << "Starting optimized IDDFS solver with max depth " << maxDepth << "..." << endl;
                auto start = chrono::high_resolution_clock::now();
                
                IDDFSSolverOptimized<RubiksCubeBitboard, HashBitboard> solver(guiCube.getCube(), maxDepth);
                solution = solver.solve();
                
                auto end = chrono::high_resolution_clock::now();
                auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
                
                cout << "IDDFS Solver completed in " << duration.count() << "ms" << endl;
                cout << "Solution length: " << solution.size() << " moves" << endl;
                
                solving = false;
            } catch (const exception& e) {
                cout << "IDDFS Solver error: " << e.what() << endl;
                solving = false;
            }
        }).detach();
    }
    
    void solveIDAstar(const string& dbPath = "") {
        solving = true;
        solverType = "IDA*";
        
        thread([this, dbPath]() {
            try {
                cout << "Starting IDA* solver..." << endl;
                auto start = chrono::high_resolution_clock::now();
                
                // Use default database path if none provided
                string finalPath = dbPath.empty() ? "../Databases/cornerDepth5V1.txt" : dbPath;
                IDAstarSolver<RubiksCubeBitboard, HashBitboard> solver(guiCube.getCube(), finalPath);
                solution = solver.solve();
                
                auto end = chrono::high_resolution_clock::now();
                auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
                
                cout << "IDA* Solver completed in " << duration.count() << "ms" << endl;
                cout << "Solution length: " << solution.size() << " moves" << endl;
                
                solving = false;
            } catch (const exception& e) {
                cout << "IDA* Solver error: " << e.what() << endl;
                solving = false;
            }
        }).detach();
    }
    
    void clearSolution() {
        solution.clear();
    }
};

// Button creation helper
Button makeButton(const sf::Font& font, const std::string& label, float x, float y, float w, float h, const std::string& action) {
    Button btn;
    btn.rect.setPosition(x, y);
    btn.rect.setSize({w, h});
    btn.rect.setFillColor(sf::Color(70, 120, 200));
    btn.rect.setOutlineColor(sf::Color::Black);
    btn.rect.setOutlineThickness(2);
    btn.label.setFont(font);
    btn.label.setString(label);
    btn.label.setCharacterSize(18);
    btn.label.setFillColor(sf::Color::White);
    sf::FloatRect textRect = btn.label.getLocalBounds();
    btn.label.setOrigin(textRect.left + textRect.width/2, textRect.top + textRect.height/2);
    btn.label.setPosition(x + w/2, y + h/2);
    btn.action = action;
    btn.enabled = true;
    return btn;
}

int main() {
    srand((unsigned)time(0));
    sf::RenderWindow window(sf::VideoMode(1000, 800), "Rubik's Cube Solver - Optimized GUI");
    window.setFramerateLimit(60);

    // Load font
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            cout << "Failed to load font!" << endl;
            return 1;
        }
    }

    // Initialize cube and solver
    GUICube cube;
    SolverWrapper solver(cube);
    
    // Cube net layout (cross)
    const int S = 45; // Slightly larger squares
    const int ox = 250, oy = 120;
    std::vector<std::tuple<RubiksCube::FACE, int, int>> facePos = {
        {RubiksCube::FACE::UP, 3, 0},      // Top
        {RubiksCube::FACE::LEFT, 0, 3},    // Left
        {RubiksCube::FACE::FRONT, 3, 3},   // Center
        {RubiksCube::FACE::RIGHT, 6, 3},   // Right
        {RubiksCube::FACE::BACK, 9, 3},    // Far right
        {RubiksCube::FACE::DOWN, 3, 6}     // Bottom
    };

    bool showSolverOptions = false;
    bool autoPlaySolution = false;
    int currentMoveIndex = 0;
    sf::Clock moveClock;
    sf::Clock solveClock;
    
    // Control buttons
    std::vector<Button> buttons;
    std::vector<Button> solverButtons;
    std::vector<Button> moveButtons;
    
    // Move buttons (18 moves)
    std::vector<std::string> moveLabels = {
        "L", "L'", "L2", "R", "R'", "R2",
        "U", "U'", "U2", "D", "D'", "D2",
        "F", "F'", "F2", "B", "B'", "B2"
    };
    
    // Create move buttons in a grid
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 3; ++j) {
            int idx = i * 3 + j;
            float x = 50 + j * 80;
            float y = 600 + i * 50;
            moveButtons.push_back(makeButton(font, moveLabels[idx], x, y, 70, 40, moveLabels[idx]));
        }
    }
    
    // Control buttons
    int rightX = 750, rightY = 100, btnW = 120, btnH = 45, btnGap = 20;
    buttons.push_back(makeButton(font, "Scramble", rightX, rightY, btnW, btnH, "SCRAMBLE"));
    buttons.push_back(makeButton(font, "Reset", rightX, rightY+btnH+btnGap, btnW, btnH, "RESET"));
    buttons.push_back(makeButton(font, "Print State", rightX, rightY+2*(btnH+btnGap), btnW, btnH, "PRINT"));
    buttons.push_back(makeButton(font, "Solve", rightX, rightY+3*(btnH+btnGap), btnW, btnH, "SOLVE"));
    buttons.push_back(makeButton(font, "Auto Play", rightX, rightY+4*(btnH+btnGap), btnW, btnH, "AUTOPLAY"));
    
    // Solver option buttons
    int solverBtnW = 100, solverBtnH = 35, solverBtnGap = 15;
    int solverStartY = rightY+5*(btnH+btnGap)+20;
    auto makeSolverButton = [&](const std::string& label, int y, const std::string& action) {
        Button btn = makeButton(font, label, rightX+10, y, solverBtnW, solverBtnH, action);
        btn.rect.setFillColor(sf::Color(120, 180, 80));
        btn.label.setCharacterSize(14);
        sf::FloatRect textRect = btn.label.getLocalBounds();
        btn.label.setOrigin(textRect.left + textRect.width/2, textRect.top + textRect.height/2);
        btn.label.setPosition(btn.rect.getPosition().x + solverBtnW/2, btn.rect.getPosition().y + solverBtnH/2);
        return btn;
    };
    solverButtons.push_back(makeSolverButton("DFS (Fast)", solverStartY, "DFS_SOLVE"));
    solverButtons.push_back(makeSolverButton("BFS (Optimal)", solverStartY+solverBtnH+solverBtnGap, "BFS_SOLVE"));
    solverButtons.push_back(makeSolverButton("IDDFS (Balanced)", solverStartY+2*(solverBtnH+solverBtnGap), "IDDFS_SOLVE"));
    solverButtons.push_back(makeSolverButton("IDA* (Advanced)", solverStartY+3*(solverBtnH+solverBtnGap), "IDASTAR_SOLVE"));

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mouse(event.mouseButton.x, event.mouseButton.y);
                
                // Check control buttons
                for (auto& btn : buttons) {
                    if (btn.enabled && btn.rect.getGlobalBounds().contains(mouse)) {
                        if (btn.action == "SCRAMBLE") {
                            cube.scramble();
                            solver.clearSolution();
                            autoPlaySolution = false;
                        }
                        else if (btn.action == "RESET") {
                            cube.reset();
                            solver.clearSolution();
                            autoPlaySolution = false;
                        }
                        else if (btn.action == "PRINT") {
                            cube.printState();
                        }
                        else if (btn.action == "SOLVE") {
                            showSolverOptions = !showSolverOptions;
                        }
                        else if (btn.action == "AUTOPLAY") {
                            autoPlaySolution = !autoPlaySolution;
                            currentMoveIndex = 0;
                            moveClock.restart();
                        }
                    }
                }
                
                // Check solver buttons
                if (showSolverOptions) {
                    for (auto& btn : solverButtons) {
                        if (btn.enabled && btn.rect.getGlobalBounds().contains(mouse)) {
                            if (btn.action == "DFS_SOLVE") {
                                cout << "Starting optimized DFS solver..." << endl;
                                solver.solveDFS(8);
                            }
                            else if (btn.action == "BFS_SOLVE") {
                                cout << "Starting optimized BFS solver..." << endl;
                                solver.solveBFS();
                            }
                            else if (btn.action == "IDDFS_SOLVE") {
                                cout << "Starting optimized IDDFS solver..." << endl;
                                solver.solveIDDFS(7);
                            }
                            else if (btn.action == "IDASTAR_SOLVE") {
                                cout << "Starting IDA* solver..." << endl;
                                solver.solveIDAstar();
                            }
                            showSolverOptions = false;
                        }
                    }
                }
                
                // Check move buttons
                for (auto& btn : moveButtons) {
                    if (btn.enabled && btn.rect.getGlobalBounds().contains(mouse)) {
                        for (int i = 0; i < 18; ++i) {
                            if (btn.action == moveLabels[i]) {
                                cube.doMove(static_cast<RubiksCube::MOVE>(i));
                                break;
                            }
                        }
                    }
                }
            }
        }
        
        // Auto-play solution
        if (autoPlaySolution && !solver.getSolution().empty() && moveClock.getElapsedTime().asMilliseconds() > 800) {
            if (currentMoveIndex < solver.getSolution().size()) {
                cube.doMove(solver.getSolution()[currentMoveIndex]);
                currentMoveIndex++;
                moveClock.restart();
            } else {
                autoPlaySolution = false;
                cout << "Solution completed! Total moves: " << solver.getSolution().size() << endl;
            }
        }
        
        window.clear(sf::Color(240, 240, 255));

        // Draw cube net
        for (size_t idx = 0; idx < facePos.size(); ++idx) {
            RubiksCube::FACE face;
            int fx, fy;
            std::tie(face, fx, fy) = facePos[idx];
            
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    sf::RectangleShape sq({(float)S-2, (float)S-2});
                    sq.setPosition(ox+S*fx+S*j, oy+S*fy+S*i);
                    sq.setFillColor(COLORS[cube.getFaceColor(face, i, j)]);
                    sq.setOutlineColor(sf::Color::Black);
                    sq.setOutlineThickness(2);
                    window.draw(sq);
                }
            }
            
            // Draw face labels
            sf::Text t(COLOR_NAMES[cube.getFaceColor(face, 0, 0)], font, 16);
            t.setFillColor(sf::Color::Black);
            t.setOrigin(t.getLocalBounds().width/2, 0);
            t.setPosition(ox + S*fx + 1.5*S, oy + S*fy - 25);
            window.draw(t);
        }

        // Draw buttons
        for (auto& btn : buttons) {
            if (btn.enabled) {
                window.draw(btn.rect);
                window.draw(btn.label);
            }
        }
        
        if (showSolverOptions) {
            for (auto& btn : solverButtons) {
                if (btn.enabled) {
                    window.draw(btn.rect);
                    window.draw(btn.label);
                }
            }
        }
        
        for (auto& btn : moveButtons) {
            if (btn.enabled) {
                window.draw(btn.rect);
                window.draw(btn.label);
            }
        }

        // Draw status information
        sf::Text title("Rubik's Cube Solver - Optimized GUI", font, 24);
        title.setFillColor(sf::Color(30, 60, 160));
        title.setPosition(50, 30);
        window.draw(title);
        
        // Status text
        string statusText = "Status: ";
        if (solver.isSolving()) {
            statusText += "Solving with " + solver.getSolverType() + "...";
        } else if (autoPlaySolution) {
            statusText += "Auto-playing solution (" + to_string(currentMoveIndex) + "/" + to_string(solver.getSolution().size()) + ")";
        } else if (cube.isSolved()) {
            statusText += "Cube is solved!";
        } else {
            statusText += "Ready";
        }
        
        sf::Text status(statusText, font, 16);
        status.setFillColor(sf::Color::Black);
        status.setPosition(50, 70);
        window.draw(status);
        
        // Solution info
        if (!solver.getSolution().empty()) {
            string solutionText = "Solution: " + to_string(solver.getSolution().size()) + " moves";
            sf::Text solutionInfo(solutionText, font, 14);
            solutionInfo.setFillColor(sf::Color(0, 100, 0));
            solutionInfo.setPosition(50, 95);
            window.draw(solutionInfo);
        }

        window.display();
    }
    return 0;
} 
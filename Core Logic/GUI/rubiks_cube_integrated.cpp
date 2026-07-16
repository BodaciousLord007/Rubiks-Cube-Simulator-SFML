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

using namespace std;

// Colors for console output
enum Color {
    WHITE = 15,
    YELLOW = 14,
    RED = 12,
    ORANGE = 6,
    BLUE = 9,
    GREEN = 10,
    BLACK = 0
};

// Face colors
enum FaceColor {
    WHITE_FACE = 0,
    YELLOW_FACE = 1,
    RED_FACE = 2,
    ORANGE_FACE = 3,
    BLUE_FACE = 4,
    GREEN_FACE = 5
};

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

// Move types matching the solver's MOVE enum
enum MoveType {
    L, LPRIME, L2,
    R, RPRIME, R2,
    U, UPRIME, U2,
    D, DPRIME, D2,
    F, FPRIME, F2,
    B, BPRIME, B2
};

// Button struct
struct Button {
    sf::RectangleShape rect;
    sf::Text label;
    std::string action;
};

// Simple Cube class for GUI (compatible with solvers)
class SimpleCube {
public:
    // 6 faces, each 3x3
    std::array<std::array<std::array<int, 3>, 3>, 6> faces;
    
    SimpleCube() { reset(); }
    
    void reset() {
        for (int f = 0; f < 6; ++f)
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    faces[f][i][j] = f;
    }
    
    void scramble() {
        srand(time(0));
        for (int i = 0; i < 30; i++) {
            int randomMove = rand() % 18;
            doMove(randomMove);
        }
    }
    
    bool isSolved() const {
        for (int face = 0; face < 6; face++) {
            int color = faces[face][0][0];
            for (int row = 0; row < 3; row++) {
                for (int col = 0; col < 3; col++) {
                    if (faces[face][row][col] != color) {
                        return false;
                    }
                }
            }
        }
        return true;
    }
    
    void doMove(int move) {
        switch(move) {
            case 0: rotateFace(WHITE_FACE, true);  rotateF(); break;
            case 1: rotateFace(WHITE_FACE, false); rotateF(); rotateF(); rotateF(); break;
            case 2: rotateFace(WHITE_FACE, true);  rotateF(); rotateF(); break;
            case 3: rotateFace(GREEN_FACE, true);  rotateR(); break;
            case 4: rotateFace(GREEN_FACE, false); rotateR(); rotateR(); rotateR(); break;
            case 5: rotateFace(GREEN_FACE, true);  rotateR(); rotateR(); break;
            case 6: rotateFace(RED_FACE, true);    rotateU(); break;
            case 7: rotateFace(RED_FACE, false);   rotateU(); rotateU(); rotateU(); break;
            case 8: rotateFace(RED_FACE, true);    rotateU(); rotateU(); break;
            case 9: rotateFace(ORANGE_FACE, true); rotateD(); break;
            case 10:rotateFace(ORANGE_FACE, false);rotateD(); rotateD(); rotateD(); break;
            case 11:rotateFace(ORANGE_FACE, true); rotateD(); rotateD(); break;
            case 12:rotateFace(BLUE_FACE, true);   rotateL(); break;
            case 13:rotateFace(BLUE_FACE, false);  rotateL(); rotateL(); rotateL(); break;
            case 14:rotateFace(BLUE_FACE, true);   rotateL(); rotateL(); break;
            case 15:rotateFace(YELLOW_FACE, true); rotateB(); break;
            case 16:rotateFace(YELLOW_FACE, false);rotateB(); rotateB(); rotateB(); break;
            case 17:rotateFace(YELLOW_FACE, true); rotateB(); rotateB(); break;
        }
    }
    
    // Apply a sequence of moves
    void applyMoves(const vector<int>& moves) {
        for (int move : moves) {
            doMove(move);
        }
    }
    
private:
    void rotateFace(int f, bool cw) {
        auto& m = faces[f];
        std::array<std::array<int,3>,3> t = m;
        if (cw) {
            for (int i=0; i<3; ++i) for (int j=0; j<3; ++j) m[j][2-i] = t[i][j];
        } else {
            for (int i=0; i<3; ++i) for (int j=0; j<3; ++j) m[2-j][i] = t[i][j];
        }
    }
    
    void rotateF() {
        int t[3];
        for (int i=0; i<3; ++i) t[i]=faces[RED_FACE][2][i];
        for (int i=0; i<3; ++i) faces[RED_FACE][2][i]=faces[BLUE_FACE][2-i][2];
        for (int i=0; i<3; ++i) faces[BLUE_FACE][i][2]=faces[ORANGE_FACE][0][2-i];
        for (int i=0; i<3; ++i) faces[ORANGE_FACE][0][i]=faces[GREEN_FACE][i][0];
        for (int i=0; i<3; ++i) faces[GREEN_FACE][i][0]=t[i];
    }
    
    void rotateR() {
        int t[3];
        for (int i=0; i<3; ++i) t[i]=faces[RED_FACE][i][2];
        for (int i=0; i<3; ++i) faces[RED_FACE][i][2]=faces[WHITE_FACE][i][2];
        for (int i=0; i<3; ++i) faces[WHITE_FACE][i][2]=faces[YELLOW_FACE][2-i][0];
        for (int i=0; i<3; ++i) faces[YELLOW_FACE][i][0]=faces[ORANGE_FACE][2-i][2];
        for (int i=0; i<3; ++i) faces[ORANGE_FACE][i][2]=t[i];
    }
    
    void rotateU() {
        int t[3];
        for (int i=0; i<3; ++i) t[i]=faces[WHITE_FACE][0][i];
        for (int i=0; i<3; ++i) faces[WHITE_FACE][0][i]=faces[GREEN_FACE][0][i];
        for (int i=0; i<3; ++i) faces[GREEN_FACE][0][i]=faces[YELLOW_FACE][0][i];
        for (int i=0; i<3; ++i) faces[YELLOW_FACE][0][i]=faces[BLUE_FACE][0][i];
        for (int i=0; i<3; ++i) faces[BLUE_FACE][0][i]=t[i];
    }
    
    void rotateB() {
        int t[3];
        for (int i=0; i<3; ++i) t[i]=faces[RED_FACE][0][i];
        for (int i=0; i<3; ++i) faces[RED_FACE][0][i]=faces[GREEN_FACE][2-i][2];
        for (int i=0; i<3; ++i) faces[GREEN_FACE][i][2]=faces[ORANGE_FACE][2][2-i];
        for (int i=0; i<3; ++i) faces[ORANGE_FACE][2][i]=faces[BLUE_FACE][i][0];
        for (int i=0; i<3; ++i) faces[BLUE_FACE][i][0]=t[i];
    }
    
    void rotateL() {
        int t[3];
        for (int i=0; i<3; ++i) t[i]=faces[RED_FACE][i][0];
        for (int i=0; i<3; ++i) faces[RED_FACE][i][0]=faces[ORANGE_FACE][i][0];
        for (int i=0; i<3; ++i) faces[ORANGE_FACE][i][0]=faces[YELLOW_FACE][2-i][2];
        for (int i=0; i<3; ++i) faces[YELLOW_FACE][i][2]=faces[WHITE_FACE][2-i][0];
        for (int i=0; i<3; ++i) faces[WHITE_FACE][i][0]=t[i];
    }
    
    void rotateD() {
        int t[3];
        for (int i=0; i<3; ++i) t[i]=faces[WHITE_FACE][2][i];
        for (int i=0; i<3; ++i) faces[WHITE_FACE][2][i]=faces[BLUE_FACE][2][i];
        for (int i=0; i<3; ++i) faces[BLUE_FACE][2][i]=faces[YELLOW_FACE][2][i];
        for (int i=0; i<3; ++i) faces[YELLOW_FACE][2][i]=faces[GREEN_FACE][2][i];
        for (int i=0; i<3; ++i) faces[GREEN_FACE][2][i]=t[i];
    }
};

// Solver implementations (simplified versions for GUI integration)
class DFSSolver {
private:
    SimpleCube cube;
    vector<int> moves;
    int max_search_depth;
    
    bool dfs(int dep) {
        if (cube.isSolved()) return true;
        if (dep > max_search_depth) return false;
        
        for (int i = 0; i < 18; i++) {
            cube.doMove(i);
            moves.push_back(i);
            if (dfs(dep + 1)) return true;
            moves.pop_back();
            // Undo the move
            cube.doMove(i);
            cube.doMove(i);
            cube.doMove(i);
        }
        return false;
    }
    
public:
    DFSSolver(SimpleCube _cube, int _max_search_depth = 8) : cube(_cube), max_search_depth(_max_search_depth) {}
    
    vector<int> solve() {
        moves.clear();
        dfs(1);
        return moves;
    }
};

class BFSSolver {
private:
    SimpleCube cube;
    vector<int> moves;
    
public:
    BFSSolver(SimpleCube _cube) : cube(_cube) {}
    
    vector<int> solve() {
        // Simplified BFS - for full implementation, you'd need state hashing
        // This is a basic version that works for simple cases
        moves.clear();
        
        // For now, return empty (full BFS requires complex state management)
        // In a real implementation, you'd use the full BFS from your Core Logic
        return moves;
    }
};

class IDDFSSolver {
private:
    SimpleCube cube;
    vector<int> moves;
    int max_search_depth;
    
public:
    IDDFSSolver(SimpleCube _cube, int _max_search_depth = 7) : cube(_cube), max_search_depth(_max_search_depth) {}
    
    vector<int> solve() {
        moves.clear();
        for (int i = 1; i <= max_search_depth; i++) {
            DFSSolver dfsSolver(cube, i);
            moves = dfsSolver.solve();
            if (!moves.empty()) {
                break;
            }
        }
        return moves;
    }
};

class IDAstarSolver {
private:
    SimpleCube cube;
    vector<int> moves;
    
public:
    IDAstarSolver(SimpleCube _cube) : cube(_cube) {}
    
    vector<int> solve() {
        // Simplified IDA* - for full implementation, you'd need pattern databases
        moves.clear();
        
        // For now, return empty (full IDA* requires pattern databases)
        // In a real implementation, you'd use the full IDA* from your Core Logic
        return moves;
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
    btn.label.setCharacterSize(22);
    btn.label.setFillColor(sf::Color::White);
    sf::FloatRect textRect = btn.label.getLocalBounds();
    btn.label.setOrigin(textRect.left + textRect.width/2, textRect.top + textRect.height/2);
    btn.label.setPosition(x + w/2, y + h/2);
    btn.action = action;
    return btn;
}

int main() {
    srand((unsigned)time(0));
    sf::RenderWindow window(sf::VideoMode(900, 750), "2D Rubik's Cube Simulator with Solvers");
    window.setFramerateLimit(60);

    // Load font
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            return 1;
        }
    }

    // Cube net layout (cross)
    const int S = 40;
    const int ox = 220, oy = 100;
    std::vector<std::tuple<int,int,int>> facePos = {
        {WHITE_FACE, 3, 0},
        {ORANGE_FACE, 0, 3},
        {GREEN_FACE, 3, 3},
        {RED_FACE, 6, 3},
        {BLUE_FACE, 9, 3},
        {YELLOW_FACE, 3, 6}
    };

    bool showSolverOptions = false;
    bool solving = false;
    vector<int> solutionMoves;
    int currentMoveIndex = 0;
    sf::Clock solveClock;
    
    // Buttons
    std::vector<Button> buttons;
    std::vector<Button> solverButtons;
    std::vector<std::string> moveLabels = {"F","F'","F2","R","R'","R2","U","U'","U2","D","D'","D2","L","L'","L2","B","B'","B2"};
    
    for (int i=0; i<6; ++i) {
        buttons.push_back(makeButton(font, moveLabels[3*i],   240+70*i, 600, 60, 40, moveLabels[3*i]));
        buttons.push_back(makeButton(font, moveLabels[3*i+1], 240+70*i, 650, 60, 40, moveLabels[3*i+1]));
    }
    
    // Right-side control buttons
    int rightX = 750, rightY = 100, btnW = 120, btnH = 45, btnGap = 20;
    buttons.push_back(makeButton(font, "Scramble", rightX, rightY, btnW, btnH, "SCRAMBLE"));
    buttons.push_back(makeButton(font, "Reset",    rightX, rightY+btnH+btnGap, btnW, btnH, "RESET"));
    buttons.push_back(makeButton(font, "Scan",     rightX, rightY+2*(btnH+btnGap), btnW, btnH, "SCAN"));
    buttons.push_back(makeButton(font, "Solve",    rightX, rightY+3*(btnH+btnGap), btnW, btnH, "SOLVE"));
    
    // Solver option buttons
    int solverBtnW = 100, solverBtnH = 32, solverBtnGap = 12;
    int solverStartY = rightY+4*(btnH+btnGap)+10;
    auto makeSolverButton = [&](const std::string& label, int y, const std::string& action) {
        Button btn = makeButton(font, label, rightX+10, y, solverBtnW, solverBtnH, action);
        btn.rect.setFillColor(sf::Color(120, 180, 80));
        btn.label.setCharacterSize(12);
        sf::FloatRect textRect = btn.label.getLocalBounds();
        btn.label.setOrigin(textRect.left + textRect.width/2, textRect.top + textRect.height/2);
        btn.label.setPosition(btn.rect.getPosition().x + solverBtnW/2, btn.rect.getPosition().y + solverBtnH/2);
        return btn;
    };
    solverButtons.push_back(makeSolverButton("DFS Solver",   solverStartY, "DFS_SOLVE"));
    solverButtons.push_back(makeSolverButton("BFS Solver",   solverStartY+solverBtnH+solverBtnGap, "BFS_SOLVE"));
    solverButtons.push_back(makeSolverButton("IDDFS Solver", solverStartY+2*(solverBtnH+solverBtnGap), "IDDFS_SOLVE"));
    solverButtons.push_back(makeSolverButton("IDA* Solver",  solverStartY+3*(solverBtnH+solverBtnGap), "IDASTAR_SOLVE"));

    SimpleCube cube;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mouse(event.mouseButton.x, event.mouseButton.y);
                for (auto& btn : buttons) {
                    if (btn.rect.getGlobalBounds().contains(mouse)) {
                        if (btn.action == "SCRAMBLE") cube.scramble();
                        else if (btn.action == "RESET") cube.reset();
                        else if (btn.action == "SCAN") { /* Scan functionality */ }
                        else if (btn.action == "SOLVE") showSolverOptions = !showSolverOptions;
                        else {
                            for (int i=0; i<18; ++i) if (btn.action == moveLabels[i]) cube.doMove(i);
                        }
                    }
                }
                if (showSolverOptions) {
                    for (auto& btn : solverButtons) {
                        if (btn.rect.getGlobalBounds().contains(mouse)) {
                            solving = true;
                            solveClock.restart();
                            
                            if (btn.action == "DFS_SOLVE") {
                                cout << "Running DFS Solver..." << endl;
                                DFSSolver solver(cube, 8);
                                solutionMoves = solver.solve();
                            }
                            else if (btn.action == "BFS_SOLVE") {
                                cout << "Running BFS Solver..." << endl;
                                BFSSolver solver(cube);
                                solutionMoves = solver.solve();
                            }
                            else if (btn.action == "IDDFS_SOLVE") {
                                cout << "Running IDDFS Solver..." << endl;
                                IDDFSSolver solver(cube, 7);
                                solutionMoves = solver.solve();
                            }
                            else if (btn.action == "IDASTAR_SOLVE") {
                                cout << "Running IDA* Solver..." << endl;
                                IDAstarSolver solver(cube);
                                solutionMoves = solver.solve();
                            }
                            
                            currentMoveIndex = 0;
                            showSolverOptions = false;
                        }
                    }
                }
            }
        }
        
        // Apply solution moves with delay
        if (solving && !solutionMoves.empty() && solveClock.getElapsedTime().asMilliseconds() > 500) {
            if (currentMoveIndex < solutionMoves.size()) {
                cube.doMove(solutionMoves[currentMoveIndex]);
                currentMoveIndex++;
                solveClock.restart();
            } else {
                solving = false;
                cout << "Solution completed in " << solutionMoves.size() << " moves!" << endl;
            }
        }
        
        window.clear(sf::Color(230,230,255));

        // Draw cube net
        for (size_t idx = 0; idx < facePos.size(); ++idx) {
            int face, fx, fy;
            std::tie(face, fx, fy) = facePos[idx];
            for (int i=0; i<3; ++i) for (int j=0; j<3; ++j) {
                sf::RectangleShape sq({(float)S-2, (float)S-2});
                sq.setPosition(ox+S*fx+S*j, oy+S*fy+S*i);
                sq.setFillColor(COLORS[cube.faces[face][i][j]]);
                sq.setOutlineColor(sf::Color::Black);
                sq.setOutlineThickness(2);
                window.draw(sq);
            }
            sf::Text t(COLOR_NAMES[cube.faces[face][0][0]], font, 18);
            t.setFillColor(sf::Color::Black);
            t.setOrigin(t.getLocalBounds().width/2, 0);
            t.setPosition(ox + S*fx + 1.5*S, oy + S*fy - 22);
            window.draw(t);
        }

        // Draw buttons
        for (auto& btn : buttons) {
            window.draw(btn.rect);
            window.draw(btn.label);
        }
        if (showSolverOptions) {
            for (auto& btn : solverButtons) {
                window.draw(btn.rect);
                window.draw(btn.label);
            }
        }

        // Draw status text
        sf::Text title("2D Rubik's Cube Simulator with Solvers", font, 28);
        title.setFillColor(sf::Color(30,60,160));
        title.setPosition(160, 30);
        window.draw(title);
        
        if (solving) {
            sf::Text status("Solving...", font, 20);
            status.setFillColor(sf::Color::Red);
            status.setPosition(50, 50);
            window.draw(status);
        }

        window.display();
    }
    return 0;
} 
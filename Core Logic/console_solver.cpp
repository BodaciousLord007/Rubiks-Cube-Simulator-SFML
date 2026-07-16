#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <thread>
#include <ctime>
#include <cstdlib>

// Include the core model and solver implementations
#include "Model/RubiksCube.h"
#include "Model/RubiksCubeBitboard.cpp"
#include "Solver/DFSSolver_Optimized.h"
#include "Solver/BFSSolver_Optimized.h"
#include "Solver/IDDFSSolver_Optimized.h"
#include "Solver/IDAstarSolver.h"

using namespace std;

// Console-based Rubik's Cube Solver
class ConsoleSolver {
private:
    RubiksCubeBitboard cube;
    
public:
    ConsoleSolver() : cube() {}
    
    void reset() {
        cube = RubiksCubeBitboard();
    }
    
    void scramble(int moves = 20) {
        cube.randomShuffleCube(moves);
    }
    
    bool isSolved() const {
        return cube.isSolved();
    }
    
    void doMove(RubiksCube::MOVE move) {
        cube.move(move);
    }
    
    void applyMoves(const vector<RubiksCube::MOVE>& moves) {
        for (auto move : moves) {
            cube.move(move);
        }
    }
    
    const RubiksCubeBitboard& getCube() const {
        return cube;
    }
    
    void printState() const {
        cube.print();
    }
    
    // Interactive console interface
    void runInteractive() {
        cout << "=== Rubik's Cube Console Solver ===" << endl;
        cout << "===================================" << endl;
        
        while (true) {
            cout << "\nCurrent cube state:" << endl;
            printState();
            
            cout << "\nCommands:" << endl;
            cout << "1. scramble [moves] - Scramble the cube" << endl;
            cout << "2. reset - Reset to solved state" << endl;
            cout << "3. solve [algorithm] - Solve the cube" << endl;
            cout << "4. move [move] - Apply a single move" << endl;
            cout << "5. test - Run performance test" << endl;
            cout << "6. quit - Exit" << endl;
            cout << "\nEnter command: ";
            
            string command;
            getline(cin, command);
            
            if (command == "quit" || command == "6") {
                break;
            }
            else if (command.substr(0, 8) == "scramble") {
                int moves = 20;
                if (command.length() > 9) {
                    moves = stoi(command.substr(9));
                }
                scramble(moves);
                cout << "Cube scrambled with " << moves << " moves." << endl;
            }
            else if (command == "reset" || command == "2") {
                reset();
                cout << "Cube reset to solved state." << endl;
            }
            else if (command.substr(0, 5) == "solve") {
                string algorithm = "dfs";
                if (command.length() > 6) {
                    algorithm = command.substr(6);
                }
                solveCube(algorithm);
            }
            else if (command.substr(0, 4) == "move") {
                if (command.length() > 5) {
                    string moveStr = command.substr(5);
                    applyMoveFromString(moveStr);
                }
            }
            else if (command == "test" || command == "5") {
                runPerformanceTest();
            }
            else {
                cout << "Unknown command. Try again." << endl;
            }
        }
    }
    
    void solveCube(const string& algorithm) {
        cout << "Solving with " << algorithm << " algorithm..." << endl;
        
        auto start = chrono::high_resolution_clock::now();
        vector<RubiksCube::MOVE> solution;
        
        try {
            if (algorithm == "dfs" || algorithm == "1") {
                DFSSolverOptimized<RubiksCubeBitboard, HashBitboard> solver(cube, 8);
                solution = solver.solve();
                cout << "DFS Solver completed." << endl;
            }
            else if (algorithm == "bfs" || algorithm == "2") {
                BFSSolverOptimized<RubiksCubeBitboard, HashBitboard> solver(cube, 500000);
                solution = solver.solve();
                cout << "BFS Solver completed." << endl;
            }
            else if (algorithm == "iddfs" || algorithm == "3") {
                IDDFSSolverOptimized<RubiksCubeBitboard, HashBitboard> solver(cube, 7);
                solution = solver.solve();
                cout << "IDDFS Solver completed." << endl;
            }
            else if (algorithm == "idastar" || algorithm == "4") {
                IDAstarSolver<RubiksCubeBitboard, HashBitboard> solver(cube, "Databases/cornerDepth5V1.txt");
                solution = solver.solve();
                cout << "IDA* Solver completed." << endl;
            }
            else {
                cout << "Unknown algorithm. Available: dfs, bfs, iddfs, idastar" << endl;
                return;
            }
            
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
            
            cout << "Solution found in " << duration.count() << "ms" << endl;
            cout << "Solution length: " << solution.size() << " moves" << endl;
            
            if (!solution.empty()) {
                cout << "Solution: ";
                for (auto move : solution) {
                    cout << cube.getMove(move) << " ";
                }
                cout << endl;
                
                cout << "Apply solution? (y/n): ";
                string response;
                getline(cin, response);
                
                if (response == "y" || response == "yes") {
                    cout << "Applying solution..." << endl;
                    applyMoves(solution);
                    cout << "Solution applied!" << endl;
                }
            }
            
        } catch (const exception& e) {
            cout << "Solver error: " << e.what() << endl;
        }
    }
    
    void applyMoveFromString(const string& moveStr) {
        // Map move strings to enum values
        if (moveStr == "L") doMove(RubiksCube::MOVE::L);
        else if (moveStr == "L'") doMove(RubiksCube::MOVE::LPRIME);
        else if (moveStr == "L2") doMove(RubiksCube::MOVE::L2);
        else if (moveStr == "R") doMove(RubiksCube::MOVE::R);
        else if (moveStr == "R'") doMove(RubiksCube::MOVE::RPRIME);
        else if (moveStr == "R2") doMove(RubiksCube::MOVE::R2);
        else if (moveStr == "U") doMove(RubiksCube::MOVE::U);
        else if (moveStr == "U'") doMove(RubiksCube::MOVE::UPRIME);
        else if (moveStr == "U2") doMove(RubiksCube::MOVE::U2);
        else if (moveStr == "D") doMove(RubiksCube::MOVE::D);
        else if (moveStr == "D'") doMove(RubiksCube::MOVE::DPRIME);
        else if (moveStr == "D2") doMove(RubiksCube::MOVE::D2);
        else if (moveStr == "F") doMove(RubiksCube::MOVE::F);
        else if (moveStr == "F'") doMove(RubiksCube::MOVE::FPRIME);
        else if (moveStr == "F2") doMove(RubiksCube::MOVE::F2);
        else if (moveStr == "B") doMove(RubiksCube::MOVE::B);
        else if (moveStr == "B'") doMove(RubiksCube::MOVE::BPRIME);
        else if (moveStr == "B2") doMove(RubiksCube::MOVE::B2);
        else {
            cout << "Unknown move: " << moveStr << endl;
            cout << "Available moves: L, L', L2, R, R', R2, U, U', U2, D, D', D2, F, F', F2, B, B', B2" << endl;
            return;
        }
        
        cout << "Applied move: " << moveStr << endl;
    }
    
    void runPerformanceTest() {
        cout << "\n=== Performance Test ===" << endl;
        
        vector<int> testDepths = {3, 4, 5};
        
        for (int depth : testDepths) {
            cout << "\nTesting with " << depth << "-move scramble:" << endl;
            
            // Create test cube
            RubiksCubeBitboard testCube;
            auto scrambleMoves = testCube.randomShuffleCube(depth);
            
            cout << "Scramble: ";
            for (auto move : scrambleMoves) {
                cout << testCube.getMove(move) << " ";
            }
            cout << endl;
            
            // Test optimized DFS
            auto start = chrono::high_resolution_clock::now();
            DFSSolverOptimized<RubiksCubeBitboard, HashBitboard> solver(testCube, 8);
            auto solution = solver.solve();
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
            
            cout << "Optimized DFS: " << duration.count() << "ms, " << solution.size() << " moves" << endl;
        }
        
        cout << "\nPerformance test completed!" << endl;
    }
};

int main() {
    srand((unsigned)time(0));
    
    ConsoleSolver solver;
    solver.runInteractive();
    
    return 0;
} 
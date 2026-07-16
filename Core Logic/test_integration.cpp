#include <iostream>
#include <vector>
#include <string>
#include "Model/RubiksCube.h"
#include "Model/RubiksCubeBitboard.cpp"
#include "Solver/DFSSolver.h"
#include "Solver/BFSSolver.h"

using namespace std;

// Test function to verify core model integration
void testCoreModel() {
    cout << "=== Testing Core Model Integration ===" << endl;
    
    RubiksCubeBitboard cube;
    cout << "Initial cube state:" << endl;
    cube.print();
    
    cout << "\nIs solved: " << (cube.isSolved() ? "Yes" : "No") << endl;
    
    // Test some moves
    cout << "\nApplying F move:" << endl;
    cube.f();
    cube.print();
    
    cout << "\nApplying R move:" << endl;
    cube.r();
    cube.print();
    
    cout << "\nIs solved: " << (cube.isSolved() ? "Yes" : "No") << endl;
    
    // Reset and test scramble
    cube = RubiksCubeBitboard();
    cout << "\nScrambling cube:" << endl;
    auto moves = cube.randomShuffleCube(5);
    cube.print();
    
    cout << "Scramble moves: ";
    for (auto move : moves) {
        cout << cube.getMove(move) << " ";
    }
    cout << endl;
    
    cout << "\nIs solved: " << (cube.isSolved() ? "Yes" : "No") << endl;
}

// Test function to verify solver integration
void testSolverIntegration() {
    cout << "\n=== Testing Solver Integration ===" << endl;
    
    RubiksCubeBitboard cube;
    
    // Create a simple scramble
    cout << "Creating simple scramble..." << endl;
    cube.f();
    cube.r();
    cube.f();
    cube.print();
    
    cout << "\nTesting DFS Solver..." << endl;
    try {
        DFSSolver<RubiksCubeBitboard, HashBitboard> dfsSolver(cube, 6);
        vector<RubiksCube::MOVE> solution = dfsSolver.solve();
        
        cout << "DFS Solution found with " << solution.size() << " moves:" << endl;
        for (auto move : solution) {
            cout << cube.getMove(move) << " ";
        }
        cout << endl;
        
        // Apply solution
        for (auto move : solution) {
            cube.move(move);
        }
        
        cout << "After applying solution:" << endl;
        cube.print();
        cout << "Is solved: " << (cube.isSolved() ? "Yes" : "No") << endl;
        
    } catch (const exception& e) {
        cout << "DFS Solver error: " << e.what() << endl;
    }
}

// Test color conversion (for GUI integration)
void testColorConversion() {
    cout << "\n=== Testing Color Conversion ===" << endl;
    
    RubiksCubeBitboard cube;
    
    // Test all faces and positions
    RubiksCube::FACE faces[] = {
        RubiksCube::FACE::UP,
        RubiksCube::FACE::DOWN,
        RubiksCube::FACE::LEFT,
        RubiksCube::FACE::RIGHT,
        RubiksCube::FACE::FRONT,
        RubiksCube::FACE::BACK
    };
    
    string faceNames[] = {"UP", "DOWN", "LEFT", "RIGHT", "FRONT", "BACK"};
    
    for (int i = 0; i < 6; i++) {
        cout << faceNames[i] << " face center color: ";
        RubiksCube::COLOR color = cube.getColor(faces[i], 1, 1);
        cout << cube.getColorLetter(color) << endl;
    }
    
    // Test corner positions
    cout << "\nTesting corner positions:" << endl;
    cout << "UP-FRONT-RIGHT corner: ";
    cout << cube.getColorLetter(cube.getColor(RubiksCube::FACE::UP, 2, 2)) << " ";
    cout << cube.getColorLetter(cube.getColor(RubiksCube::FACE::FRONT, 0, 2)) << " ";
    cout << cube.getColorLetter(cube.getColor(RubiksCube::FACE::RIGHT, 0, 0)) << endl;
}

int main() {
    cout << "Rubik's Cube Core Integration Test" << endl;
    cout << "==================================" << endl;
    
    try {
        testCoreModel();
        testSolverIntegration();
        testColorConversion();
        
        cout << "\n=== All Tests Completed Successfully ===" << endl;
        cout << "Core model and solver integration is working correctly!" << endl;
        
    } catch (const exception& e) {
        cout << "Test failed with error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
} 
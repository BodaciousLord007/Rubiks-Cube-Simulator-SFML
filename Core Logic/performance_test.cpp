#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include "Model/RubiksCube.h"
#include "Model/RubiksCubeBitboard.cpp"
#include "Solver/DFSSolver.h"
#include "Solver/DFSSolver_Optimized.h"
#include "Solver/BFSSolver.h"
#include "Solver/BFSSolver_Optimized.h"
#include "Solver/IDDFSSolver.h"
#include "Solver/IDDFSSolver_Optimized.h"

using namespace std;

// Performance test function
void testPerformance() {
    cout << "=== Rubik's Cube Solver Performance Test ===" << endl;
    cout << "=============================================" << endl;
    
    // Create test cases with different scramble depths
    vector<int> scrambleDepths = {3, 4, 5, 6};
    
    for (int scrambleDepth : scrambleDepths) {
        cout << "\n--- Testing with " << scrambleDepth << " move scramble ---" << endl;
        
        // Create scrambled cube
        RubiksCubeBitboard cube;
        auto scrambleMoves = cube.randomShuffleCube(scrambleDepth);
        
        cout << "Scramble moves: ";
        for (auto move : scrambleMoves) {
            cout << cube.getMove(move) << " ";
        }
        cout << endl;
        
        // Test DFS Solvers
        cout << "\nDFS Solvers:" << endl;
        
        // Original DFS
        auto start = chrono::high_resolution_clock::now();
        DFSSolver<RubiksCubeBitboard, HashBitboard> originalDFS(cube, 8);
        auto originalSolution = originalDFS.solve();
        auto end = chrono::high_resolution_clock::now();
        auto originalTime = chrono::duration_cast<chrono::milliseconds>(end - start);
        
        cout << "  Original DFS: " << originalTime.count() << "ms, " 
             << originalSolution.size() << " moves" << endl;
        
        // Optimized DFS
        start = chrono::high_resolution_clock::now();
        DFSSolverOptimized<RubiksCubeBitboard, HashBitboard> optimizedDFS(cube, 8);
        auto optimizedSolution = optimizedDFS.solve();
        end = chrono::high_resolution_clock::now();
        auto optimizedTime = chrono::duration_cast<chrono::milliseconds>(end - start);
        
        cout << "  Optimized DFS: " << optimizedTime.count() << "ms, " 
             << optimizedSolution.size() << " moves" << endl;
        
        if (originalTime.count() > 0) {
            double speedup = (double)originalTime.count() / optimizedTime.count();
            cout << "  Speedup: " << speedup << "x" << endl;
        }
        
        // Test IDDFS Solvers (for smaller scrambles)
        if (scrambleDepth <= 5) {
            cout << "\nIDDFS Solvers:" << endl;
            
            // Original IDDFS
            start = chrono::high_resolution_clock::now();
            IDDFSSolver<RubiksCubeBitboard, HashBitboard> originalIDDFS(cube, 6);
            auto originalIDDFSSolution = originalIDDFS.solve();
            end = chrono::high_resolution_clock::now();
            auto originalIDDFSTime = chrono::duration_cast<chrono::milliseconds>(end - start);
            
            cout << "  Original IDDFS: " << originalIDDFSTime.count() << "ms, " 
                 << originalIDDFSSolution.size() << " moves" << endl;
            
            // Optimized IDDFS
            start = chrono::high_resolution_clock::now();
            IDDFSSolverOptimized<RubiksCubeBitboard, HashBitboard> optimizedIDDFS(cube, 6);
            auto optimizedIDDFSSolution = optimizedIDDFS.solve();
            end = chrono::high_resolution_clock::now();
            auto optimizedIDDFSTime = chrono::duration_cast<chrono::milliseconds>(end - start);
            
            cout << "  Optimized IDDFS: " << optimizedIDDFSTime.count() << "ms, " 
                 << optimizedIDDFSSolution.size() << " moves" << endl;
            
            if (originalIDDFSTime.count() > 0) {
                double speedup = (double)originalIDDFSTime.count() / optimizedIDDFSTime.count();
                cout << "  Speedup: " << speedup << "x" << endl;
            }
        }
        
        // Test BFS Solvers (for very small scrambles)
        if (scrambleDepth <= 4) {
            cout << "\nBFS Solvers:" << endl;
            
            // Original BFS
            start = chrono::high_resolution_clock::now();
            BFSSolver<RubiksCubeBitboard, HashBitboard> originalBFS(cube);
            auto originalBFSSolution = originalBFS.solve();
            end = chrono::high_resolution_clock::now();
            auto originalBFSTime = chrono::duration_cast<chrono::milliseconds>(end - start);
            
            cout << "  Original BFS: " << originalBFSTime.count() << "ms, " 
                 << originalBFSSolution.size() << " moves" << endl;
            
            // Optimized BFS
            start = chrono::high_resolution_clock::now();
            BFSSolverOptimized<RubiksCubeBitboard, HashBitboard> optimizedBFS(cube, 100000);
            auto optimizedBFSSolution = optimizedBFS.solve();
            end = chrono::high_resolution_clock::now();
            auto optimizedBFSTime = chrono::duration_cast<chrono::milliseconds>(end - start);
            
            cout << "  Optimized BFS: " << optimizedBFSTime.count() << "ms, " 
                 << optimizedBFSSolution.size() << " moves" << endl;
            
            if (originalBFSTime.count() > 0) {
                double speedup = (double)originalBFSTime.count() / optimizedBFSTime.count();
                cout << "  Speedup: " << speedup << "x" << endl;
            }
        }
    }
}

// Memory usage test
void testMemoryUsage() {
    cout << "\n=== Memory Usage Test ===" << endl;
    cout << "=========================" << endl;
    
    RubiksCubeBitboard cube;
    cube.randomShuffleCube(4);
    
    cout << "Testing memory usage with 4-move scramble..." << endl;
    
    // Test DFS memory usage
    cout << "\nDFS Memory Usage:" << endl;
    
    // Original DFS (will be very slow/memory intensive)
    cout << "  Original DFS: May cause memory issues or take too long..." << endl;
    
    // Optimized DFS
    cout << "  Optimized DFS: Efficient state tracking..." << endl;
    DFSSolverOptimized<RubiksCubeBitboard, HashBitboard> optimizedDFS(cube, 6);
    auto solution = optimizedDFS.solve();
    cout << "  Completed successfully with " << solution.size() << " moves" << endl;
}

// Solution quality test
void testSolutionQuality() {
    cout << "\n=== Solution Quality Test ===" << endl;
    cout << "=============================" << endl;
    
    RubiksCubeBitboard cube;
    cube.randomShuffleCube(5);
    
    cout << "Testing solution quality with 5-move scramble..." << endl;
    
    // Test different solvers
    vector<pair<string, int>> solutions;
    
    // Optimized DFS
    DFSSolverOptimized<RubiksCubeBitboard, HashBitboard> dfsSolver(cube, 8);
    auto dfsSolution = dfsSolver.solve();
    solutions.push_back({"DFS", (int)dfsSolution.size()});
    
    // Optimized IDDFS
    IDDFSSolverOptimized<RubiksCubeBitboard, HashBitboard> iddfsSolver(cube, 7);
    auto iddfsSolution = iddfsSolver.solve();
    solutions.push_back({"IDDFS", (int)iddfsSolution.size()});
    
    // Optimized BFS (if not too large)
    if (iddfsSolution.size() <= 8) {
        BFSSolverOptimized<RubiksCubeBitboard, HashBitboard> bfsSolver(cube, 100000);
        auto bfsSolution = bfsSolver.solve();
        solutions.push_back({"BFS", (int)bfsSolution.size()});
    }
    
    cout << "\nSolution lengths:" << endl;
    for (auto& sol : solutions) {
        cout << "  " << sol.first << ": " << sol.second << " moves" << endl;
    }
    
    // Find optimal solution
    int minMoves = INT_MAX;
    string bestSolver = "";
    for (auto& sol : solutions) {
        if (sol.second < minMoves) {
            minMoves = sol.second;
            bestSolver = sol.first;
        }
    }
    
    cout << "\nBest solution: " << bestSolver << " with " << minMoves << " moves" << endl;
}

int main() {
    cout << "Rubik's Cube Solver Performance Analysis" << endl;
    cout << "========================================" << endl;
    
    try {
        testPerformance();
        testMemoryUsage();
        testSolutionQuality();
        
        cout << "\n=== Performance Analysis Complete ===" << endl;
        cout << "Key improvements in optimized solvers:" << endl;
        cout << "1. State tracking to avoid revisiting states" << endl;
        cout << "2. Redundant move pruning" << endl;
        cout << "3. Memory management for BFS" << endl;
        cout << "4. Efficient state reuse in IDDFS" << endl;
        cout << "5. Better error handling and timeouts" << endl;
        
    } catch (const exception& e) {
        cout << "Test failed with error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
} 
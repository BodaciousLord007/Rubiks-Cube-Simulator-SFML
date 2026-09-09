//
// Optimized DFS Solver with State Tracking
//

#include<bits/stdc++.h>
#include "../Model/RubiksCube.h"

#ifndef RUBIKS_CUBE_SOLVER_DFSSOLVER_OPTIMIZED_H
#define RUBIKS_CUBE_SOLVER_DFSSOLVER_OPTIMIZED_H

template<typename T, typename H>
class DFSSolverOptimized {
private:
    vector<RubiksCube::MOVE> moves;
    int max_search_depth;
    unordered_set<T, H> visited;
    T originalCube;
    
    // Optimized DFS with state tracking
    bool dfs(T& cube, int dep) {
        if (cube.isSolved()) return true;
        if (dep >= max_search_depth) return false;
        
        // Check if we've seen this state before
        if (visited.find(cube) != visited.end()) return false;
        visited.insert(cube);
        
        // Try moves in order of preference (avoid redundant moves)
        for (int i = 0; i < 18; i++) {
            auto move = static_cast<RubiksCube::MOVE>(i);
            
            // Skip redundant moves (e.g., L followed by L')
            if (!moves.empty()) {
                auto lastMove = moves.back();
                if ((i == 0 && lastMove == RubiksCube::MOVE::LPRIME) ||
                    (i == 1 && lastMove == RubiksCube::MOVE::L) ||
                    (i == 2 && lastMove == RubiksCube::MOVE::L) ||
                    (i == 3 && lastMove == RubiksCube::MOVE::RPRIME) ||
                    (i == 4 && lastMove == RubiksCube::MOVE::R) ||
                    (i == 5 && lastMove == RubiksCube::MOVE::R) ||
                    (i == 6 && lastMove == RubiksCube::MOVE::UPRIME) ||
                    (i == 7 && lastMove == RubiksCube::MOVE::U) ||
                    (i == 8 && lastMove == RubiksCube::MOVE::U) ||
                    (i == 9 && lastMove == RubiksCube::MOVE::DPRIME) ||
                    (i == 10 && lastMove == RubiksCube::MOVE::D) ||
                    (i == 11 && lastMove == RubiksCube::MOVE::D) ||
                    (i == 12 && lastMove == RubiksCube::MOVE::FPRIME) ||
                    (i == 13 && lastMove == RubiksCube::MOVE::F) ||
                    (i == 14 && lastMove == RubiksCube::MOVE::F) ||
                    (i == 15 && lastMove == RubiksCube::MOVE::BPRIME) ||
                    (i == 16 && lastMove == RubiksCube::MOVE::B) ||
                    (i == 17 && lastMove == RubiksCube::MOVE::B)) {
                    continue;
                }
            }
            
            cube.move(move);
            moves.push_back(move);
            
            if (dfs(cube, dep + 1)) return true;
            
            moves.pop_back();
            cube.invert(move);
        }
        
        return false;
    }

public:
    T rubiksCube;

    DFSSolverOptimized(T _rubiksCube, int _max_search_depth = 8) {
        originalCube = _rubiksCube;
        rubiksCube = _rubiksCube;
        max_search_depth = _max_search_depth;
    }

    vector<RubiksCube::MOVE> solve() {
        moves.clear();
        visited.clear();
        
        // Start with a copy to avoid modifying original
        T cubeCopy = originalCube;
        
        if (dfs(cubeCopy, 0)) {
            rubiksCube = cubeCopy;
        }
        
        return moves;
    }
};

#endif //RUBIKS_CUBE_SOLVER_DFSSOLVER_OPTIMIZED_H 
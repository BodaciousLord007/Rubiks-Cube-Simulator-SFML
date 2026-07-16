//
// Optimized IDDFS Solver with Efficient State Reuse
//

#include<bits/stdc++.h>
#include "../Model/RubiksCube.h"

#ifndef RUBIKS_CUBE_SOLVER_IDDFSSOLVER_OPTIMIZED_H
#define RUBIKS_CUBE_SOLVER_IDDFSSOLVER_OPTIMIZED_H

template<typename T, typename H>
class IDDFSSolverOptimized {
private:
    int max_search_depth;
    vector<RubiksCube::MOVE> moves;
    T originalCube;
    
    // Optimized DFS for IDDFS that reuses visited set
    bool dfs(T& cube, int dep, int maxDepth, unordered_set<T, H>& visited) {
        if (cube.isSolved()) return true;
        if (dep >= maxDepth) return false;
        
        // Check if we've seen this state before
        if (visited.find(cube) != visited.end()) return false;
        visited.insert(cube);
        
        // Try moves in order of preference
        for (int i = 0; i < 18; i++) {
            auto move = static_cast<RubiksCube::MOVE>(i);
            
            // Skip redundant moves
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
            
            if (dfs(cube, dep + 1, maxDepth, visited)) return true;
            
            moves.pop_back();
            cube.invert(move);
        }
        
        return false;
    }

public:
    T rubiksCube;

    IDDFSSolverOptimized(T _rubiksCube, int _max_search_depth = 7) {
        originalCube = _rubiksCube;
        rubiksCube = _rubiksCube;
        max_search_depth = _max_search_depth;
    }

    vector<RubiksCube::MOVE> solve() {
        moves.clear();
        unordered_set<T, H> visited;
        
        // Iterative deepening with state reuse
        for (int depth = 1; depth <= max_search_depth; depth++) {
            T cubeCopy = originalCube;
            moves.clear();
            
            if (dfs(cubeCopy, 0, depth, visited)) {
                rubiksCube = cubeCopy;
                return moves;
            }
            
            // Clear visited set for next iteration to allow deeper exploration
            visited.clear();
        }
        
        return moves;
    }
};

#endif //RUBIKS_CUBE_SOLVER_IDDFSSOLVER_OPTIMIZED_H 
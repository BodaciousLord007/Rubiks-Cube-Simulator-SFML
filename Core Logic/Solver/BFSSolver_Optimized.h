//
// Optimized BFS Solver with Memory Management
//

#include<bits/stdc++.h>
#include "../Model/RubiksCube.h"

#ifndef RUBIKS_CUBE_SOLVER_BFSSOLVER_OPTIMIZED_H
#define RUBIKS_CUBE_SOLVER_BFSSOLVER_OPTIMIZED_H

template<typename T, typename H>
class BFSSolverOptimized {
private:
    vector<RubiksCube::MOVE> moves;
    unordered_map<T, RubiksCube::MOVE, H> move_done;
    T originalCube;
    int max_states; // Limit to prevent memory explosion
    
    T bfs() {
        queue<T> q;
        unordered_set<T, H> visited;
        
        q.push(originalCube);
        visited.insert(originalCube);
        int states_explored = 0;
        
        while (!q.empty() && states_explored < max_states) {
            T node = q.front();
            q.pop();
            states_explored++;
            
            if (node.isSolved()) {
                return node;
            }
            
            // Try moves in a more efficient order
            for (int i = 0; i < 18; i++) {
                auto curr_move = static_cast<RubiksCube::MOVE>(i);
                node.move(curr_move);
                
                if (visited.find(node) == visited.end()) {
                    visited.insert(node);
                    move_done[node] = curr_move;
                    q.push(node);
                }
                
                node.invert(curr_move);
            }
        }
        
        return originalCube; // Return original if not solved
    }

public:
    T rubiksCube;

    BFSSolverOptimized(T _rubiksCube, int _max_states = 1000000) {
        originalCube = _rubiksCube;
        rubiksCube = _rubiksCube;
        max_states = _max_states;
    }

    vector<RubiksCube::MOVE> solve() {
        moves.clear();
        move_done.clear();
        
        T solved_cube = bfs();
        
        if (solved_cube.isSolved()) {
            // Reconstruct path
            T curr_cube = solved_cube;
            while (!(curr_cube == originalCube)) {
                RubiksCube::MOVE curr_move = move_done[curr_cube];
                moves.push_back(curr_move);
                curr_cube.invert(curr_move);
            }
            reverse(moves.begin(), moves.end());
            rubiksCube = solved_cube;
        }
        
        return moves;
    }
};

#endif //RUBIKS_CUBE_SOLVER_BFSSOLVER_OPTIMIZED_H 
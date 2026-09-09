//
// Created for Rubik's Cube 2D Array Representation
// 6 faces x 9 stickers per face
//

#ifndef RUBIKS_CUBE_2D_ARRAY_CPP
#define RUBIKS_CUBE_2D_ARRAY_CPP

#include "RubiksCube.h"

class RubiksCube2dArray : public RubiksCube {
private:
    // Rotate a face clockwise (index ind from 0 to 5)
    // 0 1 2       6 3 0
    // 3 4 5  -->  7 4 1
    // 6 7 8       8 5 2
    void rotateFace(int ind) {
        char temp[9];
        for (int i = 0; i < 9; i++) temp[i] = cube[ind][i];

        cube[ind][0] = temp[6];
        cube[ind][1] = temp[3];
        cube[ind][2] = temp[0];
        cube[ind][3] = temp[7];
        cube[ind][4] = temp[4];
        cube[ind][5] = temp[1];
        cube[ind][6] = temp[8];
        cube[ind][7] = temp[5];
        cube[ind][8] = temp[2];
    }

public:
    // 2D Array: 6 faces, each face having 9 stickers (3x3 flattened)
    char cube[6][9]{};

    RubiksCube2dArray() {
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 9; j++) {
                cube[i][j] = getColorLetter(COLOR(i));
            }
        }
    }

    COLOR getColor(FACE face, unsigned row, unsigned col) const override {
        char color = cube[int(face)][row * 3 + col];
        switch (color) {
            case 'B': return COLOR::BLUE;
            case 'R': return COLOR::RED;
            case 'G': return COLOR::GREEN;
            case 'O': return COLOR::ORANGE;
            case 'Y': return COLOR::YELLOW;
            default:  return COLOR::WHITE;
        }
    }

    void setColor(FACE face, int row, int col, COLOR color) override {
        cube[int(face)][row * 3 + col] = getColorLetter(color);
    }

    bool isSolved() const override {
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 9; j++) {
                if (cube[i][j] != getColorLetter(COLOR(i))) return false;
            }
        }
        return true;
    }

    RubiksCube &u() override {
        rotateFace(0);

        char temp[3] = {cube[4][2], cube[4][1], cube[4][0]};
        cube[4][2] = cube[1][2]; cube[4][1] = cube[1][1]; cube[4][0] = cube[1][0];
        cube[1][2] = cube[2][2]; cube[1][1] = cube[2][1]; cube[1][0] = cube[2][0];
        cube[2][2] = cube[3][2]; cube[2][1] = cube[3][1]; cube[2][0] = cube[3][0];
        cube[3][2] = temp[0];    cube[3][1] = temp[1];    cube[3][0] = temp[2];

        return *this;
    }

    RubiksCube &uPrime() override {
        u(); u(); u();
        return *this;
    }

    RubiksCube &u2() override {
        u(); u();
        return *this;
    }

    RubiksCube &l() override {
        rotateFace(1);

        char temp[3] = {cube[0][0], cube[0][3], cube[0][6]};
        cube[0][0] = cube[4][8]; cube[0][3] = cube[4][5]; cube[0][6] = cube[4][2];
        cube[4][8] = cube[5][0]; cube[4][5] = cube[5][3]; cube[4][2] = cube[5][6];
        cube[5][0] = cube[2][0]; cube[5][3] = cube[2][3]; cube[5][6] = cube[2][6];
        cube[2][0] = temp[0];    cube[2][3] = temp[1];    cube[2][6] = temp[2];

        return *this;
    }

    RubiksCube &lPrime() override {
        l(); l(); l();
        return *this;
    }

    RubiksCube &l2() override {
        l(); l();
        return *this;
    }

    RubiksCube &f() override {
        rotateFace(2);

        char temp[3] = {cube[0][6], cube[0][7], cube[0][8]};
        cube[0][6] = cube[1][8]; cube[0][7] = cube[1][5]; cube[0][8] = cube[1][2];
        cube[1][8] = cube[5][2]; cube[1][5] = cube[5][1]; cube[1][2] = cube[5][0];
        cube[5][2] = cube[3][0]; cube[5][1] = cube[3][3]; cube[5][0] = cube[3][6];
        cube[3][0] = temp[0];    cube[3][3] = temp[1];    cube[3][6] = temp[2];

        return *this;
    }

    RubiksCube &fPrime() override {
        f(); f(); f();
        return *this;
    }

    RubiksCube &f2() override {
        f(); f();
        return *this;
    }

    RubiksCube &r() override {
        rotateFace(3);

        char temp[3] = {cube[0][2], cube[0][5], cube[0][8]};
        cube[0][2] = cube[2][2]; cube[0][5] = cube[2][5]; cube[0][8] = cube[2][8];
        cube[2][2] = cube[5][2]; cube[2][5] = cube[5][5]; cube[2][8] = cube[5][8];
        cube[5][2] = cube[4][6]; cube[5][5] = cube[4][3]; cube[5][8] = cube[4][0];
        cube[4][6] = temp[0];    cube[4][3] = temp[1];    cube[4][0] = temp[2];

        return *this;
    }

    RubiksCube &rPrime() override {
        r(); r(); r();
        return *this;
    }

    RubiksCube &r2() override {
        r(); r();
        return *this;
    }

    RubiksCube &b() override {
        rotateFace(4);

        char temp[3] = {cube[0][0], cube[0][1], cube[0][2]};
        cube[0][0] = cube[3][2]; cube[0][1] = cube[3][5]; cube[0][2] = cube[3][8];
        cube[3][2] = cube[5][8]; cube[3][5] = cube[5][7]; cube[3][8] = cube[5][6];
        cube[5][8] = cube[1][6]; cube[5][7] = cube[1][3]; cube[5][6] = cube[1][0];
        cube[1][6] = temp[0];    cube[1][3] = temp[1];    cube[1][0] = temp[2];

        return *this;
    }

    RubiksCube &bPrime() override {
        b(); b(); b();
        return *this;
    }

    RubiksCube &b2() override {
        b(); b();
        return *this;
    }

    RubiksCube &d() override {
        rotateFace(5);

        char temp[3] = {cube[2][6], cube[2][7], cube[2][8]};
        cube[2][6] = cube[1][6]; cube[2][7] = cube[1][7]; cube[2][8] = cube[1][8];
        cube[1][6] = cube[4][6]; cube[1][7] = cube[4][7]; cube[1][8] = cube[4][8];
        cube[4][6] = cube[3][6]; cube[4][7] = cube[3][7]; cube[4][8] = cube[3][8];
        cube[3][6] = temp[0];    cube[3][7] = temp[1];    cube[3][8] = temp[2];

        return *this;
    }

    RubiksCube &dPrime() override {
        d(); d(); d();
        return *this;
    }

    RubiksCube &d2() override {
        d(); d();
        return *this;
    }

    bool operator==(const RubiksCube2dArray &r1) const {
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 9; j++) {
                if (r1.cube[i][j] != cube[i][j]) return false;
            }
        }
        return true;
    }

    RubiksCube2dArray &operator=(const RubiksCube2dArray &r1) {
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 9; j++) {
                cube[i][j] = r1.cube[i][j];
            }
        }
        return *this;
    }
};

struct Hash2d {
    size_t operator()(const RubiksCube2dArray &r1) const {
        string str = "";
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 9; j++) {
                str += r1.cube[i][j];
            }
        }
        return hash<string>()(str);
    }
};

#endif // RUBIKS_CUBE_2D_ARRAY_CPP

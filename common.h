#pragma once
#include <iostream>
#include <string>
#include <complex>
#include <cstdlib>
using namespace std;

const int MAX_SIZE = 100;
typedef complex<double> Cplx;   // used for calculations: real() + imag()*i

// Any error: print ERROR and stop the program.
inline void fail() {
    cout << "ERROR" << endl;
    exit(0);
}

// Values are stored as float: one array for real parts, one for imaginary parts.
class Matrix {
private:
    int rows, cols;
    float re[MAX_SIZE][MAX_SIZE];
    float im[MAX_SIZE][MAX_SIZE];
public:
    Matrix() : rows(0), cols(0) {}
    void resize(int r, int c) {
        if (r < 1 || c < 1 || r > MAX_SIZE || c > MAX_SIZE) fail();
        rows = r;
        cols = c;
    }
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    bool isSquare() const { return rows == cols; }
    Cplx get(int i, int j) const { return Cplx(re[i][j], im[i][j]); }
    void set(int i, int j, Cplx v) {
        re[i][j] = (float)v.real();
        im[i][j] = (float)v.imag();
    }
};


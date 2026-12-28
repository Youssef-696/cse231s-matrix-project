// PART 4 (Member 4): determinant, inverse, divide.
#pragma once
#include "common.h"
#include "part3_multiply.h"

// A pivot this small is treated as zero (floats have small rounding errors).
inline double zeroLimit(const Matrix& a) {
    double biggest = 0;
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            if (abs(a.get(i, j)) > biggest) biggest = abs(a.get(i, j));
    return biggest * 1e-7;
}

inline void copyToArray(const Matrix& a, Cplx w[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            w[i][j] = a.get(i, j);
}

// Row (from col downwards) with the largest value in this column.
inline int findPivot(Cplx w[MAX_SIZE][MAX_SIZE], int n, int col) {
    int best = col;
    for (int r = col + 1; r < n; r++)
        if (abs(w[r][col]) > abs(w[best][col])) best = r;
    return best;
}

inline void swapRows(Cplx w[MAX_SIZE][MAX_SIZE], int n, int r1, int r2) {
    for (int j = 0; j < n; j++) swap(w[r1][j], w[r2][j]);
}

// Make the matrix upper triangular; det = product of the diagonal.
inline Cplx determinant(const Matrix& a) {
    if (!a.isSquare()) fail();
    static Cplx w[MAX_SIZE][MAX_SIZE];
    int n = a.getRows();
    double limit = zeroLimit(a);
    copyToArray(a, w);
    Cplx det = 1;

    for (int col = 0; col < n; col++) {
        int p = findPivot(w, n, col);
        if (abs(w[p][col]) <= limit) return 0;
        if (p != col) {
            swapRows(w, n, p, col);
            det = -det;                      // a row swap flips the sign
        }
        det *= w[col][col];
        for (int r = col + 1; r < n; r++) {
            Cplx factor = w[r][col] / w[col][col];
            for (int j = col; j < n; j++) w[r][j] -= factor * w[col][j];
        }
    }
    return det;
}

// Gauss-Jordan: do the same row operations on A and on I.
// When A becomes I, the other side is the inverse.
inline void inverse(const Matrix& a, Matrix& out) {
    if (!a.isSquare()) fail();
    static Cplx w[MAX_SIZE][MAX_SIZE], inv[MAX_SIZE][MAX_SIZE];
    int n = a.getRows();
    double limit = zeroLimit(a);
    copyToArray(a, w);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            inv[i][j] = (i == j) ? 1.0 : 0.0;

    for (int col = 0; col < n; col++) {
        int p = findPivot(w, n, col);
        if (abs(w[p][col]) <= limit) fail(); // singular: no inverse
        swapRows(w, n, p, col);
        swapRows(inv, n, p, col);

        Cplx pivot = w[col][col];
        for (int j = 0; j < n; j++) {
            w[col][j] /= pivot;
            inv[col][j] /= pivot;
        }
        for (int r = 0; r < n; r++) {
            if (r == col) continue;
            Cplx factor = w[r][col];
            for (int j = 0; j < n; j++) {
                w[r][j] -= factor * w[col][j];
                inv[r][j] -= factor * inv[col][j];
            }
        }
    }

    out.resize(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            out.set(i, j, inv[i][j]);
}

// A / B = A * inverse(B)
inline void divide(const Matrix& a, const Matrix& b, Matrix& out) {
    static Matrix inv;
    inverse(b, inv);
    multiply(a, inv, out);
}

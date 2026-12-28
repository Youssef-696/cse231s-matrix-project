// PART 3 (Member 3): multiply and power.
#pragma once
#include "common.h"

// out must be a different object from a and b.
inline void multiply(const Matrix& a, const Matrix& b, Matrix& out) {
    if (a.getCols() != b.getRows()) fail();
    out.resize(a.getRows(), b.getCols());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < b.getCols(); j++) {
            Cplx sum = 0;
            for (int k = 0; k < a.getCols(); k++)
                sum += a.get(i, k) * b.get(k, j);   // row i times column j
            out.set(i, j, sum);
        }
}

// The exponent must be a positive integer: digits only, not zero.
inline long parsePower(const string& s) {
    if (s.empty() || s.size() > 9) fail();
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') fail();
    long x = atol(s.c_str());
    if (x <= 0) fail();
    return x;
}

// Fast power: A^5 = A * A^4, so we keep squaring instead of multiplying x times.
inline void power(const Matrix& a, long x, Matrix& out) {
    if (!a.isSquare()) fail();
    static Matrix base, temp;
    base = a;
    int n = a.getRows();

    out.resize(n, n);                        // start with the identity matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            out.set(i, j, i == j ? 1.0 : 0.0);

    while (x > 0) {
        if (x % 2 == 1) {
            multiply(out, base, temp);
            out = temp;
        }
        x /= 2;
        if (x > 0) {
            multiply(base, base, temp);
            base = temp;
        }
    }
}

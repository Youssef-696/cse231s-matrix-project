// PART 2 (Member 2): printing, add, subtract, transpose (and main.cpp).
#pragma once
#include <sstream>
#include <iomanip>
#include "common.h"

// Up to 4 decimals, without extra zeros: 4.0000 -> 4, 22.1200 -> 22.12
inline string formatReal(double v) {
    ostringstream ss;
    ss << fixed << setprecision(4) << v;
    string s = ss.str();
    if (s.find('.') != string::npos) {
        while (s[s.size() - 1] == '0') s.erase(s.size() - 1);
        if (s[s.size() - 1] == '.') s.erase(s.size() - 1);
    }
    if (s == "-0") s = "0";
    return s;
}

inline string formatValue(Cplx v) {
    string r = formatReal(v.real());
    string im = formatReal(v.imag());
    if (im == "0") return r;                 // purely real
    if (im == "1") im = "";                  // 1i  -> i
    if (im == "-1") im = "-";                // -1i -> -i
    if (r == "0") return im + "i";           // purely imaginary
    if (im.empty() || im[0] != '-') r += "+";
    return r + im + "i";
}

inline string matrixToString(const Matrix& m) {
    string s = "[";
    for (int i = 0; i < m.getRows(); i++) {
        if (i > 0) s += ";";
        for (int j = 0; j < m.getCols(); j++) {
            if (j > 0) s += " ";
            s += formatValue(m.get(i, j));
        }
    }
    return s + "]";
}

// sign is +1 for add and -1 for subtract.
inline void addOrSubtract(const Matrix& a, const Matrix& b, Matrix& out, double sign) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) fail();
    out.resize(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            out.set(i, j, a.get(i, j) + sign * b.get(i, j));
}

inline void add(const Matrix& a, const Matrix& b, Matrix& out) {
    addOrSubtract(a, b, out, 1);
}

inline void subtract(const Matrix& a, const Matrix& b, Matrix& out) {
    addOrSubtract(a, b, out, -1);
}

// out must be a different object from a.
inline void transpose(const Matrix& a, Matrix& out) {
    out.resize(a.getCols(), a.getRows());
    for (int i = 0; i < a.getRows(); i++)
        for (int j = 0; j < a.getCols(); j++)
            out.set(j, i, a.get(i, j));
}

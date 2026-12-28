#pragma once
#include <sstream>
#include <vector>
#include "common.h"

// Removes spaces, tabs and '\r' from both ends.
inline string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// -5, 2.5 +-.75
inline bool isNumber(const string& s) {
    size_t i = 0;
    int digits = 0, dots = 0;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) i++;
    for (; i < s.size(); i++) {
        if (s[i] >= '0' && s[i] <= '9') digits++;
        else if (s[i] == '.') dots++;
        else return false;
    }
    return digits > 0 && dots <= 1;
}

inline double toNumber(const string& s) {
    if (!isNumber(s)) fail();
    double v = atof(s.c_str());
    if (v > 3.4e38 || v < -3.4e38) fail();   // does not fit in a float
    return v;
}

// Accepts: 5   -2.5   3i   -i   2+3i   2.5-i
inline Cplx parseValue(const string& token) {
    if (token.empty()) fail();
    char last = token[token.size() - 1];
    if (last != 'i' && last != 'j') return Cplx(toNumber(token), 0);

    string body = token.substr(0, token.size() - 1);   // remove the i
    size_t pos = body.find_last_of("+-");              // where imag part starts
    string realText = "0", imagText = body;
    if (pos != string::npos && pos > 0) {
        realText = body.substr(0, pos);
        imagText = body.substr(pos);
    }
    if (imagText == "" || imagText == "+") imagText = "1";
    if (imagText == "-") imagText = "-1";
    return Cplx(toNumber(realText), toNumber(imagText));
}

// Turns "[1 2;3 4]" into a Matrix.
inline void parseMatrix(const string& line, Matrix& m) {
    string s = trim(line);
    if (s.size() < 2 || s[0] != '[' || s[s.size() - 1] != ']') fail();
    s = s.substr(1, s.size() - 2);                      // remove [ ]

    static Cplx data[MAX_SIZE][MAX_SIZE];
    int rows = 0, cols = 0;
    size_t start = 0;
    while (true) {
        size_t semi = s.find(';', start);
        string rowText = (semi == string::npos) ? s.substr(start)
                                                : s.substr(start, semi - start);
        if (rows >= MAX_SIZE) fail();

        istringstream in(rowText);
        string token;
        int count = 0;
        while (in >> token) {
            if (count >= MAX_SIZE) fail();
            data[rows][count] = parseValue(token);
            count++;
        }
        if (count == 0) fail();                         // empty row
        if (rows == 0) cols = count;
        else if (count != cols) fail();                 // unequal rows
        rows++;

        if (semi == string::npos) break;
        start = semi + 1;
    }

    m.resize(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            m.set(i, j, data[i][j]);
}

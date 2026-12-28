// test_part2.cpp - run it and every line should say PASS.
#include "common.h"
#include "part1_input.h"
#include "part2_basic.h"

void check(const string& name, const string& actual, const string& expected) {
    cout << name << ": expected " << expected << ", got " << actual
         << (actual == expected ? "  PASS" : "  FAIL") << endl;
}

int main() {
    static Matrix a, b, out;
    parseMatrix("[1 -2.5 3;4 5.25 6;7 8 9.12]", a);
    parseMatrix("[3 4.2 10.2;12 -1 0;67 2 13]", b);
    add(a, b, out);
    check("add", matrixToString(out), "[4 1.7 13.2;16 4.25 6;74 10 22.12]");
    subtract(a, a, out);
    check("subtract", matrixToString(out), "[0 0 0;0 0 0;0 0 0]");
    parseMatrix("[1 -2.5;4 5.2]", a);
    transpose(a, out);
    check("transpose", matrixToString(out), "[1 4;-2.5 5.2]");
    return 0;
}

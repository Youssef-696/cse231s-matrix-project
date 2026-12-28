// test_part4.cpp - run it and every line should say PASS.
#include "common.h"
#include "part1_input.h"
#include "part2_basic.h"
#include "part4_solve.h"

void check(const string& name, const string& actual, const string& expected) {
    cout << name << ": expected " << expected << ", got " << actual
         << (actual == expected ? "  PASS" : "  FAIL") << endl;
}

int main() {
    static Matrix a, b, out;
    parseMatrix("[1 -2.5;4 5.2]", a);
    check("determinant", formatValue(determinant(a)), "15.2");
    inverse(a, out);
    check("inverse", matrixToString(out), "[0.3421 0.1645;-0.2632 0.0658]");
    divide(a, a, out);
    check("divide", matrixToString(out), "[1 0;0 1]");
    parseMatrix("[1 2 3;4 5 6;7 8 9]", a);
    check("singular det", formatValue(determinant(a)), "0");
    return 0;
}

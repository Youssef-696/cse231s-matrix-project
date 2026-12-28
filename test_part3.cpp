// test_part3.cpp - run it and every line should say PASS.
#include "common.h"
#include "part1_input.h"
#include "part2_basic.h"
#include "part3_multiply.h"

void check(const string& name, const string& actual, const string& expected) {
    cout << name << ": expected " << expected << ", got " << actual
         << (actual == expected ? "  PASS" : "  FAIL") << endl;
}

int main() {
    static Matrix a, b, out;
    parseMatrix("[1 -2.5;4 5.2]", a);
    power(a, parsePower("2"), out);
    check("power", matrixToString(out), "[-9 -15.5;24.8 17.04]");
    parseMatrix("[i]", a);
    multiply(a, a, out);
    check("i times i", matrixToString(out), "[-1]");
    parseMatrix("[1 2;3 4]", a);
    parseMatrix("[5;6]", b);
    multiply(a, b, out);
    check("2x2 times 2x1", matrixToString(out), "[17;39]");
    return 0;
}

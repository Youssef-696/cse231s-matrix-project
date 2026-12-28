// test_part1.cpp - run it and every line should say PASS.
#include "common.h"
#include "part1_input.h"
#include "part2_basic.h"

void check(const string& name, const string& actual, const string& expected) {
    cout << name << ": expected " << expected << ", got " << actual
         << (actual == expected ? "  PASS" : "  FAIL") << endl;
}

int main() {
    static Matrix a, b, out;
    parseMatrix("[1 -2.5;4 5.2]", a);
    check("real matrix", matrixToString(a), "[1 -2.5;4 5.2]");
    parseMatrix("[2+3i -i;4i 5]", a);
    check("complex matrix", matrixToString(a), "[2+3i -i;4i 5]");
    cout << "Bad input, should print ERROR:" << endl;
    parseMatrix("[1 -2.5 10;4 5.2]", a);
    cout << "FAIL" << endl;
    return 0;
}

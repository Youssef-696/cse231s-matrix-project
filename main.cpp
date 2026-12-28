// main.cpp (Member 2): connects the four parts.
#include "common.h"
#include "part1_input.h"
#include "part2_basic.h"
#include "part3_multiply.h"
#include "part4_solve.h"

string readLine() {
    string line;
    if (!getline(cin, line)) fail();        // missing input
    return line;
}

int main() {
    static Matrix a, b, result;
    parseMatrix(readLine(), a);
    string op = trim(readLine());

    if (op == "+" || op == "-" || op == "*" || op == "/") {
        parseMatrix(readLine(), b);
        if (op == "+") add(a, b, result);
        else if (op == "-") subtract(a, b, result);
        else if (op == "*") multiply(a, b, result);
        else divide(a, b, result);
    }
    else if (op == "^") power(a, parsePower(trim(readLine())), result);
    else if (op == "T") transpose(a, result);
    else if (op == "I") inverse(a, result);
    else if (op == "D") {
        cout << formatValue(determinant(a)) << endl;
        return 0;
    }
    else fail();                            // unknown operator

    cout << matrixToString(result) << endl;
    return 0;
}

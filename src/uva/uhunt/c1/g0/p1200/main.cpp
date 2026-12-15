#include <complex>
#include <vector>
#include <iostream>
#include <ostream>

using namespace std;

bool is_variable(string expression) {
    return !expression.empty() && expression[expression.length() - 1] == 'x';
}

pair<int, int> sum_variable_constant(string equation) {
    int sum_variable = 0, sum_constant = 0;

    string expression;
    for (char letter : equation) {
        bool is_empty = expression.empty(), is_operator = letter == '+' || letter == '-';
        if (!is_empty && is_operator) {
            if (is_variable(expression)) {
                if (expression == "x" || expression == "+x") sum_variable += 1;
                else if (expression == "-x") sum_variable -= 1;
                else sum_variable += stoi(expression.substr(0, expression.length() - 1));
            } else {
                sum_constant += stoi(expression);
            }

            expression.clear();
        }

        expression += letter;
    }
    bool is_empty = expression.empty();
    if (!is_empty) {
        if (is_variable(expression)) {
            if (expression == "x" || expression == "+x") sum_variable += 1;
            else if (expression == "-x") sum_variable -= 1;
            else sum_variable += stoi(expression.substr(0, expression.length() - 1));
        } else {
            sum_constant += stoi(expression);
        }

        expression.clear();
    }

    return make_pair(sum_variable, sum_constant);
}

int floor_div(int a, int b) {
    int quotient = a / b, remainder = a % b;
    bool negative_rounding = quotient < 0 && remainder != 0;
    return negative_rounding? quotient - 1 : quotient;
}

// 1200 - A DP Problem
// Time limit: 3.000 seconds
// https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=3641
int main() {
    int totalCases = 0;
    cin >> totalCases;

    for (int i = 0; i < totalCases; i++) {
        string equation;
        cin >> equation;

        string equation1 = equation.substr(0, equation.find_first_of("="));
        string equation2 = equation.substr(equation.find_first_of("=") + 1, equation.length());

        pair<int, int> v1c1 = sum_variable_constant(equation1), v2c2 = sum_variable_constant(equation2);
        int v1 = v1c1.first, c1 = v1c1.second, v2 = v2c2.first, c2 = v2c2.second;
        int v = v1 - v2, c = c2 - c1;

        if (v == 0 && c == 0) cout << "IDENTITY" << endl;
        else if (v == 0 && c != 0) cout << "IMPOSSIBLE" << endl;
        else cout << floor_div(c, v) << endl;
    }
}
#include <complex>
#include <vector>
#include <iostream>
#include <ostream>

using namespace std;

bool is_variable(string expression) {
    return !expression.empty() && expression[expression.length() - 1] == 'x';
}

pair<int, int> get_variable_constant(string expression) {
    int variable = 0, constant = 0;
    bool is_empty = expression.empty();
    if (!is_empty) {
        if (is_variable(expression)) {
            if (expression == "x" || expression == "+x") variable = 1;
            else if (expression == "-x") variable = -1;
            else variable += stoi(expression.substr(0, expression.length() - 1));
        } else {
            constant += stoi(expression);
        }
    }

    return make_pair(variable, constant);
}

pair<int, int> get_sum_variable_constant(string equation) {
    int sum_variable = 0, sum_constant = 0;

    string expression;
    for (char letter: equation) {
        bool is_operator = letter == '+' || letter == '-';
        if (is_operator) {
            pair<int, int> vc = get_variable_constant(expression);
            sum_variable += vc.first, sum_constant += vc.second;
            expression.clear();
        }

        expression += letter;
    }
    pair<int, int> vc = get_variable_constant(expression);
    sum_variable += vc.first, sum_constant += vc.second;

    return make_pair(sum_variable, sum_constant);
}

int get_floor_div(int a, int b) {
    int quotient = a / b, remainder = a % b;
    bool is_negative_rounding = quotient < 0 && remainder != 0;
    return is_negative_rounding ? quotient - 1 : quotient;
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

        int equal_idx = equation.find_first_of("=");
        string equation1 = equation.substr(0, equal_idx);
        string equation2 = equation.substr(equal_idx + 1, equation.length());

        pair<int, int> v1c1 = get_sum_variable_constant(equation1), v2c2 = get_sum_variable_constant(equation2);
        int v1 = v1c1.first, c1 = v1c1.second, v2 = v2c2.first, c2 = v2c2.second;
        int v = v1 - v2, c = c2 - c1;

        if (v == 0 && c == 0) cout << "IDENTITY" << endl;
        else if (v == 0 && c != 0) cout << "IMPOSSIBLE" << endl;
        else cout << get_floor_div(c, v) << endl;
    }
}

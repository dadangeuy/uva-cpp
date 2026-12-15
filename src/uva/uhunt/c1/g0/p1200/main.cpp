#include <complex>
#include <vector>
#include <iostream>
#include <ostream>

using namespace std;

struct Input {
    string equation;
};

struct Output {
    bool is_impossible = true;
    bool is_identity = false;
    int x = 0;
};

class Process {
public:
    Output process(Input input) {
        int equal_idx = input.equation.find_first_of('=');
        string expression1 = input.equation.substr(0, equal_idx);
        string expression2 = input.equation.substr(equal_idx + 1, input.equation.length());

        pair<int, int> vc1 = get_sum_variable_constant(expression1), vc2 = get_sum_variable_constant(expression2);
        int v1 = vc1.first, c1 = vc1.second, v2 = vc2.first, c2 = vc2.second;
        int v = v1 - v2, c = c2 - c1;

        Output output;
        output.is_impossible = (v == 0 && c != 0);
        output.is_identity = (v == 0 && c == 0);
        if (!output.is_impossible && !output.is_identity) {
            output.x = get_floor_div(c, v);
        }

        return output;
    }

private:
    pair<int, int> get_sum_variable_constant(string expression) {
        int sum_variable = 0, sum_constant = 0;
        string term;

        for (char letter: expression) {
            bool is_operator = letter == '+' || letter == '-';
            if (is_operator) {
                pair<int, int> vc = get_variable_constant(term);
                sum_variable += vc.first;
                sum_constant += vc.second;

                term.clear();
            }

            term += letter;
        }

        const pair<int, int> vc = get_variable_constant(term);
        sum_variable += vc.first;
        sum_constant += vc.second;

        return make_pair(sum_variable, sum_constant);
    }

    pair<int, int> get_variable_constant(string term) {
        int variable = 0, constant = 0;
        bool is_empty = term.empty();
        if (!is_empty) {
            bool is_variable = term[term.length() - 1] == 'x';
            if (is_variable) {
                if (term == "x" || term == "+x") variable = 1;
                else if (term == "-x") variable = -1;
                else variable += stoi(term.substr(0, term.length() - 1));
            } else {
                constant += stoi(term);
            }
        }

        return make_pair(variable, constant);
    }

    int get_floor_div(int a, int b) {
        int quotient = a / b, remainder = a % b;
        bool is_negative_rounding = quotient < 0 && remainder != 0;

        return is_negative_rounding ? quotient - 1 : quotient;
    }
};

// 1200 - A DP Problem
// Time limit: 3.000 seconds
// https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=3641
int main() {
    int totalCases = 0;
    cin >> totalCases;

    Process process;
    for (int i = 0; i < totalCases; i++) {
        Input input;
        cin >> input.equation;

        Output output = process.process(input);
        if (output.is_impossible) cout << "IMPOSSIBLE" << endl;
        else if (output.is_identity) cout << "IDENTITY" << endl;
        else cout << output.x << endl;
    }
}

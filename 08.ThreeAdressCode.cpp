#include <bits/stdc++.h>
using namespace std;

int tempCount = 1;

string newTemp() {
    return "t" + to_string(tempCount++);
}
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}
int main() {
    string expr;
    cin >> expr;

    stack<string> operands;
    stack<char> operators;

    for (char ch : expr) {

        // Operand
        if (isalnum(ch)) {
            operands.push(string(1, ch));
        }

        // Opening bracket
        else if (ch == '(') {
            operators.push(ch);
        }

        // Closing bracket
        else if (ch == ')') {
            while (!operators.empty() && operators.top() != '(') {

                string op2 = operands.top(); operands.pop();
                string op1 = operands.top(); operands.pop();
                char op = operators.top(); operators.pop();

                string temp = newTemp();
                cout << temp << " = " << op1 << " " << op << " " << op2 << endl;
                operands.push(temp);
            }
            operators.pop(); // remove '('
        }

        // Operator
        
        else {
            while (!operators.empty() &&
                   operators.top() != '(' &&
                   precedence(operators.top()) >= precedence(ch)) {

                string op2 = operands.top(); operands.pop();
                string op1 = operands.top(); operands.pop();
                char op = operators.top(); operators.pop();

                string temp = newTemp();
                cout << temp << " = " << op1 << " " << op << " " << op2 << endl;
                operands.push(temp);
            }
            operators.push(ch);
        }
    }

    // Remaining operators
    while (!operators.empty()) {
        string op2 = operands.top(); operands.pop();
        string op1 = operands.top(); operands.pop();
        char op = operators.top(); operators.pop();

        string temp = newTemp();
        cout << temp << " = " << op1 << " " << op << " " << op2 << endl;
        operands.push(temp);
    }

    return 0;
}
#include <iostream>
#include <vector>
#include <stack>  // Add this include for the stack class

using namespace std;

// Function to determine the precedence of operators
int precedence(char op) {
    if (op == 'v') return 1; // OR operator
    else if (op == '^') return 2; // AND operator
    else if (op == '~') return 4; // NOT operator (highest precedence)
    else if (op == '>' || op == '<') return 3; // Implies and Bidirectional operators
    return 0; // Default precedence
}

// Function to perform unary NOT operation
bool notOp(bool a) {
    return !a;
}

// Function to perform binary AND operation
bool andOp(bool a, bool b) {
    return a && b;
}

// Function to perform binary OR operation
bool orOp(bool a, bool b) {
    return a || b;
}

// Function to perform binary Implies operation
bool impliesOp(bool a, bool b) {
    return (!a) || b;
}

// Function to perform binary Bidirectional operation
bool bidirectionalOp(bool a, bool b) {
    return (a && b) || (!a && !b);
}

// Function to evaluate a postfix expression
bool evalPostfix(const string& postfix, const vector<bool>& values) {
    stack<bool> operands;

    for (char ch : postfix) {
        if (ch == 'T' || ch == 'F') {
            operands.push(ch == 'T');
        }
        else if (ch == ' ' || ch == '(' || ch == ')') {
            continue;
        }
        else if (ch == '~') {
            // Unary NOT operator
            bool operand = operands.top();
            operands.pop();
            operands.push(notOp(operand));
        }
        else {
            // Binary operators
            bool operand2 = operands.top();
            operands.pop();
            bool operand1 = operands.top();
            operands.pop();

            switch (ch) {
            case 'v':
                operands.push(orOp(operand1, operand2));
                break;
            case '^':
                operands.push(andOp(operand1, operand2));
                break;
            case '>':
                operands.push(impliesOp(operand1, operand2));
                break;
            case '<':
                operands.push(bidirectionalOp(operand1, operand2));
                break;
            }
        }
    }

    return operands.top();
}

// Function to convert infix expression to postfix
string infixToPostfix(const string& expr, const vector<bool>& values) {
    stack<char> operators;
    string postfix = "(";

    for (int i = 0; i < expr.length(); i++) {
        if (expr[i] == ' ')
            continue;

        if (expr[i] == 'A' || expr[i] == 'B' || expr[i] == 'C') {
            postfix += (values[expr[i] - 'A'] ? 'T' : 'F') + " ";
        }
        else if (expr[i] == '(') {
            operators.push(expr[i]);
        }
        else if (expr[i] == ')') {
            while (!operators.empty() && operators.top() != '(') {
                postfix += operators.top();
                operators.pop();
            }
            if (!operators.empty())
                operators.pop();
        }
        else {
            while (!operators.empty() && operators.top() != '(' &&
                precedence(operators.top()) >= precedence(expr[i])) {
                postfix += operators.top();
                operators.pop();
            }
            operators.push(expr[i]);
        }
    }

    while (!operators.empty()) {
        postfix += operators.top();
        operators.pop();
    }

    postfix += ")";
    return postfix;
}

int main() {
    cout << "You can use the following expressions; " << endl
        << "v for OR" << endl
        << "^ for AND" << endl
        << "~ for NOT" << endl
        << "> Implies" << endl
        << "< Bidirectional" << endl;

    string expr;
    cout << "Enter the expression with variables: ";
    cin >> expr;

    int varCount = 0;
    vector<char> variables;

    for (char ch : expr) {
        if (ch >= 'A' && ch <= 'Z') {
            varCount++;
            if (find(variables.begin(), variables.end(), ch) == variables.end()) {
                variables.push_back(ch);
            }
        }
    }

    vector<bool> values(1 << varCount, false);

    cout << "Truth Table for " << expr << endl;

    // Print header
    for (char variable : variables) {
        cout << variable << " ";
    }
    cout << "| Result" << endl;

    // Print separator
    for (int i = 0; i < varCount; i++) {
        cout << "--";
    }
    cout << "|-------" << endl;

    // Print truth table
    for (int i = 0; i < (1 << varCount); i++) {
        for (int j = varCount - 1; j >= 0; j--) {
            cout << ((i >> j) & 1 ? 'T' : 'F') << " ";
        }
        string postfix = infixToPostfix(expr, values);
        bool result = evalPostfix(postfix, values);
        cout << "| " << (result ? "T" : "F") << endl;
    }

    return 0;
}

#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <map>
#include <cctype>
#include <stdexcept>

using namespace std;

bool isNumber(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}

bool isVariable(const string& s) {
    if (s.empty() || !isalpha(static_cast<unsigned char>(s[0]))) return false;
    for (char c : s) {
        if (!isalnum(static_cast<unsigned char>(c))) return false;
    }
    return true;
}


vector<string> tokenize(const string& expr) {
    vector<string> tokens;
    size_t i = 0;
    while (i < expr.length()) {
        if (isspace(expr[i])) {
            i++;
            continue;
        }
        if (isdigit(expr[i])) {
            string num;
            while (i < expr.length() && isdigit(expr[i])) {
                num += expr[i++];
            }
            if (i < expr.length() && isalpha(expr[i])) {
                throw runtime_error("Error: invalid identifier (starts with a digit).");
            }
            tokens.push_back(num);
        }
        else if (isalpha(expr[i])) {
            string var;
            while (i < expr.length() && isalnum(expr[i])) {
                var += expr[i++];
            }
            tokens.push_back(var);
        }
        else if (expr[i] == '+') {
            if (i + 1 < expr.length() && expr[i + 1] == '+') {
                tokens.push_back("++");
                i += 2;
            } else {
                tokens.push_back("+");
                i++;
            }
        }
        else if (expr[i] == '-') {
            if (i + 1 < expr.length() && expr[i + 1] == '-') {
                tokens.push_back("--");
                i += 2;
            } else {
                tokens.push_back("-");
                i++;
            }
        }
        else if (expr[i] == '*' || expr[i] == '(' || expr[i] == ')') {
            tokens.push_back(string(1, expr[i]));
            i++;
        }
        else {
            throw runtime_error(string("Error: invalid character '") + expr[i] + "'.");
        }
    }
    return tokens;
}

int getPrecedence(const string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*") return 2;
    if (op == "u+" || op == "u-") return 3;
    return 0;
}

vector<string> toRPN(const vector<string>& tokens) {
    vector<string> output;
    stack<string> st;

    for (size_t i = 0; i < tokens.size(); ++i) {
        string token = tokens[i];

        if (isNumber(token) || isVariable(token)) {
            output.push_back(token);
        }
        else if (token == "++" || token == "--") {
            if (i == 0 || (!isNumber(tokens[i - 1]) && !isVariable(tokens[i - 1]) && tokens[i - 1] != ")")) {
                throw runtime_error("Error: postfix operator '" + token + "' must follow an operand.");
            }
            output.push_back("p" + token);
        }
        else if (token == "(") {
            st.push(token);
        }
        else if (token == ")") {
            while (!st.empty() && st.top() != "(") {
                output.push_back(st.top());
                st.pop();
            }
            if (st.empty()) {
                throw runtime_error("Error: mismatched parentheses (extra closing parenthesis).");
            }
            st.pop();
        }
        else if (token == "+" || token == "-" || token == "*") {
            if ((token == "+" || token == "-") &&
                (i == 0 || tokens[i - 1] == "(" || tokens[i - 1] == "+" || tokens[i - 1] == "-" || tokens[i - 1] == "*")) {
                token = "u" + token;
            }

            bool isRightAssoc = (token == "u+" || token == "u-");

            while (!st.empty() && st.top() != "(") {
                string top = st.top();
                if (getPrecedence(top) > getPrecedence(token) ||
                   (getPrecedence(top) == getPrecedence(token) && !isRightAssoc)) {
                    output.push_back(top);
                    st.pop();
                } else {
                    break;
                }
            }
            st.push(token);
        }
    }

    while (!st.empty()) {
        if (st.top() == "(") {
            throw runtime_error("Error: mismatched parentheses (unclosed parenthesis).");
        }
        output.push_back(st.top());
        st.pop();
    }

    return output;
}

long long evaluateRPN(const vector<string>& rpn, const map<string, long long>& vars) {
    stack<long long> st;

    for (const string& token : rpn) {
        if (isNumber(token)) {
            st.push(stoll(token));
        }
        else if (isVariable(token)) {
            st.push(vars.at(token));
        }
        else if (token == "u+" || token == "u-" || token == "p++" || token == "p--") {
            if (st.empty()) {
                throw runtime_error("Error: insufficient operands for unary operation.");
            }
            long long a = st.top();
            st.pop();

            if (token == "u+") st.push(a);
            else if (token == "u-") st.push(-a);
            else if (token == "p++") st.push(a + 1);
            else if (token == "p--") st.push(a - 1);
        }
        else if (token == "+" || token == "-" || token == "*") {
            if (st.size() < 2) {
                throw runtime_error("Error: insufficient operands for binary operation.");
            }
            long long b = st.top(); st.pop();
            long long a = st.top(); st.pop();

            if (token == "+") st.push(a + b);
            else if (token == "-") st.push(a - b);
            else if (token == "*") st.push(a * b);
        }
    }

    if (st.size() != 1) {
        throw runtime_error("Error: invalid expression syntax (extra operands).");
    }

    return st.top();
}

int main() {
    string expression;
    cout << "Enter expression: ";
    getline(cin, expression);

    try {
        vector<string> tokens = tokenize(expression);
        if (tokens.empty()) {
            throw runtime_error("Error: empty expression.");
        }

        vector<string> rpn = toRPN(tokens);

        cout << "Reverse Polish Notation: ";
        for (const string& t : rpn) {
            cout << t << " ";
        }
        cout << endl;

        map<string, long long> variables;
        for (const string& t : rpn) {
            if (isVariable(t) && variables.find(t) == variables.end()) {
                long long val;
                cout << "Enter value for variable '" << t << "' (N U {0}): ";
                if (!(cin >> val) || val < 0) {
                    throw runtime_error("Error: variable value must belong to N U {0} (integer >= 0).");
                }
                variables[t] = val;
            }
        }

        long long result = evaluateRPN(rpn, variables);
        cout << "Result: " << result << endl;

    } catch (const exception& e) {
        cerr << e.what() << endl;
    }

    return 0;
}

#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include <stack>
using namespace std;

bool isKeyword(const string& word) {
    string keywords[] = {"int", "float", "if", "else", "for", "while", "return", "void", "main"};
    for (auto &kw : keywords) {
        if (word == kw)
            return true;
    }
    return false;
}

bool isOperator(char c) {
    string ops = "+-*/=%<>!";
    return ops.find(c) != string::npos;
}

bool isBalanced(const string& code) {
    stack<char> s;
    for (char c : code) {
        if (c == '(' || c == '{' || c == '[')
            s.push(c);
        else if (c == ')' || c == '}' || c == ']') {
            if (s.empty())
                return false;
            char top = s.top();
            if ((c == ')' && top == '(') ||
                (c == '}' && top == '{') ||
                (c == ']' && top == '['))
                s.pop();
            else
                return false;
        }
    }
    return s.empty();
}

void tokenize(const string& code) {
    cout << "\n=== Tokens Found ===\n";
    regex tokenRegex(R"([\w]+|[{}();=+*/<>!-])");
    auto words_begin = sregex_iterator(code.begin(), code.end(), tokenRegex);
    auto words_end = sregex_iterator();

    for (auto i = words_begin; i != words_end; ++i) {
        string token = (*i).str();
        if (isKeyword(token))
            cout << "Keyword:\t" << token << endl;
        else if (regex_match(token, regex("[0-9]+")))
            cout << "Number:\t\t" << token << endl;
        else if (regex_match(token, regex("[a-zA-Z_][a-zA-Z0-9_]*")))
            cout << "Identifier:\t" << token << endl;
        else if (isOperator(token[0]))
            cout << "Operator:\t" << token << endl;
        else if (token == "{" || token == "}" || token == "(" || token == ")" || token == ";")
            cout << "Symbol:\t\t" << token << endl;
        else
            cout << "Unknown Token:\t" << token << endl;
    }
}

bool hasMissingSemicolon(const string& code) {
    regex stmtRegex(R"([a-zA-Z_][a-zA-Z0-9_]*\s*=\s*[^;]+$)");
    return regex_search(code, stmtRegex);
}

int main() {
    string code;
    cout << "Enter your code (end with #):\n";
    string line;
    while (getline(cin, line)) {
        if (line == "#") break;
        code += line + "\n";
    }

    tokenize(code);

    cout << "\n=== Syntax Checking ===\n";
    bool balanced = isBalanced(code);
    if (!balanced)
        cout << "Error: Unbalanced parentheses or brackets!\n";
    else
        cout << "Parentheses and brackets are balanced.\n";

    if (hasMissingSemicolon(code))
        cout << "Error: Missing semicolon in statement.\n";
    else
        cout << "All statements properly terminated.\n";

    cout << "\nSyntax check complete.\n";
    return 0;
}

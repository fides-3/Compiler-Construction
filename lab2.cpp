#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

enum TokenType {
    KEYWORD, OPERATOR, RELATIONAL_OPERATOR, PUNCTUATION, IDENTIFIER, CONSTANT
};

struct Token {
    string lexeme;
    TokenType type;
};

const vector<string> keywords = {"int", "if", "then", "else", "endif", "while", "do", "enddo", "print"};
const vector<string> operators = {"=", "+", "-", "*", "/", "(", ")", "[", "]"};
const vector<string> relational_operators = {"<=", ">=", "==", "!=", "<", ">"};
const vector<char> punctuation = {';', ','};

bool isKeyword(const string& word) {
    for (const string& k : keywords) if (word == k) return true;
    return false;
}
bool isOperator(const string& op) {
    for (const string& o : operators) if (op == o) return true;
    return false;
}
bool isRelationalOperator(const string& op) {
    for (const string& o : relational_operators) if (op == o) return true;
    return false;
}
bool isPunctuation(char c) {
    for (char p : punctuation) if (c == p) return true;
    return false;
}

vector<Token> tokenize(const string& program) {
    vector<Token> tokens;
    size_t i = 0;

    while (i < program.size()) {
        char ch = program[i];

        // Skip whitespace
        if (isspace(ch)) { i++; continue; }

        // Two-char relational operators
        if (i + 1 < program.size()) {
            string two = string(1, ch) + program[i + 1];
            if (isRelationalOperator(two)) {
                tokens.push_back({two, RELATIONAL_OPERATOR});
                i += 2; continue;
            }
        }

        // One-char relational operators
        string one(1, ch);
        if (isRelationalOperator(one)) {
            tokens.push_back({one, RELATIONAL_OPERATOR});
            i++; continue;
        }

        // Operators
        if (isOperator(one)) {
            tokens.push_back({one, OPERATOR});
            i++; continue;
        }

        // Punctuation
        if (isPunctuation(ch)) {
            tokens.push_back({one, PUNCTUATION});
            i++; continue;
        }

        // Identifiers and keywords
        if (isalpha(ch)) {
            string lexeme = "";
            while (i < program.size() && (isalpha(program[i]) || isdigit(program[i])))
                lexeme += program[i++];
            tokens.push_back({lexeme, isKeyword(lexeme) ? KEYWORD : IDENTIFIER});
            continue;
        }

        // Constants
        if (isdigit(ch)) {
            string lexeme = "";
            while (i < program.size() && isdigit(program[i]))
                lexeme += program[i++];
            tokens.push_back({lexeme, CONSTANT});
            continue;
        }

        i++; // skip unknown
    }
    return tokens;
}

void printTokens(const vector<Token>& tokens) {
    for (const Token& t : tokens) {
        string type;
        switch (t.type) {
            case KEYWORD:             type = "Keyword";             break;
            case OPERATOR:            type = "Operator";            break;
            case RELATIONAL_OPERATOR: type = "Relational Operator"; break;
            case PUNCTUATION:         type = "Punctuation";         break;
            case IDENTIFIER:          type = "Identifier";          break;
            case CONSTANT:            type = "Constant";            break;
            default:                  type = "Unknown";             break;
        }
        cout << t.lexeme << " : " << type << endl;
    }
}

int main() {
    string program = "int x = 10; if (x < 20) then print(x); endif";
    vector<Token> tokens = tokenize(program);
    cout << "Tokens:" << endl;
    printTokens(tokens);
    return 0;
}
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

ofstream OutFile("output.txt");

void printBoth(string text) {
    cout << text << endl;
    OutFile << text << endl;
}


bool isKeyword(string word) {
    string keywords[] = {
        "auto", "bool", "char", "char8_t", "char16_t", "char32_t",
        "double", "float", "int", "long", "short", "signed", "unsigned",
        "void", "wchar_t", "break", "case", "continue", "default", "do",
        "else", "for", "goto", "if", "return", "switch", "while",
        "alignas", "alignof", "asm", "concept", "const", "consteval",
        "constexpr", "constinit", "decltype", "explicit", "export",
        "extern", "friend", "inline", "mutable", "noexcept", "register",
        "requires", "static", "static_assert", "thread_local",
        "typedef", "typeid", "typename", "using", "volatile",
        "class", "enum", "namespace", "struct", "template", "this",
        "union", "virtual", "private", "protected", "public",
        "delete", "new", "catch", "throw", "try",
        "const_cast", "dynamic_cast", "reinterpret_cast", "static_cast",
        "false", "nullptr", "true", "co_await", "co_return", "co_yield",
        "import", "module", "main", "sizeof"
    };

    int size = sizeof(keywords) / sizeof(keywords[0]);
    for (int i = 0; i < size; i++) {
        if (word == keywords[i]) {
            return true;
        }
    }
    return false;
}


bool isOperator(string word) {
    string operators[] = {
        "+", "-", "*", "/", "%", "=",
        "+=", "-=", "*=", "/=", "%=",
        "++", "--",
        "==", "!=", "<", ">", "<=", ">=", "<=>",
        "!", "&&", "||",
        "~", "&", "|", "^", "<<", ">>",
        "&=", "|=", "^=", "<<=", ">>=",
        "->", "->*", ".*", "?", "::"
    };

    int size = sizeof(operators) / sizeof(operators[0]);
    for (int i = 0; i < size; i++) {
        if (word == operators[i]) {
            return true;
        }
    }
    return false;
}


bool isPunctuation(string word) {
    string punctuation[] = {
        ";", ",", ":", ".", "(", ")", "{", "}", "[", "]", "#", "##"
    };

    int size = sizeof(punctuation) / sizeof(punctuation[0]);
    for (int i = 0; i < size; i++) {
        if (word == punctuation[i]) {
            return true;
        }
    }
    return false;
}


bool isNumber(string s) {
    if (s.empty()) return false;

    bool flag = true;
    int dotCount = 0;
    int digitCount = 0;

    for (int i = 0; i < s.length(); i++) {
        if ((int)s[i] == 46) {
            dotCount++;
            if (dotCount > 1) {
                flag = false;
                break;
            }
        }
        else if ((int)s[i] >= 48 && (int)s[i] <= 57) {
            digitCount++;
        }
        else {
            flag = false;
            break;
        }
    }

    return (flag && digitCount > 0);
}


bool isIdentifier(string s) {
    if (s.empty()) return false;

    if (!(((int)s[0] >= 65 && (int)s[0] <= 90) ||
          ((int)s[0] >= 97 && (int)s[0] <= 122) ||
          (int)s[0] == 95)) {
        return false;
    }

    for (int i = 1; i < s.length(); i++) {
        if (!(((int)s[i] >= 65 && (int)s[i] <= 90) ||
              ((int)s[i] >= 97 && (int)s[i] <= 122) ||
              (int)s[i] == 95 ||
              ((int)s[i] >= 48 && (int)s[i] <= 57))) {
            return false;
        }
    }
    return true;
}


bool isLiteral(string word) {
    if (word.length() >= 2) {
        if (((int)word[0] == 34 && (int)word[word.length() - 1] == 34) ||
            ((int)word[0] == 39 && (int)word[word.length() - 1] == 39)) {
            return true;
        }
    }
    return false;
}


void classifyToken(string word) {
    if (isKeyword(word)) {
        printBoth("  " + word + " : Keyword");
    }
    else if (isOperator(word)) {
        printBoth("  " + word + " : Operator");
    }
    else if (isPunctuation(word)) {
        printBoth("  " + word + " : Punctuation");
    }
    else if (isNumber(word)) {
        printBoth("  " + word + " : Numeric Constant");
    }
    else if (isIdentifier(word)) {
        printBoth("  " + word + " : Identifier");
    }
    else if (isLiteral(word)) {
        printBoth("  " + word + " : String/Char Literal");
    }
    else {
        printBoth("  " + word + " : Invalid Token");
    }
}


void processLine(string myText, int lineNum) {
    printBoth("\n--- Line " + to_string(lineNum) + ": " + myText + " ---");

    int tokenCount = 0;
    int n = myText.length();
    int start = 0;

    while (start < n) {

        while (start < n && (myText[start] == ' ' || myText[start] == '\t' || myText[start] == '\r')) {
            start++;
        }
        if (start >= n) break;

        int End = start;


        if ((int)myText[start] == 34) {
            End++;
            while (End < n && (int)myText[End] != 34) {
                End++;
            }
            if (End < n) End++;
        }
        else {
            while (End < n && myText[End] != ' ' && myText[End] != '\t' && myText[End] != '\r') {
                End++;
            }
        }

        string token = myText.substr(start, End - start);

        if (token == "//") {
            break;
        }

        classifyToken(token);
        tokenCount++;
        start = End + 1;
    }
    printBoth("Total tokens in Line " + to_string(lineNum) + ": " + to_string(tokenCount));
}


void readFile(string filename) {
    ifstream MyReadFile(filename);

    if (!MyReadFile.is_open()) {
        cout << "Error opening " << filename << "!" << endl;
        return;
    }

    string myText;
    int lineNum = 1;

    while (getline(MyReadFile, myText)) {
        processLine(myText, lineNum);
        lineNum++;
    }

    MyReadFile.close();
}

int main() {
    readFile("text_code.txt");
    OutFile.close();
    return 0;
}

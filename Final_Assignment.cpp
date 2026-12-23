#include <iostream>
#include <string>

using namespace std;

bool checkDFA(string input) {
    const int DEAD = 25;

    int dfa[26][2] = {
        {DEAD, 1},
        {2, DEAD},
        {3, 4},
        {5, 6},
        {7, 8},
        {5, 6},
        {9, 10},
        {11, 12},
        {3, 8},
        {13, 14},
        {15, 10},
        {5, 6},
        {16, 17},
        {5, 6},
        {18, 6},
        {5, 6},
        {19, 20},
        {21, 17},
        {13, 14},
        {5, 6},
        {22, 23},
        {5, 6},
        {19, 20},
        {24, 17},
        {13, 14},
        {DEAD, DEAD}
    };

    bool isFinal[26] = {
        false, false, false, true, false,
        true, false, true, false, true,
        false, true, false, true, true,
        true, true, false, true, true,
        true, true, true, false, true,
        false
    };

    string stateNames[26] = {
        "A", "B", "C", "D", "E", "F", "G", "H", "I", "J",
        "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T",
        "U", "V", "W", "X", "Y", "Dead"
    };

    int currentState = 0;
    cout << "\nTransitions:\n";
    cout << stateNames[currentState];

    for (int i = 0; i < input.length(); i++) {
        char ch = input[i];
        int symbol;

        if (ch == 'a') {
            symbol = 0;
        } else if (ch == 'b') {
            symbol = 1;
        } else {
            cout << "\nInvalid character '" << ch << "'! Only 'a' and 'b' are allowed.\n";
            return false;
        }

        currentState = dfa[currentState][symbol];
        cout << " --(" << ch << ")--> " << stateNames[currentState];
    }

    cout << "\n\nFinal State: " << stateNames[currentState] << endl;
    return isFinal[currentState];
}

int main() {
    string input;
    cout << "Enter a string over {a, b}: ";
    cin >> input;

    if (checkDFA(input)) {
        cout << "Result: ACCEPTED" << endl;
    } else {
        cout << "Result: REJECTED" << endl;
    }
    return 0;
}

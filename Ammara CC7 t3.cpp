#include <iostream>
#include <string>
using namespace std;

string input;
int i = 0;

void E();
void Eprime();
void T();
void Tprime();
void F();

void error() {
    cout << "Syntax Error\n";
    exit(0);
}

// E --> T E'
void E() {
    T();
    Eprime();
}

// E' --> + T E' | - T E' | e
void Eprime() {
    if (input[i] == '+') {
        i++;
        T();
        Eprime();
    }
    else if (input[i] == '-') {
        i++;
        T();
        Eprime();
    }
}

// T --> F T'
void T() {
    F();
    Tprime();
}

// T' --> * F T' | / F T' | e
void Tprime() {
    if (input[i] == '*') {
        i++;
        F();
        Tprime();
    }
    else if (input[i] == '/') {
        i++;
        F();
        Tprime();
    }
}

// F --> id | (E)
void F() {
    if (input.substr(i, 2) == "id") {
        i += 2;
    }
    else if (input[i] == '(') {
        i++;
        E();
        if (input[i] == ')')
            i++;
        else
            error();
    }
    else {
        error();
    }
}

int main() {
    cout << "Enter expression: ";
    cin >> input;

    E();

    if (i == input.length())
        cout << "String Accepted\n";
    else
        cout << "String Rejected\n";

    return 0;
}

#include <iostream>
#include <string>
using namespace std;

string input;
int i = 0;

// Function declarations
void E();
void Eprime();
void T();
void Tprime();
void F();

// Match function
void match(char expected) {
    if (input[i] == expected) {
        i++;
    } else {
        cout << "Syntax Error\n";
        exit(0);
    }
}

// E --> T E'
void E() {
    T();
    Eprime();
}

// E' --> - T E' | e
void Eprime() {
    if (input[i] == '-') {
        match('-');
        T();
        Eprime();
    }
}

// T --> F T'
void T() {
    F();
    Tprime();
}

// T' --> * F T' | e
void Tprime() {
    if (input[i] == '*') {
        match('*');
        F();
        Tprime();
    }
}

// F --> i | (E)
void F() {
    if (input[i] == 'i') {
        match('i');
    }
    else if (input[i] == '(') {
        match('(');
        E();
        match(')');
    }
    else {
        cout << "Syntax Error\n";
        exit(0);
    }
}

// Main function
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

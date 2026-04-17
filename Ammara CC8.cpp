#include <iostream>
#include <string>
using namespace std;

string input;   // stores input string
int i = 0;      // pointer to current position in input

void S();       // function for non-terminal S

// function to handle error
void error()
{
    cout << "String Rejected" << endl;
    exit(0);
}

// function to match terminal symbols
void match(char c)
{
    // if current input character matches expected character
    if(input[i] == c)
        i++;    // move to next character
    else
        error(); // mismatch ? reject
}

// function for grammar rule: S ? aSb | e
void S()
{
    // check if current symbol is 'a'
    if(input[i] == 'a')
    {
        match('a');   // match 'a' from input

        S();          // recursive call for S (parsing middle part)

        match('b');   // after recursion, match corresponding 'b'
    }
    // else case ? e production
    // do nothing (empty string)
}

int main()
{
    cout << "Enter string: ";
    cin >> input;

    S();  // start parsing from start symbol S

    // if entire string is consumed
    if(input[i] == '\0')
        cout << "String Accepted" << endl;
    else
        cout << "String Rejected" << endl;

    return 0;
}

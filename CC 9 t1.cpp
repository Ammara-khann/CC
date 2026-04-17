#include <iostream>
#include <stack>
#include <vector>
#include <map>
using namespace std;

int main() {

    // ===== ACTION TABLE =====
    map<int, map<string, string>> action;

    action[0]["a"] = "s3";
    action[0]["b"] = "s4";

    action[1]["$"] = "acc";

    action[2]["c"] = "s6";
    action[2]["d"] = "s7";

    action[3]["a"] = "s3";
    action[3]["b"] = "s4";

    action[4]["a"] = "r3";
    action[4]["b"] = "r3";
    action[4]["c"] = "r3";
    action[4]["d"] = "r3";
    action[4]["$"] = "r3";

    action[5]["$"] = "r1";

    action[6]["c"] = "s6";
    action[6]["d"] = "s7";

    action[7]["a"] = "r5";
    action[7]["b"] = "r5";
    action[7]["c"] = "r5";
    action[7]["d"] = "r5";
    action[7]["$"] = "r5";

    action[8]["a"] = "r2";
    action[8]["b"] = "r2";
    action[8]["c"] = "r2";
    action[8]["d"] = "r2";
    action[8]["$"] = "r2";

    action[9]["a"] = "r4";
    action[9]["b"] = "r4";
    action[9]["c"] = "r4";
    action[9]["d"] = "r4";
    action[9]["$"] = "r4";


    // ===== GOTO TABLE =====
    map<int, map<string, int>> goTo;

    goTo[0]["S"] = 1;
    goTo[0]["A"] = 2;

    goTo[2]["B"] = 5;

    goTo[3]["A"] = 8;

    goTo[6]["B"] = 9;


    // ===== PRODUCTION LENGTH =====
    map<int, int> prodLen;
    prodLen[1] = 2; // S ? A B
    prodLen[2] = 2; // A ? a A
    prodLen[3] = 1; // A ? b
    prodLen[4] = 2; // B ? c B
    prodLen[5] = 1; // B ? d


    // ===== INPUT =====
    vector<string> input;
    string sym;

    cout << "Enter input (space separated, end with $): ";
    while (cin >> sym) {
        input.push_back(sym);
        if (sym == "$") break;
    }


    // ===== STACK =====
    stack<int> st;
    st.push(0);

    int i = 0;

    cout << "\n=== Parsing Steps ===\n";

    while (true) {
        int state = st.top();
        string curr = input[i];

        if (action[state][curr] == "") {
            cout << "Error at symbol: " << curr << endl;
            break;
        }

        string act = action[state][curr];

        if (act[0] == 's') {
            // SHIFT
            int next = stoi(act.substr(1));
            st.push(next);

            cout << "Shift '" << curr << "', push state " << next << endl;
            i++;
        }

        else if (act[0] == 'r') {
            // REDUCE
            int prod = stoi(act.substr(1));
            int len = prodLen[prod];

            for (int j = 0; j < len; j++)
                st.pop();

            int top = st.top();
            string lhs;

            if (prod == 1) lhs = "S";
            else if (prod == 2 || prod == 3) lhs = "A";
            else lhs = "B";

            st.push(goTo[top][lhs]);

            cout << "Reduce by production " << prod << " (";

            if (prod == 1) cout << "S ? A B";
            else if (prod == 2) cout << "A ? a A";
            else if (prod == 3) cout << "A ? b";
            else if (prod == 4) cout << "B ? c B";
            else cout << "B ? d";

            cout << "), push state " << st.top() << endl;
        }

        else if (act == "acc") {
            cout << "Input Accepted ?" << endl;
            break;
        }
    }

    return 0;
}

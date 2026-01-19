#include <iostream>
#include <sstream>
using namespace std;

int main() {
    int n;
    //cout << "Enter number of TAC statements: ";
    cin >> n;
    cin.ignore();

    cout << "\nOperator Arg1 Arg2 Result\n";

    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);

        string result, eq, arg1, op, arg2;
        stringstream ss(line);

        ss >> result >> eq >> arg1;

        if (ss >> op >> arg2) {
            // result = arg1 op arg2
            cout << "   "<<op << "\t   " << arg1 << "\t" << arg2 << "\t" << result << endl;
        } else {
            // result = arg1
            cout << "   =       " << arg1 << "\t-\t" << result << endl;
        }
    }

    return 0;
}

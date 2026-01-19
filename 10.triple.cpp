#include <iostream>
#include <sstream>
#include <map>
using namespace std;

int main() {
    int n;
    //cout << "Enter number of TAC statements: ";
    cin >> n;
    cin.ignore();

    map<string, int> indexMap;
    int index = 0;

    cout << "\nIndex  Op  Arg1  Arg2\n";

    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);

        string result, eq, arg1, op, arg2;
        stringstream ss(line);

        ss >> result >> eq >> arg1;

        cout << index << "\t";

        if (ss >> op >> arg2) {
            // replace temporaries by index
            if (indexMap.count(arg1)) arg1 = "(" + to_string(indexMap[arg1]) + ")";
            if (indexMap.count(arg2)) arg2 = "(" + to_string(indexMap[arg2]) + ")";

            cout << "   "<<op << " \t" << arg1 << "\t" << arg2 << endl;
        } else {
            // assignment
            if (indexMap.count(arg1)) arg1 = "(" + to_string(indexMap[arg1]) + ")";
            cout << "=\t" << arg1 << "\t" << result << endl;
        }

        indexMap[result] = index;
        index++;
    }

    return 0;
}

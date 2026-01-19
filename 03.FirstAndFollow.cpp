#include <bits/stdc++.h>
using namespace std;

map<char, string> prod;
map<char, set<char>> FIRST, FOLLOW;

int main() {
    int n;
    //cout << "Enter number of productions: ";
    cin >> n;
    char start;
    for (int i = 0; i < n; i++) {
        char lhs;
        string rhs;
        cin >> lhs >> rhs;
        prod[lhs] = rhs;
        if (i == 0) start = lhs;
    }

    // FIRST
    for (auto p : prod) {
        char lhs = p.first;
        char firstChar = p.second[0];

        if (!isupper(firstChar))
            FIRST[lhs].insert(firstChar);
        else
            FIRST[lhs].insert(prod[firstChar][0]);
    }

    // FOLLOW
    FOLLOW[start].insert('$');

    for (auto p : prod) {
        char lhs = p.first;
        string rhs = p.second;

        for (int i = 0; i < rhs.length() - 1; i++) {
            char curr = rhs[i];
            char next = rhs[i + 1];

            if (isupper(curr)) {
                if (!isupper(next))
                    FOLLOW[curr].insert(next);
                else
                    FOLLOW[curr].insert(prod[next][0]);
            }
        }

        char last = rhs[rhs.length() - 1];
        if (isupper(last))
            FOLLOW[last].insert('$');
    }

    // Output
    cout << "\nFIRST:\n";
    for (auto p : FIRST) {
        cout << p.first << " : ";
        for (char c : p.second) cout << c << " ";
        cout << endl;
    }

    cout << "\nFOLLOW:\n";
    for (auto p : FOLLOW) {
        cout << p.first << " : ";
        for (char c : p.second) cout << c << " ";
        cout << endl;
    }

    return 0;
}

#include <bits/stdc++.h>
using namespace std;


int main() {
    int n;
    cout << "Enter number of productions: ";
    cin >> n;

    map<string, vector<string>> grammar;

    cout << "Enter productions (format: A A+a):\n";
    for (int i = 0; i < n; i++) {
        string lhs, rhs;
        cin >> lhs >> rhs;
        grammar[lhs].push_back(rhs);   // key → multiple values
    }

    cout << "\nAfter removing immediate left recursion:\n";

    // Process each non-terminal (key)
    for (auto &entry : grammar) {
        string A = entry.first;
        vector<string> prods = entry.second;

        vector<string> alpha, beta;

        // Separate α and β
        for (string s : prods) {
            if (s[0] == A[0]) {
                alpha.push_back(s.substr(1)); // remove A
            } else {
                beta.push_back(s);
            }
        }

        // If no left recursion
        if (alpha.empty()) {
            for (string s : prods) {
                cout << A << " -> " << s << endl;
            }
        }
        // If left recursion exists
        else {
            string Aprime = A + "'";

            // A → βA'
            cout << A << " -> ";
            for (int i = 0; i < beta.size(); i++) {
                cout << beta[i] << Aprime;
                if (i != beta.size() - 1) cout << " | ";
            }
            cout << endl;

            // A' → αA' | ε
            cout << Aprime << " -> ";
            for (int i = 0; i < alpha.size(); i++) {
                cout << alpha[i] << Aprime << " | ";
            }
            cout << "ε" << endl;
        }
    }

    return 0;
}
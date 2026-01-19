#include <bits/stdc++.h>
using namespace std;

map<char, vector<string>> prod;
map<char, set<char>> FIRST, FOLLOW;
map<char, map<char, string>> table;
set<char> nonTerminals;
char startSymbol;

// FIRST
void findFirst(char c) {
    if (!isupper(c)) {
        FIRST[c].insert(c);
        return;
    }

    for (string rhs : prod[c]) {
        if (rhs == "#") {
            FIRST[c].insert('#');
            continue;
        }

        for (int i = 0; i < rhs.size(); i++) {
            char sym = rhs[i];
            findFirst(sym);

            for (char x : FIRST[sym])
                if (x != '#')
                    FIRST[c].insert(x);

            if (!FIRST[sym].count('#'))
                break;

            if (i == rhs.size() - 1)
                FIRST[c].insert('#');
        }
    }
}

// FOLLOW
void findFollow(char c) {
    if (c == startSymbol)
        FOLLOW[c].insert('$');

    for (auto p : prod) {
        char lhs = p.first;

        for (string rhs : p.second) {
            for (int i = 0; i < rhs.size(); i++) {
                if (rhs[i] == c) {
                    bool eps = true;

                    for (int j = i + 1; j < rhs.size(); j++) {
                        char next = rhs[j];
                        findFirst(next);

                        for (char x : FIRST[next])
                            if (x != '#')
                                FOLLOW[c].insert(x);

                        if (!FIRST[next].count('#')) {
                            eps = false;
                            break;
                        }
                    }

                    if (i == rhs.size() - 1 || eps) {
                        if (lhs != c) {
                            findFollow(lhs);
                            for (char x : FOLLOW[lhs])
                                FOLLOW[c].insert(x);
                        }
                    }
                }
            }
        }
    }
}

int main() {
    int n;
    //cout << "Enter number of productions: ";
    cin >> n;
    //cout << "Use # for epsilon\n";

    for (int i = 0; i < n; i++) {
        char lhs;
        string rhs;
        cin >> lhs >> rhs;
        prod[lhs].push_back(rhs);
        nonTerminals.insert(lhs);
        if (i == 0) startSymbol = lhs;
    }

    // FIRST
    for (char nt : nonTerminals)
        findFirst(nt);

    // FOLLOW
    for (char nt : nonTerminals)
        findFollow(nt);

    // Build LL(1) Table
    for (auto p : prod) {
        char A = p.first;
        for (string alpha : p.second) {
            set<char> firstAlpha;

            if (alpha == "#")
                firstAlpha.insert('#');
            else {
                char sym = alpha[0];
                findFirst(sym);
                firstAlpha = FIRST[sym];
            }

            for (char t : firstAlpha) {
                if (t != '#')
                    table[A][t] = alpha;
            }

            if (firstAlpha.count('#')) {
                for (char b : FOLLOW[A])
                    table[A][b] = alpha;
            }
        }
    }

    // Output FIRST
    cout << "\nFIRST Sets\n";
    for (char nt : nonTerminals) {
        cout << "FIRST(" << nt << ") = { ";
        for (char x : FIRST[nt]) cout << x << " ";
        cout << "}\n";
    }

    // Output FOLLOW
    cout << "\nFOLLOW Sets\n";
    for (char nt : nonTerminals) {
        cout << "FOLLOW(" << nt << ") = { ";
        for (char x : FOLLOW[nt]) cout << x << " ";
        cout << "}\n";
    }

    // Output LL(1) Table
    cout << "\nLL(1) Parsing Table\n";
    for (auto row : table) {
        for (auto col : row.second) {
            cout << "M[" << row.first << "," << col.first << "] = "
                 << row.first << "->" << col.second << endl;
        }
    }

    return 0;
}

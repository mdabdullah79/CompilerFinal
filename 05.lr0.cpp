#include <bits/stdc++.h>
using namespace std;

struct Item {
    char lhs;
    string rhs;
    int dot;
};

vector<Item> grammar;
vector<vector<Item>> states;
map<pair<int,char>, int> transitions;

// check item equality
bool sameItem(Item a, Item b) {
    return a.lhs == b.lhs && a.rhs == b.rhs && a.dot == b.dot;
}

// closure
vector<Item> closure(vector<Item> I) {
    bool added = true;
    while (added) {
        added = false;
        for (auto it : I) {
            if (it.dot < it.rhs.size() && isupper(it.rhs[it.dot])) {
                char B = it.rhs[it.dot];
                for (auto g : grammar) {
                    if (g.lhs == B) {
                        Item newItem = {B, g.rhs, 0};
                        bool exists = false;
                        for (auto x : I)
                            if (sameItem(x, newItem)) exists = true;
                        if (!exists) {
                            I.push_back(newItem);
                            added = true;
                        }
                    }
                }
            }
        }
    }
    return I;
}

// goto
vector<Item> goTo(vector<Item> I, char X) {
    vector<Item> J;
    for (auto it : I) {
        if (it.dot < it.rhs.size() && it.rhs[it.dot] == X) {
            J.push_back({it.lhs, it.rhs, it.dot + 1});
        }
    }
    return closure(J);
}

// check state equality
bool sameState(vector<Item> a, vector<Item> b) {
    if (a.size() != b.size()) return false;
    for (auto i : a) {
        bool found = false;
        for (auto j : b)
            if (sameItem(i, j)) found = true;
        if (!found) return false;
    }
    return true;
}

int main() {
    // Grammar
    grammar.push_back({'S',"CC",0});
    grammar.push_back({'C',"cC",0});
    grammar.push_back({'C',"d",0});

    // I0
    vector<Item> start;
    start.push_back({'S',"CC",0});
    start = closure(start);
    states.push_back(start);

    // Construct states
    for (int i = 0; i < states.size(); i++) {
        set<char> symbols;
        for (auto it : states[i])
            if (it.dot < it.rhs.size())
                symbols.insert(it.rhs[it.dot]);

        for (char X : symbols) {
            vector<Item> next = goTo(states[i], X);
            if (next.empty()) continue;

            int id = -1;
            for (int j = 0; j < states.size(); j++)
                if (sameState(states[j], next)) id = j;

            if (id == -1) {
                id = states.size();
                states.push_back(next);
            }
            transitions[{i, X}] = id;
        }
    }

    // Print states
    for (int i = 0; i < states.size(); i++) {
        cout << "\nI" << i << ":\n";
        for (auto it : states[i]) {
            cout << it.lhs << " -> ";
            for (int k = 0; k < it.rhs.size(); k++) {
                if (k == it.dot) cout << ".";
                cout << it.rhs[k];
            }
            if (it.dot == it.rhs.size()) cout << ".";
            cout << endl;
        }
    }

    return 0;
}

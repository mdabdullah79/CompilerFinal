#include <iostream>
#include <map>
using namespace std;

struct Node {
    string op;
    string left, right;
};

map<string, int> exprMap;   // expression → node index
Node dag[20];
int nodeCount = 0;

// Create or reuse node
int getNode(string op, string left, string right) {
    string key = op + "," + left + "," + right;

    if (exprMap.count(key))
        return exprMap[key];

    dag[nodeCount] = {op, left, right};
    exprMap[key] = nodeCount;
    return nodeCount++;
}

int main() {
    map<string, int> varNode;

    // b + c
    varNode["b"] = getNode("id", "b", "");
    varNode["c"] = getNode("id", "c", "");
    int n1 = getNode("+", "b", "c");

    // a = b + c
    varNode["a"] = n1;

    // d = b + c (reused)
    varNode["d"] = n1;

    // e = a * d
    int n2 = getNode("*", "a", "d");
    varNode["e"] = n2;

    cout << "DAG Nodes\n";
    cout << "Index\tOp\tLeft\tRight\n";

    for (int i = 0; i < nodeCount; i++) {
        cout << i << "\t" << dag[i].op << "\t"
             << dag[i].left << "\t"
             << dag[i].right << endl;
    }

    return 0;
}

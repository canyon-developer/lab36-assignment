#include <fstream>
#include <iostream>
#include <string>
#include "IntBinaryTree.h"
using namespace std;

bool loadCodes(IntBinaryTree &tree) {
    ifstream input("codes.txt");
    if (!input) {
        cerr << "Could not open codes.txt.\n";
        return false;
    }

    string code;
    int recordCount = 0;
    while (input >> code) {
        tree.insertNode(code);
        ++recordCount;
    }
    if (!input.eof()) {
        cerr << "Error reading codes.txt.\n";
        return false;
    }
    cout << "Loaded " << recordCount << " records from codes.txt.\n";
    return true;
}

int main() {
    IntBinaryTree tree;
    if (!loadCodes(tree))
        return 1;
    cout << "Codes in sorted order:\n";
    tree.displayInOrder();
    return 0;
}

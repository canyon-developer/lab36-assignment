#include <fstream>
#include <iostream>
#include <string>
#include "IntBinaryTree.h"
using namespace std;

int main() {
    IntBinaryTree tree;
    ifstream input("codes.txt");
    if (!input) {
        cerr << "Could not open codes.txt.\n";
        return 1;
    }

    string code;
    int recordCount = 0;
    while (input >> code) {
        tree.insertNode(code);
        ++recordCount;
    }
    if (!input.eof()) {
        cerr << "Error reading codes.txt.\n";
        return 1;
    }
    cout << "Loaded " << recordCount << " records from codes.txt.\n";
    cout << "Codes in sorted order:\n";
    tree.displayInOrder();
    return 0;
}

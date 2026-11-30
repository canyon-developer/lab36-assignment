#include <iostream>
#include "IntBinaryTree.h"
using namespace std;

int main() {
    IntBinaryTree tree;
    tree.insertNode("B2");
    tree.insertNode("A1");
    tree.insertNode("C3");

    cout << "String codes in order:\n";
    tree.displayInOrder();
    if (!tree.searchNode("B2") || tree.searchNode("Z9")) {
        cerr << "String search test failed.\n";
        return 1;
    }

    tree.remove("B2");
    if (tree.searchNode("B2")) {
        cerr << "String deletion test failed.\n";
        return 1;
    }
    cout << "After deleting B2:\n";
    tree.displayInOrder();
    cout << "String tests passed.\n";
    return 0;
}

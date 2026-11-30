#include <iostream>
#include "IntBinaryTree.h"
using namespace std;

int main() {
    IntBinaryTree tree;

    // Insert a few integers.
    tree.insertNode(50);
    tree.insertNode(30);
    tree.insertNode(70);

    cout << "Values in sorted order:\n";
    tree.displayInOrder();

    const int target = 50;
    if (tree.searchNode(target)) {
        cout << target << " was found. Removing it.\n";
        tree.remove(target);
    } else {
        cout << target << " was not found.\n";
    }

    return 0;
}
